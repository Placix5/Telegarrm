#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <vector>

class DbManager;

// Ajustes editables desde la web, guardados en la tabla settings (docs/DECISIONS.md, D-032).
struct AppSettings {
    // Búfer de descargas: files_directory de TDLib. Vacío = dentro de su base de datos (db/tdlib).
    // Se aplica al reiniciar el servicio.
    std::string downloadDir;
    // Bibliotecas finales (para Jellyfin)
    std::string moviesDir;
    std::string seriesDir;
    std::vector<std::string> extraMoviesDirs;
    std::vector<std::string> extraSeriesDirs;
    // Espacio que debe quedar libre tras cada descarga
    std::int64_t minFreeBytes = 2'000'000'000;
    // Al mejorar una versión (seguimiento, D-037): conservar la anterior en vez de borrarla
    bool keepReplaced = false;
};

AppSettings loadSettings(DbManager& db);
bool saveSettings(DbManager& db, const AppSettings& settings);
std::vector<std::string> libraryRoots(const AppSettings& settings, const std::string& kind);

// Comprobación de una ruta: que sea absoluta, exista, sea una carpeta y el servicio pueda escribir
// en ella (se crea y se borra un fichero de prueba: con el aislamiento de systemd, los permisos del
// sistema de archivos no bastan para saberlo)
struct PathCheck {
    bool ok = false;
    std::string error;            // Motivo en castellano si !ok
    std::int64_t freeBytes = 0;
    std::optional<std::uint64_t> device;  // Sistema de archivos (para saber si mover es renombrar)
};

PathCheck checkPath(const std::string& path);

// ¿Se puede mover un fichero de una carpeta a otra con un simple renombrado? Se prueba de verdad:
// dentro del aislamiento de systemd cada ReadWritePaths es un punto de montaje distinto y rename()
// falla entre ellos (EXDEV) aunque estén en el mismo disco. std::nullopt si no se pudo probar.
std::optional<bool> canRename(const std::string& fromDir, const std::string& toDir);

// Secreto de la configuración (D-054): de la variable NAME o, en Docker, del archivo que diga
// NAME_FILE (Docker secrets, montados en /run/secrets). Del archivo se quitan los espacios y saltos de
// línea de los extremos. value vacío y error vacío: no está configurado (tampoco con un archivo vacío,
// para que el token de TMDB, opcional, se pueda dejar sin poner). Con error: no se pudo leer, o están
// las dos (no se sabría cuál vale).
struct Secret {
    std::string value;
    std::string error;
};
Secret readSecret(const std::string& name);

