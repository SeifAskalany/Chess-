#ifndef CHESSBOARD_H
#define CHESSBOARD_H

#include <vector>
#include <stack>
#include <string>
using namespace std;

enum PieceType {
    EMPTY, PAWN, ROOK, KNIGHT, BISHOP, QUEEN, KING
};

enum Color {
    NONE, WHITE, BLACK
};

struct Piece {
    PieceType type;
    Color color;
};

struct Move {
    int fromX = 0, fromY = 0;
    int toX = 0, toY = 0;
    PieceType promotion = EMPTY;
};

struct BoardState {
    Piece board[8][8];
    bool enp;
    int  enpr;
    int  enpc;
    bool whiteKingMoved;       // stores whether the white king had moved so undoMove can restore white castling rights
    bool blackKingMoved;       // stores whether the black king had moved so undoMove can restore black castling rights
    bool whiteRookAMoved;      // stores whether the white queenside rook had moved so undoMove can restore queenside rights
    bool whiteRookHMoved;      // stores whether the white kingside rook had moved so undoMove can restore kingside rights
    bool blackRookAMoved;      // stores whether the black queenside rook had moved so undoMove can restore queenside rights
    bool blackRookHMoved;      // stores whether the black kingside rook had moved so undoMove can restore kingside rights
};

class ChessBoard {
private:
    Piece board[8][8];
    bool enp = false;
    int  enpr = -1;
    int  enpc = -1;
    bool whiteKingMoved = false;   // true if white king has moved
    bool blackKingMoved = false;   // true if black king has moved
    bool whiteRookAMoved = false;  // true if white queenside rook (col 0) has moved
    bool whiteRookHMoved = false;  // true if white kingside rook (col 7) has moved
    bool blackRookAMoved = false;  // true if black queenside rook (col 0) has moved
    bool blackRookHMoved = false;  // true if black kingside rook (col 7) has moved

    stack<BoardState> history; // stores previous states so undoMove can restore earlier positions
    stack<BoardState> redoStack; // stores undone states so they can be replayed

    void helperPromotion(vector<Move>&, int, int, int, int);

    vector<Move> getKnightMoves(int, int);
    vector<Move> getBishopMoves(int, int);
    vector<Move> getRookMoves(int, int);
    vector<Move> getQueenMoves(int, int);
    vector<Move> getPawnMoves(int, int);
    vector<Move> getKingMoves(int, int);
    vector<Move> getAllMoves(Color);

    bool isInside(int, int);

    int minimax(int, Color, int, int);

public:
    void initialize();
    void print();
    char getpiecechar(Piece);

    void makeMove(Move);
    void undoMove(); // reverses the latest saved state so the user can undo a move pair
    void redoMove(); // replays the last undone move
    void saveGame(string filename);
    void loadGame(string filename);

    vector<Move> getLegalMoves(Color);

    bool isKingInCheck(Color);
    bool isCheckmate(Color);
    bool isStalemate(Color);

    int  evaluateBoard();
    Move getBestMove(Color, int);
};

#endif
