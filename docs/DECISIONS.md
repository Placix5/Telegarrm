# Registro de decisiones

Cada decisión técnica o de proyecto se anota aquí cuando se toma, con su motivo. Las decisiones no se borran: si cambian, la antigua se marca como **Sustituida** y se enlaza la nueva.

Formato: **Contexto** (qué problema había), **Decisión**, **Alternativas descartadas** y **Consecuencias** (qué implica a partir de ahora). Las decisiones de Plácido se indican como tales.

| ID | Decisión | Estado |
| --- | --- | --- |
| [D-001](#d-001-reparto-de-papeles) | Claude Code lleva el proyecto; Gemini revisa | Vigente |
| [D-002](#d-002-commits-solo-en-local) | Commits solo en local | Vigente |
| [D-003](#d-003-interfaz-json-de-tdlib-con-la-api-td_sendtd_receive) | Interfaz JSON de TDLib con `td_send`/`td_receive` | Vigente |
| [D-004](#d-004-tdlib-compilado-desde-el-código-fuente-en-tdtdlib) | TDLib compilado en `~/td/tdlib` | Vigente |
| [D-005](#d-005-dependencias-de-solo-cabecera-dentro-del-repositorio) | Dependencias de solo cabecera en el repositorio | Vigente |
| [D-006](#d-006-credenciales-solo-por-variables-de-entorno) | Credenciales solo por variables de entorno | Vigente |
| [D-007](#d-007-inicio-de-sesión-de-telegram-desde-la-web) | Inicio de sesión de Telegram desde la web | Vigente |
| [D-008](#d-008-sesión-de-tdlib-en-dbtdlib-con-permisos-0700) | Sesión de TDLib en `db/tdlib` (0700) | Vigente |
| [D-009](#d-009-modelo-de-hilos-de-telegramclient) | Modelo de hilos de `TelegramClient` | Vigente |
| [D-010](#d-010-parada-ordenada-con-sigwait-en-un-hilo-dedicado) | Parada ordenada con `sigwait` | Vigente |
| [D-011](#d-011-una-sola-instancia-so_reuseaddr-y-puerto-reservado-antes-de-tdlib) | Una sola instancia | Vigente |
| [D-012](#d-012-servicio-de-usuario-de-systemd) | Servicio de usuario de systemd | Sustituida por D-013 |
| [D-013](#d-013-servicio-de-sistema-aislado-y-regla-de-polkit) | Servicio de sistema aislado + polkit | Vigente |
| [D-014](#d-014-sqlite-una-conexión-wal-y-migraciones-versionadas) | SQLite: una conexión, WAL, migraciones | Vigente |
| [D-015](#d-015-sincronización-del-historial-de-los-canales) | Sincronización del historial | Vigente |
| [D-016](#d-016-web-sin-frameworks-ni-paso-de-compilación) | Web sin frameworks | Vigente |
| [D-017](#d-017-selección-de-canales-a-cargo-del-usuario) | Selección de canales a cargo del usuario | Vigente |
| [D-018](#d-018-sin-comandos-de-shell-montados-con-cadenas) | Sin comandos de shell montados con cadenas | Vigente |
| [D-019](#d-019-localización-y-datos-personales) | Localización y datos personales | Vigente |
| [D-020](#d-020-catálogo-en-memoria-derivado-de-los-mensajes) | Catálogo en memoria derivado de los mensajes | Vigente |
| [D-021](#d-021-las-fichas-separan-los-elementos-del-catálogo) | Las fichas separan los elementos del catálogo | Sustituida por D-026 |
| [D-022](#d-022-tests-con-ctest-sin-framework-externo) | Tests con CTest, sin framework externo | Vigente |
| [D-023](#d-023-portadas-descargadas-bajo-demanda-con-tdlib) | Portadas descargadas bajo demanda con TDLib | Vigente |
| [D-024](#d-024-búsqueda-y-navegación-en-el-navegador) | Búsqueda y navegación en el navegador | Vigente |
| [D-025](#d-025-temas-de-los-foros) | Temas de los foros | Vigente |
| [D-026](#d-026-obras-versiones-y-partes) | Obras, versiones y partes | Vigente |
| [D-027](#d-027-qué-archivos-pertenecen-a-una-ficha) | Qué archivos pertenecen a una ficha | Vigente |
| [D-028](#d-028-compilación-optimizada-por-defecto-y-caché-del-análisis) | Compilación optimizada y caché del análisis | Vigente |
| [D-029](#d-029-metadatos-de-themoviedb-tmdb) | Metadatos de TheMovieDB (TMDB) | Vigente |
| [D-030](#d-030-cómo-se-integra-tmdb) | Cómo se integra TMDB | Vigente |
| [D-031](#d-031-cola-de-descargas) | Cola de descargas | Vigente (dónde quedan los archivos: D-034) |
| [D-032](#d-032-ajustes-desde-la-web-y-reinicio-con-el-código-75) | Ajustes desde la web y reinicio con el código 75 | Vigente |
| [D-033](#d-033-estructura-de-carpetas-srvmedia-y-jellyfin) | Estructura de carpetas `/srv/media` y Jellyfin | Vigente |
| [D-034](#d-034-importación-a-la-biblioteca) | Importación a la biblioteca | Vigente |
| [D-035](#d-035-seguimiento-de-series-y-películas) | Seguimiento de series y películas | Vigente (ampliada por D-041 y D-042) |
| [D-036](#d-036-mensajes-nuevos-en-tiempo-real) | Mensajes nuevos en tiempo real | Vigente |
| [D-037](#d-037-sustitución-de-versiones-e-historial-de-actividad) | Sustitución de versiones e historial de actividad | Vigente (ampliada por D-041) |
| [D-038](#d-038-nombre-de-la-serie-repetido-en-los-archivos) | Nombre de la serie repetido en los archivos | Vigente |
| [D-039](#d-039-calidad-real-del-vídeo-con-ffprobe) | Calidad real del vídeo con ffprobe | Vigente |
| [D-040](#d-040-descargar-los-episodios-que-faltan-o-la-serie-completa) | Descargar los episodios que faltan (o la serie completa) | Vigente (ampliada por D-041 y D-042) |
| [D-041](#d-041-la-biblioteca-dice-qué-episodios-se-tienen) | La biblioteca dice qué episodios se tienen | Vigente |
| [D-042](#d-042-calidad-real-antes-de-descargar) | Calidad real antes de descargar | Vigente |
| [D-043](#d-043-novedades-en-la-web-fase-41) | Novedades en la web (Fase 4.1) | Vigente |
| [D-044](#d-044-confirmaciones-y-errores-con-el-estilo-de-la-página) | Confirmaciones y errores con el estilo de la página | Vigente |
| [D-045](#d-045-la-ficha-abierta-se-actualiza-sola) | La ficha abierta se actualiza sola | Vigente |
| [D-046](#d-046-la-web-en-el-móvil) | La web en el móvil | Vigente |
| [D-047](#d-047-canales-de-anime) | Canales de anime | Vigente |
| [D-048](#d-048-la-misma-obra-en-varios-canales) | La misma obra en varios canales | Vigente |
| [D-049](#d-049-temporadas-y-arcos-con-ficha-propia) | Temporadas y arcos con ficha propia | Vigente |
| [D-050](#d-050-películas-con-otro-nombre-en-tmdb) | Películas con otro nombre en TMDB | Vigente |
| [D-051](#d-051-revisar-la-biblioteca-y-archivos-repetidos) | Revisar la biblioteca y archivos repetidos | Vigente |
| [D-052](#d-052-pestaña-biblioteca-y-borrado-desde-la-web) | Pestaña «Biblioteca» y borrado desde la web | Vigente |
| [D-053](#d-053-contraseña-para-la-web-y-la-api) | Contraseña para la web y la API | Vigente |
| [D-054](#d-054-imagen-de-docker-sin-secretos) | Imagen de Docker sin secretos | Vigente; el compose principal, sustituido por D-055 |
| [D-055](#d-055-compose-sencillo-de-copiar-y-pegar) | Compose sencillo de copiar y pegar | Vigente |
| [D-056](#d-056-temporadas-en-un-archivo) | Temporadas en un archivo | Vigente; el contenido de los ZIP, por su índice (D-057) |
| [D-057](#d-057-qué-hay-dentro-de-los-comprimidos) | Qué hay dentro de los comprimidos | Vigente |
| [D-058](#d-058-resubidas-de-la-misma-versión) | Resubidas de la misma versión | Vigente |
| [D-059](#d-059-mensajes-borrados-en-los-canales) | Mensajes borrados en los canales | Vigente |
| [D-061](#d-061-varias-bibliotecas-de-descarga) | Varias bibliotecas de descarga | Vigente |

---

## D-001: Reparto de papeles
*06/10/2026 · Decisión de Plácido*

- **Contexto**: al principio Gemini planificaba (documentos `docs/0X_current_task.md`) y Claude Code programaba. La documentación de Gemini resultó incoherente en varios puntos.
- **Decisión**: Claude Code lleva el proyecto completo (plan técnico y código). Gemini revisa el código y la documentación. Plácido decide prioridades y valida en uso real.
- **Consecuencias**: el plan vigente es [ROADMAP.md](ROADMAP.md), que mantiene Claude Code. Los documentos 01–03 de Gemini quedan como histórico.

## D-002: Commits solo en local
*06/10/2026 · Decisión de Plácido*

- **Decisión**: Claude Code hace commits pequeños en local; Plácido decide cuándo subirlos a GitHub.
- **Consecuencias**: la Pi no necesita credenciales de GitHub.

## D-003: Interfaz JSON de TDLib con la API `td_send`/`td_receive`
*06/10/2026 · Recomendación de Claude Code aceptada por Plácido*

- **Contexto**: TDLib ofrece una interfaz C++ nativa (`Td::TdStatic`, `td_api.h`) y otra JSON (`Td::TdJson`). El proyecto antiguo usaba JSON con la API `td_json_client_*`, ya obsoleta.
- **Decisión**: interfaz JSON con la API actual (`td_create_client_id`, `td_send`, `td_receive`).
- **Alternativas descartadas**: la interfaz nativa es tipada, pero `td_api.h` es enorme (compilaciones mucho más lentas en la Pi), obliga a enlazar TDLib de forma estática y el código antiguo habría que reescribirlo entero.
- **Consecuencias**: dependencia de `nlohmann/json`. TDLib envía los `int64` como cadenas JSON (ej. `media_album_id`). Los errores de forma se detectan en ejecución, así que se valida cada campo y se capturan las excepciones para que un mensaje raro no tumbe ningún hilo.

## D-004: TDLib compilado desde el código fuente en `~/td/tdlib`
*06/10/2026*

- **Contexto**: Debian no empaqueta TDLib.
- **Decisión**: clonar `tdlib/td` y compilar solo `libtdjson` compartida (`-DTD_INSTALL_STATIC_LIBRARIES=OFF`, target `tdjson`, `-j3` con `nice`; unos 30 minutos en la Pi 5). Se instala en `~/td/tdlib`, donde CMake la busca, y el binario la encuentra por `RUNPATH`.
- **`find_package(Td)` sin versión**: TDLib declara compatibilidad *exacta*, así que pedir `1.8.0` falla con la 1.8.67 y cualquier actualización rompería la configuración. El mínimo (1.8.0) se comprueba a mano.
- **Consecuencias**: actualizar TDLib supone recompilarlo. El binario necesita `~/td/tdlib/lib` en tiempo de ejecución.

## D-005: Dependencias de solo cabecera dentro del repositorio
*06/10/2026*

- **Decisión**: `cpp-httplib` 0.59.0 (heredada de la estructura base) y `nlohmann/json` 3.12.0 en `include/`. La copia de `json.hpp` se comprobó byte a byte contra el tag `v3.12.0` (SHA-256 `aaf127c0…5de63`).
- **Alternativas descartadas**: el paquete `nlohmann-json3-dev` necesita `sudo` y fija la versión de la distribución.
- **Consecuencias**: el proyecto compila igual en cualquier máquina. Actualizarlas es reemplazar el fichero y verificarlo.

## D-006: Credenciales solo por variables de entorno
*06/10/2026 · Decisión de Plácido*

- **Decisión**: `TELEGARRM_API_ID` y `TELEGARRM_API_HASH` solo por entorno. Como servicio, se leen de `~/.config/telegarrm/env` (permisos `600`).
- **Alternativas descartadas**: guardarlas en la tabla `settings` (lo proponía la nota de la tarea 03, hoy en `historico/tarea-03.md`), porque los secretos acabarían en la BD y en sus copias de seguridad. Tampoco un `config.json` como el proyecto antiguo.
- **Consecuencias**: sin ellas, el servicio no arranca y da un error claro. Nunca se escriben en logs ni en la BD.

## D-007: Inicio de sesión de Telegram desde la web
*06/10/2026*

- **Contexto**: el proyecto antiguo pedía teléfono y código por terminal; la nota de la tarea 03 (`historico/tarea-03.md`) proponía hacerlo por CLI la primera vez.
- **Decisión**: endpoints `/api/telegram/auth/{phone,code,password}` y un formulario web guiado por el `authorizationState` de TDLib.
- **Motivo**: el objetivo del proyecto es no depender de SSH, y un servicio de systemd no tiene terminal.
- **Consecuencias**: hasta que la web tenga autenticación y HTTPS, el inicio de sesión viaja en claro por la red local (pendiente en ROADMAP, "Transversal"). Si Telegram cierra la sesión (ej. revocada desde otro dispositivo), se crea un cliente nuevo para volver a iniciarla desde la web.

## D-008: Sesión de TDLib en `db/tdlib` con permisos `0700`
*06/10/2026*

- **Decisión**: la sesión da acceso completo a la cuenta de Telegram, así que su carpeta se crea con permisos `0700`. `db/` está en `.gitignore`.
- **Consecuencias**: no debe copiarse ni subirse a ningún sitio. Las copias de seguridad de `db/` deben tratarse como secretas.

## D-009: Modelo de hilos de `TelegramClient`
*06/10/2026*

- **Decisión**:
  - Un único hilo llama a `td_receive`, porque TDLib no admite llamadas concurrentes.
  - Cada petición lleva un `@extra` con un identificador que la asocia a su *handler*. `send()` es asíncrono y `request()` es síncrono con timeout, para los hilos HTTP y de sincronización.
  - Al parar se envía `close` y se espera a `authorizationStateClosed` (máximo 10 s), para que TDLib guarde su base de datos.
- **Alternativas descartadas**: el esquema del proyecto antiguo (variables globales y esperas en bucle sin asociar respuestas).
- **Consecuencias**:
  - Los *handlers* se ejecutan en el hilo receptor y no pueden llamar a `request()`, porque se bloquearía.
  - Solo puede haber un `TelegramClient` por proceso.
  - Si TDLib se cierra durante el arranque (ej. base de datos bloqueada), no se reintenta, para evitar bucles; solo se recrea el cliente tras un cierre de sesión (`LoggingOut`).

## D-010: Parada ordenada con `sigwait` en un hilo dedicado
*06/10/2026*

- **Decisión**: SIGINT y SIGTERM se bloquean al principio de `main()`, antes de crear ningún hilo. Un hilo dedicado las espera con `sigwait` y llama a `svr.stop()`. El orden de parada es: servidor HTTP → sincronización → TDLib → BD.
- **Alternativas descartadas**: un manejador de señales que llame a `svr.stop()`. Funciona con httplib 0.59, pero depende de que `stop()` siga siendo seguro en un manejador en futuras versiones.
- **Consecuencias**: en Windows no hace nada (no es plataforma objetivo).

## D-011: Una sola instancia: `SO_REUSEADDR` y puerto reservado antes de TDLib
*06/10/2026*

- **Contexto**: cpp-httplib activa `SO_REUSEPORT` por defecto. Dos instancias podían escuchar a la vez en el puerto 8080, repartirse las peticiones y escribir en la misma BD.
- **Decisión**: usar solo `SO_REUSEADDR` (permite reiniciar enseguida) y reservar el puerto antes de arrancar TDLib.
- **Consecuencias**: una segunda instancia termina con código 1 sin tocar la sesión de Telegram de la primera.

## D-012: Servicio de usuario de systemd
*06/10/2026 · **Sustituida por [D-013](#d-013-servicio-de-sistema-aislado-y-regla-de-polkit)***

- **Decisión original**: servicio de usuario (`systemctl --user`), para poder reiniciarlo sin `sudo` durante el desarrollo.
- **Por qué se sustituyó**: necesitaba `loginctl enable-linger` para arrancar con la Pi sin sesión iniciada, el aislamiento de systemd era limitado y lo habitual en un servidor es un servicio de sistema (propuesta de Plácido).

## D-013: Servicio de sistema aislado y regla de polkit
*06/10/2026 · Propuesta de Plácido*

- **Decisión**:
  - **Unidad**: `/etc/systemd/system/telegarrm.service`, con `User=plax` y aislamiento:
    - `ProtectSystem=strict` y `ProtectHome=read-only`; solo `db/` tiene escritura.
    - Sin capacidades, `NoNewPrivileges`, filtros seccomp y `MemoryDenyWriteExecute`.
    - Solo las familias de red necesarias.
  - **Instalación**: `sudo ./deploy/install-service.sh`, que copia la unidad y la regla a `/etc` como ficheros de root. Se repite cuando cambie algo en `deploy/`.
  - **polkit**: la regla `deploy/50-telegarrm.rules` permite a `plax` hacer `start`, `stop` y `restart` *solo* de esta unidad sin `sudo`, para desplegar versiones nuevas. No permite habilitarla, modificarla ni tocar otras unidades.
- **Unidad copiada, no enlazada**: systemd la lee como root. Si fuera un enlace a la `home`, `plax` podría cambiar `User=` o `ExecStart=` y escalar privilegios.
- **Verificación**: antes de instalarlo se probó el binario real con las 24 propiedades del servicio mediante `systemd-run --user`. TDLib conecta, el sincronizador escribe en `db/` y la parada es ordenada. Dentro del proceso: `Seccomp: 2`, `NoNewPrivs: 1` y la raíz en solo lectura.
- **Verificación tras instalarlo** (06/10/2026):
  - Corre como `plax` con `CapEff` vacío, `NoNewPrivs: 1` y `Seccomp: 2`.
  - Solo `db/` se monta con escritura y la raíz es de solo lectura.
  - `systemd-analyze security` da una exposición de 3.1 ("OK").
  - `plax` reinicia el servicio sin `sudo` en unos 50 ms. polkit le niega `disable` y cualquier acción sobre otras unidades.
- **Consecuencias**:
  - Cambiar algo en `deploy/` exige volver a ejecutar el script con `sudo`.
  - En la Fase 3 hay que añadir la ruta de la biblioteca de series y películas a `ReadWritePaths`.
  - Los logs se consultan con `journalctl -u telegarrm`.

## D-014: SQLite: una conexión, WAL y migraciones versionadas
*06/10/2026*

- **Decisión**:
  - Una única conexión protegida por un `std::mutex`: hay pocas escrituras y así es más simple.
  - `journal_mode=WAL` y `synchronous=NORMAL`, para escribir menos en la tarjeta SD. En un corte de luz como mucho se pierde la última transacción, sin corromper la BD.
  - Migraciones numeradas con `PRAGMA user_version`. Nunca se edita una migración ya aplicada: los cambios van en una nueva.
  - `foreign_keys=ON`: quitar un canal borra sus mensajes en cascada.
- **Consecuencias**: el esquema evoluciona sin perder datos (la BD real pasó de v0 a v2 tras una copia de seguridad). Si en algún momento hay mucha concurrencia de lectura, se puede pasar a una conexión por hilo.

## D-015: Sincronización del historial de los canales
*06/10/2026*

- **Decisión**:
  - Hilo propio (`ChannelSync`) con peticiones síncronas a TDLib.
  - Se guardan todos los mensajes con texto o fichero, no solo los ficheros. Los textos y los pies de las portadas dan contexto al parser (nombre de la serie, temporadas).
  - De las fotos solo se guarda el pie. La imagen se pedirá a TDLib cuando haga falta (portadas del catálogo).
  - Lotes de 100 mensajes (máximo de TDLib) con 500 ms de pausa entre ellos. Se respetan los `FLOOD_WAIT` y se buscan mensajes nuevos cada 15 minutos.
  - El cursor del canal (mensaje más nuevo, más antiguo e historial completo) se guarda en la misma transacción que cada lote. Tras un reinicio continúa sin huecos ni duplicados.
- **Consecuencias**: aún no se detectan ediciones ni borrados de mensajes, ni hay escucha en tiempo real (Fase 4, `updateNewMessage`). El timeout de las peticiones (20 s) queda por debajo del `TimeoutStopSec` de systemd (30 s).

## D-016: Web sin frameworks ni paso de compilación
*06/10/2026*

- **Decisión**:
  - HTML, CSS y JavaScript sin dependencias, servidos por el propio binario.
  - Sondeo cada 2 s en lugar de WebSockets: suficiente en la red local y sin dependencias nuevas. Se revisará con la cola de descargas.
  - El contenido que viene de Telegram se pinta siempre con `textContent`, nunca con `innerHTML`.
- **Consecuencias**: nada que compilar ni instalar. Si la interfaz crece mucho, se valorará una librería pequeña sin paso de compilación.

## D-017: Selección de canales a cargo del usuario
*06/10/2026*

- **Decisión**: `/api/telegram/chats` lista canales, supergrupos y grupos (también los archivados) con el rol de la cuenta, sin chats privados. El usuario elige en la web qué vigilar; la aplicación no elige por él.
- **Contexto**: la cuenta no es propietaria de ningún canal, y el contenido parece repartido en canales de una sola serie (ej. `Generator Rex [Castellano]`). Falta que Plácido confirme cómo está organizado, porque afecta al diseño del parser y del catálogo.
- **Consecuencias**: para las pruebas solo se añadió temporalmente un canal de serie, que se quitó después junto con sus mensajes.

## D-018: Sin comandos de shell montados con cadenas
*06/10/2026*

- **Contexto**: el código antiguo usa `popen`/`system` concatenando nombres de fichero y tokens (`ffprobe`, `curl` contra TheTVDB). Un nombre con comillas permite inyectar comandos.
- **Decisión**: al migrarlo, procesos externos con `posix_spawn` y argumentos separados, y peticiones HTTP con el cliente de `cpp-httplib`.

## D-019: Localización y datos personales
*06/10/2026 · Normativa de la empresa (Andalucía, España, UE)*

- **Decisión**: unidades del Sistema Internacional (tamaños en kB/MB/GB y velocidades en MB/s, en base 1000), fechas `dd/mm/aaaa`, hora `Europe/Madrid` y textos en español. Los datos personales (teléfono, sesión) se quedan solo en la Pi y no hay telemetría.
- **Consecuencias**: la web formatea fechas y números con `es-ES`; la API devuelve fechas como segundos Unix (UTC) y tamaños en bytes.

## D-020: Catálogo en memoria derivado de los mensajes
*06/10/2026*

- **Contexto**: el catálogo (series, películas y sus archivos) se obtiene interpretando los mensajes guardados, y el parser irá mejorando con cada canal nuevo.
- **Decisión**: la clase `Catalog` lo calcula en memoria a partir de la tabla `messages`. Lo hace al arrancar y cada vez que cambian los mensajes de un canal: mensajes nuevos, cada 1000 mensajes durante una carga larga y al completar el historial. Cada canal guarda su lista de elementos como punteros compartidos inmutables, así que la API los lee sin copias ni bloqueos largos.
- **Alternativas descartadas**: tablas `media`/`episodes` en SQLite. Cada mejora del parser obligaría a migrar o recalcular datos guardados, y aún no hay nada que necesite persistir.
- **Consecuencias**: mejorar el parser solo requiere reiniciar el servicio. Calcular un canal de 100 mensajes es instantáneo; con miles habrá que medirlo. Los elementos se identifican por `(chat_id, id del mensaje de la ficha)`, un identificador estable que podrán usar las descargas (Fase 3) y el seguimiento (Fase 4). Esos datos sí se guardarán en tablas.

## D-021: Las fichas separan los elementos del catálogo
*06/10/2026 · **Sustituida por [D-026](#d-026-obras-versiones-y-partes)***

- **Contexto**: en los canales reales (`Ultimate Spider-Man`, `Generator Rex`) cada serie empieza con una foto con pie (la "ficha": título, año, calidad, géneros e idioma), seguida de los vídeos. Hay fotos sin pie que son portadas de temporada, y textos sueltos de cierre, créditos o enlaces. Cada autor usa un formato distinto.
- **Decisión**:
  - Cada foto con pie abre un elemento nuevo y los vídeos o comprimidos siguientes le pertenecen. Las fotos sin pie y los textos no cortan.
  - **Título**: primero el de la ficha; si no hay, el nombre de la serie en los ficheros; después el nombre del fichero (películas) y, en último caso, el título del canal sin `[etiquetas]`.
  - Es una **serie** si algún fichero tiene marcador de episodio (`1x01`, `#01x01`, `S01E01`, `T1E3`, `Temporada 1 Capítulo 3`); si no, es una **película**.
  - Un "título de episodio" repetido en más de la mitad de los episodios es el nombre de la serie (`1x01 - Ultimate Spiderman.mkv`) y se descarta.
- **Alternativas descartadas**: un elemento por canal, que fallaría con un canal "biblioteca" con muchas series o películas. Agrupar solo por el nombre del fichero tampoco sirve: hay canales cuyos ficheros no lo llevan.
- **Consecuencias**: funciona tanto con canales de una serie como con canales biblioteca. Un mismo episodio publicado dos veces (una versión mejorada) aparece dos veces en la ficha y cuenta como un solo episodio: la base para el reemplazo de la Fase 4. Pendiente de validar con películas reales.

## D-022: Tests con CTest, sin framework externo
*06/10/2026*

- **Decisión**: `tests/parser_tests.cpp` usa dos macros propias (`CHECK`, `CHECK_EQ`) y se registra en CTest. El código, salvo `main()`, se compila como biblioteca estática (`telegarrm_core`) que comparten el ejecutable y los tests. Los casos reproducen mensajes reales de los canales sincronizados.
- **Alternativas descartadas**: GoogleTest o Catch2, por ser una dependencia más que descargar y compilar en la Pi para unos pocos tests.
- **Consecuencias**: `ctest --test-dir build` tras compilar. Se comprobó que los tests detectan fallos (una copia con expectativas erróneas falla con mensajes claros). Si los tests crecen mucho, se puede adoptar un framework.

## D-023: Portadas descargadas bajo demanda con TDLib
*06/10/2026*

- **Decisión**: `GET /api/catalog/{chat}/{ficha}/poster` pide a TDLib la foto de la ficha. Elige el tamaño más pequeño de al menos 600 px de ancho (en la práctica, 853×1280 y unos 150 kB), la descarga si hace falta y la sirve con caché de navegador de una semana. TDLib la guarda en `db/tdlib`.
- **Alternativas descartadas**: descargar todas las portadas al sincronizar, porque se gastaría tráfico y disco en portadas que quizá nunca se vean.
- **Consecuencias**: la primera vista de una portada tarda unos 0,25 s; después, unos 0,02 s. Mientras se descarga, la petición ocupa un hilo del servidor HTTP; las imágenes usan `loading="lazy"` para no pedirlas todas a la vez.

## D-024: Búsqueda y navegación en el navegador
*06/10/2026*

- **Decisión**: `/api/catalog` devuelve el resumen de todos los elementos, y la web filtra y ordena en el navegador (sin distinguir mayúsculas ni acentos, ordenando con las reglas del español). La navegación usa rutas con `#` (`#/catalogo`, `#/catalogo/{chat}/{ficha}`, `#/canales`, `#/estado`). Sin sesión de Telegram solo se muestra *Estado*.
- **Alternativas descartadas**: búsqueda en el servidor, innecesaria para un catálogo de decenas o cientos de títulos.
- **Consecuencias**: búsqueda instantánea y sin peticiones. Si el catálogo llega a miles de títulos, habrá que paginar en la API.

## D-025: Temas de los foros
*06/10/2026*

- **Contexto**: el canal principal de Plácido ("Canal Principal", unos 33 000 mensajes) es un supergrupo con temas: *Películas*, *Películas 4K*, *Series*, *Series en emisión*, *Índices y colecciones*, *Avisos importantes* y *General*. Los mensajes de los distintos temas se publican intercalados en el tiempo.
- **Decisión**:
  - Cada mensaje guarda su tema (`messages.topic_id`, migración v3) y cada sincronización guarda la lista de temas con sus nombres (`getForumTopics`, tabla `topics`).
  - Las fichas se agrupan **dentro de cada tema**.
  - El nombre del tema orienta el tipo: "Películas…" → película, "Series…" → serie (los marcadores de episodio mandan).
  - Una obra presente en un tema "…en emisión" se marca como *en emisión*.
- **Alternativas descartadas**: agrupar por canal, que mezclaría archivos de un tema con la ficha de otro.
- **Consecuencias**: la migración v3 reinició los cursores para releer el historial una vez y rellenar el tema de los mensajes ya guardados (antes se hizo copia de la BD). La Fase 4 vigilará el tema "Series en emisión" para las descargas automáticas.

## D-026: Obras, versiones y partes
*06/10/2026 · Sustituye a D-021*

- **Contexto**: en el canal grande cada ficha es una temporada, un episodio en emisión (una ficha por episodio) o una versión de una película (1080p en *Películas* y 4K en *Películas 4K*). Además, los archivos grandes van troceados (`.zip.001`…, `.part01.rar`, `_part06.rar`). Plácido quiere elegir qué versión descargar.
- **Decisión**:
  - **Release** (archivo lógico): un vídeo, o todas las partes de un comprimido troceado, ordenadas por número aunque se publiquen desordenadas. Lleva calidad, HDR, etiquetas de versión (REMUX, Open Matte, SDR, IMAX, Extendida, Rotulado en castellano/inglés…), temporada y episodio.
  - **Item** (obra): une los bloques del mismo tipo con la misma clave de título o título alternativo, aunque estén en temas o canales distintos. Las películas homónimas con años distintos se separan (*La guerra de los mundos* de 2005 y de 2025).
  - El identificador de la obra es su ficha más antigua; `find()` acepta cualquiera de sus fichas, así que los enlaces no se rompen.
- **Consecuencias**:
  - El catálogo del canal grande pasa de unas 3200 fichas a unas 2200 obras: 294 películas con varias calidades y 9 series en emisión unidas a sus temporadas completas (*Outlander*: 8 temporadas y 93 episodios en una sola obra).
  - La Fase 3 descargará *Releases* concretos.
  - Las películas sin año en ninguna ficha pueden unirse por error con un *remake* (*Vaiana* de 2016 y de 2026). Se resolverá con TMDB (D-029).

## D-027: Qué archivos pertenecen a una ficha
*06/10/2026*

- **Contexto**: en *Películas 4K* muchas películas se suben sin ficha justo detrás de la ficha de otra. Con "todo lo que sigue a una ficha es suyo", la ficha de *Hokum* acabó con 53 películas.
- **Decisión**: un archivo pertenece al bloque abierto si:
  - es otra parte de un archivo troceado ya visto (mismo nombre base), o
  - es el primer archivo tras la ficha (aunque se llame distinto: "The Crow" para "El Cuervo"; su nombre pasa a valer para los siguientes), o
  - su nombre encaja con el título: igual, o uno contiene al otro (`vigilantes` en `myheroacademiavigilantes`; con claves de menos de 4 letras, solo como prefijo).

  Si no, abre un bloque sin ficha, que después se une con su ficha por título.
- **Alternativas descartadas**: usar el álbum de Telegram. Se probó y encadenaba obras, porque un mismo álbum puede llevar las últimas partes de una película y las primeras de la siguiente.
- **Títulos alternativos**: solo con contenido real (al menos 3 caracteres, sin conjunciones ni artículos). De `Hokum (1080p y 1080p REMUX)` quedaba "y", que unía cientos de películas. Las etiquetas técnicas (`Open Matte`, `REMUX`, `SDR`…) tampoco cuentan: `(Open Matte 1080p)` unía *Sonic* con *No es país para viejos*.
- **Otros errores reales corregidos**, todos con test de regresión:
  - El año ya no se toma de la sinopsis.
  - `…_2_0x264` ya no se interpreta como el episodio 0x264.
  - Los corchetes al principio son parte del nombre (`[REC] 2`).
  - `icase` de `std::regex` no convierte las mayúsculas acentuadas (`INGLÉS`), así que los patrones las incluyen.

## D-028: Compilación optimizada por defecto y caché del análisis
*06/10/2026*

- **Contexto**: reconstruir el catálogo del canal grande tardaba 25,5 s en cada arranque y bloqueaba la sincronización. La causa principal: CMake sin tipo de compilación no optimiza (`-O0`), y con `std::regex` eso lo hace entre 5,5 y 7 veces más lento (medido con los 29 816 nombres de fichero reales).
- **Decisión**:
  - `CMAKE_BUILD_TYPE=RelWithDebInfo` por defecto (`-O2` y con símbolos, para diagnosticar fallos).
  - Caché del análisis por mensaje, compartida entre las partes de un mismo archivo troceado.
  - Filtro previo por palabras clave antes de las expresiones de etiquetas.
  - El primer cálculo del catálogo lo hace el hilo de sincronización al arrancar, para no retrasar la web.
- **Consecuencias**: arranque en frío en 2,1 s (12 veces menos) y reconstrucciones incrementales por debajo de 1 s. Si el catálogo crece mucho más, el siguiente paso sería sustituir las expresiones más usadas por código a mano o por una biblioteca de expresiones más rápida.

## D-029: Metadatos de TheMovieDB (TMDB)
*06/10/2026 · Aprobada por Gemini y Plácido; implementada en D-030*

- **Contexto**: Plácido quiere títulos de episodios, descripciones y datos fiables de cada serie y película, y propuso TheTVDB o TheMovieDB.
- **Decisión propuesta**: TMDB.
  - Gratuito para uso **no comercial**, con atribución: logo de TMDB y el aviso *"This product uses the TMDB API but is not endorsed or certified by TMDB"* en una sección de créditos de la web.
  - Cubre series y películas, tiene datos en español (`es-ES`): títulos, sinopsis, episodios y carátulas.
  - 220 obras ya traen su identificador de TMDB en el nombre de los archivos (`tmdbid_8078`), lo que da una coincidencia exacta.
  - La credencial irá en `TELEGARRM_TMDB_TOKEN`, en el mismo fichero de entorno (D-006).
  - Las respuestas se guardarán en una caché en SQLite, para no repetir consultas.
- **Alternativas evaluadas** (06/10/2026, comparando los datos reales de *Ted Lasso*):

  | Fuente | Licencia / coste | Cobertura | En castellano |
  | --- | --- | --- | --- |
  | **TMDB** | Gratis para uso no comercial con atribución; uso comercial de pago | Series y películas, carátulas | Sinopsis y títulos de episodio ("Piloto", "Pastitas"…) |
  | **TVmaze** | CC BY-SA 4.0: libre para cualquier uso con atribución | Solo series, sin películas | No: títulos y resúmenes en inglés ("Pilot", "Biscuits"…) |
  | **Wikidata** | CC0 (dominio público) | Series y películas; pocos episodios; sin carátulas (derechos de autor) | Título y descripción breve ("serie de televisión de comedia estadounidense"); solo 11 de 44 episodios con título en castellano |
  | **TheTVDB** | API v4: PIN de suscriptor de pago para proyectos personales | Solo series | — |

  No hay ninguna fuente abierta que iguale a TMDB en castellano (títulos de episodio, sinopsis y carátulas).
- **Cómo reducir la dependencia de TMDB** (por si deja de ser gratuito o cambia sus condiciones):
  1. Telegarrm funciona sin TMDB: el catálogo sale de las fichas de Telegram (título, año, calidad y, en el canal grande, sinopsis). TMDB solo lo enriquece.
  2. Todo lo obtenido se guarda en local (SQLite y carátulas en disco): lo ya consultado se conserva aunque TMDB cierre.
  3. De cada obra se guardan sus identificadores externos (IMDb, TVDB, Wikidata), que TMDB proporciona. Con ellos, cambiar de fuente sería un cruce exacto.
  4. Los metadatos se piden a través de un "proveedor" intercambiable: TMDB es el primero. Wikidata (CC0) y TVmaze (CC BY-SA) se podrían añadir como alternativa o complemento.
- **Consecuencias**: solo se envían a TMDB títulos y años, nunca datos personales. Si el proyecto llegara a tener uso comercial, habría que pedir licencia a TMDB.

## D-030: Cómo se integra TMDB
*06/10/2026 · Implementa D-029*

- **Decisión**:
  - **`TmdbClient`**: cliente HTTPS (cpp-httplib con OpenSSL, verificando el certificado con los del sistema), una petición cada vez y como mucho unas 10 por segundo.
    - Cada respuesta, también los 404, se guarda en `tmdb_cache` (migración v4), y si TMDB falla se usa la guardada aunque haya caducado.
    - El token solo va en la cabecera `Authorization`: nunca en la clave de la caché ni en los logs.
    - Las carátulas se guardan en `db/tmdb/images`. Solo se aceptan rutas con la forma `/abc.jpg`, para que no se pueda salir de la carpeta.
  - **`MetadataService`**: un hilo que recorre el catálogo, primero las series en emisión y lo más reciente.
    - Usa el `tmdbid` del nombre de los archivos si lo hay; si no, busca por título y títulos alternativos, con y sin año.
    - **Puntuación**: título exacto (castellano u original) 100 puntos y contenido 50; año igual +30, a un año +15 y distinto −40. Se acepta desde 80, es decir, título exacto o contenido con el mismo año: mejor sin datos que con los de otra obra.
    - **Qué guarda** (tablas `metadata` y `metadata_episodes`): identificadores (TMDB, IMDb, TVDB, Wikidata), título, título original, sinopsis, géneros, carátula y los episodios de las temporadas presentes en el catálogo.
  - **Cada obra se identifica** por `tipo|título normalizado|año`. Si el parser cambia el título o el año, se vuelve a buscar, casi sin coste gracias a la caché.
  - **Validez**: búsquedas y películas 30 días, series 7 días, series en emisión 1 día; las obras sin coincidencia se reintentan al mes.
  - **En la web**: la sinopsis de TMDB tiene preferencia sobre la de la ficha, y los títulos y sinopsis de episodio vienen de TMDB. La carátula es la foto de la ficha y, si no hay, la de TMDB. Los créditos de TMDB (logo y aviso) van en el pie de todas las páginas.
- **Consecuencias**:
  - La primera pasada sobre ~2200 obras dura unos 16 minutos (unas 2,4 obras/s). En las primeras 100, el 95 % encontró coincidencia.
  - **Sin token** (comprobado): no se hace ninguna petición, `/api/status` informa `metadata.enabled = false` y la web sigue mostrando lo ya guardado (601 obras en la prueba, *Ted Lasso* con sus títulos de episodio en castellano).
  - **Pendiente**: usar TMDB para separar *remakes* que el catálogo une (D-026).

## D-031: Cola de descargas
*06/10/2026 · Inicio de la Fase 3*

- **Decisión**:
  - **Qué se encola**: tablas `downloads` y `download_parts` (migración v5). Cada descarga es un archivo lógico del catálogo (D-026) con todas sus partes. `POST /api/downloads` recibe solo `chat_id` y `message_id`, y el resto se toma del catálogo, nunca del navegador. Solo puede haber una descarga activa (en cola, descargando o descargada) por archivo.
  - **`DownloadManager`**: un hilo que descarga de una en una, pidiendo a TDLib todas las partes y siguiendo el progreso cada segundo (se guarda cada 5 s).
    - Antes de empezar comprueba que cabe, con 2 GB de margen, para no llenar la tarjeta SD.
    - Reintenta las partes que se detienen (hasta 5 veces) y falla si no avanza en 15 minutos.
    - Tras un reinicio, lo que se estaba descargando vuelve a la cola y TDLib continúa donde lo dejó.
    - Cancelar para la descarga, **borra lo descargado a medias** y deja el progreso a cero.
  - **Dónde quedan los archivos**: en la caché de TDLib (`db/tdlib/documents`), porque la biblioteca final (disco y carpetas) aún no está definida. *Actualizado por D-032 y D-034: TDLib descarga en el búfer de* Ajustes *y la importación lleva cada descarga a la biblioteca.*
  - **Web**:
    - Botón "Almacenar en disco" en cada versión, y "Temporada completa" en cada versión de una temporada.
    - Pestaña *Descargas* con progreso, velocidad, tiempo restante y acciones (cancelar, reintentar, quitar).
- **Alternativas descartadas**: descargar varios archivos a la vez, porque TDLib ya reparte cada archivo en varias conexiones (llegó a unos 19 MB/s) y una cola secuencial es más predecible en una Raspberry Pi.
- **Consecuencias**: probado con archivos reales de 20 MB (unos 2 s) y 251 MB (cancelado y reintentado), más tests de la cola sobre una BD temporal. Siguiente paso de la Fase 3: mover y descomprimir lo descargado en la biblioteca (D-018: sin shell) y liberar la caché de TDLib. Para eso hay que definir la ruta de la biblioteca y añadirla a `ReadWritePaths` del servicio (D-013).

## D-032: Ajustes desde la web y reinicio con el código 75
*07/10/2026 · A petición de Plácido*

- **Contexto**: el búfer de descargas debe poder estar en otro disco (en el servidor, el RAID), no en la tarjeta SD ni en el SSD del sistema. En TDLib es `files_directory`, que solo se fija al arrancar el cliente.
- **Decisión**:
  - **Pestaña *Ajustes***, con los valores en la tabla `settings`: búfer de descargas, bibliotecas de películas y de series, y espacio libre mínimo.
  - **Validación al guardar**: cada ruta debe ser absoluta, existir, ser una carpeta y admitir escritura. La escritura se comprueba creando y borrando un fichero de prueba, porque con el aislamiento de systemd los permisos no bastan. Si la bloquea el aislamiento (`EROFS`), el mensaje indica el comando que la permite.
  - **Avisos útiles**: la web muestra el espacio libre de cada ruta y avisa si el búfer y las bibliotecas están en discos distintos, porque entonces cada archivo se escribiría dos veces.
  - **Aplicar el búfer**: hace falta reiniciar. "Reiniciar ahora" (`POST /api/restart`) hace la parada ordenada y sale con el código 75. La unidad lo marca como salida correcta y fuerza el reinicio (`SuccessExitStatus=75`, `RestartForceExitStatus=75`, `RestartSec=3`).
  - **Si el búfer configurado no se puede usar** al arrancar (disco sin montar, sin permiso), se arranca con el predeterminado (`db/tdlib`) y la web lo avisa, en lugar de fallar.
  - El margen de espacio libre se lee en cada descarga, así que cambiarlo no exige reiniciar.
- **Alternativas descartadas**: recrear el cliente de TDLib en caliente. Es más complejo (descargas en curso, sincronización) y un reinicio ordenado de unos segundos lo resuelve todo.
- **Permisos de escritura**: la unidad permite escribir en `db/` y en `/srv/media` (opcional, D-033). Otras rutas se añaden con `sudo ./deploy/install-service.sh /ruta…`, que las guarda en `/etc/systemd/system/telegarrm.service.d/rutas.conf` (solo rutas absolutas con caracteres seguros).
- **Verificación**: las validaciones dan los mensajes esperados (ruta relativa, inexistente, de solo lectura por el aislamiento, margen negativo). Un búfer de prueba se aplicó con "Reiniciar ahora" y una descarga real cayó en él; después se restauró el predeterminado.
- **Efecto secundario descubierto al usarlo**: TDLib guarda las rutas de los archivos *relativas* a `files_directory`. Al cambiar el búfer, lo descargado en el anterior no se reutiliza: si hace falta, TDLib lo vuelve a bajar, y lo antiguo queda huérfano y se puede borrar. Lo avisa la ayuda de *Ajustes*.

## D-033: Estructura de carpetas `/srv/media` y Jellyfin
*07/10/2026 · Aceptada por Plácido (creó `/srv/media` en la Pi)*

- **Contexto**:
  - El destino final es un servidor con un SSD para el sistema y un RAID para los datos.
  - Plácido quiere que todas las escrituras grandes ocurran en el RAID.
  - Jellyfin irá en Docker; sus imágenes y datos están en `/opt/docker`.
- **Propuesta**: montar el RAID en `/srv/media`. Según el estándar de jerarquía de ficheros (FHS), `/srv` es para los datos que sirve el sistema. `/opt/docker` se queda para la configuración de los contenedores, en el SSD.
  ```
  /srv/media/               <- RAID
  ├── descargas/            <- búfer de TDLib (Ajustes → Búfer de descargas)
  ├── peliculas/            <- biblioteca de películas (Jellyfin)
  └── series/               <- biblioteca de series (Jellyfin)
  ```
  - **Mismo sistema de archivos para todo**: pasar lo descargado a la biblioteca es un renombrado instantáneo, sin escribir los datos otra vez. Solo los comprimidos se escriben una segunda vez, al extraerlos.
  - **Lo pequeño se queda en el SSD**: la base de datos de Telegarrm, la sesión de TDLib y la caché de TMDB (`db/`).
  - **Jellyfin** monta solo las bibliotecas, en solo lectura (`/srv/media/peliculas:/media/peliculas:ro`), y no ve el búfer. Se ejecuta con el usuario de Telegarrm (`user: "1000:1000"`) o con un grupo compartido. Telegarrm crea los ficheros con `UMask=0027`, así que el grupo puede leerlos.
- **Para el postproceso** (siguiente paso de la Fase 3), nombres que Jellyfin reconoce sin ambigüedad, con el identificador de TMDB que ya tenemos (D-030):
  - `peliculas/Título (Año) [tmdbid-N]/Título (Año).mkv`
  - `series/Serie (Año) [tmdbid-N]/Season 01/Serie S01E01.mkv`
  
  Se usa `Season`, no `Temporada`, porque es lo que Jellyfin detecta con seguridad.
- **En la Pi** (solo tiene la tarjeta SD), la misma estructura en la SD sirve para probar el flujo completo. En el servidor, al montar el RAID en `/srv/media`, no hay que cambiar ningún ajuste.

## D-034: Importación a la biblioteca
*07/10/2026 · Cierra la Fase 3*

- **Decisión**: al terminar una descarga, `DownloadManager` la pasa a *importing* y `library::importRelease`:
  1. **Descomprime** con 7-Zip si es un comprimido (`.zip.001`…, `.partN.rar`, `.7z`), en una carpeta temporal oculta dentro de la biblioteca (`.telegarrm/<id>`), en el mismo disco que el destino.
     - 7-Zip se lanza **sin shell** (D-018) con `posix_spawn`: argumentos separados, `--` antes del nombre, la entrada estándar vacía (un comprimido con contraseña falla en vez de quedarse esperando) y sin heredar los descriptores del servicio.
     - El hijo recibe la máscara de señales vacía: el servicio bloquea SIGTERM en todos sus hilos (D-010) y, si el hijo la heredara, no se le podría parar.
     - El progreso (`-bsp1`) se muestra en la web.
  2. **Elige los vídeos**: descarta las muestras (con "sample" o "muestra" en el nombre y menos del 30 % del mayor) y el resto (`.nfo`, imágenes…). Los subtítulos sueltos se colocan junto al vídeo cuando solo hay uno.
  3. **Renombra para Jellyfin** con título, año e identificador de TMDB si los hay (D-030); si no, con los del catálogo:
     - `peliculas/Título (Año) [tmdbid-N]/Título (Año) - 4K HDR.mkv`. La etiqueta de versión permite tener varias versiones de una misma película.
     - `series/Serie (Año) [tmdbid-N]/Season 01/Serie S01E01 - 1080p.mkv`, con `S01E02-E03` si son varios episodios. Los vídeos sin episodio de una serie van a `extras/`.
     - Se quita lo que no vale en un nombre de fichero: `:` se convierte en ` -`, y `/ \ * ? " < > |`, los caracteres de control y los puntos finales desaparecen. La longitud se limita sin partir caracteres UTF-8.
  4. **Mueve**: un renombrado si es posible. Si no (`EXDEV`), copia a un temporal, lo renombra y borra el original.
     - Si el destino ya existe con el mismo tamaño, se da por importado, así que reintentar no duplica nada. Si es distinto, se numera: `Nombre (2).mkv`.
     - Al terminar se borran las partes del búfer y la carpeta temporal.
- **Hallazgo**: dentro del aislamiento de systemd, cada `ReadWritePaths` es un punto de montaje distinto. `rename()` falla entre ellos (`EXDEV`) aunque estén en el mismo disco. Por eso la comprobación de *Ajustes* prueba a renombrar de verdad un fichero entre el búfer y cada biblioteca, y la estructura de D-033 pone todo bajo `/srv/media` (un único punto de montaje).
- **Estados de una descarga**: `queued` → `downloading` → `importing` → `completed` (en la biblioteca, con `library_path`). Si falla, `failed` con un motivo claro. Reintentar no vuelve a descargar lo que ya está en el búfer. La migración v6 devolvió a la cola las descargas terminadas antes de existir la importación, para importarlas.
- **Criterio de TMDB, versión 2**: en series, un año distinto penaliza poco (−10), porque el año de la ficha suele ser el de la temporada (*Ultimate Spider-Man*: 2015 en la ficha, 2012 en TMDB). Al cambiar el criterio, las obras sin coincidencia se vuelven a buscar una vez.
- **Verificación**:
  - Tests con un ZIP troceado de verdad (episodios a `Season 01`, la muestra y el `.nfo` fuera, búfer y temporales limpios) y con el lanzador de procesos (un argumento `"hola; rm -rf /"` llega tal cual).
  - En la Pi, *Toy Story Toons: Fiestasaurio Rex* (ZIP de 451 MB) se descargó en ~13 s y se importó en ~4 s.
- **RAR**: Debian distribuye 7-Zip sin el códec de RAR (licencia no libre). Hace falta el paquete `7zip-rar`, que Plácido instaló el 07/10/2026. Comprobado con *Westworld 4x04*, un RAR de 2 partes y 1,86 GB: se descargó en unos 46 s (40–70 MB/s), se descomprimió en unos 20 s y quedó en `Westworld (2016) [tmdbid-63247]/Season 04/Westworld S04E04 - 1080p.mkv`, con permisos `640` y sin restos. Sin el códec, la importación falla con un mensaje que indica el paquete y se puede reintentar sin volver a descargar.
- **Nota**: TDLib guarda todos sus archivos en el búfer, también las fotos de las fichas que la web pide como carátulas (`photos/`, unos 7 MB para 40 portadas). No interfiere con la importación.

## D-035: Seguimiento de series y películas
*07/10/2026 · Fase 4*

- **Contexto**: la Fase 4 (`historico/tarea-05.md`) pide que el servicio funcione solo: descargar los episodios nuevos de lo que se sigue y sustituir una película o episodio descargado cuando llega una versión mejor.
- **Decisión**:
  - **Tabla `follows`**: una fila por obra seguida, con tipo, título, año, identificador de TMDB, clave de obra (`tipo|título|año`, la de `MetadataService`) y una ficha de la obra (`chat_id`, `anchor_id`). La obra se reencuentra en el catálogo por cualquiera de sus fichas; si ya no está, por TMDB y después por la clave. Si la ficha principal cambia, se actualiza sola.
  - **Solo cuenta lo que se publica después de seguir** (`created_at`). Seguir no descarga el catálogo antiguo; para eso están los botones de temporada.
    - **Series**: un episodio es nuevo si su primera publicación en el catálogo es posterior a seguir la serie. Así, si un canal vuelve a subir la temporada completa, los episodios antiguos que no se descargaron no se bajan.
    - **Películas**: si no está descargada, se descarga la primera versión que se publique después de seguirla; si ya lo está, solo las mejoras.
  - **Mejoras**: una versión publicada después de seguir sustituye a la que se tiene si su rango es mayor. Rango = resolución, después HDR y después REMUX. Las ediciones (Extendida, IMAX, Open Matte…) no son mejoras: son otras versiones. Las versiones en 3D nunca se eligen solas.
  - **Calidad máxima** por obra seguida (`max_quality`): «la mejor», «hasta 1080p» o «hasta 720p». Responde a «no siempre voy a querer las dos» (1080p y 4K).
  - **Archivos incompletos**: un comprimido troceado se publica en varios mensajes y puede tardar minutos en estar entero. Se espera mientras falten números de parte o todas midan lo mismo (la última suele ser más pequeña). Si no hay forma de saberlo, se espera 2 h desde la última parte. Si la mejor versión de un episodio aún está incompleta, se espera por ella en vez de bajar una peor.
  - **Una sola vez**: un archivo que el seguimiento ya puso en cola (tabla `auto_releases`) o que tiene cualquier descarga, aunque fallara o se cancelara, no se vuelve a poner en cola solo. Cancelar una descarga automática es definitivo; reintentarla, manual.
  - Si llega una versión mejor mientras la anterior aún está en cola sin empezar, la anterior se cancela.
- **Descartado**:
  - Comparar códec o audio: los nombres del canal casi nunca los llevan y un x265 no es mejor que un x264 por sí mismo.
  - Leer el número de partes de la ficha («Son 3 partes en rar»): las fichas con varias versiones lo dan por versión («4K: Son 3 partes… Remux: Son 5…»).
  - Seguir obras que aún no están en el catálogo.
- *Ampliada después*:
  - Lo que se tiene incluye los vídeos de la carpeta de la obra en la biblioteca (D-041).
  - Antes de decidir, se comprueba la calidad real de lo que se podría pedir (D-042), como mucho 10 archivos por pasada. La calidad máxima y las mejoras se aplican sobre esa calidad.
- **Consecuencias**: la evaluación (`tracking::plan`) es una función pura, probada con catálogos de ejemplo. La ejecuta `Tracker` en su hilo cuando cambia el catálogo, cuando se sigue algo y cada 5 min si hay algo esperando.
- **Verificación** (07/10/2026):
  - Tests con el formato real del tema «Series en emisión»: solo el episodio posterior a seguir; espera mientras el `.part2.rar` de un episodio en 3 partes es la última parte; la temporada vuelta a subir no cuenta; 4K como mejora de 1080p (cancela si la 1080p seguía en cola); límite de 1080p; películas y 3D.
  - En la Pi, con la fecha del seguimiento retrasada a mano en la BD para simular que ya se seguía:
    - *Presidente Curtis*, seguida desde el 21/09/2026 a las 16:00: se puso en cola solo el 1x09 (los 1x01–1x08 son anteriores). Se descargó en 20 s y quedó en `Season 01/Presidente Curtis S01E09 - 1080p.mkv`.
    - Volver a revisar no repite nada.

## D-036: Mensajes nuevos en tiempo real
*07/10/2026 · Fase 4*

- **Contexto**: hasta ahora los mensajes nuevos se leían cada 15 min. La Fase 4 pide reaccionar al momento sin saturar TDLib.
- **Decisión**:
  - Se llama a `openChat` en cada canal vigilado. TDLib solo recibe todas las actualizaciones de canales y supergrupos de los chats abiertos. No marca nada como leído (eso lo hace `viewMessages`). Al dejar de vigilar un canal, se cierra con `closeChat`.
  - `TelegramClient` reparte las actualizaciones a quien se suscribe. `ChannelSync` solo mira `updateNewMessage` de los canales vigilados y apunta el canal; no hace peticiones desde el hilo de TDLib.
  - **Agrupación**: se sincroniza 20 s después del último mensaje nuevo, y como mucho 2 min después del primero. Una película en 5 partes provoca una sincronización, no cinco. La sincronización rápida solo pide los mensajes nuevos de esos canales (`getChatHistory`), sin releer los temas.
  - El mensaje se guarda por el camino de siempre (`saveSyncBatch` con su cursor), en vez de convertir la actualización y guardarla aparte: un único escritor y ningún hueco si se pierde alguna actualización. Después, el catálogo lo analiza con el parser, TMDB lo busca y el seguimiento lo evalúa.
  - La ronda de cada 15 min se mantiene. Recupera lo que se pierda (servicio parado, cortes de red) y relee los temas.
- **Verificación** (07/10/2026): en el canal de prueba «Prueba Claude», con la serie seguida, Plácido subió `1x02 - Ultimate Spiderman.mkv` (364 MB):
  - 20:07:09: aviso `updateNewMessage`.
  - 20:07:29: sincronización rápida tras 20 s de calma. Catálogo recalculado en 121 ms, ya con el nombre «Ultimate Spiderman» (D-038). En la misma pasada, el seguimiento pone el 1x02 en cola y TMDB encuentra la serie.
  - Unos 10 s después: descargado e importado en `Ultimate Spider-Man (2012) [tmdbid-34391]/Season 01/`, junto al 1x01.
- **Descartado**: guardar directamente el mensaje de la actualización. Duplicaría la conversión y podría dejar el cursor por delante de mensajes que no llegaron como actualización.

## D-037: Sustitución de versiones e historial de actividad
*07/10/2026 · Fase 4*

- **Decisión**:
  - **Qué archivos colocó cada descarga**: columna `library_files` de `downloads`. Hace falta para borrar exactamente la versión anterior y no otra cosa.
  - **Al mejorar**, la descarga nueva lleva en `replaces` las que sustituye. Solo cuando la nueva está en la biblioteca, el gestor de descargas trata las anteriores que sigan *completed*:
    - Borra sus archivos, salvo que *Ajustes* diga conservarlos (`keep_replaced`; Jellyfin muestra entonces las dos versiones).
    - Las marca como `replaced`.
    - Solo se borran ficheros normales dentro de las carpetas de la biblioteca y que no sean de la versión nueva. Después se quitan las carpetas que queden vacías, sin subir más allá de la biblioteca.
  - **Tabla `activity`**: registra lo que hace el sistema solo. Episodio o película en cola, mejora en cola, descarga automática terminada o fallida, versión sustituida. También seguir y dejar de seguir, para entender después por qué se descargó algo. Se conservan las 5000 entradas más recientes.
  - **Web**: botón «Seguir» en cada ficha, con la calidad máxima. Filtro «En seguimiento» en el catálogo. Pestaña *Actividad* con lo que se sigue y el historial.
  - Las descargas guardan su origen (`manual` / `auto`) y la obra seguida que las pidió (`follow_id`).
- *Ampliada por D-041*: la importación también sustituye las otras versiones del mismo episodio que encuentre en la carpeta, aunque no vengan de una descarga. El historial lo anota como `replaced` si la descarga era manual.
- **Verificación** (07/10/2026): tests de `removeFiles` (no toca nada fuera de la biblioteca, ni enlaces, ni la versión nueva; quita las carpetas vacías sin borrar la raíz). En la Pi, *El show de los Muppets - Especial*:
  1. Se descargó a mano en 1080p.
  2. Al seguirla (con la fecha retrasada a antes de su publicación), el seguimiento pidió la 4K HDR como mejora.
  3. Se descargaron 3,7 GB en 73 s y se descomprimieron en 46 s.
  4. Quedó `El show de los Muppets (2026) - 4K HDR.mkv`, se borró la 1080p y la descarga anterior pasó a *Sustituida*.
  5. El historial lo cuenta: «… ya está en la biblioteca y sustituye a la versión 1080p (1 archivo borrado)».
- Las tres descargas anteriores a la migración v7 recibieron su `library_files` a mano, para que también se puedan sustituir.

## D-038: Nombre de la serie repetido en los archivos
*07/10/2026 · Fase 4*

- **Contexto**: Plácido creó el canal «Prueba Claude» para probar el seguimiento y subió `1x01 - Ultimate Spiderman.mkv`, sin ficha. En el formato `1x01 - Texto`, el texto tras el marcador puede ser la serie o el título del episodio. Sin ficha ni nombre de serie en el fichero, el catálogo usaba el nombre del canal: la serie se llamaba «Prueba Claude» y TMDB no la encontraba. En el canal original funcionaba porque había ficha y el canal se llamaba como la serie.
- **Decisión**: sin ficha ni nombre de serie en los ficheros, si el texto tras el marcador se repite en más de la mitad de los episodios, y como mínimo en dos, es el nombre de la serie. Si el canal se llama igual, se queda el título del canal, que suele estar mejor escrito («Spider-Man»). Con un solo episodio no se puede saber y sigue mandando el canal.
- **Consecuencias**: la obra no cambia de identidad al cambiar de nombre (la identifica su primer archivo), así que un seguimiento hecho antes de que llegue el segundo episodio sigue funcionando y su título se actualiza solo.

## D-039: Calidad real del vídeo con ffprobe
*07/10/2026 · Fase 4*

- **Contexto**: la calidad salía solo del nombre del fichero o de la ficha. Los dos episodios de *Ultimate Spider-Man* de la biblioteca resultaron ser 720p (1280×720). El 1x01 se había importado como «1080p» porque así lo decía la ficha del canal original, y el 1x02 como «calidad desconocida». Para el seguimiento (D-035) «desconocida» es la peor calidad, así que un 720p publicado después habría pasado por mejora.
- **Decisión**:
  - Al importar, cada vídeo se analiza con `ffprobe` (paquete `ffmpeg`), lanzado sin shell (D-018). Se usan el ancho y el alto del primer flujo de vídeo y su transferencia de color.
  - **Resolución**: se mira también el ancho, por las películas panorámicas (1920×800 es 1080p). 2160p desde 3200 de ancho o 1800 de alto; 1080p desde 1600 o 900; 720p desde 1100 o 650; después 576p, 480p y 360p.
  - **HDR**: transferencia PQ (`smpte2084`) o HLG (`arib-std-b67`), o metadatos de Dolby Vision. Si ffprobe no da información de color, se mantiene lo que diga el nombre.
  - Lo que diga el archivo manda sobre el nombre y la ficha. Se usa para el nombre en la biblioteca («- 720p») y se guarda en la descarga, que es lo que compara el seguimiento. Las etiquetas (REMUX, Extendida…) siguen saliendo del nombre.
  - Las descargas ya terminadas se analizan una vez al arrancar (ajuste `quality_probe_version`) para corregir su calidad en la BD. Sus archivos no se renombran.
  - Sin `ffprobe`, todo sigue como antes (calidad del nombre).
- **Descartado**: `mediainfo`, que añade otra dependencia. `ffprobe` ya viene con `ffmpeg`, que Plácido instaló el 07/10/2026.
- **Verificación**:
  - Tests con salidas reales de ffprobe (720p, 4K PQ, Dolby Vision, archivo roto) y una importación con un vídeo de 1280×720 generado con `ffmpeg` y llamado «1080p»: queda como `S01E02 - 720p.mkv`.
  - En la Pi, al arrancar se corrigieron los dos episodios de *Ultimate Spider-Man* (720p). El resto (1080p, 4K HDR) ya era correcto.
  - Cada análisis tarda unos 0,1 s y funciona dentro del aislamiento de systemd.

## D-040: Descargar los episodios que faltan (o la serie completa)
*07/10/2026 · Fase 4*

- **Contexto**: Plácido quiere saber si tiene todos los episodios de una serie y, si no, descargar los que faltan de una vez, sin ir temporada por temporada. También pidió un botón de serie completa.
- **Decisión**:
  - Son el mismo botón. En la ficha de una serie, el recuadro «Serie completa» dice cuántos episodios conocidos hay descargados o en cola y ofrece «Descargar los N que faltan». Si no se tiene ninguno, el botón dice «Descargar la serie completa».
  - Por cada episodio que falta se elige su mejor versión dentro de la calidad elegida (la del seguimiento si se sigue la serie) y sin 3D. Un archivo con varios episodios (1x01-02) cubre todos los que trae.
  - Un episodio cuenta como «tenido» si alguna de sus versiones está en cola, descargándose, importándose o en la biblioteca. Una descarga fallida o cancelada no cuenta.
  - Lo elige el servidor (`POST /api/catalog/{chat}/{ficha}/download`) con la misma lógica que el seguimiento (`tracking::missingEpisodes`), probada con tests. Antes comprueba que caben en la biblioteca de series con el margen de *Ajustes*.
- *Ampliada después*: cuentan también los episodios que ya hay en la biblioteca (D-041), y la mejor versión se elige con la calidad comprobada si existe (D-042).
- **Verificación**: en la Pi, la serie de prueba muestra «Tienes 1 de 2 episodios conocidos» y el botón para el que falta. Westworld (35 episodios, 143 GB) se rechaza porque no cabe en los 101 GB libres, sin poner nada en cola.

## D-041: La biblioteca dice qué episodios se tienen
*07/10/2026 · Fase 4*

- **Contexto**: «Descargar el episodio que falta» bajó otra vez el 1x01 de *Ultimate Spider-Man*, que ya estaba en la biblioteca. Era una descarga del canal original, que Plácido había quitado: su archivo ya no estaba en el catálogo y «lo que se tiene» solo salía de las descargas que el catálogo reconoce. Quedaron dos archivos idénticos con etiquetas distintas: «- 1080p», de la ficha falsa del canal original, y «- 720p», leída del vídeo (D-039).
- **Decisión**:
  - **Lo que se tiene** de una obra son sus descargas en curso o terminadas más los vídeos que ya hay en su carpeta de la biblioteca. La carpeta se busca por `[tmdbid-N]` (también `[tmdbid=N]`, la otra forma que entiende Jellyfin) o, si no, por su nombre. Así cuentan los archivos de canales quitados, los copiados a mano y los de otras herramientas.
    - El episodio sale del nombre del archivo (`S01E01`, `1x01`…).
    - La calidad sale de la etiqueta del nombre o, si no la lleva, del propio vídeo con ffprobe. Ese análisis se guarda en memoria por ruta, tamaño y fecha.
    - Lo usan el recuadro «Serie completa» (D-040) y el seguimiento (D-035).
  - **Un archivo por episodio**: al importar un episodio, los otros vídeos del mismo episodio en esa carpeta, con sus subtítulos, se sustituyen. Se borran salvo que *Ajustes* diga conservarlos (`keep_replaced`), y las descargas que los colocaron pasan a *Sustituida*. Así, si se cuela un duplicado, se queda el más reciente, como pidió Plácido.
  - En **películas** sí puede haber varias versiones a propósito (1080p y 4K). Solo se sustituyen cuando la descarga la pidió el seguimiento como mejora.
  - La ficha marca los episodios que ya están en la biblioteca, con su calidad.
- **Descartado**: guardar en cada descarga el identificador de TMDB para reconocerla sin el catálogo. No cubre los archivos que no vienen de una descarga, y la carpeta de la biblioteca sí.

## D-042: Calidad real antes de descargar
*07/10/2026 · Fase 4*

- **Contexto**: Plácido preguntó si se puede saber la calidad de un archivo antes de descargarlo, en vez de fiarse de lo que dice el canal. Ya había fichas que mentían (D-039).
- **Decisión**: TDLib permite descargar solo un trozo de un archivo (`downloadFile` con `offset` y `limit`). `ReleaseProber` pide los primeros 4 MB de la primera parte, saca de ahí el principio del vídeo, lo analiza con ffprobe (D-039) y borra el trozo del búfer (`cancelDownloadFile` y `deleteFile`).
  - **Dónde está el vídeo** en esos bytes:
    - Un MKV, MP4, AVI o FLV suelto: está al principio.
    - Un ZIP: se recorren sus cabeceras locales hasta el vídeo. Si lo guarda sin comprimir se copia; si usa deflate (casi todos los de los canales), se descomprime con zlib lo que haya.
    - Un RAR: si guarda el vídeo sin comprimir, está tal cual; si lo comprime, 7-Zip descomprime el principio aunque el archivo esté cortado (`7z e -so`, sin shell) y entrega lo que puede.
  - **Si no basta**:
    - Un vídeo suelto pide además un principio de 16 MB y su final. En un MP4 va primero el final (su índice suele estar ahí); en el resto, primero el principio largo (los MKV pueden llevar adjuntos delante).
    - Dentro de un comprimido solo se puede pedir el principio largo.
    - TDLib guarda cada trozo en su sitio, así que ffprobe analiza el archivo a medias.
  - **Resultado**: tabla `release_probes`, por chat y primera parte. Al importar se guarda también la calidad leída del vídeo entero. Los fallos del propio archivo se recuerdan y los de red no.
  - **Dónde se usa**:
    - La ficha muestra la calidad comprobada con «✓», con un botón «?» por versión y «Comprobar calidades» por temporada o película.
    - «Serie completa» (D-040) y la descarga manual eligen con ella.
    - El seguimiento (D-035) comprueba antes de decidir lo que podría pedir (como mucho 10 archivos por pasada), así que las mejoras y la calidad máxima se aplican sobre la calidad real.
  - Nunca se comprueba un archivo que se está descargando: otra petición `downloadFile` cambiaría su rango. Las comprobaciones van de una en una y con menos prioridad que las descargas.
- **Verificación** (07/10/2026), con 23 archivos variados de *Canal Principal* sin descargar:
  - Todos se leen. Tardan de 0,5 a 1,5 s; los que necesitan el principio largo, alrededor de 1,3 s.
  - Detecta el HDR de los 4K (*The Mandalorian and Grogu*, *Muppets*).
  - Descubre fichas falsas: *Padre no hay más que uno* dice 1080p y es 4K. Y los dos «.mp4» de *Gente Hablando* son en realidad FLV.
  - El búfer queda limpio después de cada comprobación.
- **Descartado**: descargar entero para mirar (llenaría el búfer) y fiarse del tamaño o de la duración.

## D-043: Novedades en la web (Fase 4.1)
*07/10/2026 · Fase 4.1, petición de Plácido y del arquitecto*

- **Contexto**: mejoras de uso de la web:
  - El logo lleva al catálogo.
  - El catálogo destaca lo añadido recientemente.
  - Si se está viendo la ficha de una obra y llega por Telegram algo nuevo de esa obra, aparece un aviso emergente.
- **Decisión**:
  - **Añadidas recientemente**: fila horizontal encima de la cuadrícula con las 12 obras con la publicación más reciente (`updated_at`, la fecha del último archivo), con «hace 2 h», «ayer»… Solo sin búsqueda escrita y respetando el filtro de tipo.
  - **Novedades en el servidor**: al recalcular un canal, `Catalog` compara los archivos lógicos nuevos con los que ya conocía (por cualquiera de sus partes). Los nuevos generan una novedad por obra, con su identificador, la obra y los archivos. Se guardan las 100 últimas, solo en memoria.
    - Una parte que se suma a un archivo ya conocido no cuenta.
    - Un canal que se lee por primera vez, o el arranque del servicio, tampoco.
    - Lo publicado hace más de 24 h, tampoco.
  - **Entrega a la web por sondeo**: `/api/status`, que la web ya pide cada 2 s, trae el identificador de la última novedad, y `GET /api/events?after=N` da las siguientes. El aviso llega como mucho 2 s después de que el catálogo lo conozca: unos 20 s tras publicarse, por la agrupación de D-036.
  - **Aviso**: tarjeta en la esquina inferior derecha («Nuevo en «Serie»: 4x10 (1080p)») con un botón para cerrar. Desde D-045 la ficha se actualiza sola, así que ya no lleva botón para actualizarla. Desaparece sola a los 15 s, no roba el foco, se anuncia como `role="status"` y respeta `prefers-reduced-motion`.
- **Verificación**:
  - Tests con el catálogo real sobre una BD temporal: un episodio nuevo es novedad; la segunda parte de un RAR ya conocido, no; tampoco lo antiguo ni un canal nuevo.
  - En la Pi, la fila de recientes y el aviso se ven bien en Chrome (modo oscuro).
- **Descartado**: Server-Sent Events o WebSocket. `cpp-httplib` atiende cada conexión con un hilo de su grupo (8 en la Pi) y una conexión abierta por pestaña lo agotaría; además complica la parada ordenada. El sondeo ya existía y apenas añade carga.

## D-044: Confirmaciones y errores con el estilo de la página
*07/10/2026 · Fase 4.1, petición de Plácido*

- **Contexto**: la confirmación de «Descargar la serie completa» era el `confirm()` del navegador. Plácido lo veía «muy cutre y disonante con el resto de la página»: una caja gris del sistema, sin el tema oscuro y con una pregunta escueta. Lo mismo pasaba con las otras cinco confirmaciones y con los nueve `alert()` de error.
- **Decisión**:
  - **Confirmaciones**: un único `<dialog>` modal con el estilo de la página (tarjeta, fondo atenuado, botones de la casa) y `confirmDialog()`, que devuelve una promesa.
    - Cada confirmación explica qué va a pasar y resume los datos: episodios, tamaño, calidad, lo que ya se tiene.
    - En lo que no tiene vuelta atrás (dejar de seguir, cancelar una descarga, dejar de vigilar un canal), el botón es rojo y el foco empieza en «Cancelar».
    - Esc o pulsar fuera cancela. El `<dialog>` nativo da gratis el foco atrapado y la accesibilidad.
  - **Errores**: avisos en la esquina, como los de novedades (D-043), con borde rojo.
- **Descartado**: una librería de diálogos (D-016: la web no tiene dependencias).

## D-045: La ficha abierta se actualiza sola
*07/10/2026 · Fase 4.1, petición de Plácido*

- **Contexto**: en la ficha solo se actualizaban los botones de descarga. Todo lo demás se calculaba al abrirla y no cambiaba: «✓ En tu biblioteca», el recuadro «Tienes X de Y episodios», los episodios nuevos, las calidades comprobadas. Plácido notaba que la página no se actualizaba en tiempo real.
- **Decisión**: la ficha abierta se vuelve a pedir y se redibuja en su sitio (`refreshDetail`), solo si su JSON ha cambiado:
  - cuando cambia el estado de una descarga de esa obra (la web ya sondea las descargas cada 2 s): entra en cola, termina, falla, se sustituye…;
  - cuando llega una novedad de esa obra (D-043): la fila nueva se ilumina un momento y el aviso dice que ya aparece en la ficha;
  - cada 30 s, por si cambia algo que no avisa (ej. un archivo borrado a mano de la biblioteca).
- **Sin molestar**: se conservan el desplazamiento, la «Ficha original» desplegada y la calidad elegida en «Serie completa». No se redibuja mientras se comprueban calidades, con un diálogo abierto o con un desplegable en uso. Abrir una ficha sigue mostrando «Cargando…»; refrescarla, no.
- **Descartado**: actualizar a mano cada parte de la ficha. Habría que repetir la lógica del dibujo para cada caso. Redibujar entero, pero solo cuando algo cambia, es más simple y en la práctica no se nota.

## D-046: La web en el móvil
*07/10/2026 · Fase 4.1, petición del arquitecto y de Plácido*

- **Contexto**: revisión para el móvil. Medido en Chrome con la web dentro de un marco de 390×844 px (las reglas para pantallas estrechas se aplican igual que en un teléfono):
  - En todas las pantallas la página medía 545 px y se desplazaba de lado, porque las seis pestañas no cabían en una fila.
  - En las fichas, las tablas de episodios y versiones dejaban fuera el botón «Descargar».
  - En *Descargas*, las rutas y los nombres largos sin espacios se salían.
- **Decisión** (solo CSS y un ajuste en cómo se crean las tablas; sin compilar):
  - **Navegación**: hasta 40rem (640 px), las pestañas forman una rejilla de 3×2, todas a la vista y con 44 px de alto. Se descartan una barra que se desplaza de lado (pestañas escondidas) y un menú desplegable (un toque más para todo).
  - **Tablas**: todas van dentro de una caja con `overflow-x: auto`, como red de seguridad: nunca ensanchan la página. Además, en pantallas estrechas se reorganizan para no tener que desplazarlas:
    - Episodios: cada fila es un bloque, con el número y el título arriba y las versiones con su botón debajo, a todo el ancho.
    - Versiones de una película: calidad y tamaño, el archivo debajo y la fecha con el botón al final.
  - **Al tacto** (`pointer: coarse`, y también en pantallas estrechas): botones y selectores de 44 px como mínimo (40 px los pequeños dentro de las versiones), la medida que recomiendan Apple y Google. Los campos y desplegables, a 16 px de letra: con menos, el iPhone amplía la página al tocarlos.
  - **Avisos**: en el móvil, al 90 % del ancho, separados del borde y de la barra de inicio del iPhone (`env(safe-area-inset-bottom)`). Los diálogos tienen una altura máxima con desplazamiento propio y sus botones ocupan todo el ancho.
  - **Arreglos que también afectaban al escritorio**:
    - El contador de *Descargas* enseñaba «0» porque su `display` anulaba el atributo `hidden`.
    - Las etiquetas «En emisión» y «Siguiendo» se pisaban en las tarjetas; «Siguiendo» va ahora abajo.
- **Verificación**: en el marco de 390 px, ninguna de las 8 pantallas (catálogo, ficha de serie y de película, descargas, actividad, canales, ajustes y estado) es más ancha que la ventana, y ninguna tabla necesita desplazarse. El escritorio sigue igual.

## D-047: Canales de anime
*08/10/2026*

- **Contexto**: Plácido añadió Canal Anime, un foro con un tema por obra (451 temas) y nombres de archivo a la manera del anime. *My Hero Academia* salía incompleta y la temporada 2 de *Vigilantes* daba una obra por episodio. En realidad le pasaba a todo el canal: de sus 19 576 vídeos, 17 915 no tenían ningún marcador de episodio reconocible, y el catálogo daba 9 595 obras, casi todas «películas» de un episodio.
  - **Formatos**: `Serie - 01` (9 389 archivos), `Serie S2 - 08` (3 733), `Serie 003` (2 680), `Serie T2 - 01` (456), `Serie S3 EP11`, `42 - Título`, `Serie - Final Season - 01`.
  - **Temporadas**: van en fotos («Temporada 1 - Boku no Hero Academia», «Serie S2», «Serie: Final Season»).
  - **Arcos**: las series largas tienen una ficha por arco («Exámenes Chūnin»).
- **Requisito de Plácido**: *Canal Principal* es lo primero. Si no se puede arreglar Canal Anime sin tocarlo, no se toca nada.
- **Decisión**: las reglas del anime solo se aplican en los **canales de anime**, que se detectan solos por sus nombres de archivo: al menos 20 archivos y una cuarta parte con numeración del anime y sin marcador normal. *Canal Principal* tiene un 0,4 %; Canal Anime, un 80 %. En esos canales:
  - **Episodios**: `T2 - 01`, `S2 - 08` y `S3 EP11` dicen la temporada. `Serie - 01`, `Serie 003`, `Serie 53` y `42 - Título` son **numeración absoluta**: la temporada sale de la ficha y, sin ella, es la 1. No cuentan si el número va tras OVA, ONA, Especial, Película, Opening… ni si es un año.
  - **Episodio suelto**: un número absoluto suelto no es un episodio. Hacen falta al menos dos números distintos en el bloque, o una ficha o tema de serie («Ocean's 11»).
  - **Temporadas en la ficha**: «Season 2», «2nd Season», «Serie S2», «Serie T3» y «Final Season» se quitan del título, para que todas las temporadas sean la misma obra. «Final Season» pasa a ser la siguiente a la última numerada (la 8 en *My Hero Academia*).
  - **Título alternativo**: es la línea pegada debajo del título de la ficha, si no es un dato («My Hero Academia: Vigilantes»).
  - **Temas**: cada tema que no sea de organización («Listado Animes», «Solicitud…») es una obra.
    - Sus extras con ficha propia (OVA, ONA, Especial, «Película 1», «T2 Cap 00») se unen a la serie del tema como otros archivos.
    - Un arco cuyo título no se parece al del tema es la serie del tema.
    - Los archivos con el nombre de la obra del tema son suyos.
    - Las películas con título propio («Boku no Hero Academia the Movie 4: You're Next») siguen siendo obras aparte.
  - **Aislamiento**: las obras de un canal de anime no se unen con las de otros canales. Al añadir Canal Anime, 24 obras de *Canal Principal* se habían unido a las suyas y habían cambiado de identificador (*Vinland Saga*, *Arcane*, *Black Mirror*…). Vuelven a ser solo de *Canal Principal*.
- **Verificación**: con `tools/catalog_dump.cpp` (objetivo `telegarrm_catalog_dump`, que no se instala) se calculó el catálogo de una copia de la BD.
  - El catálogo de *Canal Principal* es **idéntico línea a línea** con el código anterior y con el nuevo, y con Canal Anime y sin él: las mismas 2 226 obras que antes de añadir Canal Anime.
  - Canal Anime pasa de 9 595 obras a 1 242:
    - *My Hero Academia*: 8 temporadas y 170 episodios, más OVAs, especiales y películas numeradas.
    - *Vigilantes*: 2 temporadas y 26 episodios.
    - *Naruto*: 220 episodios.
    - *Bleach KAI*: 178.
  - Tests con nombres reales del canal (463 comprobaciones).
- **Descartado**: activar los formatos del anime en todos los canales. Cambiaba 45 obras de *Canal Principal*:
  - *Ataque a los Titanes: La temporada final* perdía parte del título.
  - *Insidious: Capítulo 2* pasaba a ser una serie.
  - *Ladybug* ganaba 100 episodios (`Ladybug - 027`): podría ser una mejora, pero es un cambio, y queda para que Plácido lo decida.
- **Pendiente**:
  - *Hunter x Hunter (2011)* sale en dos obras, porque parte de sus archivos llevan el nombre del grupo que los subtituló (`[BB]`).
  - Unas 40 «películas» siguen siendo especiales numerados («SP 06», «OVA 03»).
  - TMDB no encuentra las obras con solo el nombre japonés (*Boku no Hero Academia*), aunque sí las que tienen el título en inglés en la ficha (*Vigilantes*, *Naruto*). Tras la primera ronda en la Pi: 2 397 de 3 469 obras encontradas.

## D-048: La misma obra en varios canales
*10/10/2026*

- **Contexto**: Plácido vio dos problemas:
  - **Una película con otras dentro**: *Kimetsu no Yaiba: Guardianes de la Noche - La fortaleza infinita* tenía en su lista *Obsession* y *Mortal Kombat II*. Las tres fichas acaban en «(1080p AV1)»: el parser tomaba «AV1» como título alternativo y unía las tres obras. TMDB la confundió además con la película *AV-1*, y la descarga de Plácido acabó en `AV-1 (2022) [tmdbid-912268]`. Pasaba lo mismo con «(Not)» en las tres de *Evangelion* y con «(Parte uno)» en *Rebel Moon*.
  - **La misma serie, dos veces**: *Boku no Hero Academia* (Canal Anime) y *My Hero Academia* (*Canal Principal*) salían separadas. D-047 aisló los canales de anime a propósito, y TMDB no encontraba el nombre japonés. Ya había 64 obras con la misma ficha de TMDB en dos sitios (*Spy x Family*, *Arcane*, *Rick y Morty*…).
- **Propuesta de Plácido**: reconocer que son la misma obra por TMDB. Si no fuera posible, elegir primero el canal y después la obra.
- **Decisión**:
  - **Paréntesis de las fichas**. Solo son títulos alternativos los del final del título, o seguidos de un guion: «Here (Aquí) (1080p)», «Apocalipsis en el instituto (High School of the Dead) - Temporada 1». Nunca los que llevan datos técnicos («(1080p AV1)», «(1080p - Versión del Blu-ray)», «(TVRip)»). Los paréntesis que son parte del título quedan en él sin los paréntesis: «(500) días juntos», «(Des)encanto», «You Are (Not) Alone».
  - **Criterio de TMDB** (versión 3):
    - **Mismas palabras**: un título con las mismas palabras en otro orden (al menos tres) es el mismo título: «Guardianes de la noche: Kimetsu no Yaiba La fortaleza infinita».
    - **Títulos alternativos**: si ningún nombre encaja, se miran los títulos alternativos de los tres primeros resultados (`/{tv|movie}/{id}/alternative_titles`, en caché 30 días). Solo cuentan los iguales: «Boku no Hero Academia», tipo «Romaji».
    - **Exclusiones**: no valen las abreviaturas ni, en series, los de una temporada, un arco o un especial («Season 3 Romaji», «second series title», «Staffel 2»).
    - **Canales de anime**: publican cada arco o secuela como una serie aparte desde la temporada 1, y muchos arcos no llevan tipo en TMDB («Gintama.: Porori-hen»). Por eso en sus series no vale un alternativo si la obra se llama como la serie de TMDB y algo más («Full Metal Panic! The Second Raid», «Bakemonogatari»), y solo valen los de tipo romaji, inglés, título completo… Si no, sus episodios irían a la temporada 1 de la serie en la biblioteca y sustituirían a los de verdad (D-041).
    - **Revisión de todo**: al cambiar de versión, `MetadataService` vuelve a buscar todas las obras, mostrando mientras los datos anteriores. La fecha del cambio se guarda en `tmdb_matcher_changed_at`, para que un reinicio a mitad no deje obras con el criterio anterior.
  - **Catálogo agrupado**. `works::group` junta las obras con la misma ficha de TMDB (tipo e identificador). `/api/catalog` da una entrada por grupo:
    - Lleva los datos de la obra principal: la del canal añadido antes (*Canal Principal*), después la que se llama como en TMDB y después la de más episodios.
    - El título es el de TMDB, con lo de todas sumado y la de cada canal en `sources`.
    - La ficha (`/api/catalog/{chat}/{ficha}`) trae también `sources`.
    - En la web, la tarjeta dice «En 2 canales» y la ficha empieza con los canales donde está, cada uno con su enlace. Filtro nuevo por canal.
    - Las novedades de la misma obra en otro canal también avisan.
  - **Cada obra sigue siendo suya**: archivos, numeración, seguimiento y descargas. Lo que se descarga de cualquiera va a la misma carpeta de la biblioteca, porque la carpeta lleva el identificador de TMDB, así que cuenta como «ya lo tienes» en todas.
- **Alternativas descartadas**:
  - **Unir los archivos de todos los canales en una sola obra**, con las versiones de cada episodio juntas: sería lo más cómodo, pero la numeración no siempre coincide. Canal Anime publica cada arco como una serie desde la temporada 1 (*Yuukaku-hen* es la temporada 3 en TMDB), y un 1x01 de un canal no sería el 1x01 del otro. Queda como mejora si se resuelve la numeración.
  - **Solo elegir el canal antes que la obra** (la otra propuesta de Plácido): no junta lo que es lo mismo. Se añade como filtro.
  - **Activar las reglas del anime en todos los canales** o quitar el aislamiento de D-047: cambiaba *Canal Principal*.
- **Verificación**: `tools/catalog_dump.cpp` admite `--tmdb`, que añade la coincidencia guardada y la del criterio nuevo de cada obra.
  - **Parser**: en *Canal Principal* cambian 18 obras (que pasan a ser 25) y todas son las de los paréntesis.
    - Se separan *La fortaleza infinita*, *Obsession* y *Mortal Kombat II*; las tres de *Evangelion*, y las cuatro de *Rebel Moon*.
    - *Desencanto* y *500 días juntos* recuperan el título completo.
    - Desaparecen los alternativos sin sentido («Ultimate», «UNCUT», «16:9 y 4:3», «sin Granulado», «TVRip»…).
    - Efecto secundario: *Ataque a los Titanes: La temporada final* y sus «capítulos finales» (4x29 y 4x30) eran una obra solo porque las dos fichas decían «Versión del Blu-ray». Salían separadas hasta D-049, que las vuelve a unir.
  - **TMDB** en la Pi, tras volver a buscar todas las obras: 2 570 de 3 481 encontradas (antes, 2 400).
    - *Canal Principal*: 58 nuevas y ninguna perdida. Se corrigen 2: *La fortaleza infinita* (era *AV-1*) y *Ranma ½*, que pasa a la serie de 1989 (la de sus 161 episodios) en lugar de la de 2024.
    - Canal Anime: 117 nuevas (*Boku no Hero Academia*, *Shingeki no Kyojin*, *Kono Subarashii Sekai ni Shukufuku wo!*…). Ningún arco ni secuela cae en la serie de TMDB que lo tiene como temporada.
    - 91 obras están en más de un sitio (antes había 64 con la misma ficha de TMDB).
  - **Claves compartidas**: TMDB se consulta una vez por clave de obra (tipo, título y año), y *Look Back* (2024) tiene la misma en los dos canales. Canal Anime se calcula antes, así que su obra, sin identificador de TMDB en los archivos, se buscaba primero y caía en una película rusa con el mismo título; *Canal Principal* la habría heredado. Ahora:
    - Para cada clave se busca con la obra que lleve el identificador de TMDB en sus archivos.
    - Una obra con identificador cuyo dato guardado no salió de él se vuelve a buscar.
  - Tests: 494 comprobaciones, con búsquedas de TMDB sacadas de la caché, sin red: *Boku no Hero Academia*, un arco de *Gintama* y el título en otro orden.
- **Consecuencias**:
  - Si cambia la ficha de TMDB de una obra ya descargada, su carpeta no se mueve sola. Plácido tiene que recolocar dos descargas: *La fortaleza infinita*, que está en la carpeta de *AV-1*, y la temporada 4 de *Boku no Hero Academia*, que está en una carpeta sin identificador de TMDB.
  - **Pendiente**:
    - Unir los arcos de los canales de anime a su serie, con la temporada que les corresponde en TMDB.
    - TMDB tiene mal el título en castellano de *Battle for the Planet of the Apes* («La conquista del planeta de los simios»). Por eso las dos películas de *Canal Principal* (*La conquista…* y *Batalla…*) salen juntas.
    - *Ranma ½* de Canal Anime (la de 2024) comparte clave con la de *Canal Principal*: tiene los datos de la de 1989, y lo que se descargue de ella iría a esa carpeta.

## D-049: Temporadas y arcos con ficha propia
*10/10/2026*

- **Contexto**: Plácido vio que *Kimetsu no Yaiba* llegaba hasta la temporada 2 y el resto salía aparte. Pasaba en los dos canales:
  - **Canal Principal**: las temporadas 3 y 4 tienen ficha propia con el nombre del arco («Kimetsu no Yaiba: Guardianes de la Noche - Arco de la aldea de los herreros»). Sus archivos sí van numerados como la serie (`3x01`, `4x01`), pero un título distinto era otra obra. Igual con *Miracle Workers*, *Los diarios de la boticaria*, *Star Trek* y otras.
  - **Canal Anime**: un arco por ficha y por tema («Kimetsu no Yaiba: Mugen Ressha-hen»). Además, `Kimetsu no Yaiba S3 - Katanakaji no Sato Hen - 01` no se entendía: la temporada iba antes del nombre del arco y se tomaba como temporada 1.
  - D-048 no los juntaba: agrupa por TMDB, y las fichas de arco no se reconocen en TMDB a propósito, porque su numeración no es la de TMDB.
- **Decisión**: una ficha de serie que **continúa** otra serie del mismo canal es esa serie.
  - **Condiciones**: su título empieza por el de la serie (palabra a palabra) y su numeración sigue donde acaba la de la serie (su primer episodio va después del último de la serie). Si hay varias series candidatas, la de título más largo. Se unen de la primera en publicarse a la última, así que cada arco sigue al anterior.
  - **Canales de anime**: un arco puede volver a empezar en el 01 dentro de la misma temporada. Canal Anime pone «S2» a *Mugen Ressha-hen* (7 episodios) y a *Yuukaku-hen* (11). Entonces sus episodios se numeran a continuación (2x08 a 2x18), como en TMDB. Solo si la temporada va en el nombre del archivo y no es la 1, para no unir así una numeración absoluta.
  - **Lo que manda es la serie**: la obra conserva el título, el año y el identificador de la serie. Los de los arcos quedan como títulos alternativos.
  - **Nombres de archivo**: en los canales de anime se lee `Serie S3 - Arco - 01` (temporada 3, episodio 1), salvo si el «arco» es un especial («S2 - OVA - 01»).
  - **TMDB**: el criterio pasa a la versión 4, para volver a buscar las obras y traer los episodios de sus temporadas nuevas.
- **Alternativas descartadas**:
  - **Unir por TMDB las fichas de arco**: TMDB guarda los arcos como temporadas, pero no dice cuál es cada uno de forma fiable; los tipos de sus títulos alternativos («Season 3 Romaji») no siguen su propia numeración.
  - **Unir por el título sin mirar la numeración**: uniría los spin-offs, que vuelven a empezar en la temporada 1 (*Hora de Aventuras: Misiones Legendarias*).
- **Verificación** con `tools/catalog_dump.cpp`:
  - *Canal Principal*: 7 series unidas, todas la misma serie partida en fichas:
    - *Kimetsu no Yaiba: Guardianes de la Noche*: 4 temporadas y 63 episodios.
    - *Ataque a los Titanes: La temporada final*: vuelve a tener sus «capítulos finales», 4x29 y 4x30 (ver D-048).
    - *Miracle Workers*: 4 temporadas.
    - *Los diarios de la boticaria*: 2.
    - *Huevos verdes con jamón*: 2.
    - *Star Trek - The Original Series*: 3.
    - *Ed, Edd y Eddy*: 5.
    - Ninguna otra obra cambia, y todas conservan su identificador (seguimientos y descargas).
  - Canal Anime: unas 35 series unidas: *Kimetsu no Yaiba* (4 temporadas, 63 episodios, como en TMDB), *Shingeki no Kyojin*, *Haikyuu!!*, *Tokyo Revengers*, *Gintama*, *Ao no Exorcist*…
  - Con *Kimetsu no Yaiba* reconocida en TMDB en los dos canales, D-048 las muestra como una sola obra.
  - Tests: 505 comprobaciones.
- **Consecuencias**: un arco que vuelva a empezar en la temporada 1 sin decir la temporada sigue siendo obra aparte, igual que un spin-off.

## D-050: Películas con otro nombre en TMDB
*10/10/2026*

- **Contexto**: la película de *Kimetsu no Yaiba: Tren infinito* salía dos veces. TMDB no reconocía ninguna de las dos fichas, así que D-048 no podía juntarlas:
  - *Canal Principal*: «Kimetsu no Yaiba: Guardianes de la Noche - Tren Infinito». En TMDB es «Guardianes de la Noche: Tren infinito», sin la saga delante. Un título contenido en otro vale 50 puntos y, sin año en la ficha, no llega a 80.
  - Canal Anime: «Kimetsu no Yaiba Movie: Mugen Ressha-hen». TMDB tiene el romaji «Kimetsu no Yaiba: Mugen Ressha-hen», sin «Movie».
- **Decisión** (criterio de TMDB 5, solo en películas):
  - **Palabras de película**: «Movie», «Película», «Film» y «Gekijouban» no cuentan al comparar las palabras de dos títulos.
  - **Sin la saga de delante**: también vale el título sin lo que va antes de «:» o de « - », si quedan al menos tres palabras («Guardianes de la Noche - Tren Infinito»). Pero solo si algún título del resultado de TMDB lleva esa saga: entre los de *Tren infinito* está «Kimetsu no Yaiba: Tren infinito». Sin esa condición, «Puñales por la espalda: De entre los muertos» era *Vértigo*, que en España fue «De entre los muertos».
  - **Coincidencias aproximadas**: estas dos valen 90 puntos, no 100, para que un título entero igual gane siempre. Además, solo valen con el mismo año o si la ficha no lo dice: el especial *5-toubun no Hanayome* (2023) no es «5-toubun no Hanayome Movie» (2022).
  - **Título del archivo**: si todos los archivos de una película se llaman igual, también se busca con ese nombre. Solo vale si coincide entero, no si uno contiene al otro. Así se reconoce una ficha con una errata: «Millenium: Los hombres que no amaban a las mujeres», cuyo archivo es «Millennium_Los_hombres_que_no_amaban_a_las_mujeres», es la de 2011 y no la sueca de 2009.
- **Verificación** (`telegarrm_catalog_dump --tmdb` sobre una copia de la BD):
  - *Canal Principal*: 21 películas nuevas reconocidas, ninguna cambia y ninguna se pierde. Entre ellas, *Tren infinito*, las de *Star Wars* con número romano («Star Wars V: El Imperio Contraataca»), *Nimh* (con errata en la ficha), *Super Mario Bros.* (1993) y *Wolf Children*.
  - Canal Anime: 3 nuevas (*Mugen Ressha-hen*, *Spy x Family Code: White*, *Fate/stay night: Heaven's Feel I*).
  - Tests: 523 comprobaciones, con búsquedas de TMDB sacadas de la caché: *Mugen Ressha-hen*, *Tren infinito*, *Vértigo*, las *Quintillizas* y *Millenium*.
- **Consecuencias**: dos fichas de *Canal Principal* sin año siguen siendo ambiguas, porque TMDB tiene otra obra con el mismo título original: *Bottle Rock* cae en el corto de 1994 y no en la película de 1996, y *El elefante* puede no ser el que es. Pasaba igual con cualquier título sin año.

## D-051: Revisar la biblioteca y archivos repetidos
*10/10/2026*

- **Contexto**: dos cosas que vio Plácido.
  - **Biblioteca**: borró series desde el terminal, pero la BD seguía con sus descargas «En la biblioteca». Esos episodios contaban como que se tenían, y «Descargar los que faltan» no los ofrecía. Además, había movido a mano *La fortaleza infinita* y la temporada 4 de *Boku no Hero Academia* a su carpeta correcta (D-048). De 64 descargas en la biblioteca, 34 no estaban donde las dejó Telegarrm, pero solo 8 se habían borrado.
  - **Archivos por episodio**: en *Los diarios de la boticaria* de Canal Anime había un archivo por episodio en la temporada 1, dos en la 2 y tres en la 3. No era por los zip:
    - El canal vuelve a subir los mismos archivos: el 3x01 estaba tres veces, con el mismo nombre y el mismo tamaño en bytes.
    - Junto a cada episodio de las temporadas 1 y 2 hay un corto de dos minutos («[Otsalia] Maomao no Hitorigoto - 01», 23 MB). Su ficha («Especial de 24 episodios de 2 minutos») se unía a la serie del tema por la regla de arcos de D-047, y cada corto pasaba por otra versión del episodio.
- **Decisión**:
  - **«Revisar la biblioteca»** en *Ajustes* (`POST /api/library/scan`; desde D-052, en la pestaña «Biblioteca»). Revisa cada descarga «En la biblioteca» cuyos archivos ya no están donde los dejó:
    - Busca el mismo nombre de archivo en la biblioteca (carpeta renombrada).
    - Si no, busca en la carpeta de su obra (por su identificador de TMDB) un vídeo del mismo episodio que no sea de otra descarga (archivo renombrado). En las películas, con su calidad si hay varios.
    - Si lo encuentra, apunta dónde está. Si no, la descarga pasa al estado nuevo `deleted`, «Borrada». Deja de contar como que se tiene, se puede volver a descargar, y queda en el historial. El seguimiento no la vuelve a pedir solo.
    - Si faltan solo algunos de sus archivos (los subtítulos), se apuntan los que quedan.
    - No se hace a la vez que una importación (un cerrojo las separa). Tampoco mientras el catálogo se calcula al arrancar: sin él no se sabe la carpeta de cada obra, y lo renombrado se daría por borrado.
  - **Archivos repetidos**: el mismo archivo subido otra vez (mismo nombre, mismo tamaño y mismas partes) es una sola versión: la primera.
  - **Canales de anime**: junto a un episodio, un archivo con otro nombre de serie y menos de una décima parte del tamaño de la versión más grande es un extra, no otra versión. Pasa a «Otros archivos».
- **Alternativas descartadas**:
  - **Comprobar los archivos cada vez que se mira una obra**: Plácido pidió un botón, y la revisión también encuentra lo movido, cosa que no puede hacer una comprobación al vuelo.
  - **Hacer la revisión sola al arrancar**: mientras se mueven carpetas a mano, daría por borrado lo que solo está a medio mover.
  - **Unir los cortos por la palabra «Especial» de la ficha**: el tamaño también sirve para los canales que no lo dicen.
- **Verificación**:
  - En la Pi, la primera revisión encontró las 26 descargas movidas (25 episodios de *Boku no Hero* y *La fortaleza infinita*) y dio por borradas las 8 que lo estaban: *Ultimate Spiderman*, *Westworld*, *Muppets* y *Toy Story Toons*. La segunda ya no cambió nada.
  - *Canal Principal*: cambian 11 obras, solo en el número de archivos (copias repetidas; por ejemplo, *El Espectacular Spider-Man* pasa de 52 a 26). Ninguna cambia de temporadas ni de episodios.
  - *Los diarios de la boticaria* (Canal Anime): un archivo por episodio en las temporadas 1 y 2, y los cortos en «Otros archivos».
  - Tests: 544 comprobaciones, con una biblioteca de prueba (una carpeta renombrada, una película renombrada y un archivo borrado).
- **Consecuencias**: una descarga hecha desde una copia repetida, que ya no está en el catálogo, no se reconoce como de su obra (sí lo que hay en su carpeta, D-041). Hoy no hay ninguna.

## D-052: Pestaña «Biblioteca» y borrado desde la web
*10/10/2026*

- **Contexto**: Plácido borra series desde el terminal (D-051) y pidió poder hacerlo desde la aplicación, «de forma controlada», en una pestaña nueva «Biblioteca». No espera borrar mucho.
- **Decisión**:
  - **Pestaña «Biblioteca»** (`#/biblioteca`). Lista lo que hay de verdad en las carpetas de series y películas (`GET /api/library`):
    - Cada carpeta es una obra, con su tamaño, sus temporadas y episodios (según los nombres) y un enlace a su ficha del catálogo si su `[tmdbid-N]` coincide.
    - Sus archivos se ven al desplegarla (`GET /api/library/files`), por temporada.
    - Tiene un buscador. «Revisar la biblioteca» (D-051) pasa de *Ajustes* a esta pestaña.
  - **Borrado** (`POST /api/library/delete`, con rutas relativas a la carpeta de la obra): una obra entera, una temporada o un archivo.
    - Siempre con confirmación: qué se borra, cuántos archivos, cuánto ocupa y que no se puede deshacer. Si se sigue la obra, avisa de que lo nuevo se seguirá descargando.
    - Después, las descargas que se han quedado sin archivos pasan a «Borrada» (D-051), y queda una entrada en el historial con lo borrado y el espacio liberado.
  - **Seguridad**: la web solo da el nombre de la carpeta y rutas relativas, nunca rutas del disco.
    - La carpeta debe estar directamente dentro de la biblioteca y no ser un enlace.
    - Las rutas no pueden ser absolutas, llevar «..» ni salir de la obra por un enlace.
    - Solo se borran archivos normales, con `removeFiles` (D-037), que vuelve a comprobar que cada uno está dentro de la biblioteca y quita las carpetas que se quedan vacías.
    - El borrado usa el mismo cerrojo que las importaciones. No se hace mientras el catálogo se calcula al arrancar, porque después hay que revisar las descargas.
  - **Pestañas en el móvil**: con siete, ya no caben en la rejilla de 3×2 de D-046. Pasan a filas que se reparten el ancho (4 + 3 en un teléfono).
- **Alternativas descartadas**:
  - **Borrar desde la ficha de cada obra del catálogo**: la ficha es la de un canal (D-048), y la biblioteca puede tener cosas que ya no están en ningún canal.
  - **Mover a una papelera en lugar de borrar**: ocuparía el mismo espacio hasta vaciarla, y el motivo de borrar suele ser el espacio. Plácido no espera borrar mucho, y la confirmación avisa de que no se puede deshacer.
- **Verificación**:
  - Tests (569 comprobaciones) con una biblioteca de prueba:
    - No se borra nada fuera de la biblioteca, ni con «..», ni con rutas absolutas, ni con enlaces.
    - Se borra una temporada (con sus subtítulos y su carpeta) y la descarga pasa a «Borrada».
    - Se borra una obra entera y una película.
  - En la Pi, el endpoint rechaza las rutas peligrosas (404 o 400) sin tocar nada.
  - La web, ejecutada en Node con la API real, lista las 5 series y las 2 películas con sus fichas, despliega los archivos y pide confirmación; al cancelar, no llama a la API.
  - No se ha podido ver en Chrome (la extensión no estaba conectada): falta mirar el aspecto, sobre todo en el móvil.

## D-053: Contraseña para la web y la API
*15/10/2026*

- **Contexto**: la web no pedía nada. Desde D-052 puede borrar la biblioteca, y desde la Fase 1 inicia sesión en Telegram. Cualquiera en la red local (un invitado en el wifi, un aparato comprometido) podía hacer las dos cosas. Es además el primer requisito para usarla fuera de casa (ROADMAP). Plácido eligió hacerlo antes que llevar el programa a Docker.
- **Decisión**:
  - **Un solo usuario y una contraseña**, la de Plácido.
    - Se guarda con **scrypt** (OpenSSL, que ya se usaba): N = 2^15, r = 8, p = 1, con sal de 16 bytes, en `settings` (`auth_password`). Son 32 MiB y unos 0,1 s por comprobación en la Pi.
    - Se compara en tiempo constante. Mínimo 10 caracteres.
  - **Sesiones**:
    - Un token aleatorio de 32 bytes en una cookie `telegarrm_session` con `HttpOnly` (el JavaScript no la ve) y `SameSite=Strict` (otra web no puede usarla). Lleva `Secure` cuando un proxy dice que la petición llegó por HTTPS.
    - En la BD (migración 9, tabla `sessions`) solo se guarda su SHA-256: quien lea la BD no puede usar las sesiones.
    - Duran 30 días desde el último uso y sobreviven a los reinicios del servicio.
    - Cambiar la contraseña cierra las demás sesiones.
  - **Qué protege**: un filtro previo de `cpp-httplib` exige sesión en toda la API, salvo `/api/auth/` (estado, crear la contraseña, entrar, salir y cambiarla). Sin sesión, la API responde 401 y la web muestra la pantalla de entrada. La web estática, que no tiene datos, se sirve sin sesión. Las portadas van por la API y también la piden.
  - **Otras webs**: además de `SameSite`, las peticiones que cambian algo con un `Origin` de otra web se rechazan (403). Sin `Origin` (curl y otros clientes que no son navegadores) se aceptan con sesión.
  - **Intentos fallidos**:
    - Tras 5 de un mismo cliente (IP), hay que esperar 30 s, y la espera se dobla con cada fallo (hasta 15 min).
    - Tras 20 de todos juntos, 1 min que también se dobla.
    - Los fallos se olvidan pasada una hora. La espera se indica con `Retry-After`.
  - **Primera contraseña**: hace falta un código de un solo uso, que el servicio deja en `db/codigo-acceso.txt` con permisos 0600. Solo lo lee quien tenga acceso a la Pi; así nadie de la red puede adelantarse a crear la contraseña.
    - No va al registro del servicio, porque los secretos nunca van a los registros.
    - Se borra al crear la contraseña.
    - Mientras exista, el servicio usa el código del archivo: no cambia al reiniciar (desde el 15/10/2026, tras las pruebas en Docker de D-054).
  - **Restablecer**: `./build/telegarrm --reset-password`, desde la carpeta de Telegarrm, borra la contraseña y todas las sesiones y deja ya el código nuevo en el archivo. La web vuelve a pedir crearla con ese código.
  - **En la web**: pantalla de entrada (o de creación de la contraseña), «Salir» en la cabecera y «Contraseña de la web» en *Ajustes*.
  - **Pruebas**: `TELEGARRM_PORT` (opcional) cambia el puerto. Las pruebas de la API se hacen con otra instancia, en otra carpeta y con credenciales falsas, sin tocar la sesión ni la contraseña reales.
- **Alternativas descartadas**:
  - **Autenticación básica de HTTP**: el navegador la recuerda sin poder cerrar la sesión, y la pide con un diálogo propio.
  - **Contraseña en una variable de entorno**: habría que reiniciar el servicio para cambiarla, y estaría en claro en el archivo de entorno.
  - **Código de la primera contraseña en el registro**: es un secreto; mejor en un archivo que solo lee el usuario del servicio.
  - **Dejar entrar sin contraseña desde la propia Pi (127.0.0.1)**: detrás de un proxy inverso (HTTPS), todas las peticiones llegarían desde ahí.
  - **Varios usuarios**: no hacen falta. La tabla de sesiones admite añadirlos más adelante.
- **Verificación**:
  - Tests (606 comprobaciones): contraseña, código, sesiones, salir, límite de intentos, cambio de contraseña y restablecimiento.
  - De principio a fin, con otra instancia en el puerto 8091:
    - La API sin sesión da 401 y la web estática 200.
    - El código falso da 403; con el código bueno se crea la contraseña y llega la cookie.
    - Un POST desde otra web da 403.
    - Tras salir, la API vuelve a dar 401.
    - El sexto intento fallido da 429 con `Retry-After`.
    - `--reset-password` funciona con el servicio en marcha.
  - La web, ejecutada en Node con un servidor de mentira: crear la contraseña, errores, entrar y vuelta a la entrada al perder la sesión.
- **Consecuencias**:
  - **Pendiente**: HTTPS. Mientras tanto, la contraseña viaja en claro por la red local, como ya pasaba con el inicio de sesión de Telegram.
  - Las comprobaciones de la API del servicio real necesitan una sesión, que es de Plácido. Se hacen con otra instancia de prueba.

## D-054: Imagen de Docker sin secretos
*15/10/2026*

- **Contexto**: Telegarrm va a pasar al servidor de Plácido, que solo tendrá Docker y Jellyfin (en su propio compose). El repositorio es público en GitHub, así que ni la imagen ni el compose pueden llevar las claves de Telegram ni la de TMDB.
- **Decisiones de Plácido**: el servidor es x86_64; la imagen la compila y publica GitHub; las claves, con Docker secrets; las rutas, configurables.
- **Decisión**:
  - **`Dockerfile` en tres etapas sobre `debian:trixie-slim`**, la misma Debian que la Pi:
    1. TDLib, fijado en el commit `42e6a52`, la versión 1.8.67 de la Pi. Así la sesión de Telegram se puede llevar de una instalación a otra. Cambiarlo es una decisión, no un detalle.
    2. Telegarrm, compilado y con los tests pasados como usuario sin privilegios (algunos comprueban permisos, y como root siempre se podría escribir). Si fallan, no hay imagen.
    3. La imagen final: solo el programa, `libtdjson`, la web y lo necesario para funcionar (OpenSSL, SQLite, zlib, 7-Zip con RAR del repositorio `non-free`, ffmpeg por ffprobe y la zona horaria). Corre con el usuario 1000.
  - **GitHub Actions** (`.github/workflows/docker.yml`) la compila con cada push a `main`, en una máquina x86_64 y otra ARM64. Con emulación, compilar TDLib tardaría horas.
    - Une las dos arquitecturas bajo `ghcr.io/placix5/telegarrm:latest` y `:sha-<commit>`.
    - La caché de GitHub guarda TDLib compilado.
    - Solo usa el token que GitHub da a cada ejecución.
  - **Claves**: `TELEGARRM_API_ID_FILE`, `TELEGARRM_API_HASH_FILE` y `TELEGARRM_TMDB_TOKEN_FILE` apuntan a un archivo con el valor (`readSecret`, en `settings.cpp`).
    - Siguen valiendo las variables de siempre, que usa la Pi. Si están las dos, es un error.
    - Un archivo vacío es «sin configurar», para que el token de TMDB pueda faltar.
    - El compose los da como Docker secrets: archivos del servidor con permisos 600 que el contenedor ve en `/run/secrets/`. No están en el entorno del contenedor ni salen con `docker inspect`.
  - **Compose** (`deploy/docker/compose.yaml` y `env.example`):
    - Rutas y usuario configurables, con `/opt/docker/telegarrm/db`, `/opt/docker/telegarrm/secretos`, `/srv/media` y 1000:1000 por defecto.
    - La biblioteca se monta con la misma ruta dentro que fuera, así que las rutas de *Ajustes* valen tal cual y el paso del búfer a la biblioteca sigue sin copiar.
    - Sistema de archivos de solo lectura salvo los volúmenes y `/tmp` (en memoria, donde van los temporales de la comprobación de calidad).
    - Sin capacidades del sistema y con `no-new-privileges`.
    - `restart: unless-stopped`, que también cubre «Reiniciar ahora» (código 75), y 30 s para cerrar TDLib.
  - **Para que nada se cuele**: `.dockerignore` deja fuera `db/`, `build/`, `.git/`, `.env` y cualquier carpeta `secretos/`. `.gitignore` añade `.env` y `secretos/`.
  - **La Pi** sigue con el servicio nativo durante el desarrollo; el compose es para el servidor.
- **Alternativas descartadas**:
  - **Archivo `.env` con las claves**: más sencillo, pero quedan en el entorno del contenedor y salen con `docker inspect`. El `.env` del compose solo lleva rutas. *Reconsiderada en D-055: el compose principal lleva ahora las claves en el entorno, y Docker secrets queda como variante.*
  - **Claves en la BD, escritas desde la web**: los secretos nunca van a la BD (regla del proyecto), y Telegram las necesita antes de arrancar.
  - **Compilar en el servidor**: TDLib tarda de 30 minutos a una hora y obliga a tener las herramientas de compilación allí.
  - **Emular ARM64 en una máquina x86_64**: horas por compilación.
  - **Jellyfin en el mismo compose**: Plácido lo quiere aparte.
- **Verificación**:
  - Tests: 612 comprobaciones, con la lectura de claves por archivo.
  - `docker compose config` valida el compose con claves de prueba, y no aparece ningún valor de las claves.
  - Los paquetes de la imagen existen en Debian trixie.
  - GitHub Actions: la primera compilación tardó 17 min (ARM64) y 20 min (x86_64), con los tests pasados en las dos.
  - Imagen ARM64 probada en la Pi con el compose, otra carpeta de datos, el puerto 8091 y claves falsas:
    - `docker inspect` no muestra ninguna clave, solo las rutas `*_FILE`.
    - El proceso tiene el usuario 1000 y ninguna capacidad (`CapEff` a cero).
    - No puede escribir en `/app` ni en `/etc`; sí en `/tmp`.
    - Lleva 7-Zip con el módulo de RAR y ffprobe.
    - TDLib 1.8.67 conecta con Telegram.
    - Se crea la contraseña con el código y la sesión funciona.
    - Los ajustes aceptan la biblioteca montada, que la pestaña «Biblioteca» lista y borra.
    - «Reiniciar ahora» reinicia el contenedor (código 75) sin perder la sesión.
    - `docker compose stop` cierra TDLib en orden en 1 s.
    - `--reset-password` funciona con `docker compose exec`. Estas pruebas mostraron que el código nuevo no estaba en el archivo hasta abrir la web; ahora el comando lo deja escrito (D-053).
  - La imagen ocupa 875 MB, casi todo por ffmpeg.
- **La Pi pasa al contenedor** (15/10/2026, a petición de Plácido):
  - Plácido descartó un asistente de primera configuración que guardara las claves (como wg-easy): se quedan los Docker secrets.
  - Compose en `/opt/docker/telegarrm`, junto a los de sus otros contenedores. Las claves están en `secretos/`, escritas desde `~/.config/telegarrm/env` sin mostrarlas y con permisos 600.
  - Los datos se montan donde estaban (`~/Telegarrm/db`): sin mover la sesión de Telegram, y con vuelta atrás inmediata.
  - El servicio nativo queda desactivado (`systemctl disable`, lo hizo Plácido) para que un reinicio no arranque los dos con la misma sesión.
  - Antes del cambio se hizo una copia de la BD. El contenedor arrancó con la sesión de Telegram de siempre, el mismo catálogo, TMDB activo y la contraseña de la web ya creada.
  - **Desarrollo**: un cambio llega a la Pi tras el push y la imagen de GitHub (unos 3 min). Lo compilado en local sirve para tests e instancias de prueba.
- **Consecuencias**:
  - El paquete de GitHub (`ghcr.io/placix5/telegarrm`) se crea privado. Para que el servidor lo descargue sin iniciar sesión, hay que hacerlo público en los ajustes del paquete; no lleva secretos.
  - Los runners ARM64 de GitHub son gratuitos en repositorios públicos.
  - Cambiar la versión de TDLib, en la Pi o en el Dockerfile, obliga a revisar que la sesión siga valiendo.

## D-055: Compose sencillo de copiar y pegar
*15/10/2026*

- **Contexto**: el repositorio es público y un amigo de Plácido lo va a instalar. Con D-054, instalarlo pedía un `.env`, tres archivos de claves con permisos 600 y crear las carpetas de datos con el dueño correcto antes de arrancar. Plácido: «normalmente la gente copia un docker compose y a funcionar».
- **Decisión de Plácido**: que el compose principal sea de copiar, poner las claves y arrancar, sin subir nunca sus claves a GitHub.
- **Decisión**:
  - **`deploy/docker/compose.yaml`** es un único archivo, sin `.env`, con las claves en `environment:` (vacías en el repositorio) y la biblioteca en `/srv/media`. Se conserva todo el endurecimiento de D-054: usuario 1000, solo lectura, `cap_drop: ALL`, `no-new-privileges`, reinicio y 30 s para parar.
  - **Datos en un volumen con nombre** (`telegarrm_datos`, en `/app/db`). La imagen crea `/app/db` del usuario 1000 con permisos 700, y Docker copia dueño y permisos al volumen la primera vez: no hay que crear ninguna carpeta. Con una carpeta montada, valen los de la carpeta, así que la variante de D-054 no cambia.
  - **El código de la contraseña** se lee con `docker compose exec telegarrm cat db/codigo-acceso.txt`, sin saber dónde guarda Docker los datos. La web y el aviso de código incorrecto lo explican sin hablar de «la Pi».
  - **La variante con Docker secrets** pasa tal cual a `deploy/docker/con-secrets/` (`compose.yaml` y `env.example`), y la guía explica las dos y cuándo elegir cada una. La Pi sigue con ella, sin cambios.
  - **Para que las claves no acaben en git**: el compose y las guías dicen que se copie fuera del repositorio. `.gitignore` no puede protegerlo, porque el archivo del repositorio está versionado.
- **Alternativas descartadas**:
  - **Solo Docker secrets** (D-054): lo más seguro, pero cinco pasos antes de arrancar, y casi nadie lo espera en un servidor doméstico.
  - **Claves en un `.env` junto al compose, como secrets de tipo `environment`**: no se verían con `docker inspect`, pero son dos archivos y las claves siguen en texto plano junto al compose; la ganancia es pequeña.
  - **Un `entrypoint` que cree las carpetas y les dé dueño**: tendría que arrancar como root y bajar de usuario, en contra del endurecimiento de D-054.
  - **Asistente web que pida y guarde las claves** (como wg-easy): descartado ya en D-054; las claves acabarían guardadas por el programa.
- **Consecuencias**:
  - Con el compose sencillo, las claves se ven con `docker inspect` y están en la copia del compose de cada uno. `docker inspect` solo lo puede usar quien ya controla Docker en ese equipo; el riesgo real es compartir el compose sin borrarlas, y las guías lo avisan.
  - El volumen nace del usuario 1000. Con otro usuario, hay que montar una carpeta (lo dice la guía).
  - Copias de seguridad y mudanzas con el volumen: `docker compose cp` (con `-a` al restaurar, para conservar el dueño).
- **Verificación**: en la Pi, con una imagen local derivada de la publicada con este cambio en `/app/db`, otro proyecto (`telegarrm-prueba`), el puerto 8092 y claves falsas:
  - El volumen nuevo nace con el usuario 1000 y permisos 700. Telegarrm crea en él la BD, `tdlib/` y el código, y conecta con Telegram.
  - `docker compose exec telegarrm cat db/codigo-acceso.txt` muestra el código, y la API responde que falta crear la contraseña.
  - Copia con el contenedor parado (`docker compose cp`), volumen borrado y restaurado con `docker compose cp -a`: los archivos vuelven con el usuario 1000 y Telegarrm arranca con ellos.
  - Todo lo de la prueba (contenedor, volumen, imagen y carpetas) se borró después. El contenedor real no se tocó.

## D-056: Temporadas en un archivo
*30/10/2026*

- **Contexto**: Plácido, ya con Telegarrm en su servidor: en *Canal Principal*, *Hora de Aventuras* no tiene temporadas y sus temporadas salen en «Otros archivos»; a *Futurama* le pasa con algunas. El canal publica muchas temporadas enteras en un comprimido («HDA - Temporada 1.zip.001…007», «Futurama - Temporada 9 (4K).zip.001»). El catálogo solo conocía episodios: un archivo sin marcador de episodio era un extra. Le pasaba a unas 50 series del canal (*Monk*, *Colombo*, *Twin Peaks*, *Vikingos*, *Steven Universe*…).
- **Decisión**:
  - **Pack de temporada** (`Release::seasonPack`, con `packFirst` y `packLast`): un archivo sin episodio de una ficha de serie que es:
    - por su nombre, una temporada: «Temporada 1», «Season 2», «Temporada 01» y, si la ficha es de una serie, «T01» o «S01» (`media::parseSeasonPack`). No valen varias temporadas («Temporadas 1-3») ni «S2 01», que es un episodio del anime;
    - o, sin marcador, un comprimido de la ficha de una sola temporada («Temporada 3» o «Miniserie») sin episodios sueltos.
  - **Qué episodios trae**: los del nombre («Temporada 2 Episodios 1 a 11») o, si no, los de la ficha de esa temporada («(26 episodios - Son 7 partes en zip)», `Ficha::episodeCount`). Si no consta, la temporada cuenta, pero sus episodios no.
  - **`episode` sigue a 0**: todo lo que trata episodios (seguimiento, sustituciones, continuaciones de D-049) los sigue ignorando. Solo los tienen en cuenta, a propósito:
    - el recuento de temporadas y episodios de la obra;
    - la API (`season`, `season_pack`, `pack_episodes`);
    - la web, que los muestra dentro de su temporada, antes de los episodios sueltos;
    - «Descargar lo que falta» (`missingEpisodes`), solo en las temporadas sin episodios sueltos: el mejor pack de cada tramo si falta algún episodio suyo o, si no se sabe cuáles trae, si no se tiene ninguno de esa temporada.
  - **Descarga e importación**: la descarga lleva la temporada del pack; la de un extra suelto ya no lleva ninguna (los extras del anime de D-051 la conservaban). Al importar, un vídeo del pack que solo dice su número («03 - Título.mkv») va a la temporada del pack; uno con marcador («3x02») va donde dice; el resto, a `extras`.
  - **Títulos**: «Serie - Temporada 3 + Especial» se limpia como «Serie», igual que «Serie - Temporada 3». Antes quedaba «Serie - + Especial», una obra aparte.
  - **Canal Anime**: «Serie - S2 01 [1080p]» es la temporada 2, episodio 1.
- **Alternativas descartadas**:
  - **Pack como rango de episodios** (`episode` 1 y `episodeEnd` 26): el seguimiento y las sustituciones lo habrían tratado como un episodio más, y una cuenta de episodios equivocada en la ficha habría hecho bajar o sustituir lo que no tocaba.
  - **Leer qué hay dentro del comprimido**: haría falta descargar el principio de cada parte; la ficha y el nombre bastan para la mayoría. *Sustituida en D-057: en los ZIP basta con su final.*
  - **Seguir packs**: una temporada entera suele pesar decenas de GB y casi siempre es de una serie terminada. Se descarga a mano desde la ficha. *Sustituida en D-057: sabiendo qué trae cada pack, se puede seguir sin repetir episodios.*
- **Verificación**:
  - Tests: 659 comprobaciones, con nombres y fichas reales (*Hora de Aventuras*, *Twin Peaks*, *Futurama*, *Mi feliz matrimonio*) y una importación de un pack con 7-Zip.
  - Catálogo de una copia de la BD del 30/10/2026, antes y después:
    - *Canal Principal*: cambian 71 obras y ninguna película. 49 series ganan temporadas (*Hora de Aventuras* 0 → 10, *Futurama* 8 → 10, *Colgados en Filadelfia* 11 → 17, que son las que tiene). 10 obras «Serie - + Especial» se unen a su serie, y 3 títulos o alternativos pierden el « - + …».
    - Canal Anime: 22 episodios de *Monogatari Series: Second Season* dejan de ser obras sueltas, y *My Happy Marriage* gana su temporada 2.
  - TMDB (`--tmdb`): las obras unidas conservan su coincidencia. *Apocalipsis en el instituto* y *Panty & Stocking* ganan la suya, que antes no tenían.
  - Instancia de prueba con la copia de la BD: la API y la web (en Node, con un DOM simulado) muestran *Hora de Aventuras* con sus 10 temporadas, *Twin Peaks* con sus dos mitades y *Futurama* con los packs 1080p y 4K de las temporadas 9 y 10.
- **Consecuencias**:
  - Los archivos con una serie entera de varias temporadas («Serie Completa») siguen en «Otros archivos».
  - Si un pack trae los vídeos sin número reconocible, van a `extras` de la serie, como antes.
  - Pendiente: probar una descarga real de un pack en el contenedor.

## D-057: Qué hay dentro de los comprimidos
*30/10/2026*

- **Contexto**: con D-056, un pack de temporada se reconocía por su nombre y la ficha. Quedaban fuera las «Serie Completa» de varias temporadas (*Las Supernenas*, *Trigun*, *Monster*), los comprimidos sin marcador con un solo episodio y los packs cuya ficha no dice cuántos episodios trae. Plácido: lo ideal sería mirar qué contiene cada comprimido de una serie, si es un episodio o son varios.
- **Datos** (copia de la BD del 30/10/2026): en *Canal Principal*, unos 2.700 comprimidos lógicos son ZIP, casi todos troceados (`.zip.001`), frente a unos 220 RAR, que son sobre todo películas, y 6 7z. Las series que interesan son unos 150 ZIP con unas 1.500 partes. En Canal Anime, los packs son RAR («1ª Temporada.partN.rar»).
- **Decisión**:
  - **El índice de un ZIP está al final** (el directorio central): con los últimos 64 kB del archivo entero, de su última parte o de las dos últimas, se saben las rutas y tamaños de todo lo que lleva. Si el índice no cabe, se pide lo que diga su final, hasta 4 MB. Admite ZIP64, nombres en UTF-8 (también el campo extra de Info-ZIP) y, sin la marca de UTF-8, en la página de códigos 437. Es código puro (`archive::readZipIndex`), probado con ZIP reales de 7-Zip, también troceados.
  - **`ArchiveLister`**, en su propio hilo, pide a Telegram ese final de los ZIP de las series sin episodio en el nombre y con todas sus partes publicadas:
    - de uno en uno, con 3 s de pausa y prioridad 1, por debajo de las descargas (16) y de la calidad (8);
    - no toca un archivo que se está descargando, y el trozo no se queda en el búfer, como en D-042;
    - lo guarda en `archive_listings` (migración 10) con el tamaño del archivo: si cambia, se vuelve a leer;
    - un fallo del propio archivo (no es un ZIP, índice dañado) se recuerda; uno de red se reintenta en una hora;
    - cada 10 índices, y al acabar, recalcula el catálogo del canal. Despierta cuando cambia un canal y cada 6 h.
  - **El catálogo** usa el índice, y manda sobre el nombre:
    - los vídeos (sin las muestras) se leen con `media::episodeInArchive`: su marcador o, si solo dicen el número, la temporada de su carpeta («Temporada 2/03.mkv»), la del nombre del comprimido, la de la ficha o, en el anime, la 1;
    - un solo vídeo con episodio: el comprimido es ese episodio;
    - varios: un pack con exactamente esos episodios (`packEpisodes`, ahora una lista de temporada y episodio en vez de un rango). Si son de varias temporadas, `season` es 0;
    - sin nada reconocible, o en una película, se queda como diga el nombre.
  - **«Descargar lo que falta»**: los packs de una temporada antes que los de varias, y uno solo si aún falta algún episodio suyo. La serie completa no se baja si las temporadas sueltas ya lo cubren.
  - **Seguimiento**: un pack publicado después de seguir la serie se descarga si no se tiene ninguno de sus episodios y su temporada no tiene episodios sueltos (los de la emisión, que van por su lado). Entre packs que se solapan, los de una temporada primero. Una descarga de pack cuenta como cada uno de sus episodios, pero sin poder sustituirse ni cancelarse en bloque: si llega una versión mejor de un episodio, la importación cambia ese vídeo y no borra el pack entero.
  - **Importación**: la misma lectura de cada vídeo, con su carpeta dentro del comprimido.
  - **Web**: los episodios exactos de cada pack («Episodios 1 a 25 (según su índice)») y una sección «Varias temporadas en un archivo».
- **Alternativas descartadas**:
  - **Leer el principio de cada parte**: en un ZIP, cada vídeo lleva delante su cabecera con su nombre, pero habría que pedir un trozo por vídeo. El final basta.
  - **RAR**: no tiene un índice al final; habría que ir de cabecera en cabecera por todo el archivo, un trozo por vídeo y volumen. En las series de *Canal Principal* casi no hay RAR. Pendiente, con un RAR real con el que probarlo.
  - **Leer todos los comprimidos, también los de las películas**: no cambian nada.
  - **Leerlos al abrir la ficha**: tardaría segundos en cada una; leídos de antemano, el catálogo ya cuenta bien las temporadas.
- **Verificación**:
  - Tests: 707 comprobaciones, con ZIP reales de 7-Zip (carpetas, nombres con tildes, troceado, índice que no cabe), el catálogo con índices (*Las Supernenas*, *Hora de Aventuras*, *Futurama*, una película y un índice antiguo), lo que falta, el seguimiento con packs y una importación de varias temporadas.
  - Catálogo de una copia de la BD, sin índices leídos: *Canal Principal*, idéntico al de D-056. En Canal Anime, *Sargento Keroro* pasa de 7 «películas» («2ª Temporada»…, packs RAR) a una serie con 7 temporadas, por la forma «1ª Temporada».
  - Instancia de prueba con la copia de la BD y credenciales falsas: migración 10, el catálogo igual que el de la herramienta de comparación y parada ordenada con el hilo nuevo.
  - La primera vez habría que leer 153 comprimidos de *Canal Principal* y 6 de Canal Anime: unos 10-15 minutos.
  - Sin probar contra Telegram: la sesión de la Pi es la del contenedor. Pendiente de verlo en el registro del servidor (`[Comprimidos]`).
- **Consecuencias**:
  - Unas 1.500 descargas pequeñas (64 kB) la primera vez, y después una por cada comprimido nuevo de una serie.
  - Los RAR y 7z siguen como en D-056: por el nombre y la ficha.

## D-058: Resubidas de la misma versión
*30/10/2026*

- **Contexto**: en *Canal Principal*, *Hora de Aventuras: Misiones Legendarias* se publicó por episodios en «Series en emisión» (06/10 a 19/10) y, terminada la temporada, entera en «Series» (26/10). Plácido la sigue y tenía los 16 primeros. La web mostraba cada episodio dos veces, el de la biblioteca y el nuevo. Los nuevos tienen el mismo nombre y la misma calidad, pero son entre un 2 % y un 8 % más grandes. Plácido: si se publica otra vez algo que ya está en la biblioteca, con la misma calidad, se debería bajar el más reciente y borrar el anterior, porque al agruparlos suelen mejorar la compresión o el bitrate.
- **Decisión**:
  - **El seguimiento** (D-035) también sustituye lo que se tiene por una **resubida**: la misma versión (mismo rango: resolución, HDR y REMUX), publicada después de seguir la obra, más reciente que el archivo del que salió lo que se tiene y más grande que él. Entre varias, la más reciente. Se registra como `queued_repost` («publicada otra vez, más reciente y más grande»), y al terminar sustituye a la anterior como cualquier mejora (D-041).
  - **De qué archivo salió lo que se tiene** (`Owned::size` y `published`): el de su descarga o, si no la hay (otra instalación, o copiado a mano), el archivo del canal sin comprimir que mide exactamente lo mismo que el vídeo. Si no se sabe, no se sustituye nada.
  - **Más grande** como salvaguarda: una resubida más pequeña de la misma calidad puede ser peor (otra fuente o menos pistas de audio) y no se baja.
  - **Nombres**: la versión nueva, con el mismo nombre que la anterior, se colocaba como «Serie S01E01 - 1080p (2).mkv». Al borrarse la anterior, recupera el nombre limpio (`library::restoreNames`), también sus subtítulos. Si en *Ajustes* se conservan las sustituidas, se quedan las dos.
- **Alternativas descartadas**:
  - **Para todo lo de la biblioteca, no solo lo seguido**: descargaría solo cosas que no se han pedido seguir. Seguir una obra es lo que autoriza a Telegarrm a descargar por su cuenta (D-035).
  - **Solo la más reciente, sin mirar el tamaño**: cualquier resubida bajaría otra vez una temporada entera, aunque fuera peor.
  - **Comparar el bitrate real con ffprobe**: haría falta leer el principio de cada archivo para una diferencia que el tamaño ya indica.
- **Verificación**:
  - Tests: 714 comprobaciones, con los nombres y tamaños reales de *Misiones Legendarias*: la resubida más grande sustituye y la más pequeña no; sin saber de qué archivo salió lo que se tiene, nada; una vez bajada, no se repite; el vídeo de la biblioteca reconocido por su tamaño; y el nombre «(2)» recuperado.
  - Con una copia de la BD y la biblioteca de la Pi: el seguimiento de *Misiones Legendarias* pediría las 16 resubidas (episodios 1 a 16, unos 14,3 GB), cada una en lugar de la anterior. *Presidente Curtis*, nada.
- **Consecuencias**:
  - Una temporada resubida entera se vuelve a descargar entera.
  - Lo que no se sigue no cambia: en su ficha salen las dos versiones, y se puede descargar la nueva a mano. Al importarla, sustituye a la anterior del mismo episodio (D-041).

## D-059: Mensajes borrados en los canales
*30/10/2026*

- **Contexto**: `ChannelSync` (D-015, D-036) solo añadía mensajes: lo que el canal borraba seguía en el catálogo para siempre. Al pasar *Misiones Legendarias* de «Series en emisión» a «Series» (D-058), el canal borró los episodios antiguos, pero la ficha seguía mostrándolos. Plácido: «No tiene sentido conservarlo».
- **Decisión**:
  - **Al momento**: con los canales abiertos (D-036), TDLib avisa con `updateDeleteMessages`. Si es un borrado de verdad (`is_permanent` y no `from_cache`, que es TDLib olvidando su caché), se quitan esos mensajes y se recalcula el catálogo del canal.
  - **Repaso**: lo borrado con Telegarrm apagado, o antes de esta versión, no llega por aviso. En cada ronda completa (cada 15 min), con el historial del canal ya leído, se piden a Telegram con `getMessages` 30 lotes de 100 mensajes guardados, de los más recientes a los más antiguos (donde más se borra), y se sigue en la ronda siguiente. Con unos 50 000 mensajes, una vuelta completa tarda unas 4 h y vuelve a empezar.
  - **Salvaguardas del repaso**: un mensaje quitado por error no se vuelve a leer, porque la sincronización solo trae lo nuevo. Por eso:
    - en cada lote con mensajes que faltan, se pide uno de ellos con `getMessage` y Telegram tiene que responder 404; si lo devuelve o da otro error, no se quita nada en ese repaso;
    - si faltan más de 100 y más del 30 % de lo repasado, se avisa en el registro y no se quita nada;
    - una respuesta incompleta o un error detienen el repaso de ese canal hasta la ronda siguiente.
  - **Qué se quita**: el mensaje y lo que se sabía de su archivo (índice del comprimido, D-057, y calidad comprobada, D-042). Las descargas y la biblioteca no se tocan.
  - **Resubidas** (D-058): lo descargado de un mensaje borrado ya no tiene su archivo en el catálogo. Para saber de dónde salió, cada archivo de la biblioteca colocado por una descarga lleva el tamaño de su archivo del canal y su fecha de publicación o, si el mensaje ya no está, la fecha de la descarga, que fue después (`tracking::libraryOrigins`).
- **Alternativas descartadas**:
  - **Volver a leer el historial entero** periódicamente: 650 peticiones seguidas por canal para lo mismo que el repaso hace poco a poco.
  - **Solo el aviso al momento**: se pierden los borrados con Telegarrm apagado y los anteriores a esta versión, como los de *Misiones Legendarias*.
  - **Marcar como borrados en vez de quitarlos**: no aportan nada en el catálogo y habría que filtrarlos en todas partes.
- **Verificación**:
  - Tests: 729 comprobaciones: borrado en la BD con su índice, repaso de lo más reciente a lo más antiguo, y la resubida cuando el mensaje antiguo ya no está.
  - Instancia de prueba con una copia de la BD y credenciales falsas: el bucle de sincronización espera sin gastar CPU (0,75 % en reposo) y se para ordenadamente.
  - Sin probar contra Telegram: la sesión de la Pi es la del contenedor. En el registro del servidor se verá como «[Sync] Chat …: N mensajes borrados en Telegram».
- **Consecuencias**:
  - Unas 120 peticiones `getMessages` por hora y canal, de 100 mensajes cada una.
  - Si se quitara un mensaje que sí existe, solo se recuperaría volviendo a leer el historial del canal (quitarlo y añadirlo de nuevo en *Canales*).

## D-060: Qué hay dentro de los RAR y los 7z
*31/10/2026*

- **Contexto**: D-057 solo leía el índice de los ZIP. Plácido pidió seguir con los RAR y los 7z. En la copia de la BD del 31/10/2026, los packs de temporada en RAR por volúmenes («.part01.rar») están en los dos canales: en *Canal Principal*, *School Spirits* T3, *Carrie* T1, *Crystal Lake* T1 y *Código Lyoko* T1-T4; en Canal Anime, los «1ª Temporada.partN.rar» y algunos extras. Los 7z («.7z.001») son solo 6 películas de *Canal Principal*.
- **Decisión**:
  - **RAR**: no tiene índice. Cada archivo lleva su cabecera (nombre y tamaño) delante de sus datos, y de cabecera en cabecera se recorre el archivo, saltando los datos sin leerlos (`archive::listRar`). Admite RAR 5 y RAR 4 (con sus nombres en Unicode, o en la página de códigos OEM, como hace WinRAR). Funciona con volúmenes (cada uno empieza con su firma, y el trozo de un archivo que sigue del volumen anterior no se cuenta dos veces) y con un RAR cortado en trozos («.rar.001»). Se piden 16 kB de cada vez: unas pocas lecturas por volumen. Con los nombres cifrados no se puede, y se recuerda.
  - **7z**: sus 32 primeros bytes dicen dónde está el índice, al final; casi siempre va comprimido con LZMA, y entonces se piden también sus datos comprimidos, que van justo antes. Con esos trozos (unos kB) se escribe en `/tmp` una copia dispersa del tamaño del archivo, que no ocupa más que ellos, y la lee 7-Zip con `7z l -slt`, sin shell (D-018). Los volúmenes «.7z.001» son un 7z cortado en trozos.
  - **Lecturas comunes**: `ArchiveLister` da a cada formato un lector de cualquier trozo del archivo entero (`archive::Reader`), que lo reparte entre sus partes (`archive::spanRanges`). Lo demás de D-057 no cambia: prioridad 1, de uno en uno, sin tocar lo que se descarga, un fallo del archivo se recuerda y uno de red se reintenta.
  - **Partes desordenadas**: el catálogo buscaba el índice por la primera parte *antes* de ordenarlas, y algunos canales publican las partes al revés (de la `.018` a la `.001`). El índice se guarda con la `.001`, así que no se encontraba. Ahora se ordenan antes de buscarlo.
- **Alternativas descartadas**:
  - **Leer el índice de los 7z sin 7-Zip**: habría que descomprimir LZMA (otra dependencia, `liblzma`) y entender todo el formato de su índice. 7-Zip ya es obligatorio para la importación (D-034).
  - **Pasar también los RAR a 7-Zip con una copia dispersa**: para saber qué trozos copiar ya hay que recorrer las cabeceras, y con eso ya se tienen los nombres.
  - **El registro de «apertura rápida» de RAR 5**: es opcional y solo lo llevan algunos archivos.
- **Verificación**:
  - Tests: 762 comprobaciones. Sin el programa `rar`, los RAR de prueba se construyen a mano (sin comprimir, con sus CRC), en volúmenes, en RAR 5 y RAR 4, con nombres en Unicode y en la página OEM, y 7-Zip los lista igual que nosotros (salvo el nombre OEM, que 7-Zip deja en bruto). Solo se leen las cabeceras, no los episodios. Los 7z, hechos con 7-Zip: índice comprimido y sin comprimir, en volúmenes y con los nombres cifrados. Y un pack RAR con las partes publicadas al revés.
  - Catálogo de una copia de la BD: solo cambia *Colombo*, en *Canal Principal*. Pasa de 36 a 43 episodios, porque cuenta los 7 de la temporada 1, que se publicó al revés y cuyo índice ya estaba leído. Lo de los RAR cambiará cuando se lean, en el servidor.
  - Sin probar contra Telegram: la sesión de la Pi es la del contenedor. En el registro saldrán como «[Comprimidos] Carrie (2026) - Temporada 1 (1080p): N vídeos».
- **Consecuencias**:
  - La primera vez, 29 RAR de series más (7 en *Canal Principal* y 22 en Canal Anime, entre ellos los 7 de *Sargento Keroro*), con unas decenas de lecturas pequeñas cada uno. Ningún 7z: los que hay son películas.
  - Un 7z se lista con 7-Zip; si falta, se reintenta cada hora y se avisa en el registro.

## D-061: Varias bibliotecas de descarga
*20/12/2026*

- **Contexto**: una instalación puede necesitar varias carpetas de películas o series y elegir en cuál guardar cada descarga.
- **Decisión**: conservar las rutas originales como predeterminadas y permitir rutas adicionales por tipo. Cada descarga manual o por lote guarda la ruta elegida; el seguimiento usa la primera ruta configurada.
- **Alternativas descartadas**: cambiar el destino de las descargas pendientes al modificar ajustes podría llevar archivos a una biblioteca inesperada.
- **Consecuencias**: si se quita una ruta de destino pendiente, la importación falla sin cambiar de destino. Las rutas adicionales se incluyen al buscar, revisar y borrar archivos de la biblioteca.
