"use strict";

const STATUS_POLL_MS = 2000;
const CATALOG_POLL_MS = 15000;
const DETAIL_POLL_MS = 30000;

// Fechas, números y tamaños con formato español, hora peninsular y unidades del SI (base 1000)
const DATE_FORMAT = new Intl.DateTimeFormat("es-ES", {
  timeZone: "Europe/Madrid", day: "2-digit", month: "2-digit", year: "numeric", hour: "2-digit", minute: "2-digit",
});
const SIZE_FORMAT = new Intl.NumberFormat("es-ES", { maximumFractionDigits: 1 });
const formatDate = (unixSeconds) => DATE_FORMAT.format(new Date(unixSeconds * 1000));
const formatDay = (unixSeconds) => formatDate(unixSeconds).split(",")[0];

// "hace 5 min", "hace 3 h", "ayer", "hace 4 días" o la fecha (días según la hora de Madrid)
function relativeTime(unixSeconds) {
  const now = Date.now() / 1000;
  const seconds = now - unixSeconds;
  if (seconds < 60) return "ahora mismo";
  if (seconds < 3600) return `hace ${Math.floor(seconds / 60)} min`;
  if (formatDay(unixSeconds) === formatDay(now)) return `hace ${Math.floor(seconds / 3600)} h`;
  if (formatDay(unixSeconds) === formatDay(now - 86400)) return "ayer";
  if (seconds < 7 * 86400) return `hace ${Math.ceil(seconds / 86400)} días`;
  return formatDay(unixSeconds);
}
const formatNumber = (n) => n.toLocaleString("es-ES");
function formatSize(bytes) {
  const units = [["TB", 1e12], ["GB", 1e9], ["MB", 1e6], ["kB", 1e3]];
  for (const [unit, factor] of units) {
    if (bytes >= factor) return `${SIZE_FORMAT.format(bytes / factor)} ${unit}`;
  }
  return `${bytes} B`;
}
const plural = (n, one, many) => `${formatNumber(n)} ${n === 1 ? one : many}`;

// Textos de la conexión con Telegram (connectionState* de TDLib)
const CONNECTION = {
  connectionStateReady: ["Conectado", "ok"],
  connectionStateUpdating: ["Actualizando…", "warn"],
  connectionStateConnecting: ["Conectando…", "warn"],
  connectionStateConnectingToProxy: ["Conectando al proxy…", "warn"],
  connectionStateWaitingForNetwork: ["Esperando red…", "err"],
};

// Pasos del inicio de sesión (authorizationState* de TDLib)
const AUTH_STEPS = {
  authorizationStateWaitPhoneNumber: {
    endpoint: "/api/telegram/auth/phone", field: "phone_number",
    text: "Introduce el número de teléfono de tu cuenta de Telegram, con prefijo internacional.",
    label: "Número de teléfono", type: "tel", placeholder: "+34 600 000 000",
  },
  authorizationStateWaitCode: {
    endpoint: "/api/telegram/auth/code", field: "code",
    text: "Telegram te ha enviado un código de inicio de sesión (normalmente a la propia app de Telegram).",
    label: "Código", type: "text", placeholder: "12345", inputmode: "numeric",
  },
  authorizationStateWaitPassword: {
    endpoint: "/api/telegram/auth/password", field: "password",
    text: "Tu cuenta tiene verificación en dos pasos. Introduce tu contraseña.",
    label: "Contraseña", type: "password", placeholder: "",
  },
};

const AUTH_STATUS = {
  authorizationStateWaitTdlibParameters: ["Iniciando…", "warn"],
  authorizationStateWaitPhoneNumber: ["Sin iniciar sesión", "warn"],
  authorizationStateWaitCode: ["Esperando código", "warn"],
  authorizationStateWaitPassword: ["Esperando contraseña", "warn"],
  authorizationStateReady: ["Sesión iniciada", "ok"],
  authorizationStateLoggingOut: ["Cerrando sesión…", "warn"],
  authorizationStateClosing: ["Cerrando…", "warn"],
  authorizationStateClosed: ["Cerrada", "err"],
};

const CHAT_GROUPS = [
  ["channel", "Canales"],
  ["supergroup", "Supergrupos"],
  ["group", "Grupos"],
];

const KIND_LABEL = { series: "Serie", movie: "Película" };
const MAX_QUALITY = [["", "La mejor calidad"], ["1080p", "Hasta 1080p"], ["720p", "Hasta 720p"]];
const RECENT_COUNT = 12;     // Obras en «Añadidas recientemente»
const TOAST_MS = 15000;      // Lo que dura un aviso si no se toca

// Errores habituales de Telegram traducidos
function translateError(message) {
  const known = {
    PHONE_NUMBER_INVALID: "El número de teléfono no es válido.",
    PHONE_NUMBER_BANNED: "Este número de teléfono está bloqueado en Telegram.",
    PHONE_CODE_INVALID: "El código no es correcto.",
    PHONE_CODE_EXPIRED: "El código ha caducado. Vuelve a introducir el teléfono.",
    PASSWORD_HASH_INVALID: "La contraseña no es correcta.",
    API_ID_INVALID: "TELEGARRM_API_ID o TELEGARRM_API_HASH no son válidos.",
  };
  if (known[message]) return known[message];
  const flood = /retry after (\d+)/i.exec(message || "");
  if (flood) return `Demasiados intentos. Espera ${flood[1]} s antes de volver a probar.`;
  return message || "Error desconocido.";
}

const $ = (id) => document.getElementById(id);

// Crea un elemento con clase y texto (el contenido de Telegram nunca pasa por innerHTML)
function el(tag, className, text) {
  const node = document.createElement(tag);
  if (className) node.className = className;
  if (text !== undefined) node.textContent = text;
  return node;
}

function setStatus(id, text, cls) {
  const node = $(id);
  node.textContent = text;
  node.className = cls || "";
}

function showError(id, message) {
  $(id).textContent = message;
  $(id).hidden = !message;
}

// fetch con JSON; lanza Error con el mensaje de la API si la respuesta no es 2xx
async function api(path, options = {}) {
  const res = await fetch(path, Object.assign({ cache: "no-store" }, options, {
    headers: options.body ? { "Content-Type": "application/json" } : undefined,
  }));
  const data = await res.json().catch(() => ({}));
  // Sesión caducada o cerrada desde otro sitio (D-053): vuelta a la pantalla de entrada
  if (res.status === 401 && !path.startsWith("/api/auth/")) sessionLost();
  if (!res.ok) throw new Error(data.error || `Error HTTP ${res.status}`);
  return data;
}

// Para buscar sin distinguir mayúsculas ni acentos
const normalize = (text) => (text || "").normalize("NFD").replace(/[̀-ͯ]/g, "").toLowerCase();

// ---------------------------------------------------------------------------
// Navegación: #/catalogo, #/catalogo/<chat>/<ficha>, #/descargas, #/biblioteca, #/actividad, #/canales,
// #/ajustes, #/estado
// ---------------------------------------------------------------------------

let telegramReady = false;
let routeShown = false;

function currentRoute() {
  const parts = location.hash.replace(/^#\/?/, "").split("/").filter(Boolean);
  if (parts[0] === "canales") return { view: "channels" };
  if (parts[0] === "descargas") return { view: "downloads" };
  if (parts[0] === "biblioteca") return { view: "library" };
  if (parts[0] === "actividad") return { view: "activity" };
  if (parts[0] === "ajustes") return { view: "settings" };
  if (parts[0] === "estado") return { view: "status" };
  if (parts[0] === "catalogo" && parts.length === 3) return { view: "detail", chatId: parts[1], anchorId: parts[2] };
  return { view: "catalog" };
}

function showRoute() {
  routeShown = true;
  // Sin sesión en la web (D-053), solo la pantalla de entrada
  document.querySelector("nav").hidden = !authenticated;
  $("view-login").hidden = authenticated;
  if (!authenticated) {
    for (const view of ["catalog", "detail", "downloads", "library", "activity", "channels", "settings", "status"]) {
      $(`view-${view}`).hidden = true;
    }
    return;
  }
  let route = currentRoute();
  // Sin sesión de Telegram solo tiene sentido la pantalla de estado (inicio de sesión)
  if (!telegramReady && route.view !== "status") route = { view: "status" };

  for (const view of ["catalog", "detail", "downloads", "library", "activity", "channels", "settings", "status"]) {
    $(`view-${view}`).hidden = view !== route.view;
  }
  const navView = route.view === "detail" ? "catalog" : route.view;
  document.querySelectorAll("nav a").forEach((link) => {
    if (link.dataset.view === navView) link.setAttribute("aria-current", "page");
    else link.removeAttribute("aria-current");
  });

  if (route.view !== "detail") document.title = "Telegarrm";
  if (route.view === "catalog") loadCatalog();
  if (route.view === "detail") loadDetail(route.chatId, route.anchorId);
  if (route.view === "downloads") renderDownloads();
  if (route.view === "library") loadLibrary();
  if (route.view === "activity") loadActivity();
  if (route.view === "settings") loadSettings();
  if (route.view === "channels") {
    refreshChannels();
    if (!chatsLoaded) {
      chatsLoaded = true;  // Evita cargas repetidas mientras la primera está en curso
      loadChats();
    }
  }
}

window.addEventListener("hashchange", showRoute);

// ---------------------------------------------------------------------------
// Catálogo
// ---------------------------------------------------------------------------

let catalogItems = [];
let lastCatalogJson = null;

const itemPath = (item) => `${item.chat_id}/${item.anchor_id}`;
const posterUrl = (item) => `/api/catalog/${itemPath(item)}/poster`;

function posterElement(item) {
  const box = el("div", "poster");
  const initials = el("span", "poster-initials",
    item.title.split(/\s+/).filter(Boolean).slice(0, 2).map((word) => word[0]).join("").toUpperCase());
  if (item.has_poster) {
    const img = el("img");
    img.loading = "lazy";
    img.alt = "";
    img.src = posterUrl(item);
    // Si la portada falla, se quedan las iniciales
    img.addEventListener("error", () => img.replaceWith(initials));
    box.append(img);
  } else {
    box.append(initials);
  }
  return box;
}

// "2160p" se muestra como "4K", que es como lo llaman los canales
const qualityLabel = (quality) => (quality === "2160p" ? "4K" : quality || "Calidad desconocida");

// Etiqueta de una versión: "4K HDR · REMUX"
function versionLabel(release) {
  return [qualityLabel(release.quality) + (release.hdr ? " HDR" : ""), ...(release.tags || [])].join(" · ");
}

function itemMeta(item) {
  const parts = [];
  if (item.year) parts.push(item.year);
  parts.push(KIND_LABEL[item.kind] || item.kind);
  if (item.kind === "series") parts.push(plural(item.seasons, "temporada", "temporadas"));
  if (item.qualities.length) parts.push(item.qualities.map(qualityLabel).join(" · "));
  return parts.join(" · ");
}

// "En 2 canales" o "3 fichas" si la obra está en varios sitios (D-048)
function sourcesLabel(item) {
  const channels = new Set(item.sources.map((source) => source.chat_id)).size;
  if (channels > 1) return `En ${channels} canales`;
  return item.sources.length > 1 ? `${item.sources.length} fichas` : "";
}

// Tarjeta de una obra; en «Añadidas recientemente», con cuándo se publicó lo último
function catalogCard(item, withWhen) {
  const card = el("a", "card");
  card.href = `#/catalogo/${itemPath(item)}`;
  const body = el("div", "card-body");
  body.append(el("div", "card-title", item.title), el("div", "card-meta", itemMeta(item)));
  const sources = sourcesLabel(item);
  if (sources) body.append(el("div", "card-sources", sources));
  if (withWhen) body.append(el("div", "card-when", relativeTime(item.updated_at)));
  const poster = posterElement(item);
  if (item.airing) poster.append(el("span", "ribbon", "En emisión"));
  if (item.followed) poster.append(el("span", "ribbon follow", "Siguiendo"));
  card.append(poster, body);
  return card;
}

// Filtro «Canal»: los canales de las obras del catálogo (solo se ve si hay más de uno)
function updateChannelFilter() {
  const select = $("catalog-channel");
  const channels = new Map();
  for (const item of catalogItems) {
    for (const source of item.sources) channels.set(String(source.chat_id), source.channel_title);
  }
  const sorted = [...channels].sort((a, b) => a[1].localeCompare(b[1], "es", { sensitivity: "base" }));
  const key = JSON.stringify(sorted);
  if (select.dataset.key === key) return;
  select.dataset.key = key;
  const value = select.value;
  const all = el("option", "", "Todos los canales");
  all.value = "";
  select.replaceChildren(all, ...sorted.map(([id, title]) => {
    const option = el("option", "", title);
    option.value = id;
    return option;
  }));
  select.value = channels.has(value) ? value : "";
  select.hidden = channels.size < 2;
}

// La obra tal como está en un canal (filtro «Canal»): la tarjeta lleva a su ficha de ese canal
function inChannel(item, chatId) {
  const source = chatId ? item.sources.find((candidate) => String(candidate.chat_id) === chatId) : null;
  if (!source || (source.chat_id === item.chat_id && source.anchor_id === item.anchor_id)) return item;
  return Object.assign({}, item, {
    chat_id: source.chat_id, anchor_id: source.anchor_id, channel_title: source.channel_title, title: source.title,
    seasons: source.seasons, episodes: source.episodes, qualities: source.qualities, followed: source.followed,
  });
}

function renderCatalog() {
  updateChannelFilter();
  const query = normalize($("catalog-search").value.trim());
  const kind = $("catalog-kind").value;
  const channel = $("catalog-channel").value;
  const byTitle = (a, b) => a.title.localeCompare(b.title, "es", { sensitivity: "base" });
  const sort = $("catalog-sort").value === "recent" ? (a, b) => b.updated_at - a.updated_at || byTitle(a, b) : byTitle;
  const filtered = catalogItems
    .filter((item) => !kind || (kind === "airing" ? item.airing : kind === "followed" ? item.followed : item.kind === kind))
    .filter((item) => !channel || item.sources.some((source) => String(source.chat_id) === channel))
    .map((item) => inChannel(item, channel));
  const visible = filtered
    .filter((item) => !query || normalize([item.title, ...item.alternate_titles, ...item.genres,
      ...item.sources.map((source) => `${source.title} ${source.channel_title}`),
      item.tmdb ? item.tmdb.title : "", item.tmdb ? item.tmdb.original_title : ""].join(" ")).includes(query))
    .sort(sort);

  const grid = $("catalog-grid");
  grid.replaceChildren(...visible.map((item) => catalogCard(item, false)));

  // Añadidas recientemente (D-043): lo publicado hace menos tiempo, sin búsqueda y con los filtros
  const recent = filtered
    .slice()
    .sort((a, b) => b.updated_at - a.updated_at)
    .slice(0, RECENT_COUNT);
  $("catalog-recent").hidden = Boolean(query) || recent.length === 0;
  $("recent-row").replaceChildren(...recent.map((item) => catalogCard(item, true)));

  if (!catalogItems.length) {
    $("catalog-summary").textContent =
      "El catálogo está vacío. Añade canales en la pestaña «Canales»; se rellenará al sincronizarlos.";
  } else {
    const total = catalogItems.reduce((sum, item) => sum + item.total_size, 0);
    $("catalog-summary").textContent = `${plural(visible.length, "título", "títulos")} de ${formatNumber(catalogItems.length)} · ${formatSize(total)} en total`;
  }
}

async function loadCatalog() {
  try {
    const items = await api("/api/catalog");
    const json = JSON.stringify(items);
    if (json === lastCatalogJson) return;  // Sin cambios: no se rehacen las tarjetas
    lastCatalogJson = json;
    for (const item of items) item.sources = item.sources || [];
    catalogItems = items;
    renderCatalog();
  } catch (e) {
    $("catalog-summary").textContent = `No se pudo cargar el catálogo: ${e.message}`;
  }
}

$("catalog-search").addEventListener("input", renderCatalog);
$("catalog-kind").addEventListener("change", renderCatalog);
$("catalog-channel").addEventListener("change", renderCatalog);
$("catalog-sort").addEventListener("change", renderCatalog);

function episodeLabel(release) {
  const episode = String(release.episode).padStart(2, "0");
  const end = release.episode_end ? `-${String(release.episode_end).padStart(2, "0")}` : "";
  return `${release.season}x${episode}${end}`;
}

// Versiones de un episodio: "1080p · 1,2 GB" y su botón de descarga
// Calidad comprobada en el propio archivo (D-042): la versión con esa calidad; si no, la del nombre
function realRelease(release) {
  const probe = release.probe;
  return probe && probe.quality ? Object.assign({}, release, { quality: probe.quality, hdr: probe.hdr }) : release;
}

const isProbed = (release) => Boolean(release.probe && release.probe.quality);

function renderQuality(node, release) {
  const real = realRelease(release);
  const named = versionLabel(release);
  node.textContent = versionLabel(real);
  if (isProbed(release)) {
    node.title = `Calidad comprobada en el propio archivo${versionLabel(real) !== named ? ` (el nombre decía ${named})` : ""}`;
  } else {
    node.title = release.probe && release.probe.error ? `No se pudo comprobar: ${release.probe.error}`
      : "Calidad según el nombre o la ficha (sin comprobar)";
  }
}

// Etiqueta de versión y, en el mismo hueco, un ✓ si la calidad está comprobada o un botón «?» que la
// comprueba leyendo solo el principio del archivo
function qualityControls(release) {
  const label = el("strong", "quality-label");
  const mark = el("span", "probe-mark", "✓");
  const button = el("button", "probe secondary small", "?");
  const update = () => {
    renderQuality(label, release);
    mark.title = label.title;
    mark.hidden = !isProbed(release);
    button.hidden = isProbed(release);
    button.title = release.probe && release.probe.error
      ? `${label.title}. Pulsa para volver a intentarlo.`
      : "Comprobar la calidad real (lee solo el principio del archivo, sin descargarlo)";
  };
  button.addEventListener("click", async () => {
    button.disabled = true;
    button.textContent = "…";
    detailBusy++;
    try {
      release.probe = await api(`/api/releases/${release.chat_id}/${release.message_id}/probe`, { method: "POST" });
    } catch (e) {
      release.probe = { error: e.message };
    }
    detailBusy--;
    button.disabled = false;
    button.textContent = "?";
    update();
  });
  update();
  return [label, mark, button];
}

// Comprueba de una en una las versiones sin comprobar y después rehace la ficha (agrupa por calidad real)
function probeAllButton(releases, onDone) {
  const pending = releases.filter((release) => !release.probe);
  const button = el("button", "secondary small", "Comprobar calidades");
  button.title = "Lee el principio de cada archivo para saber su calidad real, sin descargarlo";
  button.hidden = pending.length === 0;
  button.addEventListener("click", async () => {
    button.disabled = true;
    detailBusy++;
    for (let i = 0; i < pending.length; i++) {
      button.textContent = `Comprobando ${i + 1} de ${pending.length}…`;
      try {
        pending[i].probe = await api(`/api/releases/${pending[i].chat_id}/${pending[i].message_id}/probe`, { method: "POST" });
      } catch (e) {
        pending[i].probe = { error: e.message };
      }
    }
    detailBusy--;
    onDone();
  });
  return button;
}

function versionsElement(releases) {
  const box = el("div", "versions");
  for (const release of releases) {
    const chip = el("span", "version");
    chip.append(...qualityControls(release), el("span", "", formatSize(release.size)), downloadButton(release, true));
    const parts = release.parts.length > 1 ? ` (${release.parts.length} partes)` : "";
    chip.title = `${release.name}${parts}`;
    box.append(chip);
  }
  return box;
}

// Tabla con su fila de cabecera. kind da nombre al diseño para móviles (ver style.css).
function table(headers, kind) {
  const node = el("table", kind);
  const head = el("tr", "head");
  for (const [text, cls] of headers) head.append(el("th", cls || "", text));
  node.append(head);
  return node;
}

// En pantallas estrechas, una tabla nunca ensancha la página: se desplaza dentro de su caja
function scrollBox(node) {
  const box = el("div", "table-scroll");
  box.append(node);
  return box;
}

// Calidad para mostrar de un vídeo de la biblioteca: "720p", "4K HDR"
const diskLabel = (video) => (video.quality ? qualityLabel(video.quality) + (video.hdr ? " HDR" : "") : "calidad desconocida");

// Episodios que ya están en la biblioteca (D-041): "temporada:episodio" -> calidad
function episodesOnDisk(item) {
  const episodes = new Map();
  for (const video of item.on_disk || []) {
    if (video.episode === null) continue;
    for (let episode = video.episode; episode <= (video.episode_end || video.episode); episode++) {
      episodes.set(`${video.season}:${episode}`, diskLabel(video));
    }
  }
  return episodes;
}

// Series: una fila por episodio con todas sus versiones; título y sinopsis de TMDB si los hay
function episodesTable(releases, onDisk) {
  const node = table([["Episodio"], ["Título"], ["Versiones"]], "episodes");
  const byEpisode = new Map();
  for (const release of releases) {
    const key = episodeLabel(release);
    byEpisode.set(key, [...(byEpisode.get(key) || []), release]);
  }
  for (const [label, versions] of byEpisode) {
    const row = el("tr");
    const titleCell = el("td");
    const title = versions.map((release) => release.episode_title).find(Boolean) || "";
    titleCell.append(el("div", "", title));
    const overview = versions.map((release) => release.episode_overview).find(Boolean);
    if (overview) {
      const text = el("div", "episode-overview", overview);
      text.title = overview;
      titleCell.append(text);
    }
    const stored = onDisk.get(`${versions[0].season}:${versions[0].episode}`);
    if (stored) titleCell.append(el("div", "on-disk", `✓ En tu biblioteca · ${stored}`));
    const cell = el("td");
    cell.append(versionsElement(versions));
    row.append(el("td", "episode", label), titleCell, cell);
    node.append(row);
  }
  return scrollBox(node);
}

// Botones para descargar una temporada entera en una versión: el primer archivo de cada episodio
// con esa versión (los archivos ya vienen ordenados de mejor a peor)
function seasonActions(releases, onProbed) {
  const byVersion = new Map();
  for (const release of releases) {
    const label = versionLabel(realRelease(release));
    const episodes = byVersion.get(label) || new Map();
    if (!episodes.has(episodeLabel(release))) episodes.set(episodeLabel(release), release);
    byVersion.set(label, episodes);
  }
  const box = el("div", "season-actions");
  box.append(el("span", "hint", "Temporada completa:"));
  for (const [label, episodes] of byVersion) {
    const chosen = [...episodes.values()];
    const size = chosen.reduce((sum, release) => sum + release.size, 0);
    // "Almacenar en 1080p (12 GB)"; sin calidad conocida, "Almacenar (calidad desconocida, 12 GB)"
    const text = label.startsWith("Calidad desconocida")
      ? `Almacenar (${label.toLowerCase()}, ${formatSize(size)})` : `Almacenar en ${label} (${formatSize(size)})`;
    const button = el("button", "secondary small", text);
    button.addEventListener("click", async () => {
      const pending = chosen.filter((release) => !activeDownload(release));
      if (!pending.length) return;
      const ok = await confirmDialog({
        title: "Almacenar la temporada",
        text: "Se pondrán en cola los episodios de esta versión que no estén ya descargados ni en la cola.",
        facts: [["Episodios", formatNumber(pending.length)],
          ["Tamaño", formatSize(pending.reduce((sum, release) => sum + release.size, 0))], ["Versión", label]],
        confirmText: "Descargar",
      });
      if (!ok) return;
      button.disabled = true;
      for (const release of pending) await enqueue(release);
      button.disabled = false;
    });
    box.append(button);
  }
  box.append(probeAllButton(releases, onProbed));
  return box;
}

// Películas y archivos sueltos: una fila por versión
// Lo que trae un pack de temporada (D-056, D-057): "Episodios 1 a 26", "12 episodios (1 a 14)" o, con
// varias temporadas, "Temporada 1: episodios 1 a 13 · Temporada 2: ..."
function packContents(release) {
  const bySeason = new Map();
  for (const [season, episode] of release.pack_episodes) bySeason.set(season, [...(bySeason.get(season) || []), episode]);
  const parts = [];
  for (const [season, numbers] of bySeason) {
    const first = Math.min(...numbers);
    const last = Math.max(...numbers);
    const range = numbers.length === 1 ? `episodio ${first}` : numbers.length === last - first + 1 ? `episodios ${first} a ${last}`
      : `${plural(numbers.length, "episodio", "episodios")} (del ${first} al ${last})`;
    parts.push(bySeason.size > 1 ? `Temporada ${season}: ${range}` : range.charAt(0).toUpperCase() + range.slice(1));
  }
  return parts.join(" · ") + (release.pack_listed ? " (según su índice)" : "");
}

function versionsTable(releases) {
  const node = table([["Versión"], ["Archivo"], ["Publicado"], ["Tamaño", "num"], [""]], "versions-table");
  for (const release of releases) {
    const row = el("tr");
    const name = el("td", "", release.name);
    name.title = release.parts.map((part) => part.file_name).join("\n");
    if (release.pack_episodes) name.append(el("div", "hint", packContents(release)));
    const parts = release.parts.length > 1 ? ` · ${release.parts.length} partes` : "";
    const action = el("td");
    action.append(downloadButton(release, false));
    const version = el("td", "version-cell");
    version.append(...qualityControls(release));
    row.append(version, name, el("td", "", formatDate(release.date).split(",")[0]),
      el("td", "num", formatSize(release.size) + parts), action);
    node.append(row);
  }
  return scrollBox(node);
}

// Ficha abierta: la obra (para los avisos de novedades), su ruta y su JSON (para saber si ha cambiado)
let currentDetail = null;
let detailRoute = null;
let detailJson = null;
let detailBusy = 0;               // Comprobando calidades: no se redibuja hasta que termine
let seriesQualityChoice = null;   // Calidad elegida en «Serie completa» (se conserva al redibujar)
let detailDownloads = "";         // Estado de las descargas de la obra abierta (si cambia, se redibuja)

async function loadDetail(chatId, anchorId) {
  currentDetail = null;  // Hasta que cargue, no es la ficha de ninguna obra
  detailRoute = { chatId, anchorId };
  detailJson = null;
  seriesQualityChoice = null;
  const container = $("detail-content");
  container.replaceChildren(el("p", "hint", "Cargando…"));
  let item;
  try {
    item = await api(`/api/catalog/${chatId}/${anchorId}`);
  } catch (e) {
    container.replaceChildren(el("p", "err", e.message));
    return;
  }
  renderDetail(item);
}

// Vuelve a pedir la ficha abierta y, si algo ha cambiado (descargas que terminan, episodios nuevos,
// calidades comprobadas...), la redibuja en su sitio: sin «Cargando…» ni saltos (D-045)
async function refreshDetail() {
  const route = detailRoute;
  if (!route || !currentDetail || currentRoute().view !== "detail") return;
  let item;
  try {
    item = await api(`/api/catalog/${route.chatId}/${route.anchorId}`);
  } catch (e) {
    return;
  }
  // Mientras tanto no ha cambiado de ficha ni se está usando algo que el redibujo estropearía
  const active = document.activeElement;
  const choosing = active && active.tagName === "SELECT" && $("detail-content").contains(active);
  if (route !== detailRoute || detailBusy || choosing || $("dialog").open) return;
  if (JSON.stringify(item) === detailJson) return;
  const container = $("detail-content");
  const scroll = window.scrollY;
  const details = container.querySelector("details");
  const open = details ? details.open : false;
  renderDetail(item);
  const newDetails = container.querySelector("details");
  if (newDetails) newDetails.open = open;
  window.scrollTo(0, scroll);
}

// Resalta un momento las filas de unos archivos (los que acaban de publicarse)
function flashReleases(messageIds) {
  for (const id of messageIds) {
    const button = document.querySelector(`#detail-content button[data-message="${id}"]`);
    const row = button && button.closest("tr");
    if (row) {
      row.classList.remove("flash");
      void row.offsetWidth;  // Reinicia la animación si ya estaba
      row.classList.add("flash");
      setTimeout(() => row.classList.remove("flash"), 3000);
    }
  }
}

function renderDetail(item) {
  item.sources = item.sources || [];
  currentDetail = item;
  detailJson = JSON.stringify(item);
  detailDownloads = detailDownloadState();
  const container = $("detail-content");
  const info = el("div");
  const title = el("h2", "", item.title);
  const badges = el("div", "badges");
  if (item.airing) badges.append(el("span", "badge airing", "En emisión"));
  for (const text of [KIND_LABEL[item.kind], item.year, ...item.qualities.map(qualityLabel), item.hdr ? "HDR" : null,
    ...item.languages, ...item.genres]) {
    if (text) badges.append(el("span", "badge", String(text)));
  }
  info.append(title, badges);
  if (item.sources.length > 1) info.append(sourcesBox(item));
  info.append(followControls(item));
  if (item.library) info.append(seriesBox(item));
  const tmdb = item.tmdb;
  if (tmdb && tmdb.original_title && normalize(tmdb.original_title) !== normalize(item.title)) {
    info.append(el("p", "hint", `Título original: ${tmdb.original_title}`));
  }
  if (item.alternate_titles.length) {
    info.append(el("p", "hint", `También: ${item.alternate_titles.join(" · ")}`));
  }
  // Sinopsis de TMDB; si no hay, la de la ficha de Telegram
  const synopsis = item.overview || item.synopsis;
  if (synopsis) info.append(el("p", "synopsis", synopsis));
  const links = el("div", "links");
  const ids = item.external_ids;
  if (ids && tmdb) links.append(externalLink(`https://www.themoviedb.org/${tmdb.type}/${ids.tmdb}`, "Ver en TMDB"));
  if (ids && ids.imdb) links.append(externalLink(`https://www.imdb.com/title/${ids.imdb}/`, "IMDb"));
  if (links.children.length) info.append(links);

  const parts = item.kind === "series"
    ? [plural(item.seasons, "temporada", "temporadas"), plural(item.episodes, "episodio", "episodios")]
    : [plural(item.release_count, "versión", "versiones")];
  parts.push(formatSize(item.total_size));
  info.append(el("p", "", parts.join(" · ")));
  const origin = [`Canal: ${item.channel_title}`];
  if (item.topics.length) origin.push(`Temas: ${item.topics.join(", ")}`);
  info.append(el("p", "hint", origin.join(" · ")));

  if (item.description) {
    const details = el("details");
    details.append(el("summary", "", "Ficha original"), el("div", "description", item.description));
    info.append(details);
  }

  const detail = el("div", "detail");
  detail.append(posterElement(item), info);

  const files = el("div", "files");
  const onDisk = episodesOnDisk(item);
  const reload = () => refreshDetail();
  if (item.kind === "movie" && (item.on_disk || []).length) {
    info.append(el("p", "on-disk", `✓ En tu biblioteca: ${item.on_disk.map(diskLabel).join(", ")}`));
  }
  if (item.kind === "series") {
    const bySeason = new Map();
    const loose = [];
    const multiSeason = [];  // Packs con varias temporadas («Serie Completa», D-057)
    for (const release of item.releases) {
      if (release.season !== null) bySeason.set(release.season, [...(bySeason.get(release.season) || []), release]);
      else if (release.season_pack) multiSeason.push(release);
      else loose.push(release);
    }
    if (multiSeason.length) {
      const seasons = new Set();
      for (const release of multiSeason) for (const pair of release.pack_episodes || []) seasons.add(pair[0]);
      files.append(el("h3", "", `Varias temporadas en un archivo · ${plural(seasons.size, "temporada", "temporadas")}`),
        versionsTable(multiSeason));
    }
    for (const [season, releases] of bySeason) {
      // Packs de temporada (D-056): la temporada (o parte) en un archivo, aparte de los episodios sueltos
      const packs = releases.filter((release) => release.season_pack);
      const episodes = releases.filter((release) => !release.season_pack);
      const numbers = new Set();
      for (const release of releases) {
        if (release.season_pack) {
          for (const pair of release.pack_episodes || []) numbers.add(pair[1]);
        } else {
          for (let episode = release.episode; episode <= (release.episode_end || release.episode); episode++) numbers.add(episode);
        }
      }
      const size = releases.reduce((sum, release) => sum + release.size, 0);
      const header = [`Temporada ${season}`];
      if (numbers.size) header.push(plural(numbers.size, "episodio", "episodios"));
      header.push(formatSize(size));
      files.append(el("h3", "", header.join(" · ")));
      if (packs.length) {
        const onDiskCount = [...onDisk.keys()].filter((key) => key.startsWith(`${season}:`)).length;
        const parts = new Set(packs.map((release) => JSON.stringify(release.pack_episodes))).size;
        files.append(el("p", "hint", parts > 1 ? "La temporada en varios archivos, cada uno con una parte:"
          : packs.length > 1 ? "La temporada en un archivo, en varias versiones:" : "La temporada en un archivo:"));
        if (onDiskCount) files.append(el("p", "on-disk", `✓ ${plural(onDiskCount, "episodio", "episodios")} de esta temporada en tu biblioteca`));
        files.append(versionsTable(packs));
      }
      if (episodes.length) files.append(seasonActions(episodes, reload), episodesTable(episodes, onDisk));
    }
    if (loose.length) files.append(el("h3", "", "Otros archivos"), versionsTable(loose));
  } else {
    const actions = el("div", "season-actions");
    actions.append(probeAllButton(item.releases, reload));
    files.append(el("h3", "", "Versiones"), actions, versionsTable(item.releases));
  }

  container.replaceChildren(detail, files);
  document.title = `${item.title} · Telegarrm`;
  updateDownloadButtons();
}

// La misma obra en otros canales o con otro nombre (D-048). Cada una tiene sus archivos, su numeración
// y su seguimiento; lo que se descarga de cualquiera va a la misma carpeta de la biblioteca.
function sourcesBox(item) {
  const box = el("div", "sources-box");
  const channels = new Set(item.sources.map((source) => source.chat_id)).size;
  box.append(el("p", "hint", channels > 1 ? `Esta obra está en ${channels} canales. Elige de cuál ver los archivos:`
    : `Esta obra tiene ${item.sources.length} fichas en el canal. Elige cuál ver:`));
  const list = el("nav", "sources");
  list.setAttribute("aria-label", "Dónde está esta obra");
  for (const source of item.sources) {
    const link = el("a", "source");
    link.href = `#/catalogo/${source.chat_id}/${source.anchor_id}`;
    if (source.current) link.setAttribute("aria-current", "page");
    const what = source.kind === "series"
      ? [plural(source.seasons, "temporada", "temporadas"), plural(source.episodes, "episodio", "episodios")]
      : [plural(source.release_count, "versión", "versiones")];
    if (source.qualities.length) what.push(source.qualities.map(qualityLabel).join(" · "));
    link.append(el("strong", "", source.channel_title), el("span", "source-title", source.title),
      el("span", "source-meta", what.join(" · ")));
    if (source.followed) link.append(el("span", "source-follow", "✓ Siguiendo"));
    list.append(link);
  }
  box.append(list);
  return box;
}

// "mensaje:estado" de las descargas de los archivos de la ficha abierta
function detailDownloadState() {
  if (!currentDetail) return "";
  return currentDetail.releases.map((release) => {
    const download = downloadsByKey.get(releaseKey(release.chat_id, release.message_id));
    return download ? `${release.message_id}:${download.status}` : "";
  }).filter(Boolean).join(",");
}

function qualitySelect(value, onChange) {
  const select = el("select");
  for (const [option, text] of MAX_QUALITY) {
    const node = el("option", "", text);
    node.value = option;
    select.append(node);
  }
  select.value = value;
  select.setAttribute("aria-label", "Calidad máxima");
  select.addEventListener("change", () => onChange(select));
  return select;
}

async function setFollowQuality(follow, select) {
  try {
    const updated = await api(`/api/follows/${follow.id}`, { method: "PUT", body: JSON.stringify({ max_quality: select.value }) });
    follow.max_quality = updated.max_quality;
  } catch (e) {
    toastError(e.message);
    select.value = follow.max_quality;
  }
}

function confirmUnfollow(title) {
  return confirmDialog({
    title: `Dejar de seguir «${title}»`,
    text: "No se descargará nada más de forma automática. Lo que ya tienes se queda en la biblioteca.",
    confirmText: "Dejar de seguir",
    danger: true,
  });
}

// Botón «Seguir» de la ficha, con la calidad máxima y lo que hace
function followControls(item) {
  const box = el("div", "follow-box");
  const series = item.kind === "series";
  const render = () => {
    const follow = item.follow;
    const button = el("button", follow ? "secondary small" : "small", follow ? "✓ Siguiendo" : "Seguir");
    if (follow) button.title = "Dejar de seguir";
    button.addEventListener("click", async () => {
      if (follow && !(await confirmUnfollow(item.title))) return;
      button.disabled = true;
      try {
        if (follow) {
          await api(`/api/follows/${follow.id}`, { method: "DELETE" });
          item.follow = null;
        } else {
          item.follow = await api("/api/follows", {
            method: "POST", body: JSON.stringify({ chat_id: item.chat_id, anchor_id: item.anchor_id, max_quality: "" }),
          });
        }
        lastCatalogJson = null;  // La marca «Siguiendo» del catálogo ha cambiado
      } catch (e) {
        toastError(e.message);
      }
      render();
    });
    box.replaceChildren(button);
    if (follow) box.append(qualitySelect(follow.max_quality, (select) => setFollowQuality(follow, select)));
    const what = series
      ? "los episodios nuevos se descargan solos y, si llega una versión mejor, sustituye a la que tengas."
      : "si se publica una versión nueva, se descarga sola; si ya la tienes, solo las mejores, que sustituyen a la anterior.";
    const text = follow ? `Desde el ${formatDay(follow.created_at)}, ${what}` : `Al seguirla, ${what}`;
    box.append(el("p", "hint", text));
  };
  render();
  return box;
}

// Serie completa (D-040): cuántos episodios se tienen y botón para descargar los que faltan, en la
// mejor versión de cada uno dentro de la calidad elegida
function seriesBox(item) {
  const library = item.library;
  const box = el("div", "series-box");
  if (library.owned >= library.episodes) {
    box.append(el("p", "hint ok", `✓ Tienes los ${plural(library.episodes, "episodio conocido", "episodios conocidos")} (descargados o en cola).`));
    return box;
  }
  const summary = library.owned
    ? `Tienes ${formatNumber(library.owned)} de ${plural(library.episodes, "episodio conocido", "episodios conocidos")} (descargados o en cola).`
    : `${plural(library.episodes, "episodio conocido", "episodios conocidos")}; no tienes ninguno.`;
  const button = el("button", "small", "");
  const select = qualitySelect(seriesQualityChoice !== null ? seriesQualityChoice : item.follow ? item.follow.max_quality : "",
    () => {
      seriesQualityChoice = select.value;
      update();
    });
  const update = () => {
    const missing = library.missing[select.value];
    button.disabled = !missing.episodes;
    if (!missing.episodes) {
      button.textContent = "Los que faltan solo están en más calidad";
      return;
    }
    const size = formatSize(missing.size);
    if (!library.owned) button.textContent = `Descargar la serie completa (${plural(missing.episodes, "episodio", "episodios")}, ${size})`;
    else if (missing.episodes === 1) button.textContent = `Descargar el episodio que falta (${size})`;
    else button.textContent = `Descargar los ${formatNumber(missing.episodes)} episodios que faltan (${size})`;
  };
  button.addEventListener("click", async () => {
    const missing = library.missing[select.value];
    const quality = select.value ? `La mejor versión de cada episodio, hasta ${select.value}`
      : "La mejor versión de cada episodio";
    const facts = [["Episodios", formatNumber(missing.episodes) +
      (missing.files !== missing.episodes ? ` (en ${plural(missing.files, "archivo", "archivos")})` : "")],
    ["Tamaño", formatSize(missing.size)], ["Calidad", quality]];
    if (library.owned) facts.push(["Ya tienes", `${formatNumber(library.owned)} de ${plural(library.episodes, "episodio", "episodios")}`]);
    let root;
    try {
      root = await chooseLibrary("series");
    } catch (e) {
      toastError(e.message);
      return;
    }
    if (root === null) return;
    facts.push(["Biblioteca", root]);
    const ok = await confirmDialog({
      title: library.owned ? "Descargar los episodios que faltan" : "Descargar la serie completa",
      text: `Se pondrán en cola de «${item.title}» los episodios que no tienes. Se descargan de uno en uno y, al terminar cada uno, pasa a la biblioteca.`,
      facts,
      confirmText: "Descargar",
    });
    if (!ok) return;
    button.disabled = true;
    try {
      await api(`/api/catalog/${item.chat_id}/${item.anchor_id}/download`, {
        method: "POST", body: JSON.stringify({ max_quality: select.value, library_root: root }),
      });
    } catch (e) {
      toastError(e.message);
    }
    await refreshDownloads();
    refreshDetail();  // Vuelve a contar lo que falta
  });
  update();
  box.append(el("p", "hint", summary), select, button);
  return box;
}

function externalLink(url, text) {
  const link = el("a", "", text);
  link.href = url;
  link.target = "_blank";
  link.rel = "noopener";
  return link;
}

// ---------------------------------------------------------------------------
// Descargas
// ---------------------------------------------------------------------------

const DOWNLOAD_STATUS = {
  queued: "En cola", downloading: "Descargando", importing: "Importando", completed: "En la biblioteca",
  failed: "Falló", cancelled: "Cancelada", replaced: "Sustituida", deleted: "Borrada",
};
const FINISHED = ["completed", "replaced", "deleted"];
const ACTIVE_STATUSES = ["queued", "downloading", "importing", "completed"];
const IN_PROGRESS = ["queued", "downloading", "importing"];

let downloadList = [];
let downloadsByKey = new Map();  // "chat:mensaje" de la primera parte -> descarga más reciente

const releaseKey = (chatId, messageId) => `${chatId}:${messageId}`;
const percent = (d) => (d.total_size > 0 ? Math.floor((100 * d.downloaded_size) / d.total_size) : 0);

function formatDuration(seconds) {
  if (!isFinite(seconds) || seconds <= 0) return "";
  const minutes = Math.ceil(seconds / 60);
  if (minutes < 60) return `${minutes} min`;
  return `${Math.floor(minutes / 60)} h ${minutes % 60} min`;
}

function activeDownload(release) {
  const download = downloadsByKey.get(releaseKey(release.chat_id, release.message_id));
  return download && ACTIVE_STATUSES.includes(download.status) ? download : null;
}

// Botón de descarga de un archivo lógico; su texto sigue el estado de la cola
function downloadButton(release, compact) {
  const button = el("button", compact ? "download" : "download wide", "");
  button.dataset.chat = release.chat_id;
  button.dataset.message = release.message_id;
  button.dataset.compact = compact ? "1" : "";
  button.addEventListener("click", async () => {
    const download = downloadsByKey.get(releaseKey(release.chat_id, release.message_id));
    button.disabled = true;
    if (download && download.status === "failed") await downloadAction(download.id, "retry", "POST");
    else await enqueue(release);
    applyButtonState(button);
  });
  applyButtonState(button);
  return button;
}

function applyButtonState(button) {
  const download = downloadsByKey.get(releaseKey(button.dataset.chat, button.dataset.message));
  const compact = button.dataset.compact === "1";
  let text = compact ? "Descargar" : "Almacenar en disco";
  let disabled = false;
  if (download && download.status === "queued") { text = "En cola"; disabled = true; }
  if (download && download.status === "downloading") { text = `Descargando ${percent(download)} %`; disabled = true; }
  if (download && download.status === "importing") {
    text = download.import_percent !== null && download.import_percent < 100 ? `Importando ${download.import_percent} %` : "Importando…";
    disabled = true;
  }
  if (download && download.status === "completed") { text = "En la biblioteca"; disabled = true; }
  if (download && download.status === "failed") text = "Reintentar";
  button.textContent = text;
  button.disabled = disabled;
  button.className = `download${compact ? "" : " wide"}${disabled ? " secondary" : ""}`;
  // Mientras descarga, el propio botón muestra el progreso
  button.style.background = download && download.status === "downloading"
    ? `linear-gradient(to right, var(--accent-soft) ${percent(download)}%, transparent ${percent(download)}%)`
    : "";
}

function updateDownloadButtons() {
  document.querySelectorAll("button[data-message]").forEach(applyButtonState);
}

async function enqueue(release) {
  try {
    const root = await chooseLibrary(currentDetail.kind);
    if (root === null) return;
    await api("/api/downloads", { method: "POST", body: JSON.stringify({
      chat_id: release.chat_id, message_id: release.message_id, library_root: root,
    }) });
  } catch (e) {
    toastError(e.message);
  }
  await refreshDownloads();
}

async function downloadAction(id, action, method) {
  try {
    await api(action ? `/api/downloads/${id}/${action}` : `/api/downloads/${id}`, { method });
  } catch (e) {
    toastError(e.message);
  }
  await refreshDownloads();
}

function downloadTitle(d) {
  // Un pack de temporada (D-056) tiene temporada y no episodio
  const episode = d.episode ? ` · ${episodeLabel(d)}` : d.kind === "series" && d.season ? ` · temporada ${d.season}` : "";
  return `${d.title}${episode}`;
}

function renderDownloads() {
  const list = $("download-list");
  list.replaceChildren();
  $("downloads-empty").hidden = downloadList.length > 0;
  $("downloads-note").hidden = downloadList.length === 0;

  for (const d of downloadList) {
    const item = el("li");
    const head = el("div", "download-head");
    const info = el("div");
    info.append(el("div", "download-title", downloadTitle(d)),
      el("div", "download-meta", `${versionLabel(d)} · ${d.name}`));
    const status = el("div", `status-${d.status}`, DOWNLOAD_STATUS[d.status] || d.status);
    head.append(info, status);
    item.append(head);

    // Mientras importa, la barra muestra la descompresión
    const importing = d.status === "importing";
    const shown = importing ? (d.import_percent === null ? 0 : d.import_percent) : percent(d);
    if (d.status !== "cancelled" && !FINISHED.includes(d.status)) {
      const bar = el("div", "progress");
      const fill = el("div");
      fill.style.width = `${shown}%`;
      bar.append(fill);
      item.append(bar);
    }
    const meta = [];
    if (importing) {
      meta.push(d.import_percent !== null && d.import_percent < 100 ? `Descomprimiendo: ${d.import_percent} %` : "Moviendo a la biblioteca…");
    } else if (!FINISHED.includes(d.status)) {
      meta.push(`${formatSize(d.downloaded_size)} de ${formatSize(d.total_size)} (${percent(d)} %)`);
    } else {
      meta.push(formatSize(d.total_size));
    }
    if (d.status === "downloading" && d.bytes_per_second > 0) {
      meta.push(`${SIZE_FORMAT.format(d.bytes_per_second / 1e6)} MB/s`);
      const left = formatDuration((d.total_size - d.downloaded_size) / d.bytes_per_second);
      if (left) meta.push(`quedan ${left}`);
    }
    meta.push(`añadida el ${formatDate(d.created_at)}${d.origin === "auto" ? " por el seguimiento" : ""}`);
    item.append(el("div", "download-meta", meta.join(" · ")));
    if (d.status === "replaced") item.append(el("div", "download-meta", "Sustituida por una versión mejor"));
    if (d.status === "deleted") item.append(el("div", "download-meta", "Ya no está en la biblioteca (se borró fuera de Telegarrm)"));
    else if (d.library_path) item.append(el("div", "download-meta", `📁 ${d.library_path}`));
    if (d.error) item.append(el("div", "err", d.error));

    const actions = el("div", "channel-actions");
    actions.style.marginTop = "0.5rem";
    const action = (text, cls, handler) => {
      const button = el("button", `${cls} small`, text);
      button.addEventListener("click", handler);
      actions.append(button);
    };
    if (IN_PROGRESS.includes(d.status)) {
      action("Cancelar", "danger", async () => {
        const ok = await confirmDialog({
          title: "Cancelar la descarga",
          text: `${downloadTitle(d)}: se borrará lo descargado hasta ahora.`,
          confirmText: "Cancelar la descarga",
          cancelText: "Seguir descargando",
          danger: true,
        });
        if (ok) downloadAction(d.id, "cancel", "POST");
      });
    }
    if (d.status === "failed" || d.status === "cancelled") action("Reintentar", "secondary", () => downloadAction(d.id, "retry", "POST"));
    if (["completed", "replaced", "deleted", "failed", "cancelled"].includes(d.status)) action("Quitar de la lista", "secondary", () => downloadAction(d.id, "", "DELETE"));
    if (actions.children.length) item.append(actions);
    list.append(item);
  }
}

async function refreshDownloads() {
  try {
    downloadList = await api("/api/downloads");
  } catch (e) {
    return;
  }
  downloadsByKey = new Map();
  for (const d of downloadList) {  // La lista viene de la más reciente a la más antigua
    const key = releaseKey(d.chat_id, d.message_id);
    if (!downloadsByKey.has(key)) downloadsByKey.set(key, d);
  }
  const active = downloadList.filter((d) => IN_PROGRESS.includes(d.status)).length;
  $("downloads-count").textContent = active;
  $("downloads-count").hidden = active === 0;
  if (currentRoute().view === "downloads") renderDownloads();
  updateDownloadButtons();
  // Si una descarga de la obra abierta cambia de estado (entra en cola, termina, falla...), la ficha se
  // redibuja: «En tu biblioteca», «Tienes X de Y episodios»...
  if (currentRoute().view === "detail" && currentDetail && detailDownloadState() !== detailDownloads) {
    detailDownloads = detailDownloadState();
    refreshDetail();
  }
}

// ---------------------------------------------------------------------------
// Seguimiento y actividad
// ---------------------------------------------------------------------------

// Icono y estilo de cada tipo de entrada del historial
const ACTIVITY_STYLE = {
  queued_episode: ["+", "queued"], queued_movie: ["+", "queued"], queued_upgrade: ["↑", "queued"],
  queued_repost: ["↻", "queued"],
  completed: ["✓", "done"], upgraded: ["↑", "done"], replaced: ["↻", "done"], failed: ["!", "failed"],
  follow: ["●", "user"], unfollow: ["○", "user"], deleted: ["×", "user"],
};

let activityEntries = [];
let activityExpanded = false;  // Con «Ver más» pulsado no se refresca (perdería las páginas cargadas)

function renderFollows(follows) {
  const list = $("follow-list");
  list.replaceChildren();
  $("follows-empty").hidden = follows.length > 0;
  for (const follow of follows) {
    const item = el("li");
    const info = el("div");
    const title = el(follow.found ? "a" : "span", "channel-title", follow.title);
    if (follow.found) title.href = `#/catalogo/${follow.chat_id}/${follow.anchor_id}`;
    const meta = [KIND_LABEL[follow.kind] || follow.kind];
    if (follow.year) meta.push(follow.year);
    if (follow.airing) meta.push("en emisión");
    meta.push(`desde el ${formatDay(follow.created_at)}`);
    if (!follow.found) meta.push("ya no está en el catálogo");
    info.append(title, el("div", "channel-meta", meta.join(" · ")));
    const actions = el("div", "channel-actions");
    const remove = el("button", "danger small", "Dejar de seguir");
    remove.addEventListener("click", async () => {
      if (!(await confirmUnfollow(follow.title))) return;
      try {
        await api(`/api/follows/${follow.id}`, { method: "DELETE" });
        lastCatalogJson = null;
      } catch (e) {
        toastError(e.message);
      }
      loadActivity();
    });
    actions.append(qualitySelect(follow.max_quality, (select) => setFollowQuality(follow, select)), remove);
    item.append(info, actions);
    list.append(item);
  }
}

function renderActivity() {
  const list = $("activity-list");
  list.replaceChildren();
  $("activity-empty").hidden = activityEntries.length > 0;
  for (const entry of activityEntries) {
    const [icon, cls] = ACTIVITY_STYLE[entry.type] || ["·", "user"];
    const item = el("li", `activity-${cls}`);
    const text = el("div", "", entry.message);
    const meta = el("div", "activity-meta", formatDate(entry.at));
    if (entry.item) {
      const link = el("a", "", "Ver ficha");
      link.href = `#/catalogo/${entry.item.chat_id}/${entry.item.anchor_id}`;
      meta.append(" · ", link);
    }
    item.append(el("span", "activity-icon", icon), text, meta);
    list.append(item);
  }
  // Páginas de 100 (ver /api/activity): si la última vino llena, puede haber más
  $("activity-more").hidden = activityEntries.length === 0 || activityEntries.length % 100 !== 0;
}

async function loadActivity() {
  try {
    const [follows, entries] = await Promise.all([api("/api/follows"), activityExpanded ? null : api("/api/activity")]);
    renderFollows(follows);
    if (entries) {
      activityEntries = entries;
      renderActivity();
    }
  } catch (e) {
    $("activity-empty").textContent = `No se pudo cargar la actividad: ${e.message}`;
    $("activity-empty").hidden = false;
  }
}

$("activity-more").addEventListener("click", async () => {
  const last = activityEntries[activityEntries.length - 1];
  try {
    const more = await api(`/api/activity?before=${last.id}`);
    activityExpanded = true;
    activityEntries = activityEntries.concat(more);
    renderActivity();
    if (more.length < 100) $("activity-more").hidden = true;
  } catch (e) {
    toastError(e.message);
  }
});

// ---------------------------------------------------------------------------
// Novedades y avisos emergentes (D-043)
// ---------------------------------------------------------------------------

let lastEventId = null;  // Última novedad vista (null hasta el primer sondeo: lo anterior no se avisa)

// Aviso en la esquina: no roba el foco, se cierra solo y se puede cerrar o seguir su acción
function showToast(title, text, actionText, onAction, kind) {
  const toast = el("div", kind ? `toast ${kind}` : "toast");
  toast.setAttribute("role", "status");
  const body = el("div", "toast-body");
  body.append(el("strong", "", title), el("p", "", text));
  const close = () => {
    clearTimeout(timer);
    toast.classList.add("leaving");
    setTimeout(() => toast.remove(), 200);
  };
  if (actionText) {
    const action = el("button", "small", actionText);
    action.addEventListener("click", () => {
      close();
      onAction();
    });
    body.append(action);
  }
  const closeButton = el("button", "toast-close", "×");
  closeButton.setAttribute("aria-label", "Cerrar aviso");
  closeButton.addEventListener("click", close);
  toast.append(body, closeButton);
  $("toasts").append(toast);
  let timer = setTimeout(close, TOAST_MS);
  // Mientras el ratón está encima no se cierra
  toast.addEventListener("mouseenter", () => clearTimeout(timer));
  toast.addEventListener("mouseleave", () => {
    timer = setTimeout(close, TOAST_MS / 3);
  });
}

// Aviso de error en la esquina (en lugar de los avisos del navegador)
function toastError(message) {
  showToast("No se ha podido completar", message, null, null, "error");
}

// Confirmación con el estilo de la página (D-044), en lugar de la del navegador: título, explicación y
// un resumen de lo que se va a hacer. Devuelve una promesa con true si se acepta. Esc o pulsar fuera cancela.
function confirmDialog({ title, text, facts = [], content = null, confirmText = "Aceptar", cancelText = "Cancelar", danger = false }) {
  const dialog = $("dialog");
  if (dialog.open) dialog.close("cancel");  // Uno cada vez: el anterior se da por cancelado
  $("dialog-title").textContent = title;
  const body = $("dialog-body");
  body.replaceChildren();
  if (text) body.append(el("p", "", text));
  if (facts.length) {
    const list = el("dl", "dialog-facts");
    for (const [key, value] of facts) list.append(el("dt", "", key), el("dd", "", value));
    body.append(list);
  }
  if (content) body.append(content);
  const ok = $("dialog-ok");
  ok.textContent = confirmText;
  ok.className = danger ? "danger-solid" : "";
  $("dialog-cancel").textContent = cancelText;
  dialog.returnValue = "";
  return new Promise((resolve) => {
    dialog.addEventListener("close", () => resolve(dialog.returnValue === "ok"), { once: true });
    dialog.showModal();
    // En lo que no tiene vuelta atrás, el foco empieza en «Cancelar»
    (danger ? $("dialog-cancel") : ok).focus();
  });
}

// Pulsar fuera del cuadro (en el fondo) es cancelar
$("dialog").addEventListener("click", (event) => {
  if (event.target === $("dialog")) $("dialog").close("cancel");
});

// "el 1x03 (720p)", "los episodios 1x03 y 1x04", "una versión 4K HDR"
function describeNews(event) {
  const label = (release) => (release.quality ? ` (${versionLabel(release)})` : "");
  const episodes = event.releases.filter((release) => release.episode !== null);
  if (episodes.length === 1) return `Acaba de publicarse el ${episodeLabel(episodes[0])}${label(episodes[0])}.`;
  if (episodes.length > 1 && episodes.length <= 4) {
    const labels = episodes.map(episodeLabel);
    return `Acaban de publicarse los episodios ${labels.slice(0, -1).join(", ")} y ${labels[labels.length - 1]}.`;
  }
  if (episodes.length > 4) return `Acaban de publicarse ${episodes.length} episodios.`;
  const packs = event.releases.filter((release) => release.season_pack);
  if (packs.length) {
    const seasons = [...new Set(packs.map((release) => release.season).filter((season) => season !== null))];
    if (!seasons.length) return "Acaba de publicarse la serie en un archivo.";
    return seasons.length === 1 ? `Acaba de publicarse la temporada ${seasons[0]} en un archivo${packs.length === 1 ? label(packs[0]) : ""}.`
      : `Acaban de publicarse las temporadas ${seasons.slice(0, -1).join(", ")} y ${seasons[seasons.length - 1]}.`;
  }
  if (event.releases.length === 1) {
    return event.releases[0].quality ? `Acaba de publicarse una versión ${versionLabel(event.releases[0])}.`
      : "Acaba de publicarse una versión nueva.";
  }
  return `Acaban de publicarse ${event.releases.length} versiones nuevas.`;
}

// Con cada sondeo del estado: si hay novedades de la obra abierta, se avisa
async function checkEvents(lastId) {
  if (lastEventId === null || lastId < lastEventId) {
    lastEventId = lastId;  // Primera vez o el servicio se ha reiniciado
    return;
  }
  if (lastId === lastEventId) return;
  const after = lastEventId;
  lastEventId = lastId;
  let events;
  try {
    events = await api(`/api/events?after=${after}`);
  } catch (e) {
    return;
  }
  const route = currentRoute();
  for (const event of events) {
    if (route.view !== "detail" || !currentDetail) continue;
    const source = currentDetail.sources.find((candidate) => candidate.chat_id === event.item.chat_id &&
      candidate.anchor_id === event.item.anchor_id);
    if (event.item.chat_id === currentDetail.chat_id && event.item.anchor_id === currentDetail.anchor_id) {
      await refreshDetail();  // Ya aparece en la ficha, resaltado un momento
      flashReleases(event.releases.map((release) => release.message_id));
      showToast(`Novedad en «${event.item.title}»`, `${describeNews(event)} Ya aparece en la ficha.`);
    } else if (source) {
      // La misma obra en otro canal (D-048)
      await refreshDetail();
      showToast(`Novedad en «${event.item.title}»`, `${describeNews(event)} En ${source.channel_title}.`, "Ver",
        () => { location.hash = `#/catalogo/${source.chat_id}/${source.anchor_id}`; });
    }
  }
  if (events.length && route.view === "catalog") loadCatalog();
}

// ---------------------------------------------------------------------------
// Ajustes
// ---------------------------------------------------------------------------

const PATH_FIELDS = ["download_dir", "movies_dir", "series_dir"];

function extraDirRow(path) {
  const row = el("div", "field");
  const input = el("input");
  input.value = path;
  input.placeholder = "/srv/media/otra-biblioteca";
  input.spellcheck = false;
  input.setAttribute("aria-label", "Ruta de biblioteca adicional");
  const remove = el("button", "secondary small", "Quitar biblioteca");
  remove.type = "button";
  remove.addEventListener("click", () => row.remove());
  row.append(input, remove);
  return row;
}

for (const kind of ["movies", "series"]) {
  $(`add-${kind}-dir`).addEventListener("click", () => $(`extra-${kind}-dirs`).append(extraDirRow("")));
}

async function chooseLibrary(kind) {
  const settings = await api("/api/settings");
  const field = kind === "series" ? "series" : "movies";
  const roots = [settings[`${field}_dir`], ...settings[`extra_${field}_dirs`]].filter(Boolean);
  if (!roots.length) throw new Error("Define una biblioteca para este contenido en Ajustes.");
  if (roots.length === 1) return roots[0];
  const label = el("label", "", "Biblioteca de destino");
  const select = el("select");
  for (const root of roots) {
    const option = el("option", "", root);
    option.value = root;
    select.append(option);
  }
  label.append(select);
  const ok = await confirmDialog({ title: "Elegir biblioteca", content: label, confirmText: "Continuar" });
  return ok ? select.value : null;
}

function setFieldStatus(field, text, cls) {
  const node = $(`status-${field}`);
  node.textContent = text || "";
  node.className = `field-status ${cls || ""}`;
}

function renderSettings(data) {
  for (const field of PATH_FIELDS) $(`set-${field}`).value = data[field] || "";
  for (const kind of ["movies", "series"]) {
    $(`extra-${kind}-dirs`).replaceChildren(...data[`extra_${kind}_dirs`].map(extraDirRow));
    setFieldStatus(`extra_${kind}_dirs`, "");
  }
  $("set-download_dir").placeholder = `${data.default_download_dir} (predeterminado)`;
  $("set-min_free_gb").value = Math.round(data.min_free_bytes / 1e9);
  $("set-keep_replaced").checked = data.keep_replaced;

  for (const field of PATH_FIELDS) {
    const check = data.checks[field];
    if (!check) setFieldStatus(field, "Sin definir: la importación no llevará nada aquí hasta que la elijas.", "hint");
    else if (check.ok) setFieldStatus(field, `✓ Se puede escribir · ${formatSize(check.free_bytes)} libres`, "ok");
    else setFieldStatus(field, check.error, "err");
  }
  setFieldStatus("min_free_gb", "");

  const fs = $("settings-filesystem");
  fs.hidden = data.same_filesystem === null;
  fs.className = data.same_filesystem ? "hint ok" : "hint warn";
  fs.textContent = data.same_filesystem
    ? "✓ Llevar lo descargado del búfer a la biblioteca será instantáneo (un simple renombrado)."
    : "⚠ El búfer y las bibliotecas no comparten disco (o están en carpetas autorizadas por separado en el servicio): cada archivo se copiará y se escribirá dos veces. Ponlos bajo una misma carpeta, como /srv/media.";

  $("settings-warning").textContent = data.warning || "";
  $("settings-warning").hidden = !data.warning;
  $("restart-notice").hidden = !data.restart_required;
}

// ---------------------------------------------------------------------------
// Biblioteca (D-052): lo que hay en disco, con borrado controlado
// ---------------------------------------------------------------------------

let libraryData = null;
const libraryOpen = new Map();  // "tipo/carpeta" desplegada -> sus archivos (null mientras cargan)

const libraryKey = (kind, work) => JSON.stringify([kind, work.library_root, work.folder]);
const episodeCode = (file) => `${file.season}x${String(file.episode).padStart(2, "0")}` +
  (file.episode_end ? `-${String(file.episode_end).padStart(2, "0")}` : "");

async function loadLibrary() {
  try {
    libraryData = await api("/api/library");
  } catch (e) {
    $("library-summary").textContent = `No se pudo leer la biblioteca: ${e.message}`;
    return;
  }
  renderLibrary();
}

function libraryWorkMeta(kind, work) {
  const parts = [];
  if (work.year) parts.push(work.year);
  if (kind === "series") {
    const episodes = work.seasons.reduce((sum, season) => sum + season.episodes, 0);
    parts.push(plural(work.seasons.length, "temporada", "temporadas"), plural(episodes, "episodio", "episodios"));
  } else {
    parts.push(plural(work.videos, "vídeo", "vídeos"));
  }
  parts.push(formatSize(work.size));
  return parts.join(" · ");
}

function renderLibrary() {
  if (!libraryData) return;
  const query = normalize($("library-search").value.trim());
  const matches = (work) => !query || normalize(`${work.folder} ${work.item ? work.item.title : ""}`).includes(query);
  let total = 0;
  for (const [kind, listId, works, roots] of [["series", "library-series", libraryData.series, libraryData.series_roots],
    ["movie", "library-movies", libraryData.movies, libraryData.movies_roots]]) {
    total += works.reduce((sum, work) => sum + work.size, 0);
    const list = $(listId);
    const visible = works.filter(matches);
    if (!roots.length) {
      list.replaceChildren(el("li", "hint", "Sin carpeta: defínela en Ajustes."));
      continue;
    }
    if (!visible.length) {
      list.replaceChildren(el("li", "hint", works.length ? "Nada coincide con la búsqueda." : "Bibliotecas vacías."));
      continue;
    }
    list.replaceChildren(...visible.map((work) => libraryWorkElement(kind, work)));
  }
  $("library-summary").textContent = `${plural(libraryData.series.length, "serie", "series")} y ` +
    `${plural(libraryData.movies.length, "película", "películas")} · ${formatSize(total)}`;
}

function libraryWorkElement(kind, work) {
  const li = el("li", "library-work");
  const head = el("div", "library-head");
  const info = el("div", "library-info");
  info.append(el("div", "library-title", work.folder), el("div", "hint", libraryWorkMeta(kind, work)),
    el("div", "hint", work.library_root));
  const actions = el("div", "library-actions");
  if (work.item) {
    const link = el("a", "", "Ficha");
    link.href = `#/catalogo/${work.item.chat_id}/${work.item.anchor_id}`;
    actions.append(link);
  }
  const key = libraryKey(kind, work);
  const toggle = el("button", "secondary small", libraryOpen.has(key) ? "Ocultar archivos" : "Archivos");
  toggle.setAttribute("aria-expanded", libraryOpen.has(key) ? "true" : "false");
  toggle.addEventListener("click", async () => {
    if (libraryOpen.has(key)) {
      libraryOpen.delete(key);
      renderLibrary();
      return;
    }
    libraryOpen.set(key, null);
    renderLibrary();
    try {
      const data = await api(`/api/library/files?kind=${kind}&folder=${encodeURIComponent(work.folder)}&library_root=${encodeURIComponent(work.library_root)}`);
      libraryOpen.set(key, data.files);
    } catch (e) {
      libraryOpen.delete(key);
      toastError(e.message);
    }
    renderLibrary();
  });
  const remove = el("button", "danger small", kind === "series" ? "Borrar serie" : "Borrar película");
  remove.addEventListener("click", () => deleteFromLibrary(kind, work, [""], {
    title: `Borrar «${work.folder}»`,
    text: `Se borra la carpeta entera de la biblioteca${kind === "series" ? ", con todas sus temporadas" : ""}.`,
    facts: [["Archivos", formatNumber(work.files)], ["Tamaño", formatSize(work.size)]],
  }));
  actions.append(toggle, remove);
  head.append(info, actions);
  li.append(head);
  if (libraryOpen.has(key)) li.append(libraryFilesElement(kind, work, libraryOpen.get(key)));
  return li;
}

// Archivos de una obra, por temporadas (series) o en una lista (películas)
function libraryFilesElement(kind, work, files) {
  const box = el("div", "library-files");
  if (files === null) {
    box.append(el("p", "hint", "Cargando…"));
    return box;
  }
  const groups = new Map();  // Temporada (o "otros") -> archivos
  for (const file of files) {
    const group = kind === "series" && file.season !== null ? file.season : "otros";
    groups.set(group, [...(groups.get(group) || []), file]);
  }
  const ordered = [...groups.keys()].sort((a, b) => (a === "otros") - (b === "otros") || a - b);
  for (const group of ordered) {
    const groupFiles = groups.get(group);
    const size = groupFiles.reduce((sum, file) => sum + file.size, 0);
    if (kind === "series") {
      const header = el("div", "library-season");
      const name = group === "otros" ? "Otros archivos" : `Temporada ${group}`;
      const episodes = new Set(groupFiles.filter((file) => file.video && file.episode).map(episodeCode)).size;
      header.append(el("strong", "", name), el("span", "hint",
        (group === "otros" ? plural(groupFiles.length, "archivo", "archivos") : plural(episodes, "episodio", "episodios")) +
        ` · ${formatSize(size)}`));
      const removeGroup = el("button", "danger small", group === "otros" ? "Borrar estos" : "Borrar temporada");
      removeGroup.addEventListener("click", () => deleteFromLibrary(kind, work, groupFiles.map((file) => file.path), {
        title: `Borrar ${group === "otros" ? "otros archivos" : `la temporada ${group}`} de «${work.folder}»`,
        text: "Se borran sus archivos de la biblioteca (vídeos y subtítulos).",
        facts: [["Archivos", formatNumber(groupFiles.length)], ["Tamaño", formatSize(size)]],
      }));
      header.append(removeGroup);
      box.append(header);
    }
    const list = el("ul", "library-file-list");
    for (const file of groupFiles) {
      const row = el("li", "library-file");
      const name = file.path.split("/").pop();
      const label = [file.episode ? episodeCode(file) : null, file.quality ? qualityLabel(file.quality) : null,
        formatSize(file.size)].filter(Boolean).join(" · ");
      const text = el("div", "library-file-text");
      text.append(el("span", file.video ? "" : "hint", name), el("span", "hint", label));
      const removeFile = el("button", "secondary small", "Borrar");
      removeFile.setAttribute("aria-label", `Borrar ${name}`);
      removeFile.addEventListener("click", () => deleteFromLibrary(kind, work, [file.path], {
        title: `Borrar ${file.video ? "este vídeo" : "este archivo"}`,
        text: name,
        facts: [["Tamaño", formatSize(file.size)]],
      }));
      row.append(text, removeFile);
      list.append(row);
    }
    box.append(list);
  }
  return box;
}

// Confirma y borra (D-052). Lo que la aplicación descargó y ya no está pasa a «Borrada».
async function deleteFromLibrary(kind, work, paths, { title, text, facts }) {
  const notes = ["No se puede deshacer: no va a ninguna papelera."];
  if (work.item && work.item.followed) {
    notes.push("La sigues: lo que se publique a partir de ahora se seguirá descargando. Puedes dejar de seguirla en su ficha.");
  }
  const ok = await confirmDialog({
    title, text: `${text} ${notes.join(" ")}`, facts, confirmText: "Borrar", danger: true,
  });
  if (!ok) return;
  try {
    const result = await api("/api/library/delete", {
      method: "POST", body: JSON.stringify({ kind, folder: work.folder, paths, library_root: work.library_root }),
    });
    const extra = result.downloads ? ` ${plural(result.downloads, "descarga pasa", "descargas pasan")} a «Borrada».` : "";
    showToast("Borrado de la biblioteca",
      `${plural(result.files, "archivo", "archivos")}, ${formatSize(result.bytes)} liberados.${extra}`);
  } catch (e) {
    toastError(e.message);
  }
  if (paths.length === 1 && paths[0] === "") libraryOpen.delete(libraryKey(kind, work));
  else if (libraryOpen.has(libraryKey(kind, work))) {
    try {
      const data = await api(`/api/library/files?kind=${kind}&folder=${encodeURIComponent(work.folder)}&library_root=${encodeURIComponent(work.library_root)}`);
      libraryOpen.set(libraryKey(kind, work), data.files);
    } catch (e) {
      libraryOpen.delete(libraryKey(kind, work));  // Ya no queda nada en la carpeta
    }
  }
  await loadLibrary();
  refreshDownloads();
}

$("library-search").addEventListener("input", renderLibrary);

// Revisar la biblioteca (D-051): lo borrado o movido a mano
$("library-scan").addEventListener("click", async () => {
  const button = $("library-scan");
  const status = $("library-scan-status");
  button.disabled = true;
  status.className = "field-status";
  status.replaceChildren(el("span", "", "Revisando…"));
  try {
    const result = await api("/api/library/scan", { method: "POST" });
    const parts = [`${plural(result.checked, "descarga revisada", "descargas revisadas")}.`];
    if (result.moved) parts.push(`${plural(result.moved, "estaba", "estaban")} en otra carpeta y ya ${result.moved === 1 ? "está apuntada" : "están apuntadas"}.`);
    parts.push(result.missing.length
      ? `${plural(result.missing.length, "ya no está", "ya no están")} en la biblioteca:`
      : "No falta nada.");
    status.className = "field-status ok";
    status.replaceChildren(el("p", "", parts.join(" ")));
    if (result.missing.length) {
      const list = el("ul", "scan-missing");
      for (const missing of result.missing.slice(0, 20)) list.append(el("li", "", missing.description));
      if (result.missing.length > 20) list.append(el("li", "", `y ${formatNumber(result.missing.length - 20)} más`));
      status.append(list);
    }
    await refreshDownloads();
    loadLibrary();
  } catch (e) {
    status.className = "field-status err";
    status.replaceChildren(el("span", "", `No se pudo revisar: ${e.message}`));
  } finally {
    button.disabled = false;
  }
});

async function loadSettings() {
  try {
    renderSettings(await api("/api/settings"));
  } catch (e) {
    $("settings-warning").textContent = `No se pudieron cargar los ajustes: ${e.message}`;
    $("settings-warning").hidden = false;
  }
}

$("settings-form").addEventListener("submit", async (event) => {
  event.preventDefault();
  const message = $("settings-message");
  const button = $("settings-save");
  const body = { min_free_gb: Number($("set-min_free_gb").value), keep_replaced: $("set-keep_replaced").checked };
  for (const field of PATH_FIELDS) body[field] = $(`set-${field}`).value.trim();
  for (const kind of ["movies", "series"]) {
    body[`extra_${kind}_dirs`] = Array.from($(`extra-${kind}-dirs`).querySelectorAll("input"), (input) => input.value.trim());
  }

  button.disabled = true;
  message.hidden = true;
  try {
    const res = await fetch("/api/settings", {
      method: "PUT", headers: { "Content-Type": "application/json" }, body: JSON.stringify(body),
    });
    const data = await res.json().catch(() => ({}));
    if (!res.ok) {
      for (const [field, error] of Object.entries(data.fields || {})) setFieldStatus(field, error, "err");
      throw new Error(data.error || `Error HTTP ${res.status}`);
    }
    renderSettings(data);
    message.textContent = "Ajustes guardados.";
    message.className = "error-box ok";
  } catch (e) {
    message.textContent = e.message;
    message.className = "error-box err";
  } finally {
    message.hidden = false;
    button.disabled = false;
  }
});

$("restart-button").addEventListener("click", async () => {
  const button = $("restart-button");
  button.disabled = true;
  button.textContent = "Reiniciando…";
  try {
    await api("/api/restart", { method: "POST" });
  } catch (e) {
    // Si el servidor se cierra antes de responder, también vale
  }
  // Esperar a que el servicio vuelva (systemd lo arranca de nuevo en unos segundos)
  for (let attempt = 0; attempt < 60; attempt++) {
    await new Promise((resolve) => setTimeout(resolve, 1000));
    try {
      await api("/api/status");
      break;
    } catch (e) {
      // Aún no ha vuelto
    }
  }
  button.disabled = false;
  button.textContent = "Reiniciar ahora";
  loadSettings();
});

// ---------------------------------------------------------------------------
// Inicio de sesión
// ---------------------------------------------------------------------------

let currentAuthState = null;

function renderAuthForm(state, telegram) {
  const step = AUTH_STEPS[state];
  $("auth-section").hidden = !step;
  if (!step || state === currentAuthState) return;  // No borrar lo que se está escribiendo

  $("auth-text").textContent = step.text;
  $("auth-label").textContent = step.label;
  const input = $("auth-input");
  input.value = "";
  input.type = step.type;
  input.placeholder = step.placeholder;
  if (step.inputmode) input.setAttribute("inputmode", step.inputmode);
  else input.removeAttribute("inputmode");

  const hint = telegram.password_hint;
  $("auth-hint").hidden = !(state === "authorizationStateWaitPassword" && hint);
  $("auth-hint").textContent = hint ? `Pista: ${hint}` : "";
  showError("auth-error", "");
}

$("auth-form").addEventListener("submit", async (event) => {
  event.preventDefault();
  const step = AUTH_STEPS[currentAuthState];
  if (!step) return;

  const button = $("auth-submit");
  button.disabled = true;
  showError("auth-error", "");
  try {
    const raw = $("auth-input").value;
    // La contraseña se envía tal cual: puede empezar o acabar en espacio
    const value = step.type === "password" ? raw : raw.trim();
    await api(step.endpoint, { method: "POST", body: JSON.stringify({ [step.field]: value }) });
  } catch (e) {
    showError("auth-error", translateError(e.message));
  } finally {
    button.disabled = false;
    refresh();
  }
});

// ---------------------------------------------------------------------------
// Canales vigilados
// ---------------------------------------------------------------------------

let lastChannelsJson = null;
let chatsLoaded = false;

function channelMeta(channel) {
  const parts = [`${formatNumber(channel.message_count)} mensajes`, `${formatNumber(channel.file_count)} archivos`];
  if (channel.syncing) parts.push("Sincronizando…");
  else if (!channel.history_complete) parts.push("Historial pendiente");
  if (channel.last_sync_at) parts.push(`Última sincronización: ${formatDate(channel.last_sync_at)}`);
  return parts.join(" · ");
}

function renderChannels(channels) {
  const json = JSON.stringify(channels);
  if (json === lastChannelsJson) return;  // Evita rehacer la lista (y los botones) sin cambios
  lastChannelsJson = json;

  $("channels-empty").hidden = channels.length > 0;
  const list = $("channel-list");
  list.replaceChildren();
  for (const channel of channels) {
    const item = el("li");
    const info = el("div");
    info.append(el("div", "channel-title", channel.title || `Chat ${channel.id}`),
      el("div", "channel-meta", channelMeta(channel)));

    const actions = el("div", "channel-actions");
    const sync = el("button", "secondary small", "Sincronizar");
    sync.disabled = channel.syncing;
    sync.addEventListener("click", () => syncChannel(channel.id, sync));
    const remove = el("button", "danger small", "Quitar");
    remove.addEventListener("click", () => removeChannel(channel));
    actions.append(sync, remove);

    item.append(info, actions);
    list.append(item);
  }
}

async function loadChats() {
  const select = $("chat-select");
  try {
    const chats = await api("/api/telegram/chats");
    select.replaceChildren();
    const placeholder = new Option("Elige un canal o grupo…", "");
    placeholder.disabled = true;
    placeholder.selected = true;
    select.append(placeholder);

    for (const [type, label] of CHAT_GROUPS) {
      const group = document.createElement("optgroup");
      group.label = label;
      chats
        .filter((chat) => chat.type === type && !chat.watched)
        .sort((a, b) => a.title.localeCompare(b.title, "es", { sensitivity: "base" }))
        .forEach((chat) => group.append(new Option(chat.title, chat.id)));
      if (group.children.length) select.append(group);
    }
    select.disabled = false;
    $("add-submit").disabled = false;
  } catch (e) {
    chatsLoaded = false;  // Se reintenta la próxima vez que se abra la pestaña
    select.replaceChildren(new Option("No se pudieron cargar los chats", ""));
    showError("add-error", e.message);
  }
}

async function refreshChannels() {
  try {
    renderChannels(await api("/api/channels"));
  } catch (e) {
    // El siguiente sondeo lo reintentará
  }
}

async function syncChannel(id, button) {
  button.disabled = true;
  try {
    await api(`/api/channels/${id}/sync`, { method: "POST" });
  } catch (e) {
    toastError(e.message);
  }
  refreshChannels();
}

async function removeChannel(channel) {
  const ok = await confirmDialog({
    title: `Dejar de vigilar «${channel.title}»`,
    text: "Se borrarán los mensajes que Telegarrm tiene guardados de este canal (no los de Telegram) y sus obras saldrán del catálogo. Lo descargado se queda en la biblioteca.",
    confirmText: "Dejar de vigilar",
    danger: true,
  });
  if (!ok) return;
  try {
    await api(`/api/channels/${channel.id}`, { method: "DELETE" });
  } catch (e) {
    toastError(e.message);
  }
  lastCatalogJson = null;  // El catálogo ha cambiado
  await refreshChannels();
  loadChats();
}

$("add-form").addEventListener("submit", async (event) => {
  event.preventDefault();
  const select = $("chat-select");
  if (!select.value) return;

  const button = $("add-submit");
  button.disabled = true;
  showError("add-error", "");
  try {
    // Los chat_id de TDLib caben de sobra en un número de JavaScript (< 2^53)
    await api("/api/channels", { method: "POST", body: JSON.stringify({ chat_id: Number(select.value) }) });
    await refreshChannels();
    await loadChats();
  } catch (e) {
    showError("add-error", e.message);
  } finally {
    button.disabled = false;
  }
});

// ---------------------------------------------------------------------------
// Sondeo del estado
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Acceso a la web (D-053)
// ---------------------------------------------------------------------------

let authenticated = false;
let authConfigured = true;

function showLogin(message) {
  authenticated = false;
  $("login-intro").textContent = authConfigured
    ? "Escribe la contraseña de Telegarrm."
    : "Aún no hay contraseña. Créala con el código de un solo uso que hay en el servidor. Con Docker, en la carpeta del compose: «docker compose exec telegarrm cat db/codigo-acceso.txt». Sin Docker, en el archivo db/codigo-acceso.txt de la carpeta de Telegarrm.";
  $("entrar").textContent = authConfigured ? "Entrar" : "Crear la contraseña";
  $("login-code-field").hidden = authConfigured;
  $("login-repeat-field").hidden = authConfigured;
  $("login-code").required = !authConfigured;
  $("login-repeat").required = !authConfigured;
  $("login-password").autocomplete = authConfigured ? "current-password" : "new-password";
  $("login-submit").textContent = authConfigured ? "Entrar" : "Crear y entrar";
  const box = $("login-message");
  box.hidden = !message;
  box.textContent = message || "";
  showRoute();
  $(authConfigured ? "login-password" : "login-code").focus();
}

function sessionLost() {
  if (authenticated) showLogin("La sesión ha caducado o se ha cerrado. Vuelve a entrar.");
}

async function checkAuth() {
  try {
    const status = await api("/api/auth/status");
    authConfigured = status.configured;
    authenticated = status.authenticated;
  } catch (e) {
    setStatus("st-service", "Sin respuesta del servidor", "err");
    showLogin("No se pudo contactar con Telegarrm. ¿Está en marcha?");
    return;
  }
  if (authenticated) {
    showRoute();
    refresh();
  } else {
    showLogin();
  }
}

$("login-form").addEventListener("submit", async (event) => {
  event.preventDefault();
  const password = $("login-password").value;
  const box = $("login-message");
  if (!authConfigured && password !== $("login-repeat").value) {
    box.hidden = false;
    box.textContent = "Las dos contraseñas no coinciden.";
    return;
  }
  $("login-submit").disabled = true;
  try {
    if (authConfigured) {
      await api("/api/auth/login", { method: "POST", body: JSON.stringify({ password }) });
    } else {
      await api("/api/auth/setup", { method: "POST", body: JSON.stringify({ code: $("login-code").value, password }) });
    }
    for (const id of ["login-password", "login-repeat", "login-code"]) $(id).value = "";
    authenticated = true;
    authConfigured = true;
    box.hidden = true;
    routeShown = false;
    showRoute();
    refresh();
  } catch (e) {
    box.hidden = false;
    box.textContent = e.message;
    $("login-password").select();
  } finally {
    $("login-submit").disabled = false;
  }
});

$("logout").addEventListener("click", async (event) => {
  event.preventDefault();
  try {
    await api("/api/auth/logout", { method: "POST" });
  } catch (e) {
    // Se sale igualmente: la página se recarga sin datos
  }
  location.hash = "#/catalogo";
  location.reload();
});

$("password-form").addEventListener("submit", async (event) => {
  event.preventDefault();
  const message = $("password-message");
  const password = $("pw-new").value;
  if (password !== $("pw-repeat").value) {
    message.className = "field-status err";
    message.textContent = "Las dos contraseñas nuevas no coinciden.";
    return;
  }
  $("pw-submit").disabled = true;
  try {
    await api("/api/auth/password", {
      method: "POST", body: JSON.stringify({ current: $("pw-current").value, password }),
    });
    for (const id of ["pw-current", "pw-new", "pw-repeat"]) $(id).value = "";
    message.className = "field-status ok";
    message.textContent = "Contraseña cambiada. Las sesiones de otros navegadores se han cerrado.";
  } catch (e) {
    message.className = "field-status err";
    message.textContent = e.message;
  } finally {
    $("pw-submit").disabled = false;
  }
});

async function refresh() {
  if (!authenticated) return;
  let data;
  try {
    data = await api("/api/status");
  } catch (e) {
    setStatus("st-service", "Sin respuesta del servidor", "err");
    if (!routeShown) showRoute();
    return;
  }
  $("version").textContent = `v${data.version}`;
  setStatus("st-service", "En marcha", "ok");
  const dbOk = data.database && data.database.status === "ok";
  setStatus("st-db", dbOk ? "Conectada" : "Error", dbOk ? "ok" : "err");

  const tg = data.telegram || {};
  const conn = CONNECTION[tg.connection_state] || [tg.connection_state || "—", ""];
  setStatus("st-connection", conn[0], conn[1]);
  const auth = AUTH_STATUS[tg.authorization_state] || [tg.authorization_state || "—", "warn"];
  setStatus("st-auth", auth[0], auth[1]);

  renderAuthForm(tg.authorization_state, tg);
  currentAuthState = tg.authorization_state;

  const ready = tg.authorization_state === "authorizationStateReady";
  if (ready !== telegramReady || !routeShown) {
    telegramReady = ready;
    showRoute();  // Al iniciar o perder la sesión cambia lo que se puede ver
  }
  if (ready && currentRoute().view === "channels") refreshChannels();
  if (ready) refreshDownloads();
  if (data.events) checkEvents(data.events.last_id);
}

checkAuth();
setInterval(refresh, STATUS_POLL_MS);
setInterval(() => {
  if (!authenticated) return;
  if (telegramReady && currentRoute().view === "catalog") loadCatalog();
  if (telegramReady && currentRoute().view === "activity") loadActivity();
}, CATALOG_POLL_MS);
// La ficha abierta, por si cambia algo que no avisa (ej. un archivo borrado a mano de la biblioteca)
setInterval(() => {
  if (authenticated && telegramReady && currentRoute().view === "detail") refreshDetail();
}, DETAIL_POLL_MS);
