#include "settings.hpp"

#include <sys/stat.h>
#include <unistd.h>

#include <cerrno>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include <system_error>

#include "db_manager.hpp"
#include <nlohmann/json.hpp>

namespace {

constexpr const char* kDownloadDir = "download_dir";
constexpr const char* kMoviesDir = "library_movies_dir";
constexpr const char* kSeriesDir = "library_series_dir";
constexpr const char* kMinFreeBytes = "min_free_bytes";
constexpr const char* kKeepReplaced = "keep_replaced";
constexpr const char* kExtraMoviesDirs = "library_extra_movies_dirs";
constexpr const char* kExtraSeriesDirs = "library_extra_series_dirs";

std::vector<std::string> loadExtraDirs(DbManager& db, const char* key) {
    const auto text = db.getSetting(key);
    if (!text) {
        return {};
    }
    const auto json = nlohmann::json::parse(*text, nullptr, false);
    if (!json.is_array()) {
        std::cerr << "[Ajustes] Lista de bibliotecas inválida: " << key << std::endl;
        return {};
    }
    std::vector<std::string> result;
    for (const auto& value : json) {
        if (!value.is_string()) {
            std::cerr << "[Ajustes] Ruta de biblioteca inválida: " << key << std::endl;
            return {};
        }
        result.push_back(value.get<std::string>());
    }
    return result;
}

}  // namespace

AppSettings loadSettings(DbManager& db) {
    AppSettings settings;
    settings.downloadDir = db.getSetting(kDownloadDir).value_or("");
    settings.moviesDir = db.getSetting(kMoviesDir).value_or("");
    settings.seriesDir = db.getSetting(kSeriesDir).value_or("");
    settings.extraMoviesDirs = loadExtraDirs(db, kExtraMoviesDirs);
    settings.extraSeriesDirs = loadExtraDirs(db, kExtraSeriesDirs);
    if (const auto minFree = db.getSetting(kMinFreeBytes)) {
        try {
            settings.minFreeBytes = std::stoll(*minFree);
        } catch (const std::exception&) {
            // Valor dañado: se queda el predeterminado
        }
    }
    settings.keepReplaced = db.getSetting(kKeepReplaced).value_or("0") == "1";
    return settings;
}

bool saveSettings(DbManager& db, const AppSettings& settings) {
    return db.setSetting(kDownloadDir, settings.downloadDir) && db.setSetting(kMoviesDir, settings.moviesDir) &&
           db.setSetting(kSeriesDir, settings.seriesDir) &&
           db.setSetting(kExtraMoviesDirs, nlohmann::json(settings.extraMoviesDirs).dump()) &&
           db.setSetting(kExtraSeriesDirs, nlohmann::json(settings.extraSeriesDirs).dump()) &&
           db.setSetting(kMinFreeBytes, std::to_string(settings.minFreeBytes)) &&
           db.setSetting(kKeepReplaced, settings.keepReplaced ? "1" : "0");
}

std::vector<std::string> libraryRoots(const AppSettings& settings, const std::string& kind) {
    if (kind != "movie" && kind != "series") {
        return {};
    }
    const std::string& primary = kind == "series" ? settings.seriesDir : settings.moviesDir;
    std::vector<std::string> roots;
    if (!primary.empty()) {
        roots.push_back(primary);
    }
    const auto& extra = kind == "series" ? settings.extraSeriesDirs : settings.extraMoviesDirs;
    roots.insert(roots.end(), extra.begin(), extra.end());
    return roots;
}

std::optional<bool> canRename(const std::string& fromDir, const std::string& toDir) {
    namespace fs = std::filesystem;
    std::error_code ec;
    const std::string name = ".telegarrm-renombrado-" + std::to_string(::getpid());
    const fs::path from = fs::path(fromDir) / name;
    const fs::path to = fs::path(toDir) / name;
    {
        std::ofstream out(from);
        if (!(out << "ok")) {
            return std::nullopt;
        }
    }
    fs::rename(from, to, ec);
    if (!ec) {
        fs::remove(to, ec);
        return true;
    }
    fs::remove(from, ec);
    return ec == std::errc::cross_device_link ? std::optional<bool>(false) : std::nullopt;
}

PathCheck checkPath(const std::string& path) {
    PathCheck check;
    namespace fs = std::filesystem;
    std::error_code ec;
    if (path.empty() || path.front() != '/') {
        check.error = "Debe ser una ruta absoluta (empieza por /)";
        return check;
    }
    if (!fs::exists(path, ec)) {
        check.error = "La carpeta no existe";
        return check;
    }
    if (!fs::is_directory(path, ec)) {
        check.error = "No es una carpeta";
        return check;
    }

    struct stat info {};
    if (::stat(path.c_str(), &info) == 0) {
        check.device = static_cast<std::uint64_t>(info.st_dev);
    }
    const auto space = fs::space(path, ec);
    if (!ec) {
        check.freeBytes = static_cast<std::int64_t>(space.available);
    }

    // Prueba de escritura real (el aislamiento de systemd puede dejarla en solo lectura)
    const fs::path probe = fs::path(path) / (".telegarrm-prueba-" + std::to_string(::getpid()));
    {
        std::ofstream out(probe);
        out << "ok";
        if (!out) {
            const int error = errno;
            check.error = error == EROFS
                              ? "El servicio no puede escribir aquí (solo lectura): añade la ruta con "
                                "«sudo ./deploy/install-service.sh " + path + "»"
                              : std::string("No se puede escribir: ") + std::strerror(error);
            fs::remove(probe, ec);
            return check;
        }
    }
    fs::remove(probe, ec);
    check.ok = true;
    return check;
}

Secret readSecret(const std::string& name) {
    Secret secret;
    const char* direct = std::getenv(name.c_str());
    const char* file = std::getenv((name + "_FILE").c_str());
    const bool hasDirect = direct && *direct;
    const bool hasFile = file && *file;
    if (hasDirect && hasFile) {
        secret.error = "están a la vez " + name + " y " + name + "_FILE: deja solo una";
        return secret;
    }
    if (hasDirect) {
        secret.value = direct;
        return secret;
    }
    if (!hasFile) {
        return secret;
    }
    std::ifstream in(file, std::ios::binary);
    if (!in) {
        // Solo el nombre del archivo: el contenido nunca va al registro
        secret.error = "no se pudo leer " + std::string(file) + " (" + name + "_FILE)";
        return secret;
    }
    std::string text((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
    const auto first = text.find_first_not_of(" \t\r\n");
    const auto last = text.find_last_not_of(" \t\r\n");
    // Vacío: sin configurar (el token de TMDB es opcional; las claves de Telegram se echan en falta después)
    secret.value = first == std::string::npos ? "" : text.substr(first, last - first + 1);
    return secret;
}

