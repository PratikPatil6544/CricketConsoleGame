IAV Cricket Tournament – C++ Console Game

Welcome to the IAV Cricket Simulator!

Matches are simulated with random runs per ball. The team with the higher total score wins each match.
Points system:
- 1 match win = 2 points
- A tie gives both teams 1 point
- If two teams are level on points, the team with the higher total score qualifies for the final

The tournament schedule is random so that each team plays the same number of matches.

Setup Order:
1. Number of teams (2–20)
2. Players per team (1–11)
3. Number of overs (1–50)
4. Team names and player names (cannot be blank)

Menu Options:
- Show Scoreboard – Match results, points table, and top players.
- Show Teams and Players – Lists all teams and their players.
- Play Next Match – Available during league phase.
- Play Final Match – After league matches complete.
- Restart Tournament – After the final match.
- Simulate Remaining Matches – Visible only during league phase.
- Exit – Ends the program.

Randomness:
- Runs per ball are random; results may vary each run.

Quick Start with CMake:

Prerequisites:
- Git
- C++17 compatible compiler
- CMake 3.15+
- Google Test (for unit tests)

Steps:
1. Clone the repository:
   git clone 
   cd CricketConsoleGame
2. Build:
   mkdir build
   cd build
   cmake ..
   make
3. Run the game:
   ./CricketTournamentSimulator
4. Run unit tests:
   ./runTests

Project Structure:

CricketConsoleGame/
├── CMakeLists.txt
├── include/
│   ├── FinalMatch.hpp
│   ├── Logger.hpp
│   ├── Match.hpp
│   ├── MatchFactory.hpp
│   ├── NormalMatch.hpp
│   ├── Player.hpp
│   ├── Team.hpp
│   ├── TournamentManager.hpp
│   └── Utils.hpp
├── src/
│   ├── main.cpp
│   ├── Team.cpp
│   ├── TournamentManager.cpp
│   └── Utils.cpp
└── tests/
    ├── CMakeLists.txt
    ├── MatchTest.cpp
    ├── PlayerTest.cpp
    ├── SingletoneLoggerTest.cpp
    ├── TeamTest.cpp
    ├── TournamentManagerTest.cpp
    ├── UtilsTest.cpp
    └── mock/
        ├── MockMatch.hpp
        ├── MockMatchFactory.hpp
        └── MockPlayer.hpp

Logging:
- Uses singleton Logger to track setup, matches, finals, and menu actions.

Notes:
- Matches are console-simulated; no real cricket engine.
- All interactions are via terminal.
- Modify number of teams, players, and overs for each tournament.
