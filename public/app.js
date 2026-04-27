const searchForm = document.querySelector("#search-form");
const typeSelect = document.querySelector("#type-select");
const statusMessage = document.querySelector("#status-message");
const resultSummary = document.querySelector("#result-summary");
const resultsBody = document.querySelector("#results-body");
const saveButton = document.querySelector("#save-button");
const savedFilesList = document.querySelector("#saved-files");
const rootStyles = document.documentElement.style;

let currentResults = [];
let savedFiles = [];
let lastQuery = "";
let apiBaseUrl = "";
let queuedSearchCount = 0;
let typeCycleTimer = null;
let typeCycleIndex = 0;

const TYPE_THEMES = {
  Bug: { bg: "#edf8d8", bgSoft: "#d9efb0", bgAccent: "#bddf79", text: "#30451d", muted: "#587045", strong: "#7fa53a", strong2: "#a5c94d", highlight: "#dff39d" },
  Dark: { bg: "#e4e1e9", bgSoft: "#cfc9d8", bgAccent: "#aca3b8", text: "#262233", muted: "#5d566f", strong: "#4a415c", strong2: "#6e6485", highlight: "#c7bddb" },
  Dragon: { bg: "#ebe7ff", bgSoft: "#d8cfff", bgAccent: "#bca8ff", text: "#2f2662", muted: "#65589b", strong: "#6e58cf", strong2: "#8e76eb", highlight: "#d8cbff" },
  Electric: { bg: "#fff9d9", bgSoft: "#fff0a6", bgAccent: "#ffe066", text: "#5a4700", muted: "#8a6f10", strong: "#d4aa00", strong2: "#f0c227", highlight: "#fff3a8" },
  Fairy: { bg: "#fff0fa", bgSoft: "#ffd7ef", bgAccent: "#ffb9e2", text: "#5f3353", muted: "#9b5d89", strong: "#d978b9", strong2: "#f29dd1", highlight: "#ffd8ef" },
  Fighting: { bg: "#fde9e4", bgSoft: "#f8c9b8", bgAccent: "#ef9c7f", text: "#5b2e24", muted: "#8e5144", strong: "#c9654a", strong2: "#ea886b", highlight: "#f7d1c3" },
  Fire: { bg: "#fff0e2", bgSoft: "#ffd2a8", bgAccent: "#ffab5c", text: "#5e3012", muted: "#915631", strong: "#eb7d32", strong2: "#ff9d4d", highlight: "#ffd4ad" },
  Flying: { bg: "#eef5ff", bgSoft: "#d5e6ff", bgAccent: "#aac8ff", text: "#28415e", muted: "#5c7ea7", strong: "#6b9ad9", strong2: "#8ab5ef", highlight: "#d9e9ff" },
  Ghost: { bg: "#efeafd", bgSoft: "#d6cbf3", bgAccent: "#b7a3e5", text: "#362a57", muted: "#67578e", strong: "#7660b5", strong2: "#9b84dc", highlight: "#dcd2f7" },
  Grass: { bg: "#ecfae7", bgSoft: "#d2efc2", bgAccent: "#a4dc8b", text: "#1f4827", muted: "#4f7a56", strong: "#5ea85f", strong2: "#7ccf7d", highlight: "#d6f3c8" },
  Ground: { bg: "#f7efe0", bgSoft: "#e7d3b0", bgAccent: "#d0ae75", text: "#4d3d24", muted: "#7a6648", strong: "#b58b4a", strong2: "#d7a764", highlight: "#efddb9" },
  Ice: { bg: "#e9fcff", bgSoft: "#cef5ff", bgAccent: "#9ce8f7", text: "#1b4d57", muted: "#4e7c88", strong: "#5ecde3", strong2: "#83e2f2", highlight: "#caf7ff" },
  Normal: { bg: "#f5f5f5", bgSoft: "#e3e3e3", bgAccent: "#cacaca", text: "#3f3f3f", muted: "#717171", strong: "#969696", strong2: "#b5b5b5", highlight: "#ececec" },
  Poison: { bg: "#f6ebff", bgSoft: "#e1c7f4", bgAccent: "#c593e6", text: "#47235e", muted: "#784d91", strong: "#9d59c4", strong2: "#ba79de", highlight: "#e7d0f6" },
  Psychic: { bg: "#ffeaf1", bgSoft: "#ffc4d8", bgAccent: "#ff93b6", text: "#61253c", muted: "#a44c73", strong: "#de5d91", strong2: "#f58ab0", highlight: "#ffd0e0" },
  Rock: { bg: "#f4f0df", bgSoft: "#e0d5ab", bgAccent: "#c8b16a", text: "#514725", muted: "#80724a", strong: "#a89146", strong2: "#ccb162", highlight: "#ece1b9" },
  Steel: { bg: "#eef4f8", bgSoft: "#d5e0e8", bgAccent: "#aebdc9", text: "#344553", muted: "#657887", strong: "#7891a3", strong2: "#97afbf", highlight: "#dae5ec" },
  Water: { bg: "#e9f5ff", bgSoft: "#cfe8ff", bgAccent: "#9dcfff", text: "#183f68", muted: "#4d78a3", strong: "#4f90d8", strong2: "#73b0f1", highlight: "#d4ebff" }
};

function getPokemonKey(pokemon) {
  return `${pokemon.number}:${pokemon.name}`;
}

function applyThemeForType(typeName) {
  const theme = TYPE_THEMES[typeName];

  if (!theme) {
    return;
  }

  rootStyles.setProperty("--bg", theme.bg);
  rootStyles.setProperty("--bg-soft", theme.bgSoft);
  rootStyles.setProperty("--bg-accent", theme.bgAccent);
  rootStyles.setProperty("--text", theme.text);
  rootStyles.setProperty("--muted", theme.muted);
  rootStyles.setProperty("--muted-strong", theme.muted);
  rootStyles.setProperty("--strong", theme.strong);
  rootStyles.setProperty("--strong-2", theme.strong2);
  rootStyles.setProperty("--strong-alt", theme.strong2);
  rootStyles.setProperty("--highlight", theme.highlight);
  rootStyles.setProperty("--highlight-soft", `${theme.highlight}66`);
}

function startTypeCycle(types) {
  const themedTypes = types.filter((type) => TYPE_THEMES[type]);

  if (!themedTypes.length) {
    return;
  }

  clearInterval(typeCycleTimer);
  applyThemeForType(themedTypes[typeCycleIndex % themedTypes.length]);

  typeCycleTimer = window.setInterval(() => {
    typeCycleIndex = (typeCycleIndex + 1) % themedTypes.length;
    applyThemeForType(themedTypes[typeCycleIndex]);
  }, 4200);
}

function focusTypeTheme(typeName) {
  if (!TYPE_THEMES[typeName]) {
    return;
  }

  applyThemeForType(typeName);
}

function escapeHtml(value) {
  return String(value)
    .replaceAll("&", "&amp;")
    .replaceAll("<", "&lt;")
    .replaceAll(">", "&gt;")
    .replaceAll('"', "&quot;")
    .replaceAll("'", "&#39;");
}

function renderEmptyState(message) {
  resultsBody.innerHTML = `
    <tr>
      <td colspan="13" class="empty-cell">${escapeHtml(message)}</td>
    </tr>
  `;
}

function renderResults(results) {
  if (!results.length) {
    renderEmptyState("No Pokemon found for that type.");
    return;
  }

  resultsBody.innerHTML = results.map((pokemon) => `
    <tr>
      <td>${pokemon.number}</td>
      <td>${escapeHtml(pokemon.name)}</td>
      <td>${escapeHtml(pokemon.type1)}</td>
      <td>${escapeHtml(pokemon.type2 || "-")}</td>
      <td>${pokemon.total}</td>
      <td>${pokemon.hp}</td>
      <td>${pokemon.attack}</td>
      <td>${pokemon.defense}</td>
      <td>${pokemon.spAttack}</td>
      <td>${pokemon.spDefense}</td>
      <td>${pokemon.speed}</td>
      <td>${pokemon.generation}</td>
      <td>${escapeHtml(pokemon.legendary)}</td>
    </tr>
  `).join("");
}

function renderSavedFiles() {
  if (!savedFiles.length) {
    savedFilesList.innerHTML = "<li>No files exported yet.</li>";
    return;
  }

  savedFilesList.innerHTML = savedFiles.map((fileName) => `<li>${escapeHtml(fileName)}</li>`).join("");
}

function buildCsv(results) {
  const header = [
    "#",
    "Name",
    "Type 1",
    "Type 2",
    "Total",
    "HP",
    "Attack",
    "Defense",
    "Sp. Atk",
    "Sp. Def",
    "Speed",
    "Generation",
    "Legendary"
  ];

  const rows = results.map((pokemon) => [
    pokemon.number,
    pokemon.name,
    pokemon.type1,
    pokemon.type2 || "",
    pokemon.total,
    pokemon.hp,
    pokemon.attack,
    pokemon.defense,
    pokemon.spAttack,
    pokemon.spDefense,
    pokemon.speed,
    pokemon.generation,
    pokemon.legendary
  ]);

  return [header, ...rows]
    .map((row) => row.map((value) => `"${String(value).replaceAll('"', '""')}"`).join(","))
    .join("\n");
}

function getApiBaseCandidates() {
  const candidates = [];

  if (window.location.protocol !== "file:") {
    candidates.push(window.location.origin);
  }

  candidates.push("http://localhost:3000");
  candidates.push("http://127.0.0.1:3000");

  return [...new Set(candidates)];
}

async function detectApiBase() {
  const candidates = getApiBaseCandidates();

  for (const candidate of candidates) {
    try {
      const response = await fetch(`${candidate}/api/types`, {
        headers: { Accept: "application/json" }
      });

      if (!response.ok) {
        continue;
      }

      const payload = await response.json();
      if (Array.isArray(payload.types)) {
        apiBaseUrl = candidate;
        return payload;
      }
    } catch (error) {
      continue;
    }
  }

  throw new Error(
    "Could not reach the Pokemon API. Start the Node server with 'npm start' and open http://localhost:3000."
  );
}

async function apiFetch(path) {
  if (!apiBaseUrl) {
    await detectApiBase();
  }

  const response = await fetch(`${apiBaseUrl}${path}`, {
    headers: { Accept: "application/json" }
  });
  const payload = await response.json();

  if (!response.ok) {
    throw new Error(payload.error || "Request failed.");
  }

  return payload;
}

async function loadTypes() {
  try {
    const payload = await detectApiBase();

    typeSelect.innerHTML = [
      '<option value="">Choose a type</option>',
      ...payload.types.map((type) => `<option value="${escapeHtml(type)}">${escapeHtml(type)}</option>`)
    ].join("");
    startTypeCycle(payload.types);
    statusMessage.textContent = `Loaded ${payload.types.length} types. Choose a type and run a search.`;
  } catch (error) {
    typeSelect.innerHTML = '<option value="">Unavailable</option>';
    statusMessage.textContent = error.message;
  }
}

typeSelect.addEventListener("change", () => {
  focusTypeTheme(typeSelect.value.trim());
});

searchForm.addEventListener("submit", async (event) => {
  event.preventDefault();
  const selectedType = typeSelect.value.trim();

  if (!selectedType) {
    statusMessage.textContent = "Select a Pokemon type first.";
    return;
  }

  statusMessage.textContent = `Searching for ${selectedType} Pokemon...`;
  saveButton.disabled = true;
  focusTypeTheme(selectedType);

  try {
    const payload = await apiFetch(`/api/pokemon?type=${encodeURIComponent(selectedType)}`);
    const existingKeys = new Set(currentResults.map(getPokemonKey));
    const uniqueNewResults = payload.results.filter((pokemon) => !existingKeys.has(getPokemonKey(pokemon)));
    const duplicateCount = payload.results.length - uniqueNewResults.length;

    currentResults = [...currentResults, ...uniqueNewResults];
    lastQuery = payload.query;
    queuedSearchCount += 1;
    renderResults(currentResults);
    resultSummary.textContent = `${currentResults.length} Pokemon queued for export across this session. Last search: "${payload.query}" (${payload.count} matches).`;
    statusMessage.textContent = uniqueNewResults.length
      ? duplicateCount
        ? `Added ${uniqueNewResults.length} new Pokemon from type "${payload.query}" and skipped ${duplicateCount} duplicates already in the queue.`
        : `Added ${uniqueNewResults.length} Pokemon from type "${payload.query}" to the pending export.`
      : payload.results.length
        ? `All ${payload.results.length} Pokemon from type "${payload.query}" were already in the pending export.`
        : "Search completed with no matches.";
    saveButton.disabled = currentResults.length === 0;
  } catch (error) {
    renderResults(currentResults);
    resultSummary.textContent = currentResults.length
      ? `${currentResults.length} Pokemon are still queued for export.`
      : "No search results available.";
    statusMessage.textContent = error.message;
    saveButton.disabled = currentResults.length === 0;
  }
});

saveButton.addEventListener("click", () => {
  if (!currentResults.length) {
    return;
  }

  const safeType = (lastQuery || "pokemon").toLowerCase().replace(/[^a-z0-9]+/g, "-");
  const fileName = queuedSearchCount > 1
    ? "multi-type-results.csv"
    : `${safeType || "pokemon"}-results.csv`;
  const csv = buildCsv(currentResults);
  const blob = new Blob([csv], { type: "text/csv;charset=utf-8" });
  const link = document.createElement("a");

  link.href = URL.createObjectURL(blob);
  link.download = fileName;
  document.body.appendChild(link);
  link.click();
  link.remove();
  URL.revokeObjectURL(link.href);

  savedFiles = [...savedFiles, fileName];
  renderSavedFiles();
  statusMessage.textContent = `Exported ${currentResults.length} Pokemon to ${fileName}.`;
  currentResults = [];
  lastQuery = "";
  queuedSearchCount = 0;
  renderEmptyState("Run a type search to build a new export set.");
  resultSummary.textContent = "Export complete. No pending Pokemon are queued right now.";
  saveButton.disabled = true;
});

renderSavedFiles();
renderEmptyState("Run a type search to populate the session results.");
loadTypes();
