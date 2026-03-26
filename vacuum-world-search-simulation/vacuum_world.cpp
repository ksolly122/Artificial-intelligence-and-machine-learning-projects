#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <queue>
#include <unordered_map>
#include <unordered_set>
#include <algorithm>
#include <string>
#include <cmath>

// Ensure State and StateHash are properly defined
class State {
public:
    int row, col, dirt;
    
    // Existing constructor
    State(int r, int c, int d) : row(r), col(c), dirt(d) {}

    // Default constructor
    State() : row(0), col(0), dirt(0) {}

    // Equality operator (for unordered_set and other comparisons)
    bool operator==(const State& other) const {
        return row == other.row && col == other.col && dirt == other.dirt;
    }

    // Inequality operator (already present)
    bool operator!=(const State& other) const {
        return row != other.row || col != other.col || dirt != other.dirt;
    }

    // Hashing function for unordered_set or unordered_map
    struct Hash {
        size_t operator()(const State& s) const {
            return std::hash<int>()(s.row) ^ (std::hash<int>()(s.col) << 1) ^ (std::hash<int>()(s.dirt) << 2);
        }
    };
};

class VacuumWorld {
public:
    VacuumWorld(int rows, int cols); // Constructor to initialize grid size
    bool loadGridFromFile(const std::string& filename); // Method to load grid from file
    void startCleaning();

private:
    int vacuumRow = -1, vacuumCol = -1;
    int garbageRow = -1, garbageCol = -1;
    int startRow, startCol, endRow, endCol;
    std::vector<std::vector<int>> grid;
    std::vector<std::vector<char>> charGrid; // Used for displaying grid with characters
    std::vector<std::string> actions; // To record actions

    // Functions
    std::vector<State> getNeighbors(const State& current) const;
    int heuristic(const State& a, const State& b) const;
    void recordAction(const std::string& action);
    void reconstructPath(const std::unordered_map<State, State, State::Hash>& cameFrom, const State& current) const;
    void writeOutputToFile(const std::string& filename) const;
};

// Constructor definition: initializes grid size
VacuumWorld::VacuumWorld(int rows, int cols) : charGrid(rows, std::vector<char>(cols, ' ')) {
    grid.resize(rows, std::vector<int>(cols, 0)); // Initialize grid with zeros
}

// Method to load grid from a file
bool VacuumWorld::loadGridFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error: Could not open file " << filename << std::endl;
        return false;
    }

    grid.clear();
    charGrid.clear();
    std::string line;
    int rowIndex = 0;
    while (std::getline(file, line)) {
        std::vector<int> row;
        std::vector<char> charRow;
        std::istringstream ss(line);
        std::string cell;
        int colIndex = 0;
        while (std::getline(ss, cell, ',')) {
            if (cell == "O") {
                row.push_back(-1); // Obstacle
                charRow.push_back('O');
            } else if (cell == "V") {
                row.push_back(0); // Vacuum starting position
                charRow.push_back('V');
                vacuumRow = rowIndex;
                vacuumCol = colIndex;
            } else if (cell == "G") {
                row.push_back(0); // Garbage position
                charRow.push_back('G');
                garbageRow = rowIndex;
                garbageCol = colIndex;
            } else if (cell[0] == 'D') {
                row.push_back(std::stoi(cell.substr(1))); // Dirt value
                charRow.push_back('D');
            } else if (cell == "C") {
                row.push_back(-1); // Cat (Obstacle)
                charRow.push_back('C');
            } else {
                std::cerr << "Unknown cell type in CSV file: " << cell << std::endl;
                return false;
            }
            colIndex++;
        }
        grid.push_back(row);
        charGrid.push_back(charRow);
        rowIndex++;
    }

    if (vacuumRow == -1 || vacuumCol == -1 || garbageRow == -1 || garbageCol == -1) {
        std::cerr << "Error: Vacuum or garbage location not set." << std::endl;
        return false;
    }

    return true;
}

void VacuumWorld::startCleaning() {
    if (vacuumRow == -1 || vacuumCol == -1 || garbageRow == -1 || garbageCol == -1) {
        std::cerr << "Error: Vacuum or garbage location not set." << std::endl;
        return;
    }

    // Record start position
    startRow = vacuumRow;
    startCol = vacuumCol;
    std::cout << "Starting position set at: (" << startRow << ", " << startCol << ")" << std::endl;

    // List of dirty cells
    std::vector<State> dirtyCells;
    for (int r = 0; r < grid.size(); ++r) {
        for (int c = 0; c < grid[r].size(); ++c) {
            if (grid[r][c] > 0) {
                dirtyCells.emplace_back(r, c, grid[r][c]);
            }
        }
    }

    struct Node {
        State state;
        int priority;
        Node(const State& s, int p) : state(s), priority(p) {}
        bool operator>(const Node& other) const {
            return priority > other.priority;
        }
    };

    std::priority_queue<Node, std::vector<Node>, std::greater<Node>> frontier;
    frontier.push(Node(State(vacuumRow, vacuumCol, grid[vacuumRow][vacuumCol]), 0));

    std::unordered_map<State, State, State::Hash> cameFrom;
    std::unordered_map<State, int, State::Hash> costSoFar;
    std::unordered_set<State, State::Hash> visitedDirtyCells;

    cameFrom[State(vacuumRow, vacuumCol, grid[vacuumRow][vacuumCol])] = State(vacuumRow, vacuumCol, grid[vacuumRow][vacuumCol]);
    costSoFar[State(vacuumRow, vacuumCol, grid[vacuumRow][vacuumCol])] = 0;

    while (!frontier.empty()) {
        auto current = frontier.top().state;
        frontier.pop();

        // Debugging output
        std::cout << "Processing state: (" << current.row << ", " << current.col << ") with dirt: " << current.dirt << std::endl;

        // Check if current position is the garbage location
        if (current.row == garbageRow && current.col == garbageCol) {
            endRow = current.row;
            endCol = current.col;
            reconstructPath(cameFrom, current);
            writeOutputToFile("output.csv"); // Write to CSV file
            return;
        }

        // Check if all dirty cells have been cleaned
        bool allDirtyCleaned = true;
        for (const auto& dirtyCell : dirtyCells) {
            if (visitedDirtyCells.find(dirtyCell) == visitedDirtyCells.end()) {
                allDirtyCleaned = false;
                break;
            }
        }

        // If all dirty cells are cleaned but we are not at the garbage location, continue
        if (allDirtyCleaned && (current.row != garbageRow || current.col != garbageCol)) {
            frontier.push(Node(State(garbageRow, garbageCol, 0), costSoFar[current] + heuristic(State(garbageRow, garbageCol, 0), current)));
            cameFrom[State(garbageRow, garbageCol, 0)] = current;
            std::cout << "All dirty cells cleaned, moving to garbage location." << std::endl;
            continue;
        }

        // Explore neighbors
        for (const auto& next : getNeighbors(current)) {
            int newCost = costSoFar[current] + next.dirt;
            if (costSoFar.find(next) == costSoFar.end() || newCost < costSoFar[next]) {
                costSoFar[next] = newCost;
                int priority = newCost + heuristic(next, State(startRow, startCol, 0));
                frontier.push(Node(next, priority));
                cameFrom[next] = current;

                // Record actions
                if (current.row != next.row || current.col != next.col) {
                    if (next.row > current.row) recordAction("Move Down");
                    else if (next.row < current.row) recordAction("Move Up");
                    else if (next.col > current.col) recordAction("Move Right");
                    else if (next.col < current.col) recordAction("Move Left");
                }
                if (next.dirt > 0) {
                    recordAction("Suck");
                    visitedDirtyCells.insert(next);
                }
            }
        }
        
        // Debugging output
        std::cout << "Frontier size: " << frontier.size() << std::endl;
        std::cout << "Visited dirty cells count: " << visitedDirtyCells.size() << std::endl;
    }

    std::cerr << "No path to clean all dirty cells found." << std::endl;
}

std::vector<State> VacuumWorld::getNeighbors(const State& current) const {
    std::vector<State> neighbors;

    // Define possible movements (up, down, left, right)
    std::vector<std::pair<int, int>> directions = {
        { -1, 0 }, { 1, 0 }, { 0, -1 }, { 0, 1 }
    };

    for (const auto& dir : directions) {
        int newRow = current.row + dir.first;
        int newCol = current.col + dir.second;
        if (newRow >= 0 && newRow < grid.size() && newCol >= 0 && newCol < grid[0].size()) {
            // Check if the new position is valid (not an obstacle or cat)
            if (grid[newRow][newCol] != -1) {
                neighbors.emplace_back(newRow, newCol, grid[newRow][newCol]);
            }
        }
    }
    return neighbors;
}

int VacuumWorld::heuristic(const State& a, const State& b) const {
    // Manhattan distance heuristic
    return abs(a.row - b.row) + abs(a.col - b.col);
}

void VacuumWorld::recordAction(const std::string& action) {
    std::cout << "Recorded action: " << action << std::endl;
    actions.push_back(action); // Store the action
}

void VacuumWorld::reconstructPath(const std::unordered_map<State, State, State::Hash>& cameFrom, const State& current) const {
    std::vector<State> path;
    State temp = current;

    while (cameFrom.at(temp) != temp) {
        path.push_back(temp);
        temp = cameFrom.at(temp);
    }
    path.push_back(temp);
    std::reverse(path.begin(), path.end());

    std::cout << "Path reconstruction completed. Path length: " << path.size() << std::endl;

    for (const auto& step : path) {
        std::cout << "Path step: (" << step.row << ", " << step.col << "), dirt: " << step.dirt << std::endl;
    }
}

void VacuumWorld::writeOutputToFile(const std::string& filename) const {
    std::ofstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error opening file: " << filename << std::endl;
        return;
    }

    file << "Start Position: (" << startRow << ", " << startCol << ")\n";
    file << "Actions:\n";
    for (const auto& action : actions) {
        file << action << std::endl;
    }
    file << "Final Position: (" << endRow << ", " << endCol << ")\n";

    file.close();
    std::cout << "Output written to: " << filename << std::endl;
}
