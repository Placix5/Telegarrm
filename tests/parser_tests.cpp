// Tests del parser y de la construcción del catálogo. Sin framework: se ejecutan con
// `ctest --test-dir build` o directamente con ./build/telegarrm_tests.
// Los casos "reales" reproducen mensajes de canales sincronizados en la Pi (06/10/2026).

#include <cstdint>
#include <ctime>
#include <algorithm>
#include <filesystem>
#include <fstream>
#include <functional>
#include <iostream>
#include <iterator>
#include <limits>
#include <map>
#include <memory>
#include <optional>
#include <set>
#include <sstream>
#include <string>
#include <vector>

#include <unistd.h>
#include <zlib.h>

#include "archive_index.hpp"
#include "archive_lister.hpp"
#include "auth.hpp"
#include "catalog.hpp"
#include "download_manager.hpp"
#include "library.hpp"
#include "metadata.hpp"
#include "process.hpp"
#include "settings.hpp"
#include "telegram_client.hpp"
#include "media_parser.hpp"
#include "tmdb_client.hpp"
#include "tracker.hpp"

namespace {

int checks = 0;
int failures = 0;

std::string show(const std::string& value) { return "\"" + value + "\""; }
// Sin esta sobrecarga, un literal "..." se convertiría a bool antes que a std::string
std::string show(const char* value) { return show(std::string(value)); }
std::string show(int value) { return std::to_string(value); }
std::string show(std::int64_t value) { return std::to_string(value); }
std::string show(bool value) { return value ? "true" : "false"; }
std::string show(const std::optional<int>& value) { return value ? std::to_string(*value) : "(nada)"; }
std::string show(const std::optional<long>& value) { return value ? std::to_string(*value) : "(nada)"; }
std::string show(const std::vector<std::string>& values) {
    std::ostringstream out;
    out << "{";
    for (std::size_t i = 0; i < values.size(); ++i) {
        out << (i ? ", " : "") << show(values[i]);
    }
    out << "}";
    return out.str();
}

template <typename A, typename B>
void checkEq(const A& actual, const B& expected, const char* expression, int line) {
    ++checks;
    if (!(actual == expected)) {
        ++failures;
        std::cerr << "tests/parser_tests.cpp:" << line << ": " << expression << "\n    esperado: " << show(expected)
                  << "\n    obtenido: " << show(actual) << std::endl;
    }
}

#define CHECK_EQ(actual, expected) checkEq((actual), (expected), #actual, __LINE__)
#define CHECK(condition) checkEq(static_cast<bool>(condition), true, #condition, __LINE__)

using Message = DbManager::Message;
using Strings = std::vector<std::string>;

Message photo(std::int64_t id, const std::string& caption) {
    Message message;
    message.messageId = id;
    message.contentType = "messagePhoto";
    message.text = caption;
    return message;
}

Message video(std::int64_t id, const std::string& fileName, std::int64_t size, const std::string& caption = "",
              const std::string& mimeType = "video/x-matroska") {
    Message message;
    message.messageId = id;
    message.contentType = "messageDocument";
    message.fileName = fileName;
    message.fileSize = size;
    message.mimeType = mimeType;
    message.text = caption;
    return message;
}

Message text(std::int64_t id, const std::string& content) {
    Message message;
    message.messageId = id;
    message.contentType = "messageText";
    message.text = content;
    return message;
}

// Fichas reales
const std::string kSpiderManFicha =
    "\xE2\x9C\x85 | Ultimate Spider-Man\n\n\xF0\x9F\x93\x85 | 2015\n\xF0\x9F\x93\xBA | 1080p\n"
    "\xF0\x9F\x8E\xAD | #Acción #Comedia\n\xF0\x9F\x94\x8A | \xF0\x9F\x87\xAA\xF0\x9F\x87\xA6";  // ✅ 📅 📺 🎭 🔊 🇪🇦
const std::string kGeneratorRexFicha = "Generator Rex temporadas 1-3 castellano\ncréditos: @romag_01";

void testEpisodes() {
    {
        const auto e = media::parseEpisode("1x01 - Ultimate Spiderman.mkv");  // Real
        CHECK(e.has_value());
        CHECK_EQ(e->season, 1);
        CHECK_EQ(e->episode, 1);
        CHECK_EQ(e->seriesName, "");
        CHECK_EQ(e->episodeTitle, "Ultimate Spiderman");
    }
    {
        const auto e = media::parseEpisode("Generator Rex #01x01 - El Día Que Todo Cambió.mp4");  // Real
        CHECK(e.has_value());
        CHECK_EQ(e->season, 1);
        CHECK_EQ(e->episode, 1);
        CHECK_EQ(e->seriesName, "Generator Rex");
        CHECK_EQ(e->episodeTitle, "El Día Que Todo Cambió");
    }
    {
        const auto e = media::parseEpisode("The.Office.US.S02E05.720p.WEB-DL.x264.mkv");
        CHECK(e.has_value());
        CHECK_EQ(e->season, 2);
        CHECK_EQ(e->episode, 5);
        CHECK_EQ(e->seriesName, "The Office US");
        CHECK_EQ(e->episodeTitle, "");
    }
    {
        const auto e = media::parseEpisode("Serie S01E01-E02.mkv");
        CHECK(e.has_value());
        CHECK_EQ(e->episode, 1);
        CHECK_EQ(e->episodeEnd, 2);
    }
    {
        const auto e = media::parseEpisode("Serie 3x07-08 - Doble.mkv");
        CHECK(e.has_value());
        CHECK_EQ(e->season, 3);
        CHECK_EQ(e->episode, 7);
        CHECK_EQ(e->episodeEnd, 8);
        CHECK_EQ(e->episodeTitle, "Doble");
    }
    {
        const auto e = media::parseEpisode("Mi Serie T2E10.avi");
        CHECK(e.has_value());
        CHECK_EQ(e->season, 2);
        CHECK_EQ(e->episode, 10);
    }
    {
        const auto e = media::parseEpisode("Mi Serie Temporada 1 Capítulo 3.mp4");
        CHECK(e.has_value());
        CHECK_EQ(e->season, 1);
        CHECK_EQ(e->episode, 3);
    }
    // Sin marcador de episodio: películas, resoluciones y códecs no deben confundirse
    CHECK(!media::parseEpisode("Blade Runner 2049 (2017) 2160p.mkv"));
    CHECK(!media::parseEpisode("Video 1920x1080.mp4"));
    CHECK(!media::parseEpisode("Pelicula.1080p.x264.mkv"));
}

void testFichas() {
    {
        const media::Ficha f = media::parseFicha(kSpiderManFicha);
        CHECK_EQ(f.title, "Ultimate Spider-Man");
        CHECK_EQ(f.year, std::optional<int>(2015));
        CHECK_EQ(f.quality, "1080p");
        CHECK_EQ(f.genres, (Strings{"Acción", "Comedia"}));
        CHECK_EQ(f.languages, Strings{"Castellano"});
    }
    {
        const media::Ficha f = media::parseFicha(kGeneratorRexFicha);
        CHECK_EQ(f.title, "Generator Rex");
        CHECK_EQ(f.year, std::optional<int>());
        CHECK_EQ(f.quality, "");
        CHECK_EQ(f.languages, Strings{"Castellano"});
    }
    {
        // Ficha de película en texto libre
        const media::Ficha f = media::parseFicha(
            "Blade Runner 2049 (2017)\nCiencia ficción\n\xF0\x9F\x87\xAA\xF0\x9F\x87\xB8 Castellano | "
            "\xF0\x9F\x87\xBA\xF0\x9F\x87\xB8 Inglés\n4K HDR");
        CHECK_EQ(f.title, "Blade Runner 2049");
        CHECK_EQ(f.year, std::optional<int>(2017));
        CHECK_EQ(f.quality, "2160p");
        CHECK_EQ(f.languages, (Strings{"Castellano", "Inglés"}));
    }
}

void testHelpers() {
    CHECK_EQ(media::cleanTitle("Ultimate Spider-Man [Castellano] [Arreglado]"), "Ultimate Spider-Man");  // Real
    CHECK_EQ(media::cleanTitle("\xF0\x9F\x94\x90 Close Enough"), "Close Enough");                      // Real (🔐)
    CHECK_EQ(media::cleanTitle("Generator Rex (Castellano)"), "Generator Rex");                        // Real
    CHECK_EQ(media::cleanTitle("Pelicula.Larga.2019.1080p.BluRay.x264.mkv"), "Pelicula Larga 2019");

    CHECK_EQ(media::detectQuality("Serie 4K HDR"), "2160p");
    CHECK_EQ(media::detectQuality("emision 1080i"), "1080p");
    CHECK_EQ(media::detectQuality("sin calidad"), "");

    CHECK_EQ(media::detectYear("Video 1920x1080"), std::optional<int>());
    CHECK_EQ(media::detectYear("Matrix (1999)"), std::optional<int>(1999));

    CHECK_EQ(media::titleKey("Ultimate Spider-Man"), media::titleKey("Ultimate Spiderman"));
    CHECK_EQ(media::titleKey("Teoría De Cuerdas"), "teoriadecuerdas");

    CHECK_EQ(media::detectLanguages("\xF0\x9F\x87\xB2\xF0\x9F\x87\xBD Latino | \xF0\x9F\x87\xBA\xF0\x9F\x87\xB8 Inglés"),
             (Strings{"Latino", "Inglés"}));
    CHECK_EQ(media::detectLanguages("castellano y VOSE"), (Strings{"Castellano", "VOSE"}));

    CHECK(media::isMediaFile("x.mkv", ""));
    CHECK(media::isMediaFile("x.part1.rar", ""));
    CHECK(media::isMediaFile("x.001", ""));
    CHECK(media::isMediaFile("video", "video/mp4"));
    CHECK(!media::isMediaFile("x.pdf", "application/pdf"));
    CHECK(media::isArchive("x.7z"));
    CHECK(!media::isArchive("x.mkv"));
}

std::vector<Catalog::Item> build(std::int64_t chatId, const std::string& title, const std::vector<Message>& messages,
                                 const std::vector<DbManager::Topic>& topics = {}) {
    return Catalog::buildItems({{chatId, title, messages, topics}});
}

Message inTopic(Message message, std::int64_t topicId) {
    message.topicId = topicId;
    return message;
}

const Catalog::Item* findTitle(const std::vector<Catalog::Item>& items, const std::string& title) {
    for (const Catalog::Item& item : items) {
        if (item.title == title) {
            return &item;
        }
    }
    return nullptr;
}

void testCatalogSpiderMan() {
    // Canal real de una serie: ficha, episodios "NxNN - Serie.mkv" y textos de cierre
    const std::vector<Message> messages = {
        photo(1, kSpiderManFicha),
        video(2, "1x01 - Ultimate Spiderman.mkv", 365'000'000),
        video(3, "1x02 - Ultimate Spiderman.mkv", 364'000'000),
        video(4, "2x01 - Ultimate Spiderman.mkv", 429'000'000),
        video(5, "2x02 - Ultimate Spiderman.mkv", 430'000'000),
        text(6, "\xE2\x9C\x85" "FIN DE SERIE" "\xE2\x9C\x85"),
        text(7, "CREDITOS A @LexB9"),
    };
    const auto items = build(-100, "Ultimate Spider-Man [Castellano] [Arreglado]", messages);
    CHECK_EQ(static_cast<int>(items.size()), 1);
    if (items.size() != 1) {
        return;
    }
    const Catalog::Item& item = items[0];
    CHECK_EQ(item.kind, "series");
    CHECK_EQ(item.title, "Ultimate Spider-Man");
    CHECK_EQ(item.year, std::optional<int>(2015));
    CHECK_EQ(item.qualities, Strings{"1080p"});
    CHECK_EQ(item.languages, Strings{"Castellano"});
    CHECK_EQ(item.genres, (Strings{"Acción", "Comedia"}));
    CHECK_EQ(item.anchorMessageId, std::int64_t{1});
    CHECK_EQ(item.posterMessageId, std::int64_t{1});
    CHECK_EQ(item.seasonCount, 2);
    CHECK_EQ(item.episodeCount, 4);
    CHECK_EQ(item.totalSize, std::int64_t{1'588'000'000});
    CHECK(!item.airing);
    // "Ultimate Spiderman" es el nombre de la serie, no el título de cada episodio
    CHECK_EQ(item.releases[0].episodeTitle, "");
}

void testCatalogGeneratorRex() {
    // Canal real: ficha de una línea, portadas de temporada sin pie y enlaces al final
    const std::vector<Message> messages = {
        photo(10, kGeneratorRexFicha),
        photo(11, ""),
        video(12, "Generator Rex #01x01 - El Día Que Todo Cambió.mp4", 268'000'000,
              "Generator Rex #01x01 - El Día Que Todo Cambió", "video/mp4"),
        video(13, "Generator Rex #01x02 - Teoría De Cuerdas.mp4", 263'000'000,
              "Generator Rex #01x02 - Teoría De Cuerdas", "video/mp4"),
        photo(14, ""),
        video(15, "Generator Rex #02x01 - Inicio.mp4", 263'000'000, "", "video/mp4"),
        text(16, "https://t.me/ABTVEsp"),
    };
    const auto items = build(-200, "Generator Rex [Castellano]", messages);
    CHECK_EQ(static_cast<int>(items.size()), 1);
    if (items.size() != 1) {
        return;
    }
    const Catalog::Item& item = items[0];
    CHECK_EQ(item.title, "Generator Rex");
    CHECK_EQ(item.posterMessageId, std::int64_t{10});
    CHECK_EQ(item.seasonCount, 2);
    CHECK_EQ(item.episodeCount, 3);
    CHECK_EQ(item.releases[0].episodeTitle, "El Día Que Todo Cambió");
    CHECK_EQ(item.releases[1].episodeTitle, "Teoría De Cuerdas");
}

void testCatalogLibraryChannel() {
    // Canal "biblioteca" con varias fichas seguidas: cada una abre su propio elemento
    const std::vector<Message> messages = {
        photo(1, "Serie A\n2020 | 720p"),
        video(2, "Serie A S01E01.mkv", 100),
        video(3, "Serie A S01E02.mkv", 100),
        photo(4, "Película B (2010)\n1080p"),
        video(5, "Pelicula.B.2010.1080p.mkv", 2000),
        photo(6, "Película C"),
        video(7, "Pelicula C.part1.rar", 1000, "", ""),
        video(8, "Pelicula C.part2.rar", 500, "", ""),
    };
    const auto items = build(-300, "Mi biblioteca", messages);
    CHECK_EQ(static_cast<int>(items.size()), 3);
    const Catalog::Item* serie = findTitle(items, "Serie A");
    const Catalog::Item* movieB = findTitle(items, "Película B");
    const Catalog::Item* movieC = findTitle(items, "Película C");
    CHECK(serie && movieB && movieC);
    if (!serie || !movieB || !movieC) {
        return;
    }
    CHECK_EQ(serie->kind, "series");
    CHECK_EQ(serie->year, std::optional<int>(2020));
    CHECK_EQ(movieB->kind, "movie");
    CHECK_EQ(movieB->year, std::optional<int>(2010));
    CHECK_EQ(movieB->qualities, Strings{"1080p"});
    // Las dos partes del .rar forman un único archivo lógico
    CHECK_EQ(movieC->kind, "movie");
    CHECK_EQ(static_cast<int>(movieC->releases.size()), 1);
    CHECK_EQ(static_cast<int>(movieC->releases[0].parts.size()), 2);
    CHECK_EQ(movieC->releases[0].size, std::int64_t{1500});
    CHECK(movieC->releases[0].archive);
}

void testCatalogRepeatedSeriesName() {
    // Canal de prueba de Plácido (07/10/2026): sin ficha y con un nombre que no es el de la serie
    std::vector<Message> messages = {video(1, "1x01 - Ultimate Spiderman.mkv", 364'520'659)};
    auto items = build(-5000000001, "Prueba Claude", messages);
    // Con un solo episodio no se sabe si "Ultimate Spiderman" es la serie o el título del episodio
    CHECK(items.size() == 1 && items[0].title == "Prueba Claude");
    // Con dos que lo repiten, es la serie; sigue siendo la misma obra (la identifica su primer archivo)
    messages.push_back(video(2, "1x02 - Ultimate Spiderman.mkv", 364'000'000));
    items = build(-5000000001, "Prueba Claude", messages);
    CHECK(items.size() == 1 && items[0].title == "Ultimate Spiderman" && items[0].anchorMessageId == 1);
    CHECK(items.size() == 1 && items[0].releases[1].episodeTitle.empty());
    // Si el canal se llama como la serie, se queda su título (mejor escrito)
    items = build(-100, "Ultimate Spider-Man [Castellano]", messages);
    CHECK(items.size() == 1 && items[0].title == "Ultimate Spider-Man");
    // Títulos de episodio distintos: no hay nombre repetido
    items = build(-400, "Mi canal", {video(1, "1x01 - Piloto.mkv", 100), video(2, "1x02 - El regreso.mkv", 100)});
    CHECK(items.size() == 1 && items[0].title == "Mi canal");
}

void testCatalogWithoutFicha() {
    // Sin ficha: el título sale de los nombres de fichero; una resubida cuenta como el mismo episodio
    const std::vector<Message> messages = {
        video(1, "Mi Serie 1x01.mkv", 100),
        video(2, "Mi Serie 1x02.mkv", 100),
        video(3, "Mi Serie 1x01.mkv", 120),
    };
    const auto items = build(-400, "Canal", messages);
    CHECK_EQ(static_cast<int>(items.size()), 1);
    if (items.size() != 1) {
        return;
    }
    CHECK_EQ(items[0].anchorMessageId, std::int64_t{1});  // Sin ficha, lo identifica su primer archivo
    CHECK_EQ(items[0].title, "Mi Serie");
    CHECK_EQ(items[0].episodeCount, 2);
    CHECK_EQ(static_cast<int>(items[0].releases.size()), 3);
    // Las dos versiones de 1x01 quedan juntas, por orden de publicación
    CHECK_EQ(items[0].releases[0].parts[0].messageId, std::int64_t{1});
    CHECK_EQ(items[0].releases[1].parts[0].messageId, std::int64_t{3});
}

// --- Formatos reales del canal grande (grupo con temas) ---

const std::vector<DbManager::Topic> kTopics = {
    {2, "Películas", 0}, {4, "Series", 0}, {335, "Series en emisión", 0}, {16088, "Películas 4K", 0}};

void testCatalogMovieVersions() {
    // La misma película en "Películas" (1080p) y en "Películas 4K" (4K HDR), troceada en .zip.00N
    const std::string synopsis = "\n\nSINOPSIS:\n\nDos compañeros de trabajo huyen de un asesino.\n\nCastellano y VO";
    const std::vector<Message> messages = {
        inTopic(photo(100, "El asesino con ojos de corazón (1080p)" + synopsis), 2),
        inTopic(video(101, "El asesino con ojos de corazón (1080p).zip.001", 2'150'000'000, "", ""), 2),
        inTopic(video(102, "El asesino con ojos de corazón (1080p).zip.002", 1'000'000'000, "", ""), 2),
        inTopic(photo(200, "El asesino con ojos de corazón (4K HDR)" + synopsis), 16088),
        inTopic(video(201, "El asesino con ojos de corazón (4K HDR).zip.001", 2'150'000'000, "", ""), 16088),
        inTopic(video(202, "El asesino con ojos de corazón (4K HDR).zip.002", 2'150'000'000, "", ""), 16088),
        inTopic(video(203, "El asesino con ojos de corazón (4K HDR).zip.003", 900'000'000, "", ""), 16088),
    };
    const auto items = build(-500, "Canal Principal", messages, kTopics);
    CHECK_EQ(static_cast<int>(items.size()), 1);
    if (items.size() != 1) {
        return;
    }
    const Catalog::Item& item = items[0];
    CHECK_EQ(item.kind, "movie");
    CHECK_EQ(item.title, "El asesino con ojos de corazón");
    CHECK_EQ(item.qualities, (Strings{"2160p", "1080p"}));
    CHECK_EQ(item.topics, (Strings{"Películas", "Películas 4K"}));
    CHECK_EQ(item.synopsis, "Dos compañeros de trabajo huyen de un asesino.");
    CHECK_EQ(static_cast<int>(item.releases.size()), 2);
    // La mejor versión primero: 4K HDR, tres partes
    CHECK_EQ(item.releases[0].quality, "2160p");
    CHECK(item.releases[0].hdr);
    CHECK_EQ(static_cast<int>(item.releases[0].parts.size()), 3);
    CHECK_EQ(item.releases[0].size, std::int64_t{5'200'000'000});
    CHECK_EQ(item.releases[1].quality, "1080p");
    CHECK(!item.releases[1].hdr);
    CHECK_EQ(item.anchorMessageId, std::int64_t{100});
}

void testCatalogAiringSeries() {
    // Temporadas completas en "Series" y episodios sueltos en "Series en emisión", uno por ficha
    const std::vector<Message> messages = {
        inTopic(photo(10, "Ted Lasso - Temporada 3 (1080p)\n\nSINOPSIS:\n\nUn entrenador.\n\nCastellano, Latino y VOSE"), 4),
        inTopic(video(11, "Ted Lasso 3x01.mkv", 2'000'000'000), 4),
        inTopic(video(12, "Ted Lasso 3x02.mkv", 2'000'000'000), 4),
        inTopic(photo(20, "Ted Lasso - Temporada 4 (1080p)\n\nEpisodio 8\n\nCastellano, Latino y VOSE\n\n"
                          "(Son 3 partes en rar)\n\nEpisodios: [Episodio 1] [Episodios 2 y 3]\n\n"
                          "Temporadas: [Temporada 1] [Temporada 2]"), 335),
        inTopic(video(21, "Ted Lasso 4x08.part1.rar", 2'150'000'000, "", ""), 335),
        inTopic(video(22, "Ted Lasso 4x08.part2.rar", 2'150'000'000, "", ""), 335),
        inTopic(video(23, "Ted Lasso 4x08.part3.rar", 450'000'000, "", ""), 335),
        // Ficha de episodio cuyo archivo no lleva marcador: el episodio sale de la ficha
        inTopic(photo(30, "Ted Lasso - Temporada 4 (1080p)\n\nEpisodio 9"), 335),
        inTopic(video(31, "Ted Lasso nuevo.mkv", 1'500'000'000), 335),
    };
    const auto items = build(-500, "Canal Principal", messages, kTopics);
    CHECK_EQ(static_cast<int>(items.size()), 1);
    if (items.size() != 1) {
        return;
    }
    const Catalog::Item& item = items[0];
    CHECK_EQ(item.kind, "series");
    CHECK_EQ(item.title, "Ted Lasso");
    CHECK(item.airing);
    CHECK_EQ(item.seasonCount, 2);
    CHECK_EQ(item.episodeCount, 4);
    CHECK_EQ(item.languages, (Strings{"Castellano", "Latino", "VOSE"}));
    CHECK_EQ(item.synopsis, "Un entrenador.");
    CHECK_EQ(static_cast<int>(item.releases.size()), 4);
    CHECK_EQ(item.releases[2].season, 4);
    CHECK_EQ(item.releases[2].episode, 8);
    CHECK_EQ(static_cast<int>(item.releases[2].parts.size()), 3);
    CHECK_EQ(item.releases[3].episode, 9);
}

void testCatalogInterleavedTopics() {
    // Mensajes de dos temas intercalados: cada archivo va con la ficha de su tema
    const std::vector<Message> messages = {
        inTopic(photo(1, "Peli A (1080p)"), 2),
        inTopic(photo(2, "Serie B - Temporada 1"), 4),
        inTopic(video(3, "Peli A (1080p).mkv", 100), 2),
        inTopic(video(4, "Serie B 1x01.mkv", 100), 4),
    };
    const auto items = build(-500, "Canal Principal", messages, kTopics);
    CHECK_EQ(static_cast<int>(items.size()), 2);
    const Catalog::Item* movie = findTitle(items, "Peli A");
    const Catalog::Item* series = findTitle(items, "Serie B");
    CHECK(movie && series);
    if (!movie || !series) {
        return;
    }
    CHECK_EQ(movie->kind, "movie");
    CHECK_EQ(static_cast<int>(movie->releases.size()), 1);
    CHECK_EQ(movie->releases[0].parts[0].messageId, std::int64_t{3});
    CHECK_EQ(series->kind, "series");
    CHECK_EQ(series->releases[0].parts[0].messageId, std::int64_t{4});
}

void testCatalogAlternateTitles() {
    // "Hijack (Secuestro en el aire)" y "Secuestro en el aire" son la misma serie
    const std::vector<Message> messages = {
        inTopic(photo(1, "Hijack (Secuestro en el aire) - Temporada 1 (1080p)"), 4),
        inTopic(video(2, "Secuestro en el aire 1x01.mkv", 100), 4),
        inTopic(photo(3, "Secuestro en el aire - Temporada 2 (1080p)"), 4),
        inTopic(video(4, "Secuestro en el aire 2x01.mkv", 100), 4),
    };
    const auto items = build(-500, "Canal Principal", messages, kTopics);
    CHECK_EQ(static_cast<int>(items.size()), 1);
    if (items.size() != 1) {
        return;
    }
    CHECK_EQ(items[0].title, "Hijack");
    CHECK_EQ(items[0].alternateTitles, Strings{"Secuestro en el aire"});
    CHECK_EQ(items[0].seasonCount, 2);

    // D-048: tres películas con "(1080p AV1)" en la ficha (Canal Principal, 10/2026) son tres obras
    const std::vector<Message> av1 = {
        inTopic(photo(10, "Kimetsu no Yaiba: Guardianes de la Noche - La fortaleza infinita (1080p AV1)"), 2),
        inTopic(video(11, "Kimetsu no Yaiba La fortaleza infinita (1080p).mkv", 100), 2),
        inTopic(photo(12, "Obsession [Versión Cines] (1080p AV1)"), 2),
        inTopic(video(13, "Obsession (1080p).mkv", 100), 2),
        inTopic(photo(14, "Mortal Kombat II (1080p AV1)"), 2),
        inTopic(video(15, "Mortal Kombat II (1080p).mkv", 100), 2),
    };
    CHECK_EQ(static_cast<int>(build(-500, "Canal Principal", av1, kTopics).size()), 3);
}

void testCatalogRemakes() {
    // Mismo título y años distintos: dos películas
    const std::vector<Message> messages = {
        inTopic(photo(1, "La guerra de los mundos (2005) (1080p)"), 2),
        inTopic(video(2, "La guerra de los mundos (2005) (1080p).mkv", 100), 2),
        inTopic(photo(3, "La guerra de los mundos (2025) (4K HDR)"), 16088),
        inTopic(video(4, "La guerra de los mundos (2025) (4K HDR).mkv", 100), 16088),
    };
    const auto items = build(-500, "Canal Principal", messages, kTopics);
    CHECK_EQ(static_cast<int>(items.size()), 2);
    std::set<int> years;
    for (const Catalog::Item& item : items) {
        years.insert(item.year.value_or(0));
    }
    CHECK(years == (std::set<int>{2005, 2025}));
}

void testBigChannelFichas() {
    {
        const media::Ficha f = media::parseFicha(
            "Ted Lasso - Temporada 4 (1080p)\n\nEpisodio 8\n\nCastellano, Latino y VOSE\n\n(Son 3 partes en rar)\n\n"
            "Episodios: [Episodio 1] [Episodios 2 y 3] [Episodio 4]\n\nTemporadas: [Temporada 1] [Temporada 2]");
        CHECK_EQ(f.title, "Ted Lasso");
        CHECK_EQ(f.season, 4);
        CHECK_EQ(f.episode, 8);
        CHECK_EQ(f.quality, "1080p");
        CHECK_EQ(f.languages, (Strings{"Castellano", "Latino", "VOSE"}));
    }
    {
        const media::Ficha f = media::parseFicha("Serie - Temporada 2\n\nEpisodios 2 y 3");
        CHECK_EQ(f.episode, 2);
        CHECK_EQ(f.episodeEnd, 3);
    }
    {
        const media::Ficha f = media::parseFicha("Hijack (Secuestro en el aire) - Temporada 1 (1080p)\n\nSINOPSIS:\n\nUn vuelo.");
        CHECK_EQ(f.title, "Hijack");
        CHECK_EQ(f.alternateTitles, Strings{"Secuestro en el aire"});
        CHECK_EQ(f.season, 1);
        CHECK_EQ(f.synopsis, "Un vuelo.");
    }
    {
        const media::Ficha f = media::parseFicha("La guerra de los mundos (2025) (4K HDR)\n\nSINOPSIS:\n\nWill Radford.");
        CHECK_EQ(f.title, "La guerra de los mundos");
        CHECK_EQ(f.year, std::optional<int>(2025));
        CHECK_EQ(f.quality, "2160p");
        CHECK(f.hdr);
        CHECK(f.alternateTitles.empty());
    }
    {
        const media::Ficha f = media::parseFicha(
            "My Hero Academia: Vigilantes - Temporada 1\n\nAudio:\n- Japonés [VO] \n- Español (España) \n"
            "- Español (Latinoamérica) \n- Inglés ");
        CHECK_EQ(f.title, "My Hero Academia: Vigilantes");
        CHECK_EQ(f.languages, (Strings{"Japonés", "Castellano", "Latino", "Inglés"}));
    }
    {
        const media::PartInfo p = media::splitParts("Peli (4K HDR).zip.001");
        CHECK_EQ(p.base, "Peli (4K HDR).zip");
        CHECK_EQ(p.number, 1);
    }
    {
        const media::PartInfo p = media::splitParts("Ted Lasso 4x08.part2.rar");
        CHECK_EQ(p.base, "Ted Lasso 4x08.rar");
        CHECK_EQ(p.number, 2);
    }
    CHECK_EQ(media::splitParts("Serie.7z.010").number, 10);
    {
        // Variante real con guion bajo
        const media::PartInfo p = media::splitParts("Piratas_del_Caribe_1080p_REMUX_part06.rar");
        CHECK_EQ(p.base, "Piratas_del_Caribe_1080p_REMUX.rar");
        CHECK_EQ(p.number, 6);
    }
    CHECK_EQ(media::splitParts("Peli.mkv").number, 0);
    CHECK(media::qualityRank("2160p") > media::qualityRank("1080p"));
    CHECK(media::qualityRank("720p") > media::qualityRank(""));
    CHECK(media::detectHdr("Peli (4K HDR10+)"));
    CHECK(!media::detectHdr("Peli (1080p)"));
}


Message inAlbum(Message message, std::int64_t albumId) {
    message.mediaAlbumId = albumId;
    return message;
}

// Errores reales encontrados al sincronizar el canal grande (06/10/2026)
void testRealRegressions() {
    // "..._2_0x264_..." no es la temporada 0, episodio 264: es el códec
    CHECK(!media::parseEpisode("El_cielo_gira_2004_tmdbid_63619_480pLayer_3_2_0x264_spa_CanalPrincipal.mkv"));
    CHECK(!media::parseEpisode("Pelicula 5.1x264.mkv"));
    // Corchetes al principio: parte del nombre
    CHECK_EQ(media::cleanTitle("[REC] 2 (1080p)"), "REC 2");
    // "Open Matte" es una etiqueta de versión, no un título alternativo
    {
        const media::Ficha f = media::parseFicha("No es país para viejos (Open Matte 1080p)\n\nCastellano, Gallego y VOSE");
        CHECK_EQ(f.title, "No es país para viejos");
        CHECK(f.alternateTitles.empty());
        CHECK_EQ(f.year, std::optional<int>());
    }
    // "(1080p y 1080p REMUX)" no deja "y" como título alternativo (unía cientos de películas)
    CHECK(media::parseFicha("Hokum (1080p y 1080p REMUX)\n\nSINOPSIS:\n\nUn escritor.").alternateTitles.empty());
    CHECK(media::parseFicha("Otra (4K y 1080p)").alternateTitles.empty());
    // El año de la sinopsis no cuenta
    {
        const media::Ficha f = media::parseFicha(
            "Super Mario Bros: La Película (2023) (1080p)\n\nSINOPSIS:\n\nEn 1993 los fontaneros viajan.");
        CHECK_EQ(f.year, std::optional<int>(2023));
    }
    CHECK_EQ(media::detectTmdbId("Alien_Resurrección_1997_tmdbid_8078_Special_Edition_zip"), std::optional<long>(8078));
    CHECK_EQ(media::detectTmdbId("[REC]² (2009) [tmdbid-10664]"), std::optional<long>(10664));
    CHECK_EQ(media::detectTmdbId("Peli (1080p)"), std::optional<long>());
    CHECK_EQ(media::detectTags("Insidious La puerta roja (1080p REMUX)"), Strings{"REMUX"});
    CHECK_EQ(media::detectTags("El último Late Night (4K SDR)"), Strings{"SDR"});
    CHECK_EQ(media::detectTags("Sonic La película (Open Matte 1080p)"), Strings{"Open Matte"});
    CHECK_EQ(media::detectTags("Vaiana (2026) (1080p) [ROTULADO INGLÉS]"), Strings{"Rotulado en inglés"});
    CHECK_EQ(media::detectTags("Nosferatu [V. Ext] (4K HDR)"), Strings{"Extendida"});
    CHECK_EQ(media::cleanTitle("Vaiana (2026) (4K HDR) ROTULADO CASTELLANO"), "Vaiana");
    // El HDR de otra versión mencionado más abajo no cuenta
    CHECK(!media::parseFicha("Vaiana (2026) (1080p)\n\nTambién disponible en 4K HDR").hdr);

    // D-048: los datos técnicos entre paréntesis no son títulos alternativos ("AV1" unía tres películas)
    {
        const media::Ficha f = media::parseFicha(
            "Kimetsu no Yaiba: Guardianes de la Noche - La fortaleza infinita (1080p AV1)\n\nSINOPSIS:\n\nEl arco final.");
        CHECK_EQ(f.title, "Kimetsu no Yaiba: Guardianes de la Noche - La fortaleza infinita");
        CHECK(f.alternateTitles.empty());
    }
    CHECK(media::parseFicha("Ataque a los Titanes: La temporada final (1080p - Versión del Blu-ray)").alternateTitles.empty());
    CHECK(media::parseFicha("The Warriors (Los amos de la noche) (1080p Ultimate Director's Cut)").alternateTitles ==
          Strings{"Los amos de la noche"});
    CHECK(media::parseFicha("Agallas, el perro cobarde - Temporada 1 (DVDRip y 1080p los episodios del 6 al 12)")
              .alternateTitles.empty());
    // Paréntesis que son parte del título: no son alternativos y su texto se queda en el título
    {
        const media::Ficha f = media::parseFicha("Evangelion: 1.0 You Are (Not) Alone (1080p)");
        CHECK_EQ(f.title, "Evangelion: 1.0 You Are Not Alone");
        CHECK(f.alternateTitles.empty());
    }
    CHECK_EQ(media::parseFicha("(Des)encanto - Temporada 1 (1080p)\n\nCastellano y VOSE").title, "Desencanto");
    CHECK_EQ(media::parseFicha("(500) días juntos (1080p)").title, "500 días juntos");
    // Un paréntesis en mitad del título tampoco es un alternativo, aunque no se una al título
    {
        const media::Ficha f = media::parseFicha("Rebel Moon (Parte uno): La niña del fuego (1080p)");
        CHECK_EQ(f.title, "Rebel Moon : La niña del fuego");
        CHECK(f.alternateTitles.empty());
    }
    // Lo que va antes de un guion sigue siendo el final del título
    CHECK(media::parseFicha("Apocalipsis en el instituto (High School of the Dead) - Temporada 1 + OVA (1080p)")
              .alternateTitles == Strings{"High School of the Dead"});
    // El año entre paréntesis sigue fuera del título
    CHECK_EQ(media::parseFicha("Doctor Who (2005) Temporada 3 (1080p)").title, "Doctor Who");
}

void testCatalogFilesWithoutFicha() {
    // En "Películas 4K" se suben películas sin ficha detrás de otra ficha: no son suyas.
    // La película sin ficha se une después con su ficha de "Películas" por el título.
    const std::vector<Message> messages = {
        inTopic(photo(1, "El último Late Night (4K SDR)"), 16088),
        inTopic(inAlbum(video(2, "El último Late Night (4K SDR).zip.001", 2'000, "", ""), 7), 16088),
        inTopic(inAlbum(video(3, "El último Late Night (4K SDR).zip.002", 1'000, "", ""), 7), 16088),
        inTopic(inAlbum(video(4, "Las ovejas detectives (4K HDR).zip.001", 2'000, "", ""), 8), 16088),
        inTopic(inAlbum(video(5, "Las ovejas detectives (4K HDR).zip.002", 2'000, "", ""), 8), 16088),
        inTopic(photo(10, "Las ovejas detectives (1080p)"), 2),
        inTopic(inAlbum(video(11, "Las ovejas detectives (1080p).mkv", 1'500), 9), 2),
    };
    const auto items = build(-500, "Canal Principal", messages, kTopics);
    CHECK_EQ(static_cast<int>(items.size()), 2);
    const Catalog::Item* lateNight = findTitle(items, "El último Late Night");
    const Catalog::Item* sheep = findTitle(items, "Las ovejas detectives");
    CHECK(lateNight && sheep);
    if (!lateNight || !sheep) {
        return;
    }
    CHECK_EQ(static_cast<int>(lateNight->releases.size()), 1);
    CHECK_EQ(lateNight->releases[0].tags, Strings{"SDR"});
    CHECK_EQ(sheep->qualities, (Strings{"2160p", "1080p"}));
    CHECK_EQ(static_cast<int>(sheep->releases.size()), 2);
    CHECK_EQ(sheep->posterMessageId, std::int64_t{10});
}

void testCatalogSharedAlbum() {
    // Real: un álbum con las últimas partes de una película y las primeras de la siguiente
    // (sin ficha), y partes publicadas desordenadas
    const std::vector<Message> messages = {
        inTopic(photo(1, "Hokum (4K SDR)"), 16088),
        inTopic(inAlbum(video(2, "Hokum (4K SDR).zip.001", 1'000, "", ""), 5), 16088),
        inTopic(inAlbum(video(3, "Hokum (4K SDR).zip.002", 1'000, "", ""), 5), 16088),
        inTopic(inAlbum(video(4, "Proyecto Salvación (4K HDR)_part02.rar", 1'000, "", ""), 5), 16088),
        inTopic(inAlbum(video(5, "Proyecto Salvación (4K HDR)_part01.rar", 1'000, "", ""), 5), 16088),
    };
    const auto items = build(-500, "Canal Principal", messages, kTopics);
    CHECK_EQ(static_cast<int>(items.size()), 2);
    const Catalog::Item* project = findTitle(items, "Proyecto Salvación");
    CHECK(project != nullptr);
    if (project) {
        CHECK_EQ(static_cast<int>(project->releases.size()), 1);
        CHECK_EQ(project->releases[0].parts[0].number, 1);
        CHECK_EQ(project->releases[0].parts[0].messageId, std::int64_t{5});
    }
}

void testCatalogDifferentFileName() {
    // El primer archivo tras la ficha (y los de su álbum) son suyos aunque se llamen distinto
    const std::vector<Message> messages = {
        inTopic(photo(1, "El Cuervo (1994) (1080p)"), 2),
        inTopic(inAlbum(video(2, "The Crow 1994 1080p.zip.001", 1'000, "", ""), 3), 2),
        inTopic(inAlbum(video(3, "The Crow 1994 1080p.zip.002", 1'000, "", ""), 3), 2),
        inTopic(photo(4, "Sonic La película (Open Matte 1080p)"), 2),
        inTopic(inAlbum(video(5, "Sonic La película (Open Matte 1080p).mkv", 1'000), 6), 2),
        inTopic(photo(7, "No es país para viejos (Open Matte 1080p)"), 2),
        inTopic(inAlbum(video(8, "No es país para viejos (1080p Open Matte).mkv", 1'000), 9), 2),
    };
    const auto items = build(-500, "Canal Principal", messages, kTopics);
    // "Open Matte" no une a Sonic con No es país para viejos
    CHECK_EQ(static_cast<int>(items.size()), 3);
    const Catalog::Item* crow = findTitle(items, "El Cuervo");
    CHECK(crow != nullptr);
    if (crow) {
        CHECK_EQ(static_cast<int>(crow->releases.size()), 1);
        CHECK_EQ(crow->year, std::optional<int>(1994));
    }
}


// Cola de descargas sobre una BD temporal (fuera del proyecto)
void testDownloadQueue() {
    const std::string path = (std::filesystem::temp_directory_path() /
                              ("telegarrm_tests_" + std::to_string(::getpid()) + ".db")).string();
    std::filesystem::remove(path);
    {
        DbManager db(path);
        CHECK(db.open());

        DbManager::Download download;
        download.chatId = -500;
        download.messageId = 101;
        download.title = "Hokum";
        download.kind = "movie";
        download.name = "Hokum (4K HDR)";
        download.quality = "2160p";
        download.hdr = true;
        download.tags = {"REMUX"};
        download.archive = true;
        download.totalSize = 3000;
        download.libraryRoot = "/biblioteca/elegida";
        download.parts = {{101, 1, "Hokum.part01.rar", 2000, 0, ""}, {102, 2, "Hokum.part02.rar", 1000, 0, ""}};

        const auto first = db.addDownload(download);
        CHECK(first.ok);
        // El mismo archivo no se puede encolar dos veces mientras esté activo
        const auto again = db.addDownload(download);
        CHECK(again.duplicate);
        CHECK_EQ(again.id, first.id);

        auto next = db.nextQueuedDownload();
        CHECK(next.has_value());
        if (next) {
            CHECK_EQ(static_cast<int>(next->parts.size()), 2);
            CHECK_EQ(next->tags, Strings{"REMUX"});
            CHECK_EQ(next->libraryRoot, "/biblioteca/elegida");
            CHECK(next->hdr && next->archive);
        }

        // Interrumpida a medias: al arrancar vuelve a la cola con su progreso
        CHECK(db.setDownloadStatus(first.id, "downloading"));
        CHECK(db.updateDownloadProgress(first.id, 2000, {{101, 1, "Hokum.part01.rar", 2000, 2000, "/tmp/x"}}));
        CHECK_EQ(db.requeueInterruptedDownloads(), 1);
        next = db.getDownload(first.id);
        CHECK(next && next->status == "queued");
        CHECK(next && next->downloadedSize == 2000);
        CHECK(next && next->libraryRoot == "/biblioteca/elegida");
        CHECK(next && next->parts[0].localPath == "/tmp/x");

        // Cancelada, ya se puede volver a encolar (es otra descarga)
        CHECK(db.setDownloadStatus(first.id, "cancelled"));
        const auto retry = db.addDownload(download);
        CHECK(retry.ok);
        CHECK(retry.id != first.id);
        CHECK_EQ(static_cast<int>(db.listDownloads().size()), 2);

        // Borrar una descarga borra sus partes (en cascada)
        CHECK(db.deleteDownload(first.id));
        CHECK(!db.getDownload(first.id));
        CHECK_EQ(static_cast<int>(db.listDownloads().size()), 1);
    }
    std::filesystem::remove(path);
    std::filesystem::remove(path + "-wal");
    std::filesystem::remove(path + "-shm");
}


void testLibraryNames() {
    using library::WorkInfo;
    CHECK_EQ(library::sanitizeName("Batman: El regreso del Caballero Oscuro"), "Batman - El regreso del Caballero Oscuro");
    CHECK_EQ(library::sanitizeName("AC/DC: ¿Qué? *Live*"), "AC DC - ¿Qué Live");  // "?" no vale en Windows ni Samba
    CHECK_EQ(library::sanitizeName("Etc..."), "Etc");
    CHECK_EQ(library::sanitizeName("   "), "Sin título");
    {
        // Recorte sin partir caracteres UTF-8 (cada "ñ" son dos bytes)
        const std::string longName = library::sanitizeName(std::string(300, 'a') + std::string(100, '\xC3') );
        CHECK(longName.size() <= 180);
        std::string accents;
        for (int i = 0; i < 120; ++i) {
            accents += "ñ";
        }
        const std::string cut = library::sanitizeName(accents);
        CHECK(cut.size() <= 180 && cut.size() % 2 == 0);
    }
    CHECK_EQ(library::workFolderName(WorkInfo{"Ted Lasso", 2020, 97546}), "Ted Lasso (2020) [tmdbid-97546]");
    CHECK_EQ(library::workFolderName(WorkInfo{"Ted Lasso", std::nullopt, 0}), "Ted Lasso");
    CHECK_EQ(library::seasonFolderName(4), "Season 04");
    CHECK_EQ(library::movieFileName(WorkInfo{"Hokum", 2025, 1}, "4K HDR", ".mkv"), "Hokum (2025) - 4K HDR.mkv");
    CHECK_EQ(library::movieFileName(WorkInfo{"Hokum", 2025, 1}, "", ".mkv"), "Hokum (2025).mkv");
    CHECK_EQ(library::episodeFileName(WorkInfo{"Ted Lasso", 2020, 1}, 4, 8, 0, "1080p", ".mkv"), "Ted Lasso S04E08 - 1080p.mkv");
    CHECK_EQ(library::episodeFileName(WorkInfo{"Serie", std::nullopt, 0}, 1, 2, 3, "", ".mp4"), "Serie S01E02-E03.mp4");
    CHECK_EQ(library::versionLabel("2160p", true, {"REMUX"}), "4K HDR REMUX");
    CHECK_EQ(library::versionLabel("1080p", false, {}), "1080p");
    CHECK_EQ(library::versionLabel("", false, {}), "");
}

void testProcessWithoutShell() {
    // Sin shell: el ";" llega tal cual como argumento, no ejecuta nada más
    const process::Result result = process::run({"/bin/echo", "hola; rm -rf /"}, nullptr, nullptr);
    CHECK(result.started);
    CHECK_EQ(result.exitCode, 0);
    CHECK_EQ(result.output, "hola; rm -rf /\n");
    const process::Result missing = process::run({"/no/existe"}, nullptr, nullptr);
    CHECK(!missing.started);
}

void writeFile(const std::filesystem::path& path, std::size_t size, char fill) {
    std::filesystem::create_directories(path.parent_path());
    std::ofstream out(path, std::ios::binary);
    std::string data(size, fill);
    // Contenido variado para que el zip no lo comprima casi a nada (y se trocee en varias partes)
    for (std::size_t i = 0; i < data.size(); ++i) {
        data[i] = static_cast<char>((i * 2654435761u + static_cast<unsigned char>(fill)) >> 13);
    }
    out.write(data.data(), static_cast<std::streamsize>(data.size()));
}

void testLibraryImport() {
    namespace fs = std::filesystem;
    const fs::path base = fs::temp_directory_path() / ("telegarrm_import_" + std::to_string(::getpid()));
    fs::remove_all(base);
    const fs::path buffer = base / "descargas";
    const fs::path movies = base / "peliculas";
    const fs::path series = base / "series";
    fs::create_directories(movies);
    fs::create_directories(series);

    // 1) Película sin comprimir: se mueve con su nombre de Jellyfin
    writeFile(buffer / "documents" / "Peli.Original.1080p.mkv", 5000, 'p');
    library::ImportRequest movie;
    movie.id = 1;
    movie.kind = "movie";
    movie.work = {"Batman: El regreso", 2012, 123};
    movie.quality = "1080p";
    movie.parts = {(buffer / "documents" / "Peli.Original.1080p.mkv").string()};
    movie.libraryRoot = movies.string();
    const library::ImportResult moved = library::importRelease(movie, nullptr, nullptr);
    CHECK(moved.ok);
    CHECK(fs::exists(movies / "Batman - El regreso (2012) [tmdbid-123]" / "Batman - El regreso (2012) - 1080p.mkv"));
    CHECK(!fs::exists(movie.parts[0]));

    // 2) Temporada en un zip troceado: episodios a "Season 01", la muestra y el .nfo fuera
    const std::string sevenZip = library::findSevenZip();
    if (sevenZip.empty()) {
        std::cout << "(7-Zip no está instalado: se omite la prueba con comprimidos)" << std::endl;
    } else {
        const fs::path source = base / "origen";
        writeFile(source / "Serie 1x01.mkv", 6000, 'a');
        writeFile(source / "Serie 1x02.mkv", 6000, 'b');
        writeFile(source / "sample.mkv", 500, 'c');
        writeFile(source / "info.nfo", 100, 'd');
        fs::create_directories(buffer / "documents");
        const process::Result packed = process::run(
            {sevenZip, "a", "-tzip", "-mx0", "-v4k", (buffer / "documents" / "Pack.zip").string(),
             (source / "Serie 1x01.mkv").string(), (source / "Serie 1x02.mkv").string(),
             (source / "sample.mkv").string(), (source / "info.nfo").string()},
            nullptr, nullptr);
        CHECK_EQ(packed.exitCode, 0);

        std::vector<std::string> parts;
        for (const auto& entry : fs::directory_iterator(buffer / "documents")) {
            if (entry.path().filename().string().rfind("Pack.zip.", 0) == 0) {
                parts.push_back(entry.path().string());
            }
        }
        std::sort(parts.begin(), parts.end());
        CHECK(parts.size() > 1);  // De verdad está troceado

        library::ImportRequest season;
        season.id = 2;
        season.kind = "series";
        season.work = {"Serie", 2021, 0};
        season.archive = true;
        season.parts = parts;
        season.libraryRoot = series.string();
        int lastPercent = -1;
        const library::ImportResult imported =
            library::importRelease(season, [&lastPercent](int percent) { lastPercent = percent; }, nullptr);
        CHECK(imported.ok);
        if (!imported.ok) {
            std::cerr << "    error: " << imported.error << std::endl;
        }
        const fs::path seasonDir = series / "Serie (2021)" / "Season 01";
        CHECK(fs::exists(seasonDir / "Serie S01E01.mkv"));
        CHECK(fs::exists(seasonDir / "Serie S01E02.mkv"));
        CHECK(!fs::exists(series / "Serie (2021)" / "extras"));  // La muestra no se importa
        CHECK_EQ(static_cast<int>(imported.files.size()), 2);
        CHECK(!fs::exists(parts.front()));                      // El búfer queda libre
        CHECK(!fs::exists(series / ".telegarrm"));              // Sin temporales
    }
    fs::remove_all(base);
}

}  // namespace


// --- Seguimiento (Fase 4, D-035) ---

Message at(Message message, std::int64_t date) {
    message.date = date;
    return message;
}

using Action = tracking::Action;

// Archivos ya descargados o puestos en cola, por su primera parte
std::function<bool(const Catalog::Release&)> handledIds(std::set<std::int64_t> ids) {
    return [ids](const Catalog::Release& release) { return ids.count(release.parts.front().messageId) > 0; };
}

const Catalog::Release* releaseAt(const Catalog::Item& item, std::size_t index) {
    return index < item.releases.size() ? &item.releases[index] : nullptr;
}

void testTrackingRules() {
    using tracking::versionRank;
    // Resolución, después HDR, después REMUX; las ediciones no cuentan
    CHECK(versionRank("2160p", false, {}) > versionRank("1080p", true, {"REMUX"}));
    CHECK(versionRank("1080p", true, {}) > versionRank("1080p", false, {"REMUX"}));
    CHECK(versionRank("1080p", false, {"REMUX"}) > versionRank("1080p", false, {}));
    CHECK_EQ(versionRank("1080p", false, {"Extendida"}), versionRank("1080p", false, {}));
    CHECK(versionRank("720p", false, {}) > versionRank("", false, {}));

    CHECK(tracking::withinQuality("2160p", ""));
    CHECK(!tracking::withinQuality("2160p", "1080p"));
    CHECK(tracking::withinQuality("1080p", "1080p"));
    CHECK(!tracking::withinQuality("1080p", "720p"));
    CHECK(tracking::withinQuality("", "720p"));  // Calidad desconocida: cabe

    // ¿Están publicadas todas las partes?
    Catalog::Release single;
    single.parts = {{1, "Peli.mkv", 1000, 0}};
    single.date = 1000;
    CHECK(tracking::releaseComplete(single, 1000));
    Catalog::Release split;
    split.date = 1000;
    split.parts = {{1, "Serie 4x08.part1.rar", 2000, 1}, {2, "Serie 4x08.part2.rar", 2000, 2}};
    CHECK(!tracking::releaseComplete(split, 1060));        // Todas llenas: puede faltar la última
    CHECK(tracking::releaseComplete(split, 1000 + 7200));  // Dos horas sin partes nuevas
    split.parts.push_back({3, "Serie 4x08.part3.rar", 500, 3});
    CHECK(tracking::releaseComplete(split, 1060));         // La última es más pequeña
    Catalog::Release gap;
    gap.date = 1000;
    gap.parts = {{2, "Peli.zip.002", 2000, 2}, {3, "Peli.zip.003", 500, 3}};
    CHECK(!tracking::releaseComplete(gap, 1000 + 7200));   // Falta la primera
}

void testTrackingSeries() {
    // Serie en emisión (formato real del tema "Series en emisión"): se sigue en el instante 1500
    std::vector<Message> messages = {
        at(inTopic(photo(10, "Ted Lasso - Temporada 4 (1080p)\n\nEpisodio 8\n\n(Son 3 partes en rar)"), 335), 1000),
        at(inTopic(video(11, "Ted Lasso 4x08.part1.rar", 2'147'483'648, "", ""), 335), 1000),
        at(inTopic(video(12, "Ted Lasso 4x08.part2.rar", 2'147'483'648, "", ""), 335), 1000),
        at(inTopic(video(13, "Ted Lasso 4x08.part3.rar", 448'497'302, "", ""), 335), 1000),
        at(inTopic(photo(20, "Ted Lasso - Temporada 4 (1080p)\n\nEpisodio 9"), 335), 2000),
        at(inTopic(video(21, "Ted Lasso 4x09.mkv", 3'920'306'847), 335), 2000),
    };
    const tracking::Rule rule{1500, ""};
    const std::vector<tracking::Owned> none;
    auto items = build(-500, "Canal Principal", messages, kTopics);
    CHECK_EQ(static_cast<int>(items.size()), 1);
    if (items.size() != 1) {
        return;
    }

    // 1) Solo el episodio publicado después de seguir
    tracking::Plan plan = tracking::plan(items[0], rule, none, handledIds({}), 3000);
    CHECK_EQ(static_cast<int>(plan.actions.size()), 1);
    CHECK(!plan.waiting);
    if (plan.actions.size() == 1) {
        const Catalog::Release* chosen = releaseAt(items[0], plan.actions[0].release);
        CHECK(plan.actions[0].type == Action::Type::NewEpisode);
        CHECK(chosen && chosen->episode == 9);
    }
    // Ya en cola (o descargado): no se repite
    plan = tracking::plan(items[0], rule, none, handledIds({21}), 3000);
    CHECK_EQ(static_cast<int>(plan.actions.size()), 0);

    // 2) Episodio 10 a medio publicar (dos partes llenas): se espera
    messages.push_back(at(inTopic(photo(30, "Ted Lasso - Temporada 4 (1080p)\n\nEpisodio 10"), 335), 2500));
    messages.push_back(at(inTopic(video(31, "Ted Lasso 4x10.part1.rar", 2'147'483'648, "", ""), 335), 2500));
    messages.push_back(at(inTopic(video(32, "Ted Lasso 4x10.part2.rar", 2'147'483'648, "", ""), 335), 2500));
    items = build(-500, "Canal Principal", messages, kTopics);
    plan = tracking::plan(items[0], rule, none, handledIds({21}), 2600);
    CHECK_EQ(static_cast<int>(plan.actions.size()), 0);
    CHECK(plan.waiting);
    // Llega la última parte: ya se puede descargar
    messages.push_back(at(inTopic(video(33, "Ted Lasso 4x10.part3.rar", 300'000'000, "", ""), 335), 2700));
    items = build(-500, "Canal Principal", messages, kTopics);
    plan = tracking::plan(items[0], rule, none, handledIds({21}), 2800);
    CHECK_EQ(static_cast<int>(plan.actions.size()), 1);
    CHECK(!plan.waiting);
    if (plan.actions.size() == 1) {
        const Catalog::Release* chosen = releaseAt(items[0], plan.actions[0].release);
        CHECK(chosen && chosen->episode == 10 && chosen->parts.size() == 3);
    }

    // 3) El canal vuelve a subir la temporada (después de seguirla): el 4x08 no es nuevo
    messages.push_back(at(inTopic(photo(40, "Ted Lasso - Temporada 4 (1080p)\n\nSINOPSIS:\n\nOtra vez."), 4), 3000));
    messages.push_back(at(inTopic(video(41, "Ted Lasso 4x08.mkv", 3'000'000'000), 4), 3000));
    items = build(-500, "Canal Principal", messages, kTopics);
    plan = tracking::plan(items[0], rule, none, handledIds({21, 31}), 3100);
    CHECK_EQ(static_cast<int>(plan.actions.size()), 0);

    // 4) Versión mejor (4K) del 4x09, que ya está en la biblioteca en 1080p
    messages.push_back(at(inTopic(video(50, "Ted Lasso 4x09 4K HDR.mkv", 9'000'000'000), 4), 3500));
    items = build(-500, "Canal Principal", messages, kTopics);
    std::vector<tracking::Owned> owned = {{7, "completed", tracking::versionRank("1080p", false, {}), "1080p", 4, 9, 0}};
    plan = tracking::plan(items[0], rule, owned, handledIds({21, 31}), 3600);
    CHECK_EQ(static_cast<int>(plan.actions.size()), 1);
    if (plan.actions.size() == 1) {
        const Action& action = plan.actions[0];
        const Catalog::Release* chosen = releaseAt(items[0], action.release);
        CHECK(action.type == Action::Type::Upgrade);
        CHECK(chosen && chosen->parts.front().messageId == 50);
        CHECK_EQ(static_cast<int>(action.replaces.size()), 1);
        CHECK(action.cancel.empty());
        CHECK_EQ(action.previousLabel, "1080p");
    }
    // Con calidad máxima 1080p, el 4K no se pide
    plan = tracking::plan(items[0], {1500, "1080p"}, owned, handledIds({21, 31}), 3600);
    CHECK_EQ(static_cast<int>(plan.actions.size()), 0);
    // Si la de 1080p aún estaba en cola sin empezar, se cancela en vez de sustituirse después
    owned[0].status = "queued";
    plan = tracking::plan(items[0], rule, owned, handledIds({21, 31}), 3600);
    CHECK(plan.actions.size() == 1 && plan.actions[0].cancel.size() == 1 && plan.actions[0].replaces.empty());
    // Un vídeo de la biblioteca que no viene de una descarga también se mejora; lo sustituye la importación
    owned[0] = {0, "completed", tracking::versionRank("1080p", false, {}), "1080p", 4, 9, 0};
    plan = tracking::plan(items[0], rule, owned, handledIds({21, 31}), 3600);
    CHECK(plan.actions.size() == 1 && plan.actions[0].type == Action::Type::Upgrade && plan.actions[0].replaces.empty() &&
          plan.actions[0].previousLabel == "1080p");
    // Una versión igual o peor no es una mejora
    owned[0] = {7, "completed", tracking::versionRank("2160p", true, {}), "4K HDR", 4, 9, 0};
    plan = tracking::plan(items[0], rule, owned, handledIds({21, 31}), 3600);
    CHECK_EQ(static_cast<int>(plan.actions.size()), 0);
}

void testTrackingMovies() {
    std::vector<Message> messages = {
        at(inTopic(photo(10, "Dune (2021) (1080p)\n\nSINOPSIS:\n\nArena."), 2), 1000),
        at(inTopic(video(11, "Dune (2021) 1080p.mkv", 4'000'000'000), 2), 1000),
    };
    const tracking::Rule rule{1500, ""};
    auto items = build(-500, "Canal Principal", messages, kTopics);
    CHECK_EQ(static_cast<int>(items.size()), 1);
    if (items.size() != 1) {
        return;
    }
    // Seguir no descarga lo que ya estaba publicado
    tracking::Plan plan = tracking::plan(items[0], rule, {}, handledIds({}), 2000);
    CHECK_EQ(static_cast<int>(plan.actions.size()), 0);

    // Se publica en 4K (y en 3D, que nunca se elige solo): sin tenerla, se descarga la 4K
    messages.push_back(at(inTopic(photo(20, "Dune (2021) (4K HDR)\n\nSINOPSIS:\n\nArena."), 16088), 3000));
    messages.push_back(at(inTopic(video(21, "Dune (2021) 4K HDR 3D.mkv", 30'000'000'000), 16088), 3000));
    messages.push_back(at(inTopic(video(22, "Dune (2021) 4K HDR.mkv", 20'000'000'000), 16088), 3000));
    items = build(-500, "Canal Principal", messages, kTopics);
    CHECK_EQ(static_cast<int>(items.size()), 1);
    if (items.size() != 1) {
        return;
    }
    plan = tracking::plan(items[0], rule, {}, handledIds({}), 3100);
    CHECK_EQ(static_cast<int>(plan.actions.size()), 1);
    if (plan.actions.size() == 1) {
        const Catalog::Release* chosen = releaseAt(items[0], plan.actions[0].release);
        CHECK(plan.actions[0].type == Action::Type::NewMovie);
        CHECK(chosen && chosen->parts.front().messageId == 22);
    }
    // Con la de 1080p descargada (antes de seguirla), la 4K es una mejora
    const std::vector<tracking::Owned> owned = {{3, "completed", tracking::versionRank("1080p", false, {}), "1080p", 0, 0, 0}};
    plan = tracking::plan(items[0], rule, owned, handledIds({11}), 3100);
    CHECK(plan.actions.size() == 1 && plan.actions[0].type == Action::Type::Upgrade &&
          plan.actions[0].replaces == std::vector<std::int64_t>{3});
}

void testFollowsDatabase() {
    namespace fs = std::filesystem;
    const fs::path base = fs::temp_directory_path() / ("telegarrm_follows_" + std::to_string(::getpid()));
    fs::remove_all(base);
    fs::create_directories(base);
    {
        DbManager db((base / "test.db").string());
        CHECK(db.open());

        DbManager::Follow follow;
        follow.kind = "series";
        follow.title = "Ted Lasso";
        follow.year = 2020;
        follow.workKey = "series|tedlasso|2020";
        follow.chatId = -500;
        follow.anchorId = 10;
        follow.maxQuality = "1080p";
        const auto id = db.addFollow(follow);
        CHECK(id.has_value());
        CHECK(db.updateFollowQuality(*id, ""));
        follow.id = *id;
        follow.anchorId = 20;
        follow.tmdbId = 97546;
        CHECK(db.updateFollowWork(follow));
        const auto stored = db.getFollow(*id);
        CHECK(stored && stored->maxQuality.empty() && stored->anchorId == 20 && stored->tmdbId == 97546);
        CHECK(stored && stored->year == std::optional<int>(2020) && stored->createdAt > 0);
        CHECK_EQ(static_cast<int>(db.listFollows().size()), 1);

        // Descarga automática: origen, seguimiento, sustituciones y archivos colocados
        DbManager::Download download;
        download.chatId = -500;
        download.messageId = 21;
        download.title = "Ted Lasso";
        download.kind = "series";
        download.name = "Ted Lasso 4x09";
        download.totalSize = 100;
        download.origin = "auto";
        download.followId = *id;
        download.replaces = {3, 4};
        download.parts = {{21, 0, "Ted Lasso 4x09.mkv", 100, 0, ""}};
        const auto added = db.addDownload(download);
        CHECK(added.ok);
        CHECK(db.setDownloadLibrary(added.id, "/srv/media/series/Ted Lasso", {"/a.mkv", "/a.srt"}));
        const auto saved = db.getDownload(added.id);
        CHECK(saved && saved->origin == "auto" && saved->followId == std::optional<std::int64_t>(*id));
        CHECK(saved && saved->replaces == (std::vector<std::int64_t>{3, 4}));
        CHECK(saved && saved->libraryFiles == (Strings{"/a.mkv", "/a.srt"}));
        // Las manuales siguen siendo manuales
        download.messageId = 22;
        download.origin.clear();
        download.followId.reset();
        download.replaces.clear();
        const auto manual = db.addDownload(download);
        const auto manualSaved = db.getDownload(manual.id);
        CHECK(manualSaved && manualSaved->origin == "manual" && !manualSaved->followId && manualSaved->replaces.empty());

        CHECK(db.addAutoRelease(-500, 21, *id));
        CHECK(db.addAutoRelease(-500, 21, *id));  // Repetido: se ignora
        CHECK_EQ(static_cast<int>(db.listAutoReleases().size()), 1);

        // Historial: del más reciente al más antiguo, por páginas
        for (int i = 1; i <= 3; ++i) {
            CHECK(db.addActivity({0, 1000 + i, "completed", "Entrada " + std::to_string(i), -500, 21, *id, added.id}));
        }
        const auto page = db.listActivity(2, 0);
        CHECK(page.size() == 2 && page[0].message == "Entrada 3" && page[1].message == "Entrada 2");
        const auto next = page.empty() ? std::vector<DbManager::Activity>{} : db.listActivity(2, page.back().id);
        CHECK(next.size() == 1 && next[0].message == "Entrada 1" && next[0].downloadId == added.id);

        CHECK(db.deleteFollow(*id));
        CHECK(!db.getFollow(*id));
        CHECK(db.listFollows().empty());
    }
    fs::remove_all(base);
}

void testFollowMatching() {
    namespace fs = std::filesystem;
    const fs::path base = fs::temp_directory_path() / ("telegarrm_match_" + std::to_string(::getpid()));
    fs::remove_all(base);
    fs::create_directories(base);
    {
        DbManager db((base / "test.db").string());
        CHECK(db.open());
        Catalog catalog(db);
        TmdbClient tmdb(db, "", (base / "images").string());
        MetadataService metadata(db, catalog, tmdb);

        const std::vector<Message> messages = {
            at(inTopic(photo(10, "Ted Lasso - Temporada 3 (1080p)"), 4), 1000),
            at(inTopic(video(11, "Ted Lasso 3x01.mkv", 1000), 4), 1000),
            at(inTopic(photo(20, "Ted Lasso - Temporada 4 (1080p)\n\nEpisodio 9"), 335), 2000),
            at(inTopic(video(21, "Ted Lasso 4x09.mkv", 1000), 335), 2000),
        };
        std::vector<Catalog::ItemPtr> items;
        for (Catalog::Item& item : build(-500, "Canal Principal", messages, kTopics)) {
            items.push_back(std::make_shared<const Catalog::Item>(std::move(item)));
        }
        CHECK_EQ(static_cast<int>(items.size()), 1);
        if (items.size() != 1) {
            return;
        }

        DbManager::Follow byAnchor = tracking::followFor(*items[0], metadata);
        byAnchor.anchorId = 20;  // Cualquier ficha de la obra vale
        DbManager::Follow byKey = tracking::followFor(*items[0], metadata);
        byKey.anchorId = 999;    // La ficha ya no existe: por la clave de obra
        DbManager::Follow gone = byKey;
        gone.workKey = "series|otraserie|";
        const auto matches = tracking::matchFollows(items, {byAnchor, byKey, gone}, metadata);
        CHECK(matches.size() == 3 && matches[0].item == items[0] && matches[1].item == items[0] && !matches[2].item);
        CHECK_EQ(byAnchor.workKey, MetadataService::workKey(*items[0]));
    }
    fs::remove_all(base);
}

void testRemoveReplacedFiles() {
    namespace fs = std::filesystem;
    const fs::path base = fs::temp_directory_path() / ("telegarrm_replace_" + std::to_string(::getpid()));
    fs::remove_all(base);
    const fs::path movies = base / "peliculas";
    const fs::path folder = movies / "Dune (2021) [tmdbid-438631]";
    const fs::path old = folder / "Dune (2021) - 1080p.mkv";
    const fs::path oldSubtitle = folder / "Dune (2021) - 1080p.Spanish.srt";
    const fs::path fresh = folder / "Dune (2021) - 4K HDR.mkv";
    const fs::path outside = base / "otra" / "importante.mkv";
    const fs::path episode = base / "series" / "Serie (2020)" / "Season 01" / "Serie S01E01 - 1080p.mkv";
    for (const fs::path& file : {old, oldSubtitle, fresh, outside, episode}) {
        writeFile(file, 10, 'x');
    }
    std::error_code ec;
    fs::create_symlink(outside, folder / "enlace.mkv", ec);

    // Nada fuera de la biblioteca, ni enlaces, ni la versión nueva
    const std::size_t removed = library::removeFiles(
        {old.string(), oldSubtitle.string(), fresh.string(), outside.string(), (folder / "enlace.mkv").string(),
         (movies / ".." / "otra" / "importante.mkv").string(), (folder / "no-existe.mkv").string()},
        {movies.string()}, {fresh.string()});
    CHECK_EQ(static_cast<int>(removed), 2);
    CHECK(!fs::exists(old) && !fs::exists(oldSubtitle));
    CHECK(fs::exists(fresh) && fs::exists(outside));
    CHECK(fs::is_symlink(folder / "enlace.mkv"));

    // El episodio sustituido se va con sus carpetas vacías, pero la biblioteca se queda
    CHECK_EQ(static_cast<int>(library::removeFiles({episode.string()}, {movies.string(), (base / "series").string()}, {})), 1);
    CHECK(!fs::exists(base / "series" / "Serie (2020)"));
    CHECK(fs::exists(base / "series"));
    // Sin bibliotecas definidas no se borra nada
    CHECK_EQ(static_cast<int>(library::removeFiles({fresh.string()}, {"", "/"}, {})), 0);
    CHECK(fs::exists(fresh));
    fs::remove_all(base);
}


void testVideoQuality() {
    CHECK_EQ(library::qualityFromSize(3840, 2160), "2160p");
    CHECK_EQ(library::qualityFromSize(3840, 1600), "2160p");  // Panorámica
    CHECK_EQ(library::qualityFromSize(1920, 1080), "1080p");
    CHECK_EQ(library::qualityFromSize(1920, 800), "1080p");
    CHECK_EQ(library::qualityFromSize(1280, 720), "720p");
    CHECK_EQ(library::qualityFromSize(1280, 534), "720p");
    CHECK_EQ(library::qualityFromSize(720, 576), "576p");
    CHECK_EQ(library::qualityFromSize(720, 480), "480p");
    CHECK_EQ(library::qualityFromSize(640, 360), "360p");
    CHECK_EQ(library::qualityFromSize(0, 0), "");

    // Salidas reales de ffprobe en la Pi (07/10/2026)
    const auto spiderMan = library::parseProbe(
        R"({"programs":[],"stream_groups":[],"streams":[{"codec_name":"h264","width":1280,"height":720}]})");
    CHECK(spiderMan && spiderMan->quality == "720p" && !spiderMan->hdr);
    const auto muppets = library::parseProbe(
        R"({"streams":[{"codec_name":"hevc","width":3840,"height":2160,"color_space":"bt2020nc",)"
        R"("color_transfer":"smpte2084","color_primaries":"bt2020"}]})");
    CHECK(muppets && muppets->quality == "2160p" && muppets->hdr == std::optional<bool>(true));
    const auto sdr = library::parseProbe(R"({"streams":[{"width":1920,"height":1080,"color_transfer":"bt709"}]})");
    CHECK(sdr && sdr->hdr == std::optional<bool>(false));
    const auto dolby = library::parseProbe(
        R"({"streams":[{"width":3840,"height":2160,"side_data_list":[{"side_data_type":"DOVI configuration record"}]}]})");
    CHECK(dolby && dolby->hdr == std::optional<bool>(true));
    // Avisos antes del JSON, archivo no reconocido y salida rota
    CHECK(library::parseProbe("[mkv] aviso\n{\"streams\":[{\"width\":1280,\"height\":720}]}").has_value());
    CHECK(!library::parseProbe("roto.mkv: Invalid data found when processing input\n{}"));
    CHECK(!library::parseProbe("{\"streams\":[{\"width\":"));
}

void testLibraryProbe() {
    namespace fs = std::filesystem;
    const char* ffmpeg = "/usr/bin/ffmpeg";
    if (library::findFfprobe().empty() || ::access(ffmpeg, X_OK) != 0) {
        std::cout << "(ffmpeg no está instalado: se omite la prueba con vídeos reales)" << std::endl;
        return;
    }
    const fs::path base = fs::temp_directory_path() / ("telegarrm_probe_" + std::to_string(::getpid()));
    fs::remove_all(base);
    fs::create_directories(base / "descargas");
    fs::create_directories(base / "series");
    // Un fotograma de 1280x720, aunque el nombre y la ficha digan 1080p
    const fs::path video = base / "descargas" / "1x02 - Ultimate Spiderman 1080p.mkv";
    const process::Result made = process::run({ffmpeg, "-v", "error", "-y", "-f", "lavfi", "-i",
                                               "color=c=black:s=1280x720:d=0.04", "-frames:v", "1", "-c:v", "ffv1",
                                               video.string()},
                                              nullptr, nullptr);
    CHECK(made.started && made.exitCode == 0);
    const auto probed = library::probeVideo(video.string());
    CHECK(probed && probed->quality == "720p");

    library::ImportRequest request;
    request.id = 2;
    request.kind = "series";
    request.work = {"Ultimate Spider-Man", 2012, 34391};
    request.season = 1;
    request.episode = 2;
    request.quality = "1080p";
    request.parts = {video.string()};
    request.libraryRoot = (base / "series").string();
    // Antes de importarlo: el principio del vídeo dentro de un ZIP, con deflate (lo normal en ZIP), sin
    // comprimir y con otro archivo delante, como en la comprobación previa a la descarga (D-042)
    const std::string sevenZip = library::findSevenZip();
    if (!sevenZip.empty()) {
        writeFile(base / "zip" / "info.nfo", 300, 'n');
        const std::vector<std::vector<std::string>> archives = {
            {"a", "-tzip", (base / "deflate.zip").string(), video.string()},
            {"a", "-tzip", "-mx=0", (base / "store.zip").string(), video.string()},
            {"a", "-tzip", "-mx=0", (base / "nfo.zip").string(), (base / "zip" / "info.nfo").string(), video.string()},
        };
        for (std::vector<std::string> args : archives) {
            args.insert(args.begin(), sevenZip);
            args.insert(args.begin() + 2, "-bso0");
            const process::Result packed = process::run(args, nullptr, nullptr);
            CHECK(packed.started && packed.exitCode == 0);
        }
        for (const char* name : {"deflate.zip", "store.zip", "nfo.zip"}) {
            std::ifstream in(base / name, std::ios::binary);
            const std::string data((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
            std::string reason;
            const auto prefix = library::videoFromPrefix(data.substr(0, data.size() * 3 / 4), reason);
            CHECK(prefix.has_value());
            if (prefix) {
                std::ofstream(base / "prefijo.mkv", std::ios::binary) << *prefix;
                const auto info = library::probeVideo((base / "prefijo.mkv").string(), nullptr, true);
                CHECK(info && info->quality == "720p");
            }
            if (!prefix) {
                std::cerr << "    " << name << ": " << reason << std::endl;
            }
        }
    }

    const library::ImportResult result = library::importRelease(request, nullptr, nullptr);
    CHECK(result.ok);
    CHECK(result.probed && result.probed->quality == "720p");
    CHECK(fs::exists(base / "series" / "Ultimate Spider-Man (2012) [tmdbid-34391]" / "Season 01" /
                     "Ultimate Spider-Man S01E02 - 720p.mkv"));
    fs::remove_all(base);
}

void testMissingEpisodes() {
    const std::vector<Message> messages = {
        video(1, "Mi Serie 1x01 1080p.mkv", 1000),
        video(2, "Mi Serie 1x01 4K.mkv", 4000),
        video(3, "Mi Serie 1x02 1080p.mkv", 1000),
        video(4, "Mi Serie 1x03-04 1080p.mkv", 2000),
        video(5, "Mi Serie 1x04 720p.mkv", 500),
        video(6, "Mi Serie 2x01 4K 3D.mkv", 5000),
        video(7, "Mi Serie 2x01 1080p.mkv", 1000),
    };
    const auto items = build(-400, "Canal", messages);
    CHECK_EQ(static_cast<int>(items.size()), 1);
    if (items.size() != 1) {
        return;
    }
    const Catalog::Item& item = items[0];
    const auto firstParts = [&item](const std::vector<std::size_t>& chosen) {
        std::vector<std::int64_t> ids;
        for (const std::size_t index : chosen) {
            ids.push_back(item.releases[index].parts.front().messageId);
        }
        return ids;
    };

    // Sin nada descargado: la serie completa, la mejor versión de cada episodio. El 1x03-04 cubre el
    // 1x04 y el 3D nunca se elige solo
    CHECK(firstParts(tracking::missingEpisodes(item, {}, "")) == (std::vector<std::int64_t>{2, 3, 4, 7}));
    // Hasta 1080p
    CHECK(firstParts(tracking::missingEpisodes(item, {}, "1080p")) == (std::vector<std::int64_t>{1, 3, 4, 7}));
    // Con el 1x02 en la biblioteca y el 1x01 en cola (en cualquier versión) solo faltan los demás
    const std::vector<tracking::Owned> owned = {{10, "completed", 20, "1080p", 1, 2, 0}, {11, "queued", 20, "1080p", 1, 1, 0}};
    CHECK(firstParts(tracking::missingEpisodes(item, owned, "")) == (std::vector<std::int64_t>{4, 7}));
    const tracking::EpisodeCount count = tracking::countEpisodes(item, owned);
    CHECK_EQ(count.known, 5);
    CHECK_EQ(count.owned, 2);
    // Las películas no tienen episodios
    const auto movies = build(-400, "Canal", {video(1, "Peli (2020) 1080p.mkv", 1000)});
    CHECK(movies.size() == 1 && tracking::missingEpisodes(movies[0], {}, "").empty());
}


void testLibraryOnDisk() {
    namespace fs = std::filesystem;
    const fs::path base = fs::temp_directory_path() / ("telegarrm_disk_" + std::to_string(::getpid()));
    fs::remove_all(base);
    const fs::path series = base / "series";
    // Carpeta con el identificador de TMDB pero otro nombre (ej. creada por otra herramienta)
    const fs::path folder = series / "Ultimate Spiderman [tmdbid=34391]";
    writeFile(folder / "Season 01" / "Ultimate Spider-Man S01E01 - 720p.mkv", 10, 'a');
    writeFile(folder / "Season 01" / "Ultimate Spider-Man S01E02-E03 - 1080p.mkv", 10, 'b');
    writeFile(folder / "Season 01" / "Ultimate Spider-Man S01E01 - 720p.Spanish.srt", 10, 'c');
    writeFile(folder / ".telegarrm" / "5" / "Ultimate Spider-Man S01E04.mkv", 10, 'd');  // Temporal: no cuenta
    writeFile(series / "Otra serie (2020)" / "Season 01" / "Otra serie S01E01.mkv", 10, 'e');

    const library::WorkInfo work{"Ultimate Spider-Man", 2012, 34391};
    CHECK_EQ(library::findWorkFolder(series.string(), work), folder.string());
    CHECK_EQ(library::findWorkFolder(series.string(), {"Otra serie", 2020, 0}), (series / "Otra serie (2020)").string());
    CHECK_EQ(library::findWorkFolder(series.string(), {"No existe", 2020, 99}), "");
    CHECK_EQ(library::findWorkFolder("", work), "");

    auto videos = library::videosOnDisk(series.string(), work);
    std::sort(videos.begin(), videos.end(),
              [](const library::DiskVideo& a, const library::DiskVideo& b) { return a.episode < b.episode; });
    CHECK_EQ(static_cast<int>(videos.size()), 2);
    if (videos.size() == 2) {
        CHECK(videos[0].season == 1 && videos[0].episode == 1 && videos[0].quality == "720p");
        CHECK(videos[1].episode == 2 && videos[1].episodeEnd == 3 && videos[1].quality == "1080p");
    }

    // Lo que hay en la biblioteca cuenta como descargado (aunque no venga de ninguna descarga)
    const std::vector<Message> messages = {
        video(1, "1x01 - Ultimate Spiderman.mkv", 100), video(2, "1x02 - Ultimate Spiderman.mkv", 100),
        video(3, "1x03 - Ultimate Spiderman.mkv", 100), video(4, "1x04 - Ultimate Spiderman.mkv", 100)};
    const auto items = build(-5000000001, "Prueba Claude", messages);
    CHECK_EQ(static_cast<int>(items.size()), 1);
    if (items.size() == 1) {
        const std::vector<tracking::Owned> owned = tracking::ownedVersions(items[0], {}, videos);
        CHECK(owned.size() == 2 && owned[0].downloadId == 0);
        const auto missing = tracking::missingEpisodes(items[0], owned, "");
        CHECK(missing.size() == 1 && items[0].releases[missing[0]].episode == 4);
        CHECK_EQ(tracking::countEpisodes(items[0], owned).owned, 3);
    }
    fs::remove_all(base);
}

void testImportSupersedes() {
    namespace fs = std::filesystem;
    const fs::path base = fs::temp_directory_path() / ("telegarrm_supersede_" + std::to_string(::getpid()));
    fs::remove_all(base);
    const fs::path season = base / "series" / "Ultimate Spider-Man (2012) [tmdbid-34391]" / "Season 01";
    // Ya en la biblioteca: el 1x01 con otra etiqueta y sus subtítulos, y el 1x02
    writeFile(season / "Ultimate Spider-Man S01E01 - 1080p.mkv", 50, 'a');
    writeFile(season / "Ultimate Spider-Man S01E01 - 1080p.Spanish.srt", 5, 'b');
    writeFile(season / "Ultimate Spider-Man S01E02.mkv", 50, 'c');
    writeFile(base / "descargas" / "1x01 - Ultimate Spiderman.mkv", 60, 'd');

    library::ImportRequest request;
    request.id = 12;
    request.kind = "series";
    request.work = {"Ultimate Spider-Man", 2012, 34391};
    request.season = 1;
    request.episode = 1;
    request.quality = "720p";
    request.parts = {(base / "descargas" / "1x01 - Ultimate Spiderman.mkv").string()};
    request.libraryRoot = (base / "series").string();
    request.replaceOthers = true;
    library::ImportResult result = library::importRelease(request, nullptr, nullptr);
    CHECK(result.ok);
    auto superseded = result.superseded;
    std::sort(superseded.begin(), superseded.end());
    CHECK(superseded == (Strings{(season / "Ultimate Spider-Man S01E01 - 1080p.Spanish.srt").string(),
                                 (season / "Ultimate Spider-Man S01E01 - 1080p.mkv").string()}));
    // No se borra aquí: lo hace el gestor de descargas (según Ajustes)
    CHECK(fs::exists(season / "Ultimate Spider-Man S01E01 - 1080p.mkv"));

    // Películas: a mano se pueden tener varias versiones
    const fs::path movies = base / "peliculas";
    writeFile(movies / "Dune (2021)" / "Dune (2021) - 1080p.mkv", 50, 'e');
    writeFile(base / "descargas" / "Dune 4K.mkv", 80, 'f');
    library::ImportRequest movie;
    movie.id = 13;
    movie.kind = "movie";
    movie.work = {"Dune", 2021, 0};
    movie.quality = "2160p";
    movie.parts = {(base / "descargas" / "Dune 4K.mkv").string()};
    movie.libraryRoot = movies.string();
    result = library::importRelease(movie, nullptr, nullptr);
    CHECK(result.ok && result.superseded.empty());
    // ...salvo que sea una mejora del seguimiento
    writeFile(base / "descargas" / "Dune 4K HDR.mkv", 90, 'g');
    movie.hdr = true;
    movie.parts = {(base / "descargas" / "Dune 4K HDR.mkv").string()};
    movie.replaceOthers = true;
    result = library::importRelease(movie, nullptr, nullptr);
    CHECK(result.ok && result.superseded.size() == 2);
    fs::remove_all(base);
}


void testFindVideoStart() {
    const std::string ebml("\x1A\x45\xDF\xA3\xA3\x42\x86\x81\x01\x42\x82\x88matroska", 20);
    CHECK(library::findVideoStart(ebml + "datos") == std::optional<std::size_t>(0));
    // Dentro de un ZIP sin comprimir: cabecera local (PK\3\4...), nombre y después el MKV
    const std::string zip = std::string("PK\x03\x04\x0A\x00\x00\x00", 8) + std::string(22, '\0') + "Peli (2020) 1080p.mkv";
    CHECK(library::findVideoStart(zip + ebml) == std::optional<std::size_t>(zip.size()));
    // Una firma EBML suelta sin "matroska" detrás no cuenta
    CHECK(!library::findVideoStart(std::string("\x1A\x45\xDF\xA3", 4) + std::string(80, 'x')));
    const std::string mp4 = std::string("\x00\x00\x00\x20", 4) + "ftypisom";
    CHECK(library::findVideoStart("Rar!\x1A\x07" + mp4) == std::optional<std::size_t>(6));
    CHECK(library::findVideoStart(std::string("RIFF\x10\x00\x00\x00" "AVI LIST", 16)) == std::optional<std::size_t>(0));
    CHECK(!library::findVideoStart("RIFF\x10"));  // Cortado: no se lee fuera de los datos
    CHECK(!library::findVideoStart("texto sin vídeo"));
    // Vídeo Flash con extensión .mp4 (real: "Gente Hablando - S01E05.mp4" empieza por 46 4C 56 01)
    CHECK(library::findVideoStart(std::string("FLV\x01\x05\x00\x00\x00\x09", 9)) == std::optional<std::size_t>(0));
}


void testCatalogEvents() {
    namespace fs = std::filesystem;
    const fs::path base = fs::temp_directory_path() / ("telegarrm_events_" + std::to_string(::getpid()));
    fs::remove_all(base);
    fs::create_directories(base);
    {
        DbManager db((base / "test.db").string());
        CHECK(db.open());
        const auto now = static_cast<std::int64_t>(std::time(nullptr));
        const auto inChat = [](std::int64_t chatId, Message message, std::int64_t date) {
            message.chatId = chatId;
            message.date = date;
            return message;
        };
        CHECK(db.addChannel(-500, "Prueba Claude"));
        CHECK(db.saveSyncBatch(-500, {inChat(-500, video(1, "1x01 - Ultimate Spiderman.mkv", 100), now - 100)},
                               {1, 1, true}));
        Catalog catalog(db);
        catalog.rebuildChannel(-500);
        CHECK_EQ(catalog.lastEventId(), std::int64_t{0});  // Al arrancar no hay novedades

        // Llega el 1x02: una novedad de la obra, con su archivo
        CHECK(db.saveSyncBatch(-500, {inChat(-500, video(2, "1x02 - Ultimate Spiderman.mkv", 100), now)}, {2, 1, true}));
        catalog.rebuildChannel(-500);
        CHECK_EQ(catalog.lastEventId(), std::int64_t{1});
        auto events = catalog.eventsAfter(0);
        CHECK(events.size() == 1 && events[0].releases.size() == 1 && events[0].releases[0].episode == 2);
        CHECK(events.size() == 1 && events[0].anchorMessageId == 1 && events[0].title == "Ultimate Spiderman");

        // Un RAR en dos partes: la primera es novedad; la segunda, no (es el mismo archivo)
        CHECK(db.saveSyncBatch(-500, {inChat(-500, video(3, "1x03 - Ultimate Spiderman.part1.rar", 2000, "", ""), now)},
                               {3, 1, true}));
        catalog.rebuildChannel(-500);
        CHECK(db.saveSyncBatch(-500, {inChat(-500, video(4, "1x03 - Ultimate Spiderman.part2.rar", 500, "", ""), now)},
                               {4, 1, true}));
        catalog.rebuildChannel(-500);
        CHECK_EQ(catalog.lastEventId(), std::int64_t{2});
        events = catalog.eventsAfter(1);
        CHECK(events.size() == 1 && events[0].releases[0].episode == 3);

        // Algo antiguo que aparece ahora (ej. al leer el historial) no es novedad
        CHECK(db.saveSyncBatch(-500, {inChat(-500, video(5, "1x04 - Ultimate Spiderman.mkv", 100), now - 3 * 86400)},
                               {5, 1, true}));
        catalog.rebuildChannel(-500);
        // Un canal nuevo tampoco, aunque su contenido sea reciente
        CHECK(db.addChannel(-600, "Otro canal"));
        CHECK(db.saveSyncBatch(-600, {inChat(-600, video(1, "Otra serie 1x01.mkv", 100), now)}, {1, 1, true}));
        catalog.rebuildChannel(-600);
        CHECK_EQ(catalog.lastEventId(), std::int64_t{2});
        CHECK(catalog.eventsAfter(2).empty());
    }
    fs::remove_all(base);
}


// --- Canales de anime (D-047), con nombres reales de Canal Anime (08/10/2026) ---

void testAnimeArcEpisodes() {
    // D-049: "Serie S3 - Arco - 01" en los canales de anime
    auto e = media::parseEpisode("Kimetsu no Yaiba S3 - Katanakaji no Sato Hen - 01 [1080p].mkv", true);
    CHECK(e && e->season == 3 && e->episode == 1 && !e->absolute && e->seriesName == "Kimetsu no Yaiba");
    e = media::parseEpisode("Kimetsu no Yaiba S2 - Yuukaku-hen - 11 [1080p].mkv", true);
    CHECK(e && e->season == 2 && e->episode == 11);
    // Fuera de los canales de anime no cambia nada
    CHECK(!media::parseEpisode("Kimetsu no Yaiba S3 - Katanakaji no Sato Hen - 01 [1080p].mkv", false));
}

void testAnimeEpisodes() {
    const auto anime = [](const std::string& name) { return media::parseEpisode(name, true); };
    auto e = anime("[Ñ] Boku no Hero Academia - 01 [BD 720p] [142592D6].mkv");
    CHECK(e && e->absolute && e->season == 1 && e->episode == 1);
    CHECK(e && media::titleKey(e->seriesName).find("bokunoheroacademia") != std::string::npos);
    e = anime("[Ñ] Boku no Hero Academia T2 - 25.mkv");
    CHECK(e && !e->absolute && e->season == 2 && e->episode == 25);
    e = anime("Boku no Hero Academia T6 - 25 END [1080p].mkv");
    CHECK(e && e->season == 6 && e->episode == 25);
    e = anime("My Hero Academia Vigilantes S2 - 08.mkv");
    CHECK(e && !e->absolute && e->season == 2 && e->episode == 8 && e->seriesName == "My Hero Academia Vigilantes");
    e = anime("Boku no Hero - Final Season - 10.mkv");
    CHECK(e && e->absolute && e->finalSeason && e->episode == 10 && e->seriesName == "Boku no Hero");
    e = anime("Dragon Ball - 001 [h264 AAC ES-JP].mp4");
    CHECK(e && e->absolute && e->episode == 1 && e->seriesName == "Dragon Ball");
    e = anime("[NTF] Naruto Shippuden 003 [7E936FD9].avi");
    CHECK(e && e->absolute && e->episode == 3);
    e = anime("FWnF Bleach Kai 53.mkv");
    CHECK(e && e->absolute && e->episode == 53);
    e = anime("[AS] LHG HD - 01 - En la noche eterna.mp4");
    CHECK(e && e->episode == 1 && e->episodeTitle == "En la noche eterna");
    e = anime("42 - Despertar.mkv");
    CHECK(e && e->episode == 42 && e->episodeTitle == "Despertar");
    e = anime("JoJo's Bizarre Adventure Diamond is Unbreakable S3 EP11.mkv");
    CHECK(e && !e->absolute && e->season == 3 && e->episode == 11);
    // No son episodios: un ONA, un año, una película numerada
    CHECK(!anime("Boku no Hero Academia 5 ONA - 01 HLB.mkv"));
    CHECK(!anime("Batman - 1989.mkv"));
    CHECK(!anime("[Ñ] Boku no Hero Academia - Película 1.part1.rar"));
    // Fuera de los canales de anime, nada cambia (Canal Principal: "Ladybug - 027.mkv" no es un episodio)
    CHECK(!media::parseEpisode("Ladybug - 027.mkv"));
    CHECK(!media::parseEpisode("[Ñ] Boku no Hero Academia - 01 [BD 720p].mkv"));
    CHECK(media::isAnimeNumbered("Ladybug - 027.mkv"));
    CHECK(!media::isAnimeNumbered("Ladybug 1x27.mkv"));
    CHECK(!media::isAnimeNumbered("Rocky (1976) (1080p).zip.001"));

    // Fichas
    media::Ficha f = media::parseFicha(
        "Vigilante: Boku no Hero Academia Illegals S2\nMy Hero Academia: Vigilantes Season 2\n\n\xE2\xAD\x90\xEF\xB8\x8F MyAnimeList Score: 8.00",
        true);
    CHECK_EQ(f.title, "Vigilante: Boku no Hero Academia Illegals");
    CHECK_EQ(f.season, 2);
    CHECK_EQ(f.alternateTitles, Strings{"My Hero Academia: Vigilantes"});
    f = media::parseFicha("Boku no Hero Academia: Final Season\n\n\xE2\xAD\x90\xEF\xB8\x8F MyAnimeList Score:", true);
    CHECK(f.finalSeason && f.title == "Boku no Hero Academia");
    f = media::parseFicha("Temporada 3 - Boku no Hero Academia", true);
    CHECK(f.season == 3 && f.title == "Boku no Hero Academia");
    // Fuera de los canales de anime, igual que siempre
    f = media::parseFicha("Ataque a los Titanes: La temporada final\n\nSINOPSIS:");
    CHECK(!f.finalSeason && f.title == "Ataque a los Titanes: La temporada final");
    f = media::parseFicha("Rocas Cochambrosas\nCumbres Mocarrosas");
    CHECK(f.alternateTitles.empty());
}

void testCatalogAnimeChannel() {
    const std::vector<DbManager::Topic> topics = {{3840, "Boku no Hero Academia", 0}, {2187, "Naruto", 0},
                                                  {4067, "Listado Animes", 0}};
    std::vector<Message> messages;
    std::int64_t id = 1;
    const auto add = [&](Message message, std::int64_t topic) { messages.push_back(inTopic(message, topic)); };
    const auto two = [](int n) { return (n < 10 ? "0" : "") + std::to_string(n); };
    add(photo(id++, "Temporada 1 - Boku no Hero Academia"), 3840);
    for (int n = 1; n <= 13; ++n) {
        add(video(id++, "[Ñ] Boku no Hero Academia - " + two(n) + " [BD 720p].mkv", 500), 3840);
    }
    add(photo(id++, "OVA 1 - ¡Rescate! ¡Entrenamiento de salvamento!"), 3840);
    add(video(id++, "[Ñ] Boku no Hero Academia - OVA 1 [720p].mkv", 300), 3840);
    add(photo(id++, "Temporada 2 - Boku no Hero Academia"), 3840);
    for (int n = 1; n <= 12; ++n) {
        add(video(id++, "[Ñ] Boku no Hero Academia T2 - " + two(n) + ".mkv", 500), 3840);
    }
    add(photo(id++, "Boku no Hero Academia the Movie 4: You're Next\nMy Hero Academia: You're Next\n\n"
                    "\xE2\xAD\x90\xEF\xB8\x8F MyAnimeList Score: 7.51"), 3840);
    add(video(id++, "Boku no Hero Academia - You're Next [1080p].part1.rar", 2000, "", ""), 3840);
    add(video(id++, "Boku no Hero Academia - You're Next [1080p].part2.rar", 1000, "", ""), 3840);
    add(photo(id++, "Boku no Hero Academia: Final Season\n\n\xE2\xAD\x90\xEF\xB8\x8F MyAnimeList Score:"), 3840);
    for (int n = 1; n <= 5; ++n) {
        add(video(id++, "Boku no Hero - Final Season - " + two(n) + ".mkv", 1500), 3840);
    }
    // Una ficha por arco: son la serie del tema
    add(photo(id++, "Exámenes Chūnin"), 2187);
    for (int n = 20; n <= 25; ++n) {
        add(video(id++, "Naruto - 0" + std::to_string(n) + ".mkv", 300), 2187);
    }
    add(photo(id++, "Destrucción de la Hoja"), 2187);
    for (int n = 26; n <= 30; ++n) {
        add(video(id++, "Naruto - 0" + std::to_string(n) + ".mkv", 300), 2187);
    }

    const auto items = build(-700, "Canal Anime", messages, topics);
    const Catalog::Item* hero = nullptr;
    const Catalog::Item* movie = nullptr;
    const Catalog::Item* naruto = nullptr;
    for (const Catalog::Item& item : items) {
        hero = item.title == "Boku no Hero Academia" && item.kind == "series" ? &item : hero;
        movie = item.kind == "movie" && item.title.find("You're Next") != std::string::npos ? &item : movie;
        naruto = item.title == "Naruto" ? &item : naruto;
    }
    CHECK_EQ(static_cast<int>(items.size()), 3);
    CHECK(hero != nullptr && movie != nullptr && naruto != nullptr);
    if (hero) {
        // T1 (de la ficha), T2 y la "Final Season", que pasa a ser la 3; la OVA, como otro archivo
        CHECK_EQ(hero->seasonCount, 3);
        CHECK_EQ(hero->episodeCount, 30);
        CHECK_EQ(static_cast<int>(hero->releases.size()), 31);
        const bool finalIsThird = std::any_of(hero->releases.begin(), hero->releases.end(),
                                              [](const Catalog::Release& r) { return r.season == 3 && r.episode == 5; });
        CHECK(finalIsThird);
    }
    if (movie) {
        CHECK_EQ(movie->alternateTitles, Strings{"My Hero Academia: You're Next"});
    }
    if (naruto) {
        CHECK(naruto->kind == "series" && naruto->seasonCount == 1 && naruto->episodeCount == 11);
    }
}

// D-049: una ficha de serie que continúa la numeración de otra serie del canal es esa serie
void testCatalogContinuations() {
    // Canal Principal: las temporadas 3 y 4 de Kimetsu no Yaiba tienen ficha propia (10/2026)
    {
        std::vector<Message> messages;
        std::int64_t id = 1;
        const auto add = [&](Message message) { messages.push_back(inTopic(message, 4)); };
        add(photo(id++, "Kimetsu no Yaiba: Guardianes de la Noche - Temporada 1 (1080p)"));
        add(video(id++, "Kimetsu no Yaiba: Guardianes de la Noche - 1x01.mkv", 100));
        add(video(id++, "Kimetsu no Yaiba: Guardianes de la Noche - 1x02.mkv", 100));
        add(photo(id++, "Kimetsu no Yaiba: Guardianes de la Noche - Temporada 2 (1080p)"));
        add(video(id++, "Kimetsu no Yaiba: Guardianes de la Noche - 2x01.mkv", 100));
        add(photo(id++, "Hora de Aventuras - Temporada 1 (1080p)"));
        add(video(id++, "Hora de Aventuras 1x01.mkv", 100));
        add(video(id++, "Hora de Aventuras 1x02.mkv", 100));
        add(photo(id++, "Kimetsu no Yaiba: Guardianes de la Noche - Arco de la aldea de los herreros (1080p)"));
        add(video(id++, "GdlN: KnY - 3x01.mkv", 100));
        add(video(id++, "GdlN: KnY - 3x02.mkv", 100));
        add(photo(id++, "Kimetsu no Yaiba: Guardianes de la Noche - Arco del entrenamiento de los pilares (1080p)"));
        add(video(id++, "Kimetsu no Yaiba: Guardianes de la Noche - 4x01.mkv", 100));
        // Un spin-off vuelve a empezar en la temporada 1: es otra obra
        add(photo(id++, "Hora de Aventuras: Misiones Legendarias - Temporada 1 (1080p)"));
        add(video(id++, "Hora de Aventuras Misiones Legendarias 1x01.mkv", 100));
        const auto items = build(-500, "Canal Principal", messages, kTopics);
        CHECK_EQ(static_cast<int>(items.size()), 3);
        const auto kimetsu = std::find_if(items.begin(), items.end(), [](const Catalog::Item& item) {
            return item.title == "Kimetsu no Yaiba: Guardianes de la Noche";
        });
        CHECK(kimetsu != items.end() && kimetsu->seasonCount == 4 && kimetsu->episodeCount == 6 &&
              kimetsu->anchorMessageId == 1);
    }

    // Canal Anime: un arco por ficha; "S2 - Yuukaku-hen - 01" vuelve a empezar dentro de la temporada 2
    {
        const std::vector<DbManager::Topic> topics = {{77, "Kimetsu no Yaiba", 0}};
        std::vector<Message> messages;
        std::int64_t id = 1;
        const auto add = [&](Message message) { messages.push_back(inTopic(message, 77)); };
        const auto two = [](int n) { return (n < 10 ? "0" : "") + std::to_string(n); };
        add(photo(id++, "Kimetsu no Yaiba\nDemon Slayer: Kimetsu no Yaiba"));
        for (int n = 1; n <= 26; ++n) {
            add(video(id++, "Kimetsu no Yaiba - " + two(n) + " [1080p].mkv", 100));
        }
        add(photo(id++, "Kimetsu no Yaiba: Mugen Ressha-hen\nDemon Slayer: Kimetsu no Yaiba Arco del Tren Infinito"));
        for (int n = 1; n <= 7; ++n) {
            add(video(id++, "Kimetsu no Yaiba S2 - " + two(n) + " [1080p].mkv", 100));
        }
        add(photo(id++, "Kimetsu no Yaiba: Yuukaku-hen\nDemon Slayer: Kimetsu no Yaiba Entertainment District Arc"));
        for (int n = 1; n <= 11; ++n) {
            add(video(id++, "Kimetsu no Yaiba S2 - Yuukaku-hen - " + two(n) + " [1080p].mkv", 100));
        }
        add(photo(id++, "Kimetsu no Yaiba: Hashira Geiko-hen\nDemon Slayer: Kimetsu no Yaiba Hashira Training Arc"));
        for (int n = 1; n <= 8; ++n) {
            add(video(id++, "Kimetsu no Yaiba S4 - Hashira Geiko Hen - " + two(n) + " [1080p].mkv", 100));
        }
        const auto items = build(-700, "Canal Anime", messages, topics);
        CHECK_EQ(static_cast<int>(items.size()), 1);
        if (items.size() != 1) {
            return;
        }
        CHECK_EQ(items[0].title, "Kimetsu no Yaiba");
        CHECK_EQ(items[0].seasonCount, 3);
        CHECK_EQ(items[0].episodeCount, 26 + 18 + 8);
        // El arco que vuelve a empezar sigue tras el anterior: 2x08 a 2x18, como en TMDB
        std::set<std::pair<int, int>> episodes;
        for (const Catalog::Release& release : items[0].releases) {
            episodes.emplace(release.season, release.episode);
        }
        CHECK(episodes.count({2, 7}) && episodes.count({2, 8}) && episodes.count({2, 18}) && !episodes.count({2, 19}));
        CHECK(episodes.count({4, 1}) && episodes.count({4, 8}));
    }
}

// D-051: el mismo archivo subido otra vez es una sola versión; en los canales de anime, un corto junto a
// cada episodio es un extra
void testCatalogRepeatedFiles() {
    {
        const std::vector<Message> messages = {
            inTopic(photo(1, "Serie - Temporada 1 (1080p)"), 4),
            inTopic(video(2, "Serie 1x01.mkv", 100), 4),
            inTopic(video(3, "Serie 1x01.mkv", 100), 4),  // Subido otra vez
            inTopic(video(4, "Serie 1x01.mkv", 120), 4),  // Otra versión
        };
        const auto items = build(-500, "Canal Principal", messages, kTopics);
        CHECK(items.size() == 1 && items[0].releases.size() == 2 && items[0].releases[0].parts.front().messageId == 2);
    }
    {
        const std::vector<DbManager::Topic> topics = {{4815, "Los Diarios de la Boticaria", 0}};
        std::vector<Message> messages;
        std::int64_t id = 1;
        const auto two = [](int n) { return (n < 10 ? "0" : "") + std::to_string(n); };
        messages.push_back(inTopic(photo(id++, "Los Diarios de la Boticaria\nThe Apothecary Diaries"), 4815));
        for (int n = 1; n <= 24; ++n) {
            messages.push_back(inTopic(video(id++, "The Apothecary Diaries S1 - " + two(n) + " [1080p].mkv", 3000), 4815));
        }
        // La ficha de los cortos, en el tema de la serie (Canal Anime, 10/2026)
        messages.push_back(inTopic(photo(id++, "Maomao no Hitorigoto\n\nEspecial de 24 episodios de 2 minutos de duración "
                                               "cada uno de la Temporada 1"), 4815));
        for (int n = 1; n <= 24; ++n) {
            messages.push_back(inTopic(video(id++, "[Otsalia] Maomao no Hitorigoto - " + two(n) + " [1080p].mkv", 22), 4815));
        }
        const auto items = build(-700, "Canal Anime", messages, topics);
        CHECK_EQ(static_cast<int>(items.size()), 1);
        if (items.size() == 1) {
            CHECK_EQ(items[0].episodeCount, 24);
            const auto extras = std::count_if(items[0].releases.begin(), items[0].releases.end(),
                                              [](const Catalog::Release& release) { return release.episode == 0; });
            CHECK_EQ(static_cast<int>(extras), 24);
        }
    }
}

// D-051: revisar la biblioteca tras borrar o mover archivos a mano
void testLibraryScan() {
    namespace fs = std::filesystem;
    const fs::path base = fs::temp_directory_path() / ("telegarrm_scan_" + std::to_string(::getpid()));
    fs::remove_all(base);
    const fs::path series = base / "series";
    const fs::path extraSeries = base / "series-extra";
    const fs::path movies = base / "peliculas";
    {
        DbManager db((base / "test.db").string());
        CHECK(db.open());
        AppSettings settings;
        settings.seriesDir = series.string();
        settings.moviesDir = movies.string();
        settings.extraSeriesDirs = {extraSeries.string()};
        CHECK(saveSettings(db, settings));
        CHECK(libraryRoots(loadSettings(db), "series") == (Strings{series.string(), extraSeries.string()}));
        CHECK(libraryRoots(loadSettings(db), "movie") == (Strings{movies.string()}));

        // Sigue en su sitio
        const fs::path kept = series / "Serie (2020)" / "Season 01" / "Serie S01E01 - 1080p.mkv";
        writeFile(kept, 10, 'a');
        // Carpeta renombrada a mano (mismo nombre de archivo)
        const fs::path movedFrom = series / "Boku no Hero Academia (2025)" / "Season 04" / "Boku no Hero Academia S04E01 - 720p.mkv";
        const fs::path movedTo =
            extraSeries / "My Hero Academia (2016) [tmdbid-65930]" / "Season 04" / "Boku no Hero Academia S04E01 - 720p.mkv";
        writeFile(movedTo, 10, 'b');
        // Película movida y renombrada a la carpeta de su obra
        const fs::path renamedFrom = movies / "AV-1 (2022) [tmdbid-912268]" / "AV-1 (2022) - 1080p.mkv";
        const fs::path renamedTo =
            movies / "Guardianes de la noche (2025) [tmdbid-1311031]" / "Guardianes de la noche (2025) - 1080p.mkv";
        writeFile(renamedTo, 10, 'c');
        // Borrada
        const fs::path gone = series / "Westworld (2016) [tmdbid-63247]" / "Season 04" / "Westworld S04E04 - 1080p.mkv";

        std::int64_t message = 100;
        const auto add = [&](const std::string& kind, const std::string& title, int season, int episode,
                             const fs::path& file) {
            DbManager::Download download;
            download.chatId = -500;
            download.messageId = ++message;
            download.title = title;
            download.kind = kind;
            download.season = season;
            download.episode = episode;
            download.name = title;
            download.quality = "1080p";
            download.totalSize = 10;
            const auto added = db.addDownload(download);
            CHECK(added.ok);
            db.setDownloadStatus(added.id, "completed");
            db.setDownloadLibrary(added.id, file.parent_path().parent_path().string(), {file.string()});
            return added.id;
        };
        const std::int64_t keptId = add("series", "Serie", 1, 1, kept);
        const std::int64_t movedId = add("series", "Boku no Hero Academia", 4, 1, movedFrom);
        const std::int64_t renamedId = add("movie", "Kimetsu no Yaiba - La fortaleza infinita", 0, 0, renamedFrom);
        const std::int64_t goneId = add("series", "Westworld", 4, 4, gone);

        TelegramClient telegram(TelegramClient::Config{});  // Sin arrancar: la revisión no usa Telegram
        DownloadManager downloads(db, telegram, base.string(), [](const DbManager::Download& download) {
            return download.kind == "movie" ? library::WorkInfo{"Guardianes de la noche", 2025, 1311031}
                                            : library::WorkInfo{download.title, std::nullopt, 0};
        });
        const DownloadManager::LibraryScan scan = downloads.scanLibrary();
        CHECK_EQ(scan.checked, 4);
        CHECK_EQ(scan.moved, 2);
        CHECK(scan.missing.size() == 1 && scan.missing[0].id == goneId);
        CHECK(db.getDownload(keptId)->status == "completed");
        CHECK(db.getDownload(movedId)->libraryFiles == Strings{movedTo.string()});
        CHECK_EQ(db.getDownload(movedId)->libraryPath, (extraSeries / "My Hero Academia (2016) [tmdbid-65930]").string());
        CHECK(db.getDownload(renamedId)->libraryFiles == Strings{renamedTo.string()});
        CHECK_EQ(db.getDownload(goneId)->status, "deleted");
        const auto activity = db.listActivity(10, 0);
        CHECK(!activity.empty() && activity[0].type == "deleted" && activity[0].downloadId == goneId);
        // La borrada se puede volver a pedir
        DbManager::Download again = *db.getDownload(goneId);
        CHECK(db.addDownload(again).ok);

        // Otra revisión: ya no hay nada que cambiar
        const DownloadManager::LibraryScan second = downloads.scanLibrary();
        CHECK(second.checked == 3 && second.moved == 0 && second.missing.empty());
    }
    fs::remove_all(base);
}

// D-052: la pestaña «Biblioteca» lista lo que hay en disco y borra sin salir de la biblioteca
void testLibraryBrowseAndDelete() {
    namespace fs = std::filesystem;
    const fs::path base = fs::temp_directory_path() / ("telegarrm_browse_" + std::to_string(::getpid()));
    fs::remove_all(base);
    const fs::path series = base / "series";
    const fs::path movies = base / "peliculas";
    const fs::path extraSeries = base / "series-extra";
    const fs::path outside = base / "fuera";
    const fs::path work = series / "Serie (2020) [tmdbid-123]";
    writeFile(work / "Season 01" / "Serie S01E01 - 1080p.mkv", 100, 'a');
    writeFile(work / "Season 01" / "Serie S01E01 - 1080p.Spanish.srt", 5, 'b');
    writeFile(work / "Season 02" / "Serie S02E01 - 720p.mkv", 50, 'c');
    writeFile(extraSeries / work.filename() / "Season 01" / "otra.mkv", 15, 'g');
    writeFile(work / ".telegarrm-import-7" / "temporal.mkv", 9, 'd');  // Importación en curso: no se lista
    writeFile(movies / "Peli (2021)" / "Peli (2021) - 4K HDR.mkv", 200, 'e');
    writeFile(outside / "ajeno.mkv", 10, 'f');
    std::error_code ec;
    fs::create_directory_symlink(outside, series / "Enlace (2000)", ec);  // Una carpeta que lleva fuera
    fs::create_symlink(outside / "ajeno.mkv", work / "Season 02" / "enlace.mkv", ec);

    const auto list = library::listLibrary(series.string());
    CHECK_EQ(static_cast<int>(list.size()), 1);
    if (list.size() == 1) {
        CHECK_EQ(list[0].title, "Serie");
        CHECK(list[0].year == std::optional<int>(2020) && list[0].tmdbId == 123);
        CHECK_EQ(static_cast<int>(list[0].files.size()), 3);
        CHECK_EQ(list[0].size, static_cast<std::int64_t>(155));
        // Por ruta: el subtítulo ("...1080p.Spanish.srt") va antes que el vídeo
        CHECK(!list[0].files[0].video && list[0].files[1].video && list[0].files[1].season == 1 &&
              list[0].files[1].episode == 1);
    }

    // Lo que se borraría: la obra, una temporada, un archivo... y nada fuera de la biblioteca
    const std::string root = series.string();
    CHECK_EQ(static_cast<int>(library::libraryFilesToDelete(root, work.filename().string(), "").size()), 4);
    CHECK_EQ(static_cast<int>(library::libraryFilesToDelete(root, work.filename().string(), "Season 01").size()), 2);
    CHECK_EQ(static_cast<int>(library::libraryFilesToDelete(root, work.filename().string(), "Season 02/Serie S02E01 - 720p.mkv").size()), 1);
    CHECK(library::libraryFilesToDelete(root, work.filename().string(), "../../fuera/ajeno.mkv").empty());
    CHECK(library::libraryFilesToDelete(root, work.filename().string(), (outside / "ajeno.mkv").string()).empty());
    CHECK(library::libraryFilesToDelete(root, work.filename().string(), "Season 02/enlace.mkv").empty());
    CHECK(library::libraryFilesToDelete(root, "Enlace (2000)", "").empty());
    CHECK(library::libraryFilesToDelete(root, "..", "").empty());
    CHECK(library::libraryFilesToDelete(root, "Serie (2020) [tmdbid-123]/Season 01", "").empty());
    CHECK(library::libraryFilesToDelete(root, "No existe", "").empty());

    {
        DbManager db((base / "test.db").string());
        CHECK(db.open());
        AppSettings settings;
        settings.seriesDir = series.string();
        settings.moviesDir = movies.string();
        settings.extraSeriesDirs = {extraSeries.string()};
        CHECK(saveSettings(db, settings));
        DbManager::Download download;
        download.chatId = -500;
        download.messageId = 1;
        download.title = "Serie";
        download.kind = "series";
        download.season = 1;
        download.episode = 1;
        download.name = "Serie 1x01";
        const auto added = db.addDownload(download);
        db.setDownloadStatus(added.id, "completed");
        db.setDownloadLibrary(added.id, work.string(), {(work / "Season 01" / "Serie S01E01 - 1080p.mkv").string()});

        TelegramClient telegram(TelegramClient::Config{});
        DownloadManager downloads(db, telegram, base.string(), [](const DbManager::Download& d) {
            return library::WorkInfo{d.title, 2020, 123};
        });
        // Fuera de la biblioteca: no se borra nada
        auto deletion = downloads.deleteFromLibrary("series", work.filename().string(), {"../../fuera/ajeno.mkv"});
        CHECK(!deletion.ok && fs::exists(outside / "ajeno.mkv"));
        deletion = downloads.deleteFromLibrary("series", work.filename().string(), {""}, outside.string());
        CHECK(!deletion.ok && fs::exists(outside / "ajeno.mkv"));
        deletion = downloads.deleteFromLibrary("series", work.filename().string(), {""}, extraSeries.string());
        CHECK(deletion.ok && deletion.files == 1 && fs::exists(work / "Season 01" / "Serie S01E01 - 1080p.mkv"));
        // Una temporada: sus archivos y su carpeta; la descarga pasa a «Borrada»
        deletion = downloads.deleteFromLibrary("series", work.filename().string(), {"Season 01"});
        CHECK(deletion.ok && deletion.files == 2 && deletion.bytes == 105 && deletion.downloads == 1);
        CHECK(!fs::exists(work / "Season 01") && fs::exists(work / "Season 02" / "Serie S02E01 - 720p.mkv"));
        CHECK_EQ(db.getDownload(added.id)->status, "deleted");
        // La obra entera (también el temporal de una importación que se quedó a medias: con el cerrojo no
        // puede haber ninguna en curso). El enlace, y lo que apunta fuera, se quedan.
        deletion = downloads.deleteFromLibrary("series", work.filename().string(), {""});
        CHECK(deletion.ok && deletion.files == 2);
        CHECK(fs::exists(outside / "ajeno.mkv"));
        // Una película
        deletion = downloads.deleteFromLibrary("movie", "Peli (2021)", {""});
        CHECK(deletion.ok && deletion.files == 1 && !fs::exists(movies / "Peli (2021)"));
    }
    fs::remove_all(base);
}

// D-053: contraseña de la web, sesiones y límite de intentos
void testAuth() {
    namespace fs = std::filesystem;
    // Contraseña con scrypt: con sal, comprobable y nunca en claro
    const std::string stored = auth::hashPassword("una contraseña larga");
    CHECK(stored.rfind("scrypt$", 0) == 0 && stored.find("una contraseña") == std::string::npos);
    CHECK(stored != auth::hashPassword("una contraseña larga"));  // Sal distinta cada vez
    CHECK(auth::verifyPassword("una contraseña larga", stored));
    CHECK(!auth::verifyPassword("una contraseña larg", stored));
    CHECK(!auth::verifyPassword("", "basura"));
    CHECK(!auth::verifyPassword("x", "scrypt$99999999999$8$1$00$00"));  // Parámetros desorbitados
    CHECK_EQ(auth::cookieValue("tema=oscuro; telegarrm_session=abc123; otra=1", auth::kCookie), "abc123");
    CHECK_EQ(auth::cookieValue("xtelegarrm_session=no", auth::kCookie), "");

    const fs::path base = fs::temp_directory_path() / ("telegarrm_auth_" + std::to_string(::getpid()));
    fs::remove_all(base);
    fs::create_directories(base);
    {
        DbManager db((base / "test.db").string());
        CHECK(db.open());
        const std::string codePath = (base / "codigo-acceso.txt").string();
        Auth access(db, codePath);
        CHECK(!access.configured());
        CHECK(access.login("lo que sea", "10.0.0.1").status == 409);

        // El código para crear la contraseña está en un archivo que solo lee su dueño
        access.prepareSetup();
        CHECK(fs::exists(codePath));
        CHECK((fs::status(codePath).permissions() & (fs::perms::group_all | fs::perms::others_all)) == fs::perms::none);
        std::ifstream in(codePath);
        std::string line;
        std::getline(in, line);
        const std::string code = line.substr(line.rfind(' ') + 1);
        CHECK_EQ(static_cast<int>(code.size()), 11);

        CHECK(access.setup("AAAAA-AAAAA", "contraseña segura", "10.0.0.1").status == 403);
        CHECK(access.setup(code, "corta", "10.0.0.1").status == 400);
        // En minúsculas y sin guion también vale
        std::string typed = code;
        typed.erase(5, 1);
        std::transform(typed.begin(), typed.end(), typed.begin(), [](unsigned char c) { return std::tolower(c); });
        Auth::Result created = access.setup(typed, "contraseña segura", "10.0.0.1");
        CHECK(created.ok && created.token.size() == 64);
        CHECK(access.configured() && !fs::exists(codePath));
        CHECK(access.setup(code, "otra contraseña", "10.0.0.1").status == 409);
        CHECK(access.valid(created.token));
        CHECK(!access.valid("") && !access.valid(std::string(64, '0')));
        // En la BD solo está el SHA-256 del token
        CHECK(db.getSession(auth::sha256Hex(created.token)).has_value() && !db.getSession(created.token).has_value());

        // Entrar, salir
        Auth::Result session = access.login("contraseña segura", "10.0.0.2");
        CHECK(session.ok && access.valid(session.token));
        access.logout(session.token);
        CHECK(!access.valid(session.token) && access.valid(created.token));

        // Cinco fallos de un mismo cliente: espera (los demás clientes siguen pudiendo)
        for (int i = 0; i < 5; ++i) {
            CHECK(access.login("mal", "10.0.0.3").status == 401);
        }
        const Auth::Result locked = access.login("contraseña segura", "10.0.0.3");
        CHECK(locked.status == 429 && locked.retryAfter > 0);
        CHECK(access.login("contraseña segura", "10.0.0.4").ok);

        // Cambiar la contraseña cierra las demás sesiones
        Auth::Result other = access.login("contraseña segura", "10.0.0.5");
        CHECK(access.changePassword("mal", "contraseña nueva", created.token, "10.0.0.6").status == 403);
        Auth::Result changed = access.changePassword("contraseña segura", "contraseña nueva", created.token, "10.0.0.6");
        CHECK(changed.ok && access.valid(changed.token));
        CHECK(!access.valid(created.token) && !access.valid(other.token));
        CHECK(!access.login("contraseña segura", "10.0.0.7").ok && access.login("contraseña nueva", "10.0.0.7").ok);

        // telegarrm --reset-password: sin contraseña ni sesiones, y con el código nuevo ya en el archivo,
        // que el servicio en marcha (otra instancia de Auth) acepta
        CHECK(Auth::reset(db));
        CHECK(!access.configured() && !access.valid(changed.token));
        Auth command(db, codePath);
        command.prepareSetup();
        std::ifstream newCode(codePath);
        std::getline(newCode, line);
        const std::string code2 = line.substr(line.rfind(' ') + 1);
        CHECK(code2.size() == 11 && code2 != code);
        CHECK(access.setup(code2, "contraseña otra vez", "10.0.0.8").ok);
    }
    fs::remove_all(base);
}

// D-054: claves por variable de entorno o, en Docker, por archivo (Docker secrets)
void testSecrets() {
    namespace fs = std::filesystem;
    const fs::path base = fs::temp_directory_path() / ("telegarrm_secret_" + std::to_string(::getpid()));
    fs::remove_all(base);
    fs::create_directories(base);
    const std::string name = "TELEGARRM_TEST_SECRET";
    ::unsetenv(name.c_str());
    ::unsetenv((name + "_FILE").c_str());
    Secret secret = readSecret(name);
    CHECK(secret.value.empty() && secret.error.empty());  // Sin configurar

    ::setenv(name.c_str(), "directo", 1);
    CHECK_EQ(readSecret(name).value, "directo");

    writeFile(base / "clave", 0, 'x');
    { std::ofstream out(base / "clave"); out << "  desde-archivo\n\n"; }
    ::setenv((name + "_FILE").c_str(), (base / "clave").c_str(), 1);
    CHECK(!readSecret(name).error.empty());  // Las dos a la vez: no se sabe cuál vale
    ::unsetenv(name.c_str());
    secret = readSecret(name);
    CHECK(secret.error.empty() && secret.value == "desde-archivo");

    ::setenv((name + "_FILE").c_str(), (base / "no-existe").c_str(), 1);
    secret = readSecret(name);
    CHECK(secret.value.empty() && secret.error.find("no-existe") != std::string::npos);
    { std::ofstream out(base / "vacia"); out << "\n"; }
    ::setenv((name + "_FILE").c_str(), (base / "vacia").c_str(), 1);
    secret = readSecret(name);
    CHECK(secret.value.empty() && secret.error.empty());  // Vacío: sin configurar (TMDB es opcional)
    ::unsetenv((name + "_FILE").c_str());
    fs::remove_all(base);
}

// D-048: criterio de TMDB con respuestas guardadas en la caché (sin red)
void testTmdbMatching() {
    namespace fs = std::filesystem;
    const fs::path base = fs::temp_directory_path() / ("telegarrm_tmdb_" + std::to_string(::getpid()));
    fs::remove_all(base);
    fs::create_directories(base);
    {
        DbManager db((base / "test.db").string());
        CHECK(db.open());
        Catalog catalog(db);
        TmdbClient tmdb(db, "token-de-prueba", (base / "images").string());  // Todo sale de la caché
        MetadataService metadata(db, catalog, tmdb);
        const auto cache = [&db](const std::string& request, const std::string& body) {
            CHECK(db.putCachedResponse(request, 200, body));
        };
        const auto work = [](const std::string& kind, const std::string& title, bool anime) {
            Catalog::Item item;
            item.kind = kind;
            item.title = title;
            item.anime = anime;
            return item;
        };

        // "Boku no Hero Academia" es el romaji de "My Hero Academia": TMDB lo encuentra, pero el
        // resultado no lo dice; sí sus títulos alternativos
        cache("/3/search/tv?include_adult=false&language=es-ES&query=Boku+no+Hero+Academia",
              R"({"results":[{"id":280110,"name":"My Hero Academia: Vigilantes","original_name":"ヴィジランテ","first_air_date":"2025-04-07"},
                             {"id":65930,"name":"My Hero Academia","original_name":"僕のヒーローアカデミア","first_air_date":"2016-04-03"}]})");
        cache("/3/tv/280110/alternative_titles?language=es-ES",
              R"({"results":[{"iso_3166_1":"JP","title":"Vigilante: Boku no Hero Academia Illegals","type":"Romaji"}]})");
        cache("/3/tv/65930/alternative_titles?language=es-ES",
              R"({"results":[{"iso_3166_1":"JP","title":"BNHA","type":"Abbreviation"},
                             {"iso_3166_1":"JP","title":"Boku no Hero Academia","type":"Romaji"}]})");
        cache("/3/tv/65930?append_to_response=external_ids&language=es-ES",
              R"({"id":65930,"name":"My Hero Academia","original_name":"僕のヒーローアカデミア","first_air_date":"2016-04-03"})");
        auto info = metadata.resolve(work("series", "Boku no Hero Academia", true));
        CHECK(info && info->providerId == 65930 && info->title == "My Hero Academia");

        // Un arco publicado como serie en un canal de anime no es la serie de TMDB (sus episodios
        // irían a la temporada 1 de la serie), aunque TMDB lo tenga como título alternativo
        cache("/3/search/tv?include_adult=false&language=es-ES&query=Gintama.+Porori-hen",
              R"({"results":[{"id":57041,"name":"Gintama","original_name":"銀魂","first_air_date":"2006-04-04"}]})");
        cache("/3/tv/57041/alternative_titles?language=es-ES",
              R"({"results":[{"iso_3166_1":"JP","title":"Gintama.: Porori-hen","type":""}]})");
        info = metadata.resolve(work("series", "Gintama. Porori-hen", true));
        CHECK(info && info->mediaType.empty() && info->matchedBy == "none");

        // Las mismas palabras en otro orden son el mismo título
        cache("/3/search/movie?include_adult=false&language=es-ES&query=Kimetsu+no+Yaiba:+Guardianes+de+la+Noche+-+La+fortaleza+infinita",
              R"({"results":[{"id":1311031,"title":"Guardianes de la noche: Kimetsu no Yaiba La fortaleza infinita","original_title":"劇場版「鬼滅の刃」無限城編 第一章 猗窩座再来","release_date":"2025-07-18"}]})");
        cache("/3/movie/1311031?append_to_response=external_ids&language=es-ES",
              R"({"id":1311031,"title":"Guardianes de la noche: Kimetsu no Yaiba La fortaleza infinita","release_date":"2025-07-18"})");
        info = metadata.resolve(work("movie", "Kimetsu no Yaiba: Guardianes de la Noche - La fortaleza infinita", false));
        CHECK(info && info->providerId == 1311031);

        // D-050: "Movie" no cuenta ("Kimetsu no Yaiba Movie: Mugen Ressha-hen" es su romaji)
        const std::string trenInfinito =
            R"({"id":635302,"title":"Guardianes de la Noche: Tren infinito","original_title":"劇場版「鬼滅の刃」無限列車編","release_date":"2020-10-16"})";
        cache("/3/search/movie?include_adult=false&language=es-ES&query=Kimetsu+no+Yaiba+Movie:+Mugen+Ressha-hen&year=2020",
              R"({"results":[)" + trenInfinito + "]}");
        cache("/3/search/movie?include_adult=false&language=es-ES&query=Kimetsu+no+Yaiba+Movie:+Mugen+Ressha-hen",
              R"({"results":[)" + trenInfinito + "]}");
        cache("/3/movie/635302/alternative_titles?language=es-ES",
              R"({"titles":[{"iso_3166_1":"MX","title":"Kimetsu no Yaiba: Tren infinito","type":""},
                            {"iso_3166_1":"JP","title":"Kimetsu no Yaiba: Mugen Ressha-hen","type":"Romaji"}]})");
        cache("/3/movie/635302?append_to_response=external_ids&language=es-ES", trenInfinito);
        Catalog::Item mugen = work("movie", "Kimetsu no Yaiba Movie: Mugen Ressha-hen", true);
        mugen.year = 2020;
        info = metadata.resolve(mugen);
        CHECK(info && info->providerId == 635302);

        // Sin la saga de delante, si algún título del resultado lleva la saga ("Kimetsu no Yaiba: Tren infinito")
        cache("/3/search/movie?include_adult=false&language=es-ES&query=Kimetsu+no+Yaiba:+Guardianes+de+la+Noche+-+Tren+Infinito",
              R"({"results":[)" + trenInfinito + "]}");
        info = metadata.resolve(work("movie", "Kimetsu no Yaiba: Guardianes de la Noche - Tren Infinito", false));
        CHECK(info && info->providerId == 635302);
        // ...pero "De entre los muertos" no es Vértigo
        cache("/3/search/movie?include_adult=false&language=es-ES&query=Pu%C3%B1ales+por+la+espalda:+De+entre+los+muertos",
              R"json({"results":[{"id":426,"title":"Vértigo (De entre los muertos)","original_title":"Vertigo","release_date":"1958-05-09"}]})json");
        cache("/3/movie/426/alternative_titles?language=es-ES",
              R"({"titles":[{"iso_3166_1":"ES","title":"De entre los muertos","type":""}]})");
        info = metadata.resolve(work("movie", "Puñales por la espalda: De entre los muertos", false));
        CHECK(info && info->mediaType.empty());

        // Una coincidencia aproximada necesita el mismo año: el especial de 2023 no es la película de 2022
        const std::string quintillizas =
            R"({"results":[{"id":820067,"title":"Las Quintillizas: La Película","original_title":"映画 五等分の花嫁","release_date":"2022-05-20"}]})";
        cache("/3/search/movie?include_adult=false&language=es-ES&query=5-toubun+no+Hanayome&year=2023", quintillizas);
        cache("/3/search/movie?include_adult=false&language=es-ES&query=5-toubun+no+Hanayome", quintillizas);
        cache("/3/movie/820067/alternative_titles?language=es-ES",
              R"({"titles":[{"iso_3166_1":"JP","title":"5-toubun no Hanayome Movie","type":""}]})");
        Catalog::Item special = work("movie", "5-toubun no Hanayome", true);
        special.year = 2023;
        info = metadata.resolve(special);
        CHECK(info && info->mediaType.empty());

        // Con una errata en la ficha ("Millenium"), el título del archivo
        cache("/3/search/movie?include_adult=false&language=es-ES&query=Millenium:+Los+hombres+que+no+amaban+a+las+mujeres",
              R"({"results":[{"id":15472,"title":"Millennium 1: Los hombres que no amaban a las mujeres","original_title":"Män som hatar kvinnor","release_date":"2009-02-27"}]})");
        cache("/3/search/movie?include_adult=false&language=es-ES&query=Millennium+Los+hombres+que+no+amaban+a+las+mujeres",
              R"({"results":[{"id":65754,"title":"Millennium: Los hombres que no amaban a las mujeres","original_title":"The Girl with the Dragon Tattoo","release_date":"2011-12-14"}]})");
        cache("/3/movie/65754?append_to_response=external_ids&language=es-ES",
              R"({"id":65754,"title":"Millennium: Los hombres que no amaban a las mujeres","release_date":"2011-12-14"})");
        Catalog::Item millennium = work("movie", "Millenium: Los hombres que no amaban a las mujeres", false);
        millennium.releases.emplace_back();
        millennium.releases.back().name = "Millennium_Los_hombres_que_no_amaban_a_las_mujeres_1080p_zip";
        info = metadata.resolve(millennium);
        CHECK(info && info->providerId == 65754);
    }
    fs::remove_all(base);
}

// D-048: las obras con la misma ficha de TMDB van juntas en el catálogo de la web
void testWorkGroups() {
    const auto item = [](std::int64_t chatId, std::int64_t anchor, const std::string& title, int episodes) {
        Catalog::Item made;
        made.chatId = chatId;
        made.anchorMessageId = anchor;
        made.kind = "series";
        made.title = title;
        made.episodeCount = episodes;
        return std::make_shared<const Catalog::Item>(std::move(made));
    };
    const auto info = [](std::int64_t id, const std::string& title, const std::string& original) {
        auto made = std::make_shared<DbManager::Metadata>();
        made->mediaType = "tv";
        made->providerId = id;
        made->title = title;
        made->originalTitle = original;
        return std::shared_ptr<const DbManager::Metadata>(made);
    };
    const std::int64_t principal = -1001000000001;
    const std::int64_t anime = -1001000000002;
    const Catalog::ItemPtr boku = item(anime, 1, "Boku no Hero Academia", 170);
    const Catalog::ItemPtr mha = item(principal, 2, "My Hero Academia", 88);
    const Catalog::ItemPtr ova = item(anime, 3, "Boku no Hero Academia: Memories", 4);
    const Catalog::ItemPtr loose = item(principal, 4, "Sin datos de TMDB", 3);
    const Catalog::ItemPtr other = item(anime, 5, "Vigilante: Boku no Hero Academia Illegals", 26);
    const auto heroes = info(65930, "My Hero Academia", "僕のヒーローアカデミア");
    const std::map<const Catalog::Item*, MetadataService::InfoPtr> infos = {
        {boku.get(), heroes}, {mha.get(), heroes}, {ova.get(), heroes},
        {other.get(), info(280110, "My Hero Academia: Vigilantes", "ヴィジランテ")}};
    const works::Lookup lookup = [&infos](const Catalog::Item& work) {
        const auto it = infos.find(&work);
        return it != infos.end() ? it->second : nullptr;
    };
    // Canal Principal se añadió antes: su obra es la principal aunque tenga menos episodios
    const auto groups = works::group({boku, loose, mha, other, ova}, lookup, {{principal, 0}, {anime, 1}});
    CHECK_EQ(static_cast<int>(groups.size()), 3);
    if (groups.size() != 3) {
        return;
    }
    CHECK(groups[0] == (std::vector<Catalog::ItemPtr>{mha, boku, ova}));
    CHECK(groups[1] == std::vector<Catalog::ItemPtr>{loose});
    CHECK(groups[2] == std::vector<Catalog::ItemPtr>{other});
    // En un mismo canal, primero la que se llama como en TMDB y después la de más episodios
    const Catalog::ItemPtr named = item(anime, 6, "My Hero Academia", 13);
    const auto same = works::group({boku, ova, named}, [&](const Catalog::Item& work) {
        return &work == named.get() ? heroes : lookup(work);
    }, {});
    CHECK(same.size() == 1 && same[0] == (std::vector<Catalog::ItemPtr>{named, boku, ova}));
}

// D-056: packs de temporada (una temporada en un archivo) y fichas «Temporada 3 + Especial» (Canal
// Principal, 30/10/2026: Hora de Aventuras, Futurama, Monk, Twin Peaks...)
void testSeasonPacks() {
    // Nombres de archivo
    const auto pack = [](const std::string& name) { return media::parseSeasonPack(name); };
    const auto is = [&pack](const std::string& name, int season, int first, int last, bool shortForm) {
        const auto parsed = pack(name);
        return parsed && parsed->season == season && parsed->firstEpisode == first && parsed->lastEpisode == last &&
               parsed->shortForm == shortForm;
    };
    CHECK(is("HDA - Temporada 1.zip", 1, 0, 0, false));
    CHECK(is("Futurama - Temporada 10 (4K).zip", 10, 0, 0, false));
    CHECK(is("Monk (2002) [tmdbid-1695] - Temporada 01.zip", 1, 0, 0, false));
    CHECK(is("Monty Python's Flying Circus - Season 2.zip", 2, 0, 0, false));
    CHECK(is("Colombo (1971) - Temporada 1 - Grupo.zip", 1, 0, 0, false));
    CHECK(is("Serie - Temporada 1 - 1080p.zip", 1, 0, 0, false));
    CHECK(is("Twin Peaks - Temporada 2 Episodios 11 a 22 (1080p).zip", 2, 11, 22, false));
    CHECK(is("Silo - Temporada 2 (Episodios 1 a 5).zip", 2, 1, 5, false));
    CHECK(is("Clarence T01.zip", 1, 0, 0, true));
    CHECK(is("Padre Made in USA - T10.zip", 10, 0, 0, true));
    CHECK(is("Código Lyoko T3 + Preludio.zip", 3, 0, 0, true));
    CHECK(is("Bluey S01.zip", 1, 0, 0, true));
    CHECK(!pack("Futurama 8x01.zip"));                                  // Un episodio
    CHECK(!pack("Serie T1E03.mkv"));
    CHECK(!pack("Mi feliz matrimonio - S2 01 [1080p] Multi-Audio.mkv"));  // Episodio del anime
    CHECK(!pack("Serie - Temporadas 1-3.zip"));                         // Varias temporadas
    CHECK(!pack("Serie - Temporada 1 y 2.zip"));
    CHECK(!pack("Las Supernenas - Serie Completa (DVDRip).zip"));
    CHECK(!pack("Season of the Witch (2011).mkv"));

    // Fichas: número de episodios y título sin lo que se añade a la temporada
    CHECK_EQ(media::parseFicha("Hora de Aventuras - Temporada 1 (1080p)\n\nCastellano e Inglés [VO] (sin subtítulos)\n\n"
                               "(26 episodios - Son 7 partes en zip)\n\nTemporadas: [Temporada 1] [Temporada 2]")
                 .episodeCount,
             26);
    const media::Ficha special = media::parseFicha("Colgados en Filadelfia - Temporada 16 + Especial de Navidad (1080p)");
    CHECK_EQ(special.title, std::string("Colgados en Filadelfia"));
    CHECK_EQ(special.season, 16);
    CHECK_EQ(media::cleanTitle("Smiling Friends - Temporada 1 + Puppet Version + The Smiling Friends go to Brazil"),
             std::string("Smiling Friends"));
    CHECK_EQ(media::cleanTitle("Elemental + Documental de la película"), std::string("Elemental + Documental de la película"));
    // Formato del anime con la temporada y el episodio separados por un espacio (Canal Anime)
    const auto marriage = media::parseEpisode("Mi feliz matrimonio - S2 03 [1080p] Multi-Audio.mkv", true);
    CHECK(marriage && marriage->season == 2 && marriage->episode == 3 && !marriage->absolute);

    // Catálogo: los packs van a su temporada, con los episodios que dice la ficha o el nombre
    const std::vector<Message> messages = {
        inTopic(photo(1, "Hora de Aventuras - Temporada 1 (1080p)\n\n(26 episodios - Son 3 partes en zip)"), 4),
        inTopic(video(2, "HDA - Temporada 1.zip.001", 1000, "", "application/zip"), 4),
        inTopic(video(3, "HDA - Temporada 1.zip.002", 1000, "", "application/zip"), 4),
        inTopic(video(4, "HDA - Temporada 1.zip.003", 500, "", "application/zip"), 4),
        inTopic(photo(5, "Hora de Aventuras - Temporada 2 (1080p)\n\n(26 episodios)"), 4),
        inTopic(video(6, "HDA - Temporada 2.zip", 3000, "", "application/zip"), 4),
        // Sin marcador en el nombre: la temporada la dice la ficha
        inTopic(photo(7, "Hora de Aventuras - Temporada 3 (1080p)\n\n(26 episodios)"), 4),
        inTopic(video(8, "Hora de Aventuras (1080p).zip", 3000, "", "application/zip"), 4),
        inTopic(photo(9, "Hora de Aventuras - Temporada 4 + Especial (1080p)"), 4),
        inTopic(video(10, "Hora de Aventuras 4x01.mkv", 100), 4),
        inTopic(video(11, "Hora de Aventuras - Especial.mkv", 100), 4),
        inTopic(photo(12, "Twin Peaks - Temporada 2 (1080p)\n\n(22 episodios)"), 4),
        inTopic(video(13, "Twin Peaks - Temporada 2 Episodios 1 a 11 (1080p).zip", 1000, "", "application/zip"), 4),
        inTopic(video(14, "Twin Peaks - Temporada 2 Episodios 11 a 22 (1080p).zip", 1000, "", "application/zip"), 4),
        // "T2" sin ficha de serie no es una temporada
        inTopic(photo(15, "T2 Trainspotting (2017) (1080p)"), 2),
        inTopic(video(16, "T2 Trainspotting (2017) (1080p).mkv", 2000), 2),
    };
    const auto items = build(-500, "Canal Principal", messages, kTopics);
    const auto find = [&items](const std::string& title) -> const Catalog::Item* {
        for (const Catalog::Item& item : items) {
            if (item.title == title) {
                return &item;
            }
        }
        return nullptr;
    };
    CHECK_EQ(static_cast<int>(items.size()), 3);
    const Catalog::Item* adventure = find("Hora de Aventuras");
    CHECK(adventure != nullptr);
    if (adventure) {
        CHECK_EQ(adventure->seasonCount, 4);
        CHECK_EQ(adventure->episodeCount, 26 * 3 + 1);
        CHECK_EQ(static_cast<int>(adventure->releases.size()), 5);
        // Por temporada, con los packs; el especial suelto, al final
        const auto& r = adventure->releases;
        CHECK(r.size() == 5 && r[0].seasonPack && r[0].season == 1 && r[0].packEpisodes.size() == 26 &&
              r[0].packEpisodes.front() == std::make_pair(1, 1) && r[0].packEpisodes.back() == std::make_pair(1, 26) &&
              r[0].parts.size() == 3 && r[1].seasonPack && r[1].season == 2 && r[2].seasonPack && r[2].season == 3 &&
              !r[3].seasonPack && r[3].season == 4 && r[3].episode == 1 && !r[4].seasonPack && r[4].episode == 0);
        CHECK_EQ(tracking::countEpisodes(*adventure, {}).known, 26 * 3 + 1);
        // Lo que falta: los tres packs y el 4x01. Con un episodio de la temporada 2 ya en la
        // biblioteca, falta el resto de esa temporada: su pack sigue haciendo falta
        CHECK_EQ(static_cast<int>(tracking::missingEpisodes(*adventure, {}, "").size()), 4);
        const std::vector<tracking::Owned> owned = {{0, "completed", 20, "1080p", 2, 5, 0}};
        CHECK_EQ(static_cast<int>(tracking::missingEpisodes(*adventure, owned, "").size()), 4);
        // El seguimiento no baja packs: no son episodios
        CHECK_EQ(tracking::releaseEpisodeCount(r[0]), 26);
        // La descarga de un pack lleva su temporada; la de un extra, ninguna
        CHECK(makeDownload(*adventure, r[0]).season == 1 && makeDownload(*adventure, r[4]).season == 0);
    }
    const Catalog::Item* peaks = find("Twin Peaks");
    CHECK(peaks && peaks->seasonCount == 1 && peaks->episodeCount == 22 && peaks->releases.size() == 2 &&
          peaks->releases[1].packEpisodes.front() == std::make_pair(2, 11) &&
          peaks->releases[1].packEpisodes.back() == std::make_pair(2, 22));
    if (peaks) {
        // Las dos mitades hacen falta; con la primera entera, solo la segunda
        CHECK_EQ(static_cast<int>(tracking::missingEpisodes(*peaks, {}, "").size()), 2);
        const std::vector<tracking::Owned> half = {{0, "completed", 20, "1080p", 2, 1, 11}};
        const auto missing = tracking::missingEpisodes(*peaks, half, "");
        CHECK(missing.size() == 1 && peaks->releases[missing[0]].packEpisodes.front().second == 11);
    }
    const Catalog::Item* trainspotting = find("T2 Trainspotting");
    CHECK(trainspotting && trainspotting->kind == "movie" && !trainspotting->releases.front().seasonPack);

    // Importación: los vídeos del pack que solo dicen su número van a la temporada del pack
    namespace fs = std::filesystem;
    const std::string sevenZip = library::findSevenZip();
    if (sevenZip.empty()) {
        std::cout << "(7-Zip no está instalado: se omite la importación de un pack)" << std::endl;
        return;
    }
    const fs::path base = fs::temp_directory_path() / ("telegarrm_pack_" + std::to_string(::getpid()));
    fs::remove_all(base);
    const fs::path source = base / "origen";
    writeFile(source / "01 - Slumber Party Panic.mkv", 6000, 'a');
    writeFile(source / "Hora de Aventuras 3x02.mkv", 6000, 'b');
    writeFile(source / "Detrás de las cámaras.mkv", 6000, 'c');
    fs::create_directories(base / "descargas");
    const fs::path archive = base / "descargas" / "HDA - Temporada 3.zip";
    const process::Result packed = process::run(
        {sevenZip, "a", "-tzip", "-mx0", archive.string(), (source / "01 - Slumber Party Panic.mkv").string(),
         (source / "Hora de Aventuras 3x02.mkv").string(), (source / "Detrás de las cámaras.mkv").string()},
        nullptr, nullptr);
    CHECK_EQ(packed.exitCode, 0);
    library::ImportRequest request;
    request.id = 3;
    request.kind = "series";
    request.work = {"Hora de Aventuras", 2010, 0};
    request.season = 3;
    request.archive = true;
    request.parts = {archive.string()};
    request.libraryRoot = (base / "series").string();
    const library::ImportResult imported = library::importRelease(request, nullptr, nullptr);
    CHECK(imported.ok);
    const fs::path work = base / "series" / "Hora de Aventuras (2010)";
    CHECK(fs::exists(work / "Season 03" / "Hora de Aventuras S03E01.mkv"));
    CHECK(fs::exists(work / "Season 03" / "Hora de Aventuras S03E02.mkv"));
    CHECK(fs::exists(work / "extras" / "Detrás de las cámaras.mkv"));
    fs::remove_all(base);
}

// D-057: qué hay dentro de los comprimidos, por el índice del final de los ZIP
namespace {

std::string readWhole(const std::filesystem::path& path) {
    std::ifstream in(path, std::ios::binary);
    return std::string((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
}

DbManager::ArchiveListing listingOf(std::int64_t messageId, std::int64_t size, const std::vector<std::string>& names) {
    DbManager::ArchiveListing listing;
    listing.messageId = messageId;
    listing.archiveSize = size;
    for (const std::string& name : names) {
        listing.entries.emplace_back(name, 1000);
    }
    return listing;
}

}  // namespace

// D-060: RAR y 7z. No hay `rar` para crear RAR de verdad: se construyen a mano (sin comprimir, con sus
// CRC), y 7-Zip, que sí los lee, tiene que listar lo mismo que nosotros
std::string le(std::uint64_t value, int bytes) {
    std::string out;
    for (int i = 0; i < bytes; ++i) {
        out += static_cast<char>((value >> (8 * i)) & 0xFF);
    }
    return out;
}

std::uint32_t crcOf(const std::string& data) {
    return static_cast<std::uint32_t>(
        ::crc32(0, reinterpret_cast<const Bytef*>(data.data()), static_cast<uInt>(data.size())));
}

std::string vint(std::uint64_t value) {
    std::string out;
    do {
        auto byte = static_cast<unsigned char>(value & 0x7F);
        value >>= 7;
        out += static_cast<char>(value ? byte | 0x80 : byte);
    } while (value);
    return out;
}

// Un archivo (o un trozo suyo) dentro de un volumen
struct RarFile {
    std::string name;
    std::string data;        // Lo que va en este volumen
    std::uint64_t unpacked;  // Tamaño del archivo entero
    bool splitBefore = false;
    bool splitAfter = false;
    bool directory = false;
};

std::string rar5Block(const std::string& body) {
    const std::string size = vint(body.size());
    return le(crcOf(size + body), 4) + size + body;
}

std::string rar5Volume(const std::vector<RarFile>& files, int volume, bool last) {
    std::string out("Rar!\x1a\x07\x01\x00", 8);
    out += rar5Block(vint(1) + vint(0) + (volume == 0 ? vint(last ? 0 : 1) : vint(0x3) + vint(volume)));
    for (const RarFile& file : files) {
        const std::uint64_t headerFlags = (file.directory ? 0 : 0x2) | (file.splitBefore ? 0x8 : 0) | (file.splitAfter ? 0x10 : 0);
        std::string body = vint(2) + vint(headerFlags);
        if (!file.directory) {
            body += vint(file.data.size());
        }
        body += vint(file.directory ? 0x1 : 0x4) + vint(file.directory ? 0 : file.unpacked) + vint(file.directory ? 0x10 : 0x20);
        if (!file.directory) {
            body += le(crcOf(file.data), 4);
        }
        body += vint(0) + vint(0) + vint(file.name.size()) + file.name;
        out += rar5Block(body) + file.data;
    }
    out += rar5Block(vint(5) + vint(0) + vint(last ? 0 : 1));
    return out;
}

std::string rar4Block(const std::string& body) {  // body: desde el tipo
    return le(crcOf(body) & 0xFFFF, 2) + body;
}

// name4: el nombre tal cual va en la cabecera (con la marca de Unicode, el ASCII, un 0 y el codificado)
std::string rar4Volume(const std::vector<std::pair<RarFile, bool>>& files, int volume, bool last) {
    std::string out("Rar!\x1a\x07\x00", 7);
    const std::uint64_t mainFlags = (last && volume == 0 ? 0 : 0x0001) | 0x0010 | (volume == 0 ? 0x0100 : 0);
    out += rar4Block(std::string("\x73", 1) + le(mainFlags, 2) + le(13, 2) + le(0, 2) + le(0, 4));
    for (const auto& [file, unicode] : files) {
        std::uint64_t flags = 0x8000 | (file.splitBefore ? 0x01 : 0) | (file.splitAfter ? 0x02 : 0) |
                              (file.directory ? 0xE0 : 0) | (unicode ? 0x200 : 0);
        const std::string body = std::string("\x74", 1) + le(flags, 2) + le(32 + file.name.size(), 2) +
                                 le(file.data.size(), 4) + le(file.unpacked, 4) + std::string("\x02", 1) +
                                 le(crcOf(file.data), 4) + le(0x21, 4) + std::string("\x1d\x30", 2) +
                                 le(file.name.size(), 2) + le(file.directory ? 0x10 : 0x20, 4) + file.name;
        out += rar4Block(body) + file.data;
    }
    out += rar4Block(std::string("\x7b", 1) + le(0x4000 | (last ? 0 : 0x0001), 2) + le(7, 2));
    return out;
}

// Nombre de RAR 4 en Unicode: ASCII aproximado, un 0 y cada carácter como byte (modo 0) o dos (modo 2)
std::string rar4UnicodeName(const std::string& ascii, const std::vector<unsigned>& codes) {
    std::string encoded(1, '\0');  // Byte alto: no se usa
    for (std::size_t i = 0; i < codes.size(); i += 4) {
        unsigned flags = 0;
        std::string group;
        for (std::size_t k = 0; k < 4; ++k) {
            const unsigned mode = i + k < codes.size() && codes[i + k] > 0xFF ? 2 : 0;
            flags |= mode << (6 - 2 * k);
            if (i + k < codes.size()) {
                group += static_cast<char>(codes[i + k] & 0xFF);
                if (mode == 2) {
                    group += static_cast<char>(codes[i + k] >> 8);
                }
            }
        }
        encoded += static_cast<char>(flags) + group;
    }
    return ascii + std::string(1, '\0') + encoded;
}

std::set<std::pair<std::string, std::int64_t>> entrySet(const std::vector<archive::Entry>& entries) {
    std::set<std::pair<std::string, std::int64_t>> out;
    for (const archive::Entry& entry : entries) {
        out.insert({entry.name, entry.size});
    }
    return out;
}

// Lector sobre archivos locales (las partes, una detrás de otra), que cuenta lo que se le pide
struct LocalReader {
    std::vector<Catalog::Part> parts;
    std::vector<std::string> data;
    std::int64_t bytes = 0;
    int reads = 0;

    explicit LocalReader(const std::vector<std::filesystem::path>& files) {
        for (std::size_t i = 0; i < files.size(); ++i) {
            data.push_back(readWhole(files[i]));
            parts.push_back({static_cast<std::int64_t>(i + 1), files[i].filename().string(),
                             static_cast<std::int64_t>(data.back().size()), static_cast<int>(i + 1)});
        }
    }
    std::int64_t size() const {
        std::int64_t total = 0;
        for (const auto& part : parts) {
            total += part.size;
        }
        return total;
    }
    std::vector<std::int64_t> sizes() const {
        std::vector<std::int64_t> out;
        for (const auto& part : parts) {
            out.push_back(part.size);
        }
        return out;
    }
    archive::Reader reader() {
        return [this](std::int64_t offset, std::int64_t length) -> std::optional<std::string> {
            ++reads;
            bytes += length;
            std::string out;
            for (const archive::PartRange& range : archive::spanRanges(parts, offset, length)) {
                out += data[range.part].substr(static_cast<std::size_t>(range.offset), static_cast<std::size_t>(range.length));
            }
            return out;
        };
    }
};

void testArchiveRarSevenZip() {
    namespace fs = std::filesystem;
    CHECK(archive::formatOf("Carrie - Temporada 1 (1080p).part01.rar") == archive::Format::Rar);
    CHECK(archive::formatOf("Serie.RAR") == archive::Format::Rar && archive::formatOf("Serie.rar.001") == archive::Format::Rar);
    CHECK(archive::formatOf("Kairo 1080p.7z.001") == archive::Format::SevenZip && archive::formatOf("x.7z") == archive::Format::SevenZip);
    CHECK(archive::formatOf("x.zip.002") == archive::Format::Zip && archive::formatOf("x.mkv") == archive::Format::None);
    // Trozos que hay que pedir de cada parte
    const std::vector<Catalog::Part> parts = {{1, "a.part1.rar", 1000, 1}, {2, "a.part2.rar", 1000, 2}, {3, "a.part3.rar", 300, 3}};
    const auto span = archive::spanRanges(parts, 900, 1200);
    CHECK(span.size() == 3 && span[0].part == 0 && span[0].offset == 900 && span[0].length == 100 && span[1].length == 1000 &&
          span[2].part == 2 && span[2].offset == 0 && span[2].length == 100);
    CHECK(archive::spanRanges(parts, 2200, 500).size() == 1 && archive::spanRanges(parts, 2200, 500)[0].length == 100);
    // La salida de «7z l -slt»
    const auto listed = archive::parseSevenZipList(
        "Path = Temporada 1\nSize = 0\nAttributes = D drwxr-xr-x\n\nPath = Temporada 1/Serie 1x01.mkv\nSize = 3000\n"
        "Attributes = A -rw-r--r--\nCRC = \n\nPath = Leeme.txt\nSize = 5\nFolder = -\n");
    CHECK(listed.size() == 2 && listed[0].name == "Temporada 1/Serie 1x01.mkv" && listed[0].size == 3000);

    const fs::path base = fs::temp_directory_path() / ("telegarrm_rar7z_" + std::to_string(::getpid()));
    fs::remove_all(base);
    fs::create_directories(base);
    const auto save = [&base](const std::string& name, const std::string& content) {
        std::ofstream(base / name, std::ios::binary) << content;
        return base / name;
    };
    const std::string first(200000, 'a');
    const std::string second(150000, 'b');
    const std::string third(120000, 'c');

    // RAR 5 en dos volúmenes: un episodio entero, otro partido entre los dos, una carpeta y un .nfo
    const fs::path v5a = save("Serie5.part1.rar", rar5Volume({{"Serie 1x01 ñ.mkv", first, first.size()},
                                                              {"Serie 1x02.mkv", second.substr(0, 90000), second.size(), false, true}},
                                                             0, false));
    const fs::path v5b = save("Serie5.part2.rar",
                              rar5Volume({{"Serie 1x02.mkv", second.substr(90000), second.size(), true, false},
                                          {"Temporada 1", "", 0, false, false, true},
                                          {"Temporada 1/Serie 1x03.mkv", third, third.size()},
                                          {"Temporada 1/info.nfo", "hola", 4}},
                                         1, true));
    const std::set<std::pair<std::string, std::int64_t>> expected5 = {
        {"Serie 1x01 ñ.mkv", 200000}, {"Serie 1x02.mkv", 150000}, {"Temporada 1/Serie 1x03.mkv", 120000}, {"Temporada 1/info.nfo", 4}};
    LocalReader reader5({v5a, v5b});
    const archive::Listing rar5 = archive::listRar(reader5.sizes(), reader5.reader());
    CHECK(rar5.ok && entrySet(rar5.entries) == expected5);
    CHECK(reader5.reads <= 8 && reader5.bytes < 100000);  // Solo las cabeceras, no los episodios
    // El mismo RAR cortado en trozos (.rar.001...) en vez de en volúmenes
    const std::string single5 = rar5Volume({{"Serie 1x01 ñ.mkv", first, first.size()}, {"Serie 1x02.mkv", second, second.size()}}, 0, true);
    const fs::path c1 = save("Serie5.rar.001", single5.substr(0, 100000));
    const fs::path c2 = save("Serie5.rar.002", single5.substr(100000));
    LocalReader readerCut({c1, c2});
    const archive::Listing cut = archive::listRar(readerCut.sizes(), readerCut.reader());
    CHECK(cut.ok && cut.entries.size() == 2);

    // RAR 4, con un nombre en Unicode (í, ñ y €) y otro en la página de códigos 437
    const std::string unicodeName = rar4UnicodeName("Capitulo n E.mkv", {'C', 'a', 'p', 0xED, 't', 'u', 'l', 'o', ' ', 0xF1, ' ',
                                                                          0x20AC, '.', 'm', 'k', 'v'});
    const fs::path v4a = save("Serie4.part1.rar", rar4Volume({{{unicodeName, first, first.size()}, true},
                                                              {{"Serie\\1x02.mkv", second.substr(0, 1000), second.size(), false, true}, false}},
                                                             0, false));
    const fs::path v4b = save("Serie4.part2.rar",
                              rar4Volume({{{"Serie\\1x02.mkv", second.substr(1000), second.size(), true, false}, false},
                                          {{"Serie", "", 0, false, false, true}, false},
                                          {{"Cap\xa1tulo 3.mkv", third, third.size()}, false}},
                                         1, true));
    const std::set<std::pair<std::string, std::int64_t>> expected4 = {
        {"Capítulo ñ €.mkv", 200000}, {"Serie/1x02.mkv", 150000}, {"Capítulo 3.mkv", 120000}};
    LocalReader reader4({v4a, v4b});
    const archive::Listing rar4 = archive::listRar(reader4.sizes(), reader4.reader());
    CHECK(rar4.ok && entrySet(rar4.entries) == expected4);
    CHECK(reader4.bytes < 100000);

    // Lo que no es un RAR, uno cortado y uno con los nombres cifrados (RAR 5: cabecera de cifrado)
    LocalReader notRar({save("falso.rar", std::string(5000, 'x'))});
    CHECK(!archive::listRar(notRar.sizes(), notRar.reader()).ok && !archive::listRar(notRar.sizes(), notRar.reader()).readFailed);
    LocalReader truncated({save("cortado.rar", rar5Volume({{"Serie 1x01.mkv", first, first.size()}}, 0, true).substr(0, 30))});
    CHECK(!archive::listRar(truncated.sizes(), truncated.reader()).ok);
    LocalReader encrypted({save("cifrado.rar", std::string("Rar!\x1a\x07\x01\x00", 8) + rar5Block(vint(4) + vint(0) + vint(0) + vint(0)) +
                                                   std::string(300, 'z'))});
    const archive::Listing secret = archive::listRar(encrypted.sizes(), encrypted.reader());
    CHECK(!secret.ok && secret.error.find("cifrados") != std::string::npos);
    // Una lectura que falla (la red) no es un fallo del archivo
    const archive::Listing failed =
        archive::listRar(reader5.sizes(), [](std::int64_t, std::int64_t) { return std::optional<std::string>(); });
    CHECK(!failed.ok && failed.readFailed);

    const std::string sevenZip = library::findSevenZip();
    if (sevenZip.empty()) {
        std::cout << "(7-Zip no está instalado: se omiten las pruebas de 7z)" << std::endl;
        fs::remove_all(base);
        return;
    }
    // 7-Zip lee nuestros RAR igual: están bien hechos
    const auto sevenZipList = [&sevenZip](const fs::path& path) {
        std::string output;
        process::run({sevenZip, "l", "-slt", "-ba", "--", path.string()}, [&output](const std::string& chunk) { output += chunk; },
                     nullptr);
        return entrySet(archive::parseSevenZipList(output));
    };
    CHECK(sevenZipList(v5a) == expected5);
    // Salvo el nombre sin Unicode, que 7-Zip deja en bruto y nosotros pasamos de la página de códigos OEM
    auto listed4 = sevenZipList(v4a);
    auto expectedUnicode4 = expected4;
    expectedUnicode4.erase({"Capítulo 3.mkv", 120000});
    CHECK(listed4.size() == 3 && listed4.erase({"Cap\xa1tulo 3.mkv", 120000}) == 1 && listed4 == expectedUnicode4);

    // 7z hechos con 7-Zip: con el índice comprimido (lo normal), sin comprimir y en volúmenes (.7z.001...)
    const fs::path source = base / "origen";
    writeFile(source / "Temporada 1" / "Serie 1x01.mkv", 300000, 'a');
    writeFile(source / "Temporada 1" / "Serie 1x02 ñ.mkv", 200000, 'b');
    writeFile(source / "Léeme.txt", 10, 'c');
    const std::set<std::pair<std::string, std::int64_t>> expected7 = {
        {"Temporada 1/Serie 1x01.mkv", 300000}, {"Temporada 1/Serie 1x02 ñ.mkv", 200000}, {"Léeme.txt", 10}};
    const auto pack = [&](const std::string& name, std::vector<std::string> options) {
        std::vector<std::string> argv = {sevenZip, "a", "-bso0", "-bsp0"};
        argv.insert(argv.end(), options.begin(), options.end());
        argv.push_back((base / name).string());
        argv.push_back((source / "Temporada 1").string());
        argv.push_back((source / "Léeme.txt").string());
        CHECK_EQ(process::run(argv, nullptr, nullptr).exitCode, 0);
    };
    pack("normal.7z", {"-mx1"});
    pack("plano.7z", {"-mx0", "-mhc=off"});
    pack("volumenes.7z", {"-mx0", "-v150k"});
    pack("secreto.7z", {"-mx0", "-pclave", "-mhe=on"});
    const std::string temp = fs::temp_directory_path().string();
    for (const char* name : {"normal.7z", "plano.7z"}) {
        LocalReader reader7({base / name});
        const archive::Listing listing = archive::listSevenZip(reader7.size(), reader7.reader(), sevenZip, temp);
        CHECK(listing.ok && entrySet(listing.entries) == expected7);
        CHECK(reader7.reads <= 3 && reader7.bytes < 10000);
    }
    std::vector<fs::path> volumes;
    for (const auto& entry : fs::directory_iterator(base)) {
        if (entry.path().filename().string().rfind("volumenes.7z.", 0) == 0) {
            volumes.push_back(entry.path());
        }
    }
    std::sort(volumes.begin(), volumes.end());
    CHECK(volumes.size() > 2);
    LocalReader readerVolumes(volumes);
    const archive::Listing split = archive::listSevenZip(readerVolumes.size(), readerVolumes.reader(), sevenZip, temp);
    CHECK(split.ok && entrySet(split.entries) == expected7);
    LocalReader readerSecret({base / "secreto.7z"});
    const archive::Listing hidden = archive::listSevenZip(readerSecret.size(), readerSecret.reader(), sevenZip, temp);
    CHECK(!hidden.ok && !hidden.readFailed && hidden.error.find("cifrados") != std::string::npos);
    LocalReader readerNot({v5a});
    CHECK(archive::listSevenZip(readerNot.size(), readerNot.reader(), sevenZip, temp).error == "No es un 7z");
    // Sin dejar copias en el temporal
    bool leftovers = false;
    for (const auto& entry : fs::directory_iterator(temp)) {
        leftovers = leftovers || entry.path().filename().string().rfind("telegarrm-indice-" + std::to_string(::getpid()), 0) == 0;
    }
    CHECK(!leftovers);
    fs::remove_all(base);
}

void testArchiveIndex() {
    namespace fs = std::filesystem;
    // Nombres de dentro: con marcador, solo el número con la carpeta o el pack, y lo que no es episodio
    const auto at = [](const std::string& path, int season) { return media::episodeInArchive(path, season); };
    CHECK(at("Hora de Aventuras 1x05.mkv", 0) && at("Hora de Aventuras 1x05.mkv", 0)->episode == 5);
    CHECK(at("Temporada 2/03 - El cazador.mkv", 0) && at("Temporada 2/03 - El cazador.mkv", 0)->season == 2 &&
          at("Temporada 2/03 - El cazador.mkv", 0)->episode == 3);
    CHECK(at("Las Supernenas/S04/Las Supernenas - 07.avi", 1) && at("Las Supernenas/S04/Las Supernenas - 07.avi", 1)->season == 4);
    CHECK(at("HDA - 12.mkv", 1) && at("HDA - 12.mkv", 1)->season == 1 && at("HDA - 12.mkv", 1)->episode == 12);
    CHECK(!at("HDA - 12.mkv", 0));                  // Solo el número y sin saber la temporada
    CHECK(!at("Extras/Detrás de las cámaras.mkv", 3));
    CHECK(media::parseSeasonPack("1ª Temporada.part1.rar") && media::parseSeasonPack("1ª Temporada.part1.rar")->season == 1);
    CHECK(archive::cp437ToUtf8("Cap\xa1tulo \xa4") == "Capítulo ñ");
    CHECK(archive::isZipName("HDA - Temporada 1.zip.007") && archive::isZipName("Serie.ZIP") &&
          !archive::isZipName("Serie.part1.rar") && !archive::isZipName("Serie.7z.001"));
    const auto videos = archive::videoEntries({{"Serie 1x01.mkv", 5000}, {"Serie 1x02.mkv", 5000}, {"sample.mkv", 100},
                                               {"info.nfo", 10}, {"Subs/Serie 1x01.srt", 10}});
    CHECK(videos.size() == 2);

    // Lo que hay que pedir para tener el final de un archivo troceado
    const std::vector<Catalog::Part> parts = {{1, "a.zip.001", 1000, 1}, {2, "a.zip.002", 1000, 2}, {3, "a.zip.003", 300, 3}};
    const auto ranges = archive::spanRanges(parts, 1800, 500);
    CHECK(ranges.size() == 2 && ranges[0].part == 1 && ranges[0].offset == 800 && ranges[0].length == 200 &&
          ranges[1].part == 2 && ranges[1].offset == 0 && ranges[1].length == 300);
    CHECK(archive::spanRanges(parts, 2200, 100).size() == 1);

    // El índice de ZIP reales, hechos con 7-Zip, leyendo solo su final
    const std::string sevenZip = library::findSevenZip();
    if (sevenZip.empty()) {
        std::cout << "(7-Zip no está instalado: se omite la lectura de índices de ZIP)" << std::endl;
        return;
    }
    const fs::path base = fs::temp_directory_path() / ("telegarrm_indice_" + std::to_string(::getpid()));
    fs::remove_all(base);
    const fs::path source = base / "origen";
    writeFile(source / "Las Supernenas" / "Temporada 1" / "Las Supernenas 1x01.avi", 200000, 'a');
    writeFile(source / "Las Supernenas" / "Temporada 1" / "Las Supernenas 1x02.avi", 200000, 'b');
    writeFile(source / "Las Supernenas" / "Temporada 2" / "Capítulo 01.avi", 200000, 'c');
    writeFile(source / "Las Supernenas" / "Léeme.txt", 100, 'd');
    const fs::path zip = base / "Las Supernenas - Serie Completa.zip";
    const process::Result packed = process::run(
        {sevenZip, "a", "-tzip", "-mx0", zip.string(), (source / "Las Supernenas").string()}, nullptr, nullptr);
    CHECK_EQ(packed.exitCode, 0);
    const std::string whole = readWhole(zip);
    const archive::ZipIndex index = archive::readZipIndex(whole.substr(whole.size() - 65536));
    CHECK(index.ok);
    std::set<std::string> names;
    for (const archive::Entry& entry : index.entries) {
        names.insert(entry.name);
    }
    CHECK(names.count("Las Supernenas/Temporada 2/Capítulo 01.avi") == 1);
    CHECK(names.count("Las Supernenas/Léeme.txt") == 1 && names.size() == 4);  // Sin las carpetas
    CHECK(std::any_of(index.entries.begin(), index.entries.end(),
                      [](const archive::Entry& entry) { return entry.size == 200000; }));
    // Con muy poco del final no cabe el índice: dice cuánto hace falta, y con eso basta
    const archive::ZipIndex shortIndex = archive::readZipIndex(whole.substr(whole.size() - 40));
    CHECK(!shortIndex.ok && shortIndex.needTail > 40 && shortIndex.needTail < 2000);
    CHECK(archive::readZipIndex(whole.substr(whole.size() - static_cast<std::size_t>(shortIndex.needTail))).ok);
    CHECK(!archive::readZipIndex(std::string(5000, 'x')).ok);
    // Troceado como en los canales (.zip.001, .zip.002...): el final está en la última parte
    const process::Result split = process::run(
        {sevenZip, "a", "-tzip", "-mx0", "-v150k", (base / "Troceado.zip").string(), (source / "Las Supernenas").string()},
        nullptr, nullptr);
    CHECK_EQ(split.exitCode, 0);
    std::vector<fs::path> volumes;
    for (const auto& entry : fs::directory_iterator(base)) {
        if (entry.path().filename().string().rfind("Troceado.zip.", 0) == 0) {
            volumes.push_back(entry.path());
        }
    }
    std::sort(volumes.begin(), volumes.end());
    CHECK(volumes.size() > 2);
    std::vector<Catalog::Part> volumeParts;
    for (std::size_t i = 0; i < volumes.size(); ++i) {
        volumeParts.push_back({static_cast<std::int64_t>(i + 1), volumes[i].filename().string(),
                               static_cast<std::int64_t>(fs::file_size(volumes[i])), static_cast<int>(i + 1)});
    }
    LocalReader splitReader(volumes);
    const archive::Listing splitIndex = archive::listZip(splitReader.size(), splitReader.reader());
    CHECK(splitIndex.ok && splitIndex.entries.size() == 4);

    // Guardado en la BD
    {
        DbManager db((base / "test.db").string());
        CHECK(db.open());
        DbManager::ArchiveListing listing = listingOf(7, 1234, {"Temporada 1/Serie 1x01.mkv", "Serie\xff.mkv"});
        listing.chatId = -500;
        CHECK(db.saveArchiveListing(listing));
        const auto stored = db.archiveListings(-500);
        CHECK(stored.size() == 1 && stored.count(7) && stored.at(7).archiveSize == 1234 &&
              stored.at(7).entries.size() == 2 && stored.at(7).entries[0].first == "Temporada 1/Serie 1x01.mkv");
        CHECK(db.archiveListings(-600).empty());
    }

    // Importación de un pack de varias temporadas: cada vídeo a la temporada de su carpeta
    library::ImportRequest request;
    request.id = 4;
    request.kind = "series";
    request.work = {"Las Supernenas", 1998, 0};
    request.archive = true;
    request.parts = {zip.string()};
    request.libraryRoot = (base / "series").string();
    const library::ImportResult imported = library::importRelease(request, nullptr, nullptr);
    CHECK(imported.ok);
    const fs::path work = base / "series" / "Las Supernenas (1998)";
    CHECK(fs::exists(work / "Season 01" / "Las Supernenas S01E02.avi"));
    CHECK(fs::exists(work / "Season 02" / "Las Supernenas S02E01.avi"));
    fs::remove_all(base);
}

// D-057: el catálogo con lo que dice el índice de cada comprimido
void testCatalogArchiveListings() {
    std::vector<Message> messages = {
        // Una serie entera en un archivo, con varias temporadas
        inTopic(photo(1, "Las Supernenas - Serie Completa (DVDRip)\n\nSolo Castellano"), 4),
        inTopic(video(2, "Las Supernenas - Serie Completa (DVDRip).zip.001", 1000, "", "application/zip"), 4),
        inTopic(video(3, "Las Supernenas - Serie Completa (DVDRip).zip.002", 500, "", "application/zip"), 4),
        // Un pack de temporada con 25 episodios dentro, aunque la ficha diga 26
        inTopic(photo(4, "Hora de Aventuras - Temporada 1 (1080p)\n\n(26 episodios - Son 7 partes en zip)"), 4),
        inTopic(video(5, "HDA - Temporada 1.zip", 3000, "", "application/zip"), 4),
        // Un comprimido sin marcador con un solo episodio dentro
        inTopic(photo(6, "Futurama - Temporada 8 (1080p)"), 4),
        inTopic(video(7, "Futurama 8x01.zip", 100, "", "application/zip"), 4),
        inTopic(video(8, "Futurama (1080p).zip", 100, "", "application/zip"), 4),
        // Película: un vídeo dentro no la cambia
        inTopic(photo(9, "Shin Chan: Aventuras en Henderland (1996)"), 2),
        inTopic(video(10, "Shin Chan Henderland.zip", 2000, "", "application/zip"), 2),
        // El índice es de cuando el archivo tenía otro tamaño: no vale
        inTopic(photo(11, "Monk - Temporada 1 (1080p)"), 4),
        inTopic(video(12, "Monk - Temporada 01.zip", 999, "", "application/zip"), 4),
        // Un pack en RAR con las partes publicadas al revés: el índice se guarda con la primera, la 15
        inTopic(photo(13, "Carrie - Temporada 1 (1080p)"), 4),
        inTopic(video(14, "Carrie - Temporada 1 (1080p).part02.rar", 500, "", "application/x-rar"), 4),
        inTopic(video(15, "Carrie - Temporada 1 (1080p).part01.rar", 1000, "", "application/x-rar"), 4),
    };
    std::vector<std::string> adventure;
    for (int n = 1; n <= 25; ++n) {
        adventure.push_back("HDA - " + std::string(n < 10 ? "0" : "") + std::to_string(n) + " [1080p].mkv");
    }
    Catalog::ChannelInput channel{-500, "Canal Principal", messages, kTopics, {}};
    channel.listings[2] = listingOf(2, 1500, {"Las Supernenas/Temporada 1/Las Supernenas 1x01.avi",
                                              "Las Supernenas/Temporada 1/Las Supernenas 1x02.avi",
                                              "Las Supernenas/Temporada 2/Las Supernenas 2x01.avi", "Léeme.txt"});
    channel.listings[5] = listingOf(5, 3000, adventure);
    channel.listings[8] = listingOf(8, 100, {"Futurama 8x02 (1080p).mkv"});
    channel.listings[10] = listingOf(10, 2000, {"Shin Chan 1x01.mkv"});
    channel.listings[12] = listingOf(12, 1000, {"Monk 1x01.mkv", "Monk 1x02.mkv"});
    channel.listings[15] = listingOf(15, 1500, {"Carrie 1x01.mkv", "Carrie 1x02.mkv", "Carrie 1x03.mkv"});
    const std::vector<Catalog::Item> items = Catalog::buildItems({channel});
    const auto find = [&items](const std::string& title) -> const Catalog::Item* {
        for (const Catalog::Item& item : items) {
            if (item.title == title) {
                return &item;
            }
        }
        return nullptr;
    };
    const Catalog::Item* girls = find("Las Supernenas");
    CHECK(girls && girls->kind == "series" && girls->seasonCount == 2 && girls->episodeCount == 3);
    if (girls) {
        const Catalog::Release& pack = girls->releases.front();
        CHECK(pack.seasonPack && pack.listed && pack.season == 0 && pack.packEpisodes.size() == 3);
        CHECK_EQ(static_cast<int>(tracking::missingEpisodes(*girls, {}, "").size()), 1);
    }
    const Catalog::Item* adventureItem = find("Hora de Aventuras");
    CHECK(adventureItem && adventureItem->episodeCount == 25 && adventureItem->releases.front().listed &&
          adventureItem->releases.front().season == 1);
    const Catalog::Item* futurama = find("Futurama");
    CHECK(futurama && futurama->episodeCount == 2 && futurama->releases.size() == 2 &&
          futurama->releases[1].episode == 2 && !futurama->releases[1].seasonPack);
    const Catalog::Item* shinChan = find("Shin Chan: Aventuras en Henderland");
    CHECK(shinChan && shinChan->kind == "movie" && shinChan->releases.front().episode == 0);
    const Catalog::Item* monk = find("Monk");
    CHECK(monk && monk->releases.front().seasonPack && !monk->releases.front().listed &&
          monk->releases.front().packEpisodes.empty());

    const Catalog::Item* carrie = find("Carrie");
    CHECK(carrie && carrie->episodeCount == 3 && carrie->releases.front().listed &&
          carrie->releases.front().parts.front().messageId == 15);

    // Qué leer: los comprimidos de las series sin episodio en el nombre, completos
    if (girls && futurama && shinChan && carrie) {
        CHECK(archive::shouldList(*girls, girls->releases.front(), 2'000'000'000));
        CHECK(archive::shouldList(*carrie, carrie->releases.front(), 2'000'000'000));
        CHECK(!archive::shouldList(*futurama, futurama->releases[0], 2'000'000'000));  // "8x01" en el nombre
        CHECK(!archive::shouldList(*shinChan, shinChan->releases.front(), 2'000'000'000));
    }

    // Lo que falta con un pack de cada temporada y la serie completa: los de cada temporada
    std::vector<Message> both = messages;
    both.push_back(inTopic(photo(20, "Las Supernenas - Temporada 1"), 4));
    both.push_back(inTopic(video(21, "Las Supernenas - Temporada 1.zip", 700, "", "application/zip"), 4));
    both.push_back(inTopic(photo(22, "Las Supernenas - Temporada 2"), 4));
    both.push_back(inTopic(video(23, "Las Supernenas - Temporada 2.zip", 700, "", "application/zip"), 4));
    Catalog::ChannelInput bothChannel = channel;
    bothChannel.messages = both;
    bothChannel.listings[21] = listingOf(21, 700, {"Las Supernenas 1x01.avi", "Las Supernenas 1x02.avi"});
    bothChannel.listings[23] = listingOf(23, 700, {"Las Supernenas 2x01.avi", "Las Supernenas 2x02.avi"});
    const std::vector<Catalog::Item> withSeasons = Catalog::buildItems({bothChannel});
    for (const Catalog::Item& item : withSeasons) {
        if (item.title == "Las Supernenas") {
            CHECK_EQ(item.episodeCount, 4);
            const auto missing = tracking::missingEpisodes(item, {}, "");
            CHECK(missing.size() == 2 && item.releases[missing[0]].season == 1 && item.releases[missing[1]].season == 2);
        }
    }
}

// D-057: seguir una serie también baja las temporadas nuevas publicadas en un archivo
void testTrackingPacks() {
    const std::int64_t since = 1'000'000;
    const std::int64_t now = 2'000'000;
    const auto zip = [](std::int64_t id, const std::string& name, std::int64_t size) {
        return inTopic(at(video(id, name, size, "", "application/zip"), 1'500'000), 4);
    };
    std::vector<Message> messages = {
        inTopic(at(photo(1, "Monk - Temporada 1"), 500'000), 4),
        inTopic(at(video(2, "Monk 1x01.mkv", 100), 500'000), 4),
        inTopic(at(photo(3, "Monk - Temporada 2 (1080p)"), 1'500'000), 4),
        zip(4, "Monk - Temporada 02 (1080p).zip", 3000),
        zip(5, "Monk - Temporada 02 (4K).zip", 9000),
        inTopic(at(photo(6, "Monk - Serie Completa"), 1'500'000), 4),
        zip(7, "Monk - Serie Completa.zip", 20000),
    };
    Catalog::ChannelInput channel{-500, "Canal Principal", messages, kTopics, {}};
    channel.listings[4] = listingOf(4, 3000, {"Monk 2x01.mkv", "Monk 2x02.mkv"});
    channel.listings[5] = listingOf(5, 9000, {"Monk 2x01.mkv", "Monk 2x02.mkv"});
    channel.listings[7] = listingOf(7, 20000, {"Monk 1x01.mkv", "Monk 2x01.mkv", "Monk 2x02.mkv", "Monk 3x01.mkv"});
    const auto items = Catalog::buildItems({channel});
    CHECK_EQ(static_cast<int>(items.size()), 1);
    if (items.size() != 1) {
        return;
    }
    const Catalog::Item& monk = items[0];
    const auto packIds = [&monk](const tracking::Plan& plan) {
        std::vector<std::int64_t> ids;
        for (const tracking::Action& action : plan.actions) {
            ids.push_back(monk.releases[action.release].parts.front().messageId);
        }
        return ids;
    };
    // La temporada 2 en la mejor versión. La serie completa trae la 1, que tiene episodios sueltos: no
    const tracking::Rule rule{since, ""};
    CHECK(packIds(tracking::plan(monk, rule, {}, handledIds({}), now)) == (std::vector<std::int64_t>{5}));
    // Hasta 1080p, la otra
    CHECK(packIds(tracking::plan(monk, {since, "1080p"}, {}, handledIds({}), now)) == (std::vector<std::int64_t>{4}));
    // Con un episodio suyo ya en la biblioteca, no se baja el pack
    const std::vector<tracking::Owned> owned = {{0, "completed", 20, "1080p", 2, 2, 0}};
    CHECK(packIds(tracking::plan(monk, rule, owned, handledIds({}), now)).empty());
    // Ya puesto en cola: nunca se repite
    CHECK(packIds(tracking::plan(monk, rule, {}, handledIds({5}), now)) == (std::vector<std::int64_t>{4}));
    // Publicado antes de seguirla: no es nuevo
    CHECK(packIds(tracking::plan(monk, {1'600'000, ""}, {}, handledIds({}), now)).empty());
}

// D-058: la misma versión publicada otra vez, más reciente y más grande, sustituye a la que se tiene
// (Canal Principal, 26/10/2026: Hora de Aventuras: Misiones Legendarias pasa de «Series en emisión» a «Series»)
void testTrackingReposts() {
    const std::int64_t since = 1'000'000;
    const std::int64_t now = 3'000'000;
    const std::vector<Message> messages = {
        inTopic(at(photo(1, "Hora de Aventuras: Misiones Legendarias - Temporada 1 (1080p)"), 1'100'000), 335),
        inTopic(at(video(2, "Hora_de_aventuras_Misiones_legendarias_S01E01_Ballestabros_1080pDolby.mkv", 850702013),
                   1'100'000), 335),
        inTopic(at(video(3, "Hora_de_aventuras_Misiones_legendarias_S01E02_Bichos_pijos_1080pDolby.mkv", 847419074),
                   1'100'000), 335),
        inTopic(at(photo(4, "Hora de Aventuras: Misiones Legendarias - Temporada 1 (1080p)"), 2'000'000), 4),
        inTopic(at(video(5, "Hora_de_aventuras_Misiones_legendarias_S01E01_Ballestabros_1080pDolby.mkv", 872364099),
                   2'000'000), 4),
        inTopic(at(video(6, "Hora_de_aventuras_Misiones_legendarias_S01E02_Bichos_pijos_1080pDolby.mkv", 800000000),
                   2'000'000), 4),
    };
    const auto items = build(-500, "Canal Principal", messages, kTopics);
    CHECK_EQ(static_cast<int>(items.size()), 1);
    if (items.size() != 1) {
        return;
    }
    const Catalog::Item& series = items[0];
    const auto rank = tracking::versionRank("1080p", false, {});
    // Los dos episodios descargados de «Series en emisión»
    const std::vector<tracking::Owned> owned = {{10, "completed", rank, "1080p", 1, 1, 0, 850702013, 1'100'000},
                                                {11, "completed", rank, "1080p", 1, 2, 0, 847419074, 1'100'000}};
    const tracking::Plan plan = tracking::plan(series, {since, ""}, owned, handledIds({2, 3}), now);
    // El 1x01 resubido es más grande: lo sustituye. El 1x02 resubido es más pequeño: se queda el que hay
    CHECK(plan.actions.size() == 1 && series.releases[plan.actions[0].release].parts.front().messageId == 5 &&
          plan.actions[0].type == tracking::Action::Type::Repost &&
          plan.actions[0].replaces == (std::vector<std::int64_t>{10}));
    // Si no se sabe de qué archivo salió lo que se tiene, no se toca
    const std::vector<tracking::Owned> unknown = {{0, "completed", rank, "1080p", 1, 1, 0}, owned[1]};
    CHECK(tracking::plan(series, {since, ""}, unknown, handledIds({2, 3}), now).actions.empty());
    // Una vez descargada, la resubida es lo que se tiene: no se repite
    const std::vector<tracking::Owned> after = {{12, "completed", rank, "1080p", 1, 1, 0, 872364099, 2'000'000},
                                                owned[1]};
    CHECK(tracking::plan(series, {since, ""}, after, handledIds({2, 3, 5}), now).actions.empty());

    // Un vídeo de la biblioteca sin descarga se reconoce por su tamaño (no venía comprimido)
    library::DiskVideo disk;
    disk.path = "/srv/media/series/Hora de Aventuras/Season 01/x S01E01 - 1080p.mkv";
    disk.season = 1;
    disk.episode = 1;
    disk.quality = "1080p";
    disk.size = 850702013;
    const auto versions = tracking::ownedVersions(series, {}, {disk});
    CHECK(versions.size() == 1 && versions[0].size == 850702013 && versions[0].published == 1'100'000);

    // La nueva, colocada como "(2)", recupera el nombre al borrarse la anterior
    namespace fs = std::filesystem;
    const fs::path base = fs::temp_directory_path() / ("telegarrm_nombres_" + std::to_string(::getpid()));
    fs::remove_all(base);
    writeFile(base / "Serie S01E01 - 1080p (2).mkv", 10, 'a');
    writeFile(base / "Serie S01E01 - 1080p (2).Spanish.srt", 10, 'b');
    writeFile(base / "Serie S01E02 - 1080p (2).mkv", 10, 'c');
    writeFile(base / "Serie S01E02 - 1080p.mkv", 10, 'd');  // La anterior se conserva (Ajustes): no se toca
    const auto names = library::restoreNames({(base / "Serie S01E01 - 1080p (2).mkv").string(),
                                              (base / "Serie S01E01 - 1080p (2).Spanish.srt").string(),
                                              (base / "Serie S01E02 - 1080p (2).mkv").string()});
    CHECK(names == (std::vector<std::string>{(base / "Serie S01E01 - 1080p.mkv").string(),
                                             (base / "Serie S01E01 - 1080p.Spanish.srt").string(),
                                             (base / "Serie S01E02 - 1080p (2).mkv").string()}));
    CHECK(fs::exists(base / "Serie S01E01 - 1080p.mkv") && !fs::exists(base / "Serie S01E01 - 1080p (2).mkv"));
    fs::remove_all(base);
}

// D-059: lo borrado en los canales se quita
void testDeletedMessages() {
    namespace fs = std::filesystem;
    const fs::path base = fs::temp_directory_path() / ("telegarrm_borrados_" + std::to_string(::getpid()));
    fs::remove_all(base);
    fs::create_directories(base);
    {
        DbManager db((base / "test.db").string());
        CHECK(db.open());
        CHECK(db.addChannel(-500, "Canal Principal"));
        const auto inChat = [](std::int64_t chatId, Message message, std::int64_t date) {
            message.chatId = chatId;
            message.date = date;
            return message;
        };
        std::vector<Message> stored;
        for (std::int64_t id = 1; id <= 5; ++id) {
            stored.push_back(inChat(-500, video(id, "Serie 1x0" + std::to_string(id) + ".mkv", 100), 1000));
        }
        CHECK(db.saveSyncBatch(-500, stored, {5, 1, true}));
        DbManager::ArchiveListing listing = listingOf(3, 100, {"Serie 1x03.mkv"});
        listing.chatId = -500;
        CHECK(db.saveArchiveListing(listing));
        // El repaso va de los más recientes a los más antiguos, por tramos
        CHECK(db.messageIdsBefore(-500, std::numeric_limits<std::int64_t>::max(), 2) ==
              (std::vector<std::int64_t>{5, 4}));
        CHECK(db.messageIdsBefore(-500, 4, 10) == (std::vector<std::int64_t>{3, 2, 1}));
        // Se quitan con lo que se sabía de sus archivos; uno que no estaba no cuenta
        CHECK_EQ(db.deleteMessages(-500, {3, 4, 99}), 2);
        CHECK(db.messageIdsBefore(-500, 100, 10) == (std::vector<std::int64_t>{5, 2, 1}));
        CHECK(db.archiveListings(-500).empty());
        CHECK_EQ(db.deleteMessages(-500, {}), 0);
        CHECK(db.deleteMessages(-600, {1}) == 0 && db.channelMessages(-500).size() == 3);
    }
    fs::remove_all(base);

    // Resubida cuando el mensaje del que salió lo que se tiene ya se borró del canal: se sabe por su
    // descarga (tamaño, y la fecha en que se pidió)
    const std::vector<Message> messages = {
        inTopic(at(photo(4, "Hora de Aventuras: Misiones Legendarias - Temporada 1 (1080p)"), 2'000'000), 4),
        inTopic(at(video(5, "Hora_de_aventuras_Misiones_legendarias_S01E01_Ballestabros_1080pDolby.mkv", 872364099),
                   2'000'000), 4),
    };
    const auto items = build(-500, "Canal Principal", messages, kTopics);
    CHECK_EQ(static_cast<int>(items.size()), 1);
    if (items.size() == 1) {
        library::DiskVideo disk;
        disk.path = "/srv/media/series/Hora de Aventuras/Season 01/Hora de Aventuras S01E01 - 1080p.mkv";
        disk.season = 1;
        disk.episode = 1;
        disk.quality = "1080p";
        disk.size = 850702013;
        const tracking::LibraryOrigins origins = {{disk.path, {850702013, 1'200'000}}};
        const auto owned = tracking::ownedVersions(items[0], {}, {disk}, origins);
        CHECK(owned.size() == 1 && owned[0].size == 850702013 && owned[0].published == 1'200'000);
        const auto plan = tracking::plan(items[0], {1'000'000, ""}, owned, handledIds({}), 3'000'000);
        CHECK(plan.actions.size() == 1 && plan.actions[0].type == tracking::Action::Type::Repost);
        // Sin saber de dónde salió (ni descarga ni el mismo tamaño en el canal), no se toca
        CHECK(tracking::plan(items[0], {1'000'000, ""}, tracking::ownedVersions(items[0], {}, {disk}), handledIds({}),
                             3'000'000)
                  .actions.empty());
    }
}

int main() {
    testEpisodes();
    testFichas();
    testHelpers();
    testCatalogSpiderMan();
    testCatalogGeneratorRex();
    testCatalogLibraryChannel();
    testCatalogWithoutFicha();
    testCatalogRepeatedSeriesName();
    testBigChannelFichas();
    testCatalogMovieVersions();
    testCatalogAiringSeries();
    testCatalogInterleavedTopics();
    testCatalogAlternateTitles();
    testCatalogRemakes();
    testRealRegressions();
    testCatalogFilesWithoutFicha();
    testCatalogDifferentFileName();
    testCatalogSharedAlbum();
    testDownloadQueue();
    testLibraryNames();
    testProcessWithoutShell();
    testLibraryImport();
    testTrackingRules();
    testTrackingSeries();
    testTrackingMovies();
    testFollowsDatabase();
    testFollowMatching();
    testRemoveReplacedFiles();
    testVideoQuality();
    testLibraryProbe();
    testMissingEpisodes();
    testLibraryOnDisk();
    testImportSupersedes();
    testFindVideoStart();
    testCatalogEvents();
    testAnimeEpisodes();
    testAnimeArcEpisodes();
    testCatalogAnimeChannel();
    testWorkGroups();
    testTmdbMatching();
    testCatalogContinuations();
    testCatalogRepeatedFiles();
    testLibraryScan();
    testLibraryBrowseAndDelete();
    testAuth();
    testSecrets();
    testSeasonPacks();
    testArchiveIndex();
    testArchiveRarSevenZip();
    testCatalogArchiveListings();
    testTrackingPacks();
    testTrackingReposts();
    testDeletedMessages();

    std::cout << (checks - failures) << "/" << checks << " comprobaciones correctas" << std::endl;
    return failures == 0 ? 0 : 1;
}
