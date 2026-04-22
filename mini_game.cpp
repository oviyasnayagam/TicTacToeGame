#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
#include <limits>
using namespace std;

// ─── Constants ────────────────────────────────────────────────────────────────
const char EMPTY = ' ';
const char PLAYER = 'X';
const char AI     = 'O';

// ─── Scores ───────────────────────────────────────────────────────────────────
int playerWins = 0, aiWins = 0, draws = 0;

// ─── Board ────────────────────────────────────────────────────────────────────
char board[3][3];

void initBoard() {
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            board[i][j] = EMPTY;
}

void displayBoard() {
    cout << "\n";
    cout << "     1   2   3\n";
    cout << "   +---+---+---+\n";
    for (int i = 0; i < 3; i++) {
        cout << " " << (i + 1) << " | ";
        for (int j = 0; j < 3; j++) {
            char c = board[i][j];
            if      (c == PLAYER) cout << "\033[1;34mX\033[0m"; // blue X
            else if (c == AI)     cout << "\033[1;31mO\033[0m"; // red  O
            else                  cout << " ";
            cout << " | ";
        }
        cout << "\n   +---+---+---+\n";
    }
    cout << "\n";
}

// ─── Game Logic ───────────────────────────────────────────────────────────────
bool checkWin(char c) {
    for (int i = 0; i < 3; i++) {
        if (board[i][0]==c && board[i][1]==c && board[i][2]==c) return true;
        if (board[0][i]==c && board[1][i]==c && board[2][i]==c) return true;
    }
    if (board[0][0]==c && board[1][1]==c && board[2][2]==c) return true;
    if (board[0][2]==c && board[1][1]==c && board[2][0]==c) return true;
    return false;
}

bool isDraw() {
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            if (board[i][j] == EMPTY) return false;
    return true;
}

// ─── AI (Minimax) ─────────────────────────────────────────────────────────────
int minimax(bool isMaximizing) {
    if (checkWin(AI))     return  10;
    if (checkWin(PLAYER)) return -10;
    if (isDraw())         return   0;

    int best = isMaximizing ? -100 : 100;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == EMPTY) {
                board[i][j] = isMaximizing ? AI : PLAYER;
                int score   = minimax(!isMaximizing);
                board[i][j] = EMPTY;
                best = isMaximizing ? max(best, score) : min(best, score);
            }
        }
    }
    return best;
}

void aiMove() {
    int bestScore = -100, bestR = -1, bestC = -1;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == EMPTY) {
                board[i][j] = AI;
                int score   = minimax(false);
                board[i][j] = EMPTY;
                if (score > bestScore) { bestScore = score; bestR = i; bestC = j; }
            }
        }
    }
    board[bestR][bestC] = AI;
    cout << "  🤖 AI plays at (" << bestR+1 << "," << bestC+1 << ")\n";
}

// ─── Player Move ──────────────────────────────────────────────────────────────
void playerMove() {
    int row, col;
    while (true) {
        cout << "  Your move — Row (1-3): "; cin >> row;
        cout << "  Your move — Col (1-3): "; cin >> col;
        if (cin.fail() || row<1||row>3||col<1||col>3) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "  ❌ Invalid input! Enter row and col between 1-3.\n";
            continue;
        }
        if (board[row-1][col-1] != EMPTY) {
            cout << "  ❌ Cell already taken! Choose another.\n";
            continue;
        }
        board[row-1][col-1] = PLAYER;
        break;
    }
}

// ─── Scoreboard ───────────────────────────────────────────────────────────────
void showScore(const string& pName) {
    cout << "\n  ┌─────────────────────────────┐\n";
    cout << "  │         SCOREBOARD          │\n";
    cout << "  ├─────────────────────────────┤\n";
    cout << "  │  " << left << setw(12) << pName  << "  Wins: " << setw(4) << playerWins << "      │\n";
    cout << "  │  AI            Wins: " << setw(4) << aiWins  << "      │\n";
    cout << "  │  Draws              " << setw(4) << draws   << "      │\n";
    cout << "  └─────────────────────────────┘\n";
}

// ─── Single Game ──────────────────────────────────────────────────────────────
void playGame(const string& pName, bool playerFirst) {
    initBoard();
    bool playerTurn = playerFirst;

    cout << "\n  ════════════════════════════\n";
    cout << "   " << (playerFirst ? pName + " goes first! (X)" : "AI goes first! (O)") << "\n";
    cout << "  ════════════════════════════\n";

    displayBoard();

    while (true) {
        if (playerTurn) {
            cout << "  👤 " << pName << "'s turn (X)\n";
            playerMove();
        } else {
            cout << "  🤖 AI's turn (O) — thinking...\n";
            aiMove();
        }

        displayBoard();

        if (checkWin(PLAYER)) {
            cout << "  🎉 Congratulations " << pName << "! You WIN!\n";
            playerWins++;
            return;
        }
        if (checkWin(AI)) {
            cout << "  🤖 AI wins this round! Better luck next time.\n";
            aiWins++;
            return;
        }
        if (isDraw()) {
            cout << "  🤝 It's a DRAW!\n";
            draws++;
            return;
        }

        playerTurn = !playerTurn;
    }
}

// ─── Main Menu ────────────────────────────────────────────────────────────────
void showMainMenu() {
    cout << "\n╔══════════════════════════════════════╗\n";
    cout << "║        TIC TAC TOE  ❌ ⭕             ║\n";
    cout << "╠══════════════════════════════════════╣\n";
    cout << "║   1. Play (You go first)             ║\n";
    cout << "║   2. Play (AI goes first)            ║\n";
    cout << "║   3. View Scoreboard                 ║\n";
    cout << "║   4. How to Play                     ║\n";
    cout << "║   5. Exit                            ║\n";
    cout << "╚══════════════════════════════════════╝\n";
    cout << "  Choice: ";
}

void howToPlay() {
    cout << "\n  ╔══════════════ HOW TO PLAY ══════════════╗\n";
    cout << "  ║                                         ║\n";
    cout << "  ║  • You are X, AI is O                   ║\n";
    cout << "  ║  • Enter row (1-3) then col (1-3)       ║\n";
    cout << "  ║  • Get 3 in a row to win!               ║\n";
    cout << "  ║  • Rows and cols are numbered 1 to 3    ║\n";
    cout << "  ║                                         ║\n";
    cout << "  ║   Example board positions:              ║\n";
    cout << "  ║     (1,1) (1,2) (1,3)                  ║\n";
    cout << "  ║     (2,1) (2,2) (2,3)                  ║\n";
    cout << "  ║     (3,1) (3,2) (3,3)                  ║\n";
    cout << "  ║                                         ║\n";
    cout << "  ╚═════════════════════════════════════════╝\n";
}

// ─── Main ─────────────────────────────────────────────────────────────────────
int main() {
    srand(time(0));
    string playerName;

    cout << "\n  ╔══════════════════════════════════╗\n";
    cout << "  ║   Welcome to TIC TAC TOE! ❌⭕   ║\n";
    cout << "  ╚══════════════════════════════════╝\n";
    cout << "\n  Enter your name: ";
    cin.ignore(); getline(cin, playerName);
    if (playerName.empty()) playerName = "Player";

    cout << "\n  Hello, " << playerName << "! Let's play! 🎮\n";

    int choice;
    do {
        showMainMenu();
        cin >> choice;
        switch (choice) {
            case 1:
                playGame(playerName, true);
                showScore(playerName);
                break;
            case 2:
                playGame(playerName, false);
                showScore(playerName);
                break;
            case 3:
                showScore(playerName);
                break;
            case 4:
                howToPlay();
                break;
            case 5:
                cout << "\n  Thanks for playing, " << playerName << "! 👋\n";
                showScore(playerName);
                break;
            default:
                cout << "  Invalid choice!\n";
        }
    } while (choice != 5);

    return 0;
}
