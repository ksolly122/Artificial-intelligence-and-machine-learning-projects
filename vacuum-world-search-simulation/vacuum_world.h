#ifndef VACUUMWORLD_H
#define VACUUMWORLD_H

#include <vector>
#include <string>
#include <iostream>
#include <unordered_set>
#include <unordered_map>  // Include this for unordered_map

class State {
public:
    int row, col, dirt;

    State(int r, int c, int d);
    State();
    bool operator!=(const State& other) const;
    bool operator==(const State& other) const;

    // Hashing function
    struct Hash {
        size_t operator()(const State& s) const;
    };
};

class VacuumWorld {
public:
    VacuumWorld(int rows, int cols);
    bool loadGridFromFile(const std::string& filename);
    void startCleaning();  // Changed from clean() to startCleaning() to match implementation
    void printGrid() const;
    void printInitialPositions() const;

private:
    int rows, cols;
    int vacuumRow, vacuumCol;
    int garbageRow, garbageCol;
    int startRow, startCol, endRow, endCol;  // Added for path tracking
    std::vector<std::vector<int>> grid;  // Grid holding dirt levels or 0 for clean
    std::vector<std::vector<char>> charGrid;  // Grid holding character representations

    std::vector<State> getNeighbors(const State& state) const;
    int heuristic(const State& a, const State& b) const;
    void recordAction(const std::string& action);
    void reconstructPath(const std::unordered_map<State, State, State::Hash>& cameFrom, const State& current) const;
    void writeOutputToFile(const std::string& filename) const;
};

#endif // VACUUMWORLD_H
