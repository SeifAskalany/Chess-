#include "ChessBoard.h"
#include <iostream>
#include <vector>
#include <cctype>
#include <string>
#include <sstream>
using namespace std;

void printHelp() {
    cout << "Enter move as: fromRow fromCol toRow toCol\n";
    cout << "  e.g.  6 4 4 4   moves the piece at (6,4) to (4,4)\n";
    cout << "For promotion add piece type: 6 4 7 4 q  (q/r/b/n)\n";
    cout << "Uppercase = WHITE, lowercase = BLACK\n\n";
}

PieceType charToPromo(char c) {
    switch (tolower(c)) {
    case 'q': return QUEEN;
    case 'r': return ROOK;
    case 'b': return BISHOP;
    case 'n': return KNIGHT;
    default:  return QUEEN;
    }
}

int main() {
    ChessBoard cb;
    cb.initialize();
    cout << "Enter depth level: ";
    int AI_DEPTH;
    cin >> AI_DEPTH;
    cout << "=== Chess ===\n";
    cout << "You are WHITE (uppercase).  AI is BLACK (lowercase).\n";
    cout << "Depth " << AI_DEPTH << " search.\n\n";
    printHelp();

    Color current = WHITE;
    cout << "1. New Game\n";
    cout << "2. Load Game\n";
    int startChoice;
    cin >> startChoice;
    cin.ignore(1000, '\n');
    if (startChoice == 2) {
        string filename;
        cout << "Enter filename to load (default: chesssave.txt): ";
        getline(cin, filename);
        if (filename.empty()) filename = "chesssave.txt";
        cb.loadGame(filename);

        char turn;
        cout << "Whose turn is it? (w/b): ";
        cin >> turn;
        cin.ignore(1000, '\n');
        current = (tolower(turn) == 'b') ? BLACK : WHITE;
    }

    while (true) {
        cb.print();
        cout << "\n";

        if (cb.isCheckmate(current)) {
            cout << ((current == WHITE) ? "WHITE" : "BLACK") << " is in checkmate. ";
            cout << ((current == WHITE) ? "BLACK" : "WHITE") << " wins!\n";
            break;
        }
        if (cb.isStalemate(current)) {
            cout << "Stalemate! It's a draw.\n";
            break;
        }

        if (current == WHITE) {
            // ?? Human turn ??
            if (cb.isKingInCheck(WHITE)) cout << "  ** WHITE is in check! **\n";

            vector<Move> legal = cb.getLegalMoves(WHITE);
            int fx, fy, tx, ty;
            char promoChar = 'q';
            bool replayCommand = false; // tracks undo/redo so the turn stays with WHITE after replay commands

            while (true) {
                cout << "Your move (or 'save' / 'undo' / 'redo'): "; // shows every command the human can type before coordinates
                string input;
                cin >> input;
                if (input == "save") {
                    cin.ignore(1000, '\n');
                    string filename;
                    cout << "Enter filename (default: chesssave.txt): ";
                    getline(cin, filename);
                    if (filename.empty()) filename = "chesssave.txt";
                    cb.saveGame(filename);
                    cout << "Game saved.\n";
                    continue;
                }
                if (input == "undo") { // handles the undo command before parsing numeric move coordinates
                    cb.undoMove(); // undo AI's move
                    cb.undoMove(); // 
                    replayCommand = true; 
                    break; // 
                } 
                if (input == "redo") { 
                    cb.redoMove(); 
                    cb.redoMove(); 
                    replayCommand = true; // 
                    break; // break inner loop, 
                } 

                stringstream firstValue(input);
                char leftover;
                if (!(firstValue >> fx) || (firstValue >> leftover) || !(cin >> fy >> tx >> ty)) {
                    cin.clear();
                    cin.ignore(1000, '\n');
                    cout << "Invalid input. Try again.\n";
                    continue;
                }

                // Optional promotion character
                char peek = (char)cin.peek();
                if (peek != '\n' && peek != '\r' && peek != EOF)
                    cin >> promoChar;

                PieceType promo = EMPTY;
                if ((fx == 1 || fx == 6) && (tx == 0 || tx == 7))  // rough promo check
                    promo = charToPromo(promoChar);

                Move chosen{ fx, fy, tx, ty, promo };
                bool found = false;
                for (const Move& m : legal) {
                    if (m.fromX == fx && m.fromY == fy &&
                        m.toX == tx && m.toY == ty &&
                        (m.promotion == promo || promo == EMPTY || m.promotion == EMPTY)) {
                        chosen = m;          // use the legal move (preserves correct promo)
                        if (promo != EMPTY) chosen.promotion = promo;
                        found = true;
                        break;
                    }
                }
                if (!found) { cout << "Illegal move. Try again.\n"; continue; }
                cb.makeMove(chosen);
                cb.saveGame("autosave.txt");
                break;
            }
            if (!replayCommand) current = BLACK; // switches to the AI only after an actual human move, not after undo/redo

        }
        else {
            // ?? AI turn ??
            if (cb.isKingInCheck(BLACK)) cout << "  ** BLACK is in check! **\n";
            cout << "AI is thinking...\n";
            Move best = cb.getBestMove(BLACK, AI_DEPTH);
            cout << "AI moves: (" << best.fromX << "," << best.fromY << ") -> ("
                << best.toX << "," << best.toY << ")\n\n";
            cb.makeMove(best);
            cb.saveGame("autosave.txt");
            current = WHITE;
        }
    }

    return 0;
}
