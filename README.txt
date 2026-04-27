Pokemon Project Web Conversion
==============================

1. INTRODUCTION

This project has been converted from a terminal-based C client/server
program into a website that runs on a live HTTP server. The application
still keeps the same core functionality:

- Search Pokemon by type from `pokemon.csv`
- Display the current session's search results
- Export the current search results to a CSV file
- Track exported filenames for the active browser session

The data source remains the original CSV file included in the project.

2. HOW TO RUN

This version uses Node.js and does not require any external packages.

1. Open a terminal in the project folder.
2. Start the server:

   `npm start`

3. Open a browser and visit:

   `http://localhost:3000`

If you deploy the project to a hosting platform, the server will also
respect the `PORT` environment variable.

3. PROJECT STRUCTURE

- `server.js`
  Runs the HTTP server, serves the frontend, loads `pokemon.csv`, and
  exposes the API endpoints for type search.
- `public/index.html`
  Main website markup.
- `public/styles.css`
  Frontend styling and responsive layout.
- `public/app.js`
  Browser-side logic for searching, rendering session results, and CSV
  export.
- `pokemon.csv`
  Original Pokemon dataset used by the app.

4. API ENDPOINTS

- `GET /api/types`
  Returns the list of available Pokemon types.
- `GET /api/pokemon?type=Fire`
  Returns Pokemon matching the requested type.

5. LEGACY C FILES

The original C source files are still present in the repository for
reference, but the live website is now driven by the Node server and
browser frontend.

