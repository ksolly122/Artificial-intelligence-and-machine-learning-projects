#include "connect4.h"
#include <iostream>
#include <vector>
#include <algorithm>
#include <fstream>

const std::string RESET = "\033[0m";     
const std::string BLUE = "\033[34m";     
const std::string RED = "\033[31m";      
const std::string GREEN_BACKGROUND = "\033[42m"; 

const int WINNING_SCORE = 10000;
const int BLOCKING_SCORE = -1000;
const int CONNECT3_SCORE = 100;
const int CONNECT2_SCORE = 10;

Connect4::Connect4() {
    board = std::vector<std::vector<int>>(ROWS, std::vector<int>(COLS, EMPTY));
}

void Connect4::display_board(const std::vector<std::pair<int, int>>& winningPositions) {
    std::cout << "  A   B   C   D   E   F   G" << std::endl;  
    std::cout << "-----------------------------" << std::endl;
    for (int row = 0; row < ROWS; ++row) {
        std::cout << "|";
        for (int col = 0; col < COLS; ++col) {
            bool isWinningCell = false;
            for (const auto& pos : winningPositions) {
                if (pos.first == row && pos.second == col) {
                    isWinningCell = true;
                    break;
                }
            }
            if (board[row][col] == PLAYER1) {
                std::cout << (isWinningCell ? GREEN_BACKGROUND : BLUE) << " 1 " << RESET << "|";
            } else if (board[row][col] == PLAYER2) {
                std::cout << (isWinningCell ? GREEN_BACKGROUND : RED) << " 2 " << RESET << "|";
            } else {
                std::cout << "   |"; 
            }
        }
        std::cout << std::endl;
        std::cout << "-----------------------------" << std::endl;
    }
}

bool Connect4::is_valid_move(int col) {
    return board[0][col] == EMPTY;
}

bool Connect4::make_move(int col, Player player) {
    for (int row = ROWS - 1; row >= 0; --row) {
        if (board[row][col] == EMPTY) {
            board[row][col] = player;
            return true;
        }
    }
    return false;
}

bool Connect4::is_full() {
    for (int col = 0; col < COLS; ++col) {
        if (board[0][col] == EMPTY) {
            return false;
        }
    }
    return true;
}

std::vector<std::pair<int, int>> Connect4::check_win(Player player) {
    std::vector<std::pair<int, int>> winningPositions; 
    for (int row = 0; row < ROWS; ++row) {
        for (int col = 0; col < COLS; ++col) {
            if (check_direction(row, col, 1, 0, player, winningPositions) ||  
                check_direction(row, col, 0, 1, player, winningPositions) ||  
                check_direction(row, col, 1, 1, player, winningPositions) ||  
                check_direction(row, col, 1, -1, player, winningPositions)) {  
                return winningPositions; 
            }
        }
    }
    return {}; 
}

bool Connect4::check_direction(int row, int col, int d_row, int d_col, Player player, std::vector<std::pair<int, int>>& winningPositions) {
    int count = 0;
    winningPositions.clear(); 

    for (int i = 0; i < 4; ++i) {
        int r = row + i * d_row;
        int c = col + i * d_col;
        if (r >= 0 && r < ROWS && c >= 0 && c < COLS && board[r][c] == player) {
            count++;
            winningPositions.emplace_back(r, c);
        } else {
            break; 
        }
    }

    if (count == 4) {
        return true; 
    } else {
        winningPositions.clear(); 
        return false; 
    }
}

const std::vector<std::vector<int>>& Connect4::get_board() const {
    return board;
}

Player Connect4::get_current_player() const {
    return current_player;
}

// Minimax algorithm and helper functions

int minimax(Connect4 &game, int depth, int alpha, int beta, bool maximizingPlayer) {
    int board_eval = evaluate_board(game);
    if (depth == 0 || game.is_full() || board_eval != 0) {
        return board_eval;
    }

    if (maximizingPlayer) {
        int maxEval = -INF;
        for (int col = 0; col < COLS; ++col) {
            if (game.is_valid_move(col)) {
                Connect4 temp_game = game;
                temp_game.make_move(col, PLAYER1);
                int eval = minimax(temp_game, depth - 1, alpha, beta, false);
                maxEval = std::max(maxEval, eval);
                alpha = std::max(alpha, eval);
                if (beta <= alpha) {
                    break; 
                }
            }
        }
        return maxEval;
    } else {
        int minEval = INF;
        for (int col = 0; col < COLS; ++col) {
            if (game.is_valid_move(col)) {
                Connect4 temp_game = game;
                temp_game.make_move(col, PLAYER2);
                int eval = minimax(temp_game, depth - 1, alpha, beta, true);
                minEval = std::min(minEval, eval);
                beta = std::min(beta, eval);
                if (beta <= alpha) {
                    break; 
                }
            }
        }
        return minEval;
    }
}

int Connect4::get_next_open_row(int col) {
    for (int r = ROWS - 1; r >= 0; r--) {
        if (board[r][col] == EMPTY) {
            return r;
        }
    }
    return -1; // Column is full
}

bool Connect4::is_winning_move(int col, Player player) {
    int row = get_next_open_row(col); // Find the next open row in the column
    if (row == -1) return false; // No open row means the move is invalid

    // Place the piece temporarily
    board[row][col] = (player == PLAYER1) ? 1 : 2;

    // Check for a win
    bool win = check_winner(row, col, player);

    // Remove the temporary piece
    board[row][col] = EMPTY;

    return win;
}

bool Connect4::check_winner(int row, int col, Player player) {
    int count;

    // Check horizontal
    count = 0;
    for (int c = 0; c < COLS; c++) {
        if (board[row][c] == (player == PLAYER1 ? 1 : 2)) {
            count++;
            if (count >= 4) return true;
        } else {
            count = 0;
        }
    }

    // Check vertical
    count = 0;
    for (int r = 0; r < ROWS; r++) {
        if (board[r][col] == (player == PLAYER1 ? 1 : 2)) {
            count++;
            if (count >= 4) return true;
        } else {
            count = 0;
        }
    }

    // Check positive diagonal
    count = 0;
    for (int r = -3; r <= 3; r++) {
        int newRow = row + r;
        int newCol = col + r;
        if (newRow >= 0 && newRow < ROWS && newCol >= 0 && newCol < COLS) {
            if (board[newRow][newCol] == (player == PLAYER1 ? 1 : 2)) {
                count++;
                if (count >= 4) return true;
            } else {
                count = 0;
            }
        }
    }

    // Check negative diagonal
    count = 0;
    for (int r = -3; r <= 3; r++) {
        int newRow = row + r;
        int newCol = col - r;
        if (newRow >= 0 && newRow < ROWS && newCol >= 0 && newCol < COLS) {
            if (board[newRow][newCol] == (player == PLAYER1 ? 1 : 2)) {
                count++;
                if (count >= 4) return true;
            } else {
                count = 0;
            }
        }
    }

    return false; // No win found
}

int find_best_move(Connect4 &game, Player player, int depth) {
    int bestMove = -1;
    int bestValue = (player == PLAYER1) ? -INF : INF;

    // Check for immediate threats from opponent
    Player opponent = (player == PLAYER1) ? PLAYER2 : PLAYER1;
    for (int col = 0; col < COLS; ++col) {
        if (game.is_valid_move(col)) {
            Connect4 temp_game = game;
            temp_game.make_move(col, opponent);
            if (temp_game.check_win(opponent).size() > 0) {
                return col; // Block the opponent
            }
        }
    }

    // Normal evaluation for the best move
    for (int col = 0; col < COLS; ++col) {
        if (game.is_valid_move(col)) {
            Connect4 temp_game = game;
            temp_game.make_move(col, player);
            int moveValue = minimax(temp_game, depth, -INF, INF, (player == PLAYER1));

            if ((player == PLAYER1 && moveValue > bestValue) || (player == PLAYER2 && moveValue < bestValue)) {
                bestValue = moveValue;
                bestMove = col;
            }
        } else {
            std::cout << "Column " << col << " is not a valid move." << std::endl;
        }
    }

    return bestMove;
}

// Helper function to evaluate a segment of 4 positions
int score_position(const std::vector<int>& positions) {
    int player1_count = 0;
    int player2_count = 0;
    int empty_count = 0;

    for (int pos : positions) {
        if (pos == PLAYER1) player1_count++;
        else if (pos == PLAYER2) player2_count++;
        else empty_count++;
    }

    // Check for winning conditions for Player 2 (AI)
    if (player2_count == 4) return WINNING_SCORE;  
    if (player2_count == 3 && empty_count == 1) return CONNECT3_SCORE; // AI can win
    if (player2_count == 2 && empty_count == 2) return CONNECT2_SCORE;

    // Check for blocking conditions for Player 1 (Human)
    if (player1_count == 3 && empty_count == 1) return BLOCKING_SCORE;  // Strongly block Player 1
    if (player1_count == 2 && empty_count == 2) return -50;  // Moderate block

    // Evaluate Player 1 winning conditions
    if (player1_count == 4) return -WINNING_SCORE;  
    if (player1_count == 3 && empty_count == 1) return -1000; // Strong block
    if (player1_count == 2 && empty_count == 2) return -CONNECT2_SCORE;

    return 0;  
}

// Evaluate horizontal, vertical, and diagonal patterns for scoring
int evaluate_board(Connect4 &game) {
    int score = 0;

    // Evaluate each position on the board
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            if (game.get_board()[r][c] == PLAYER1) {
                score += evaluate_position(game, r, c, PLAYER1);
            } else if (game.get_board()[r][c] == PLAYER2) {
                score -= evaluate_position(game, r, c, PLAYER2);
            }
        }
    }

    return score;
}

int evaluate_position(Connect4 &game, int row, int col, Player player) {
    int score = 0;

    // Check horizontal
    score += evaluate_direction(game, row, col, 0, 1, player);  // Right
    score += evaluate_direction(game, row, col, 0, -1, player); // Left

    // Check vertical
    score += evaluate_direction(game, row, col, 1, 0, player);  // Down

    // Check diagonals
    score += evaluate_direction(game, row, col, 1, 1, player);  // Down-right
    score += evaluate_direction(game, row, col, 1, -1, player); // Down-left
    score += evaluate_direction(game, row, col, -1, 1, player); // Up-right
    score += evaluate_direction(game, row, col, -1, -1, player); // Up-left

    return score;
}

int evaluate_direction(Connect4 &game, int row, int col, int d_row, int d_col, Player player) {
    int count = 0;
    int opponentCount = 0;

    // Count how many in a row
    for (int i = 0; i < 4; i++) {
        int r = row + d_row * i;
        int c = col + d_col * i;

        if (r >= 0 && r < ROWS && c >= 0 && c < COLS) {
            if (game.get_board()[r][c] == player) {
                count++;
            } else if (game.get_board()[r][c] == (player == PLAYER1 ? PLAYER2 : PLAYER1)) {
                opponentCount++;
            }
        }
    }

    // Scoring logic based on the count of player's and opponent's pieces
    if (count == 4) {
        return 1000; // Win for player
    } else if (count == 3 && opponentCount == 0) {
        return 10; // Three in a row
    } else if (count == 2 && opponentCount == 0) {
        return 5; // Two in a row
    } else if (count == 0 && opponentCount == 3) {
        return -100; // Opponent threatens to win
    }

    return 0;
}

void write_winner_to_file(Player winner, const std::vector<std::pair<int, int>>& winningPositions, const std::string& filename) {
    std::ofstream outfile(filename, std::ios::app);  
    if (outfile.is_open()) {
        outfile << "Player " << (winner == PLAYER1 ? "1 (Human)" : "2 (AI)") << " wins!" << std::endl;
        outfile << "Winning positions: ";
        for (const auto& pos : winningPositions) {
            outfile << "(" << pos.first << ", " << pos.second << ") ";
        }
        outfile << std::endl;
        outfile.close();  // Close the file
    } else {
        std::cerr << "Unable to open file: " << filename << std::endl;
    }
}

void play_human_vs_ai(Connect4 &game) {
    Player currentPlayer = PLAYER1;
    std::vector<std::string> moves;  // Vector to store moves in the format "<player, column>"

    while (true) {
        game.display_board({});
        if (currentPlayer == PLAYER1) {
            int col;
            std::cout << "Player 1 (Enter column A-G): ";
            char input;
            std::cin >> input;
            col = input - 'A'; 
            if (game.is_valid_move(col)) {
                game.make_move(col, PLAYER1);
                moves.push_back("<1, " + std::to_string(col) + ">"); // Record move for Player 1
                std::cout << "Player 1 placed a piece in column " << col << "." << std::endl;
            } else {
                std::cout << "Invalid move. Try again." << std::endl;
                continue;
            }
        } else {
            int col = find_best_move(game, PLAYER2, 5);
            game.make_move(col, PLAYER2);
            moves.push_back("<2, " + std::to_string(col) + ">"); // Record move for Player 2
            std::cout << "Player 2 (AI) placed a piece in column " << col << "." << std::endl;
        }

        auto winningPositions = game.check_win(currentPlayer);
        if (!winningPositions.empty()) {
            game.display_board(winningPositions);
            write_winner_to_file(currentPlayer, winningPositions, "human_vs_ai_results.txt"); 
            std::cout << "Player " << (currentPlayer == PLAYER1 ? 1 : 2) << " wins!" << std::endl;

            // Clear the file and write the sequence of moves to the file
            std::ofstream outfile("human_vs_ai_results.txt", std::ios::trunc);
            if (outfile.is_open()) {
                for (const auto& move : moves) {
                    outfile << move << ", ";  // Write each move to the file
                }
                outfile.seekp(-2, std::ios_base::end); // Remove the last comma and space
                outfile << std::endl;  // End the line after all moves

                // Write the winner and the winning combination
                outfile << "Player " << (currentPlayer == PLAYER1 ? 1 : 2) << " wins with positions: ";
                for (const auto& pos : winningPositions) {
                    outfile << "(" << pos.first << ", " << pos.second << ") ";  // Format as (row, col)
                }
                outfile << std::endl;  // End the line
                outfile.close();
            } else {
                std::cerr << "Unable to open file: human_vs_ai_results.txt" << std::endl;
            }
            break;
        }

        if (game.is_full()) {
            game.display_board({});
            std::cout << "The game is a draw!" << std::endl;
            break;
        }

        currentPlayer = (currentPlayer == PLAYER1) ? PLAYER2 : PLAYER1;
    }
}

void play_ai_vs_ai(Connect4 &game) {
    Player currentPlayer = PLAYER1;
    std::vector<std::string> moves;  // Vector to store moves in the format "<player, column>"

    while (true) {
        game.display_board({});
        int col = find_best_move(game, currentPlayer, 5);
        game.make_move(col, currentPlayer);
        moves.push_back("<" + std::to_string(currentPlayer) + ", " + std::to_string(col) + ">"); // Record move
        std::cout << "Player " << (currentPlayer == PLAYER1 ? 1 : 2) << " placed a piece in column " << col << "." << std::endl;

        auto winningPositions = game.check_win(currentPlayer);
        if (!winningPositions.empty()) {
            game.display_board(winningPositions);
            write_winner_to_file(currentPlayer, winningPositions, "ai_vs_ai_results.txt");
            std::cout << "Player " << (currentPlayer == PLAYER1 ? 1 : 2) << " wins!" << std::endl;

            // Clear the file and write the sequence of moves to the file
            std::ofstream outfile("ai_vs_ai_results.txt", std::ios::trunc);
            if (outfile.is_open()) {
                for (const auto& move : moves) {
                    outfile << move << ", ";  // Write each move to the file
                }
                outfile.seekp(-2, std::ios_base::end); // Remove the last comma and space
                outfile << std::endl;  // End the line after all moves

                // Write the winner and the winning combination
                outfile << "Player " << (currentPlayer == PLAYER1 ? 1 : 2) << " wins with positions: ";
                for (const auto& pos : winningPositions) {
                    outfile << "(" << pos.first << ", " << pos.second << ") ";  // Format as (row, col)
                }
                outfile << std::endl;  // End the line
                outfile.close();
            } else {
                std::cerr << "Unable to open file: ai_vs_ai_results.txt" << std::endl;
            }
            break;
        }
        
        if (game.is_full()) {
            game.display_board({});
            std::cout << "The game is a draw!" << std::endl;
            break;
        }

        currentPlayer = (currentPlayer == PLAYER1) ? PLAYER2 : PLAYER1;
    }
}