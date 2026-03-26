// Kolby Solomon
//CS 440 Assignment 2

#include <iostream>
#include "connect4.h"

using namespace std;

int main() {
    Connect4 game;
    int mode;
    
    cout << "Select mode: 1 for Human vs AI, 2 for AI vs AI: ";
    cin >> mode;

    if (mode == 1) {
        play_human_vs_ai(game);
    } else if (mode == 2) {
        play_ai_vs_ai(game);
    } else {
        cout << "Invalid mode selected. Please choose 1 or 2." << endl;
    }

    return 0;
}
