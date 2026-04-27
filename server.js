const fs = require("fs");
const http = require("http");
const path = require("path");
const { URL } = require("url");

const PORT = Number(process.env.PORT) || 3000;
const DATA_FILE = path.join(__dirname, "pokemon.csv");
const PUBLIC_DIR = path.join(__dirname, "public");

function parseCsvLine(line) {
  const columns = line.split(",");

  if (columns.length < 13) {
    return null;
  }

  return {
    number: Number(columns[0]),
    name: columns[1],
    type1: columns[2],
    type2: columns[3] || "",
    total: Number(columns[4]),
    hp: Number(columns[5]),
    attack: Number(columns[6]),
    defense: Number(columns[7]),
    spAttack: Number(columns[8]),
    spDefense: Number(columns[9]),
    speed: Number(columns[10]),
    generation: Number(columns[11]),
    legendary: (columns[12] || "").trim()
  };
}

function loadPokemon() {
  const raw = fs.readFileSync(DATA_FILE, "utf8");
  const lines = raw.split(/\r?\n/).filter(Boolean);

  return lines.slice(1).map(parseCsvLine).filter(Boolean);
}

const pokemonList = loadPokemon();
const typeOptions = [...new Set(
  pokemonList.flatMap((pokemon) => [pokemon.type1, pokemon.type2]).filter(Boolean)
)].sort((left, right) => left.localeCompare(right));

function sendJson(response, statusCode, payload) {
  response.writeHead(statusCode, {
    "Content-Type": "application/json; charset=utf-8",
    "Cache-Control": "no-store"
  });
  response.end(JSON.stringify(payload));
}

function sendFile(response, filePath) {
  const extension = path.extname(filePath).toLowerCase();
  const contentTypes = {
    ".html": "text/html; charset=utf-8",
    ".css": "text/css; charset=utf-8",
    ".js": "application/javascript; charset=utf-8",
    ".json": "application/json; charset=utf-8"
  };

  fs.readFile(filePath, (error, content) => {
    if (error) {
      sendJson(response, 404, { error: "Resource not found." });
      return;
    }

    response.writeHead(200, {
      "Content-Type": contentTypes[extension] || "application/octet-stream"
    });
    response.end(content);
  });
}

function handleApi(requestUrl, response) {
  if (requestUrl.pathname === "/api/types") {
    sendJson(response, 200, { types: typeOptions });
    return true;
  }

  if (requestUrl.pathname === "/api/pokemon") {
    const requestedType = (requestUrl.searchParams.get("type") || "").trim();

    if (!requestedType) {
      sendJson(response, 400, { error: "A Pokemon type is required." });
      return true;
    }

    const normalizedType = requestedType.toLowerCase();
    const matches = pokemonList.filter((pokemon) => {
      return (
        pokemon.type1.toLowerCase() === normalizedType ||
        pokemon.type2.toLowerCase() === normalizedType
      );
    });

    sendJson(response, 200, {
      query: requestedType,
      count: matches.length,
      results: matches
    });
    return true;
  }

  return false;
}

function createServer() {
  return http.createServer((request, response) => {
    const requestUrl = new URL(request.url, `http://${request.headers.host || "localhost"}`);

    if (handleApi(requestUrl, response)) {
      return;
    }

    const requestedPath = requestUrl.pathname === "/" ? "/index.html" : requestUrl.pathname;
    const safePath = path.normalize(requestedPath).replace(/^(\.\.[/\\])+/, "");
    const filePath = path.join(PUBLIC_DIR, safePath);

    if (!filePath.startsWith(PUBLIC_DIR)) {
      sendJson(response, 403, { error: "Forbidden." });
      return;
    }

    sendFile(response, filePath);
  });
}

if (require.main === module) {
  const server = createServer();

  server.listen(PORT, () => {
    console.log(`Pokemon web app running on http://localhost:${PORT}`);
  });
}

module.exports = {
  createServer,
  loadPokemon,
  pokemonList,
  typeOptions
};
