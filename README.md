# CP Topic Analyzer

A C++ tool that analyzes a Codeforces user's submission history and computes topic-wise accuracy.

This project helps competitive programmers identify strengths and weak areas across problem tags such as DP, Graphs, Greedy, Math, etc., using real submission data.

---

## Why this project exists

Ratings alone do not explain why a competitive programmer is stuck.

This tool provides:
- Topic-wise attempt counts
- Topic-wise accepted solution counts
- Accuracy percentage per topic

The goal is data-driven practice instead of guesswork.

---

## What it does

Given a Codeforces handle, the program:
- Fetches all submissions using the Codeforces API
- Groups problems by their tags
- Computes attempts, accepted solutions, and accuracy per tag
- Exports results as JSON
- Displays results using a minimal HTML + JavaScript interface

---

## Sample Output (JSON)

{
  "tag": "greedy",
  "attempts": 557,
  "accepted": 123,
  "accuracy": 22.08
}

---

## How to run

Compile the program:
g++ src/main.cpp -o analyzer -lcurl

Run the analyzer:
./analyzer

Serve the UI:
python3 -m http.server

Open this URL in your browser:
http://localhost:8000/ui/index.html

---

## Author

Built by Vasu Singh as a practical exercise in API integration, data aggregation, and clean system design using C++.
