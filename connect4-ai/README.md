# Connect 4 AI

## Overview
This C++ project implements a Connect 4 game with AI decision making. It evaluates board positions, scores winning opportunities, and can run both human versus AI and AI versus AI gameplay.

## What It Does
- Implements the full Connect 4 game board and rules
- Scores board states based on threats and opportunities
- Supports AI move selection
- Includes sample output files for match results

## Skills Demonstrated
- C++
- Game state evaluation
- Heuristic scoring
- Decision making in AI
- Search and strategy logic

## Files
- `connect4.cpp`
- `connect4.h`
- `main.cpp`
- `ai_vs_ai_results.txt`
- `human_vs_ai_results.txt`

## Compile
```bash
g++ -std=c++11 main.cpp connect4.cpp -o connect4
```
