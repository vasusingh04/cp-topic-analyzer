# CP Topic Analyzer

A C++ tool that analyzes a Codeforces user's submission history and computes topic-wise performance statistics.

## What it does
- Fetches all submissions of a given Codeforces handle using the official Codeforces API
- Groups problems by tags (DP, Graphs, Math, etc.)
- Computes:
  - Total attempts per topic
  - Accepted solutions per topic
  - Accuracy percentage per topic
- Exports results as structured JSON
- Displays the analysis via a minimal HTML + JavaScript frontend

## Tech Stack
- **C++** (libcurl, nlohmann/json) — backend data fetching & processing
- **HTML + Vanilla JavaScript** — frontend visualization
- **Python HTTP Server** — local static serving

## How it works
1. C++ backend calls the Codeforces API and processes submissions
2. Topic-wise statistics are generated and written to `results.json`
3. Frontend reads `results.json` and renders a table in the browser

## How to run
```bash
./analyzer
python3 -m http.server
