// connect4.h
#ifndef CONNECT4_H
#define CONNECT4_H

#include <vector>
#include <utility>
#include <string>

enum Player { EMPTY = 0, PLAYER1 = 1, PLAYER2 = 2 };

const int ROWS = 6;
const int COLS = 7;
const int INF = 10000;

class Connect4 {
public:
    Connect4();
    void display_board(const std::vector<std::pair<int, int>>& winningPositions);
    bool is_valid_move(int col);
    bool make_move(int col, Player player);
    bool is_full();
    std::vector<std::pair<int, int>> check_win(Player player);
    bool check_direction(int row, int col, int d_row, int d_col, Player player, std::vector<std::pair<int, int>>& winningPositions);
    const std::vector<std::vector<int>>& get_board() const;
    Player get_current_player() const; 
    bool is_winning_move(int col, Player player); 

private:
    std::vector<std::vector<int>> board;
    Player current_player; 
    int get_next_open_row(int col); 
    bool check_winner(int row, int col, Player player); 
};

int evaluate_board(Connect4 &game);
int evaluate_position(Connect4 &game, int row, int col, Player player);
int evaluate_direction(Connect4 &game, int row, int col, int d_row, int d_col, Player player);
int minimax(Connect4 &game, int depth, int alpha, int beta, bool maximizingPlayer);
int find_best_move(Connect4 &game, Player player, int depth);
void play_human_vs_ai(Connect4 &game);
void play_ai_vs_ai(Connect4 &game);

#endif
