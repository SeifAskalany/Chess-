#include "ChessBoard.h"
#include <iostream>
#include <fstream>
#include <cctype>
#include <algorithm>
using namespace std;

void ChessBoard::initialize() {
    for (int i = 0; i < 8; i++)
        for (int j = 0; j < 8; j++)
            board[i][j] = { EMPTY, NONE };

    for (int i = 0; i < 8; i++) {
        board[1][i] = { PAWN, BLACK };
        board[6][i] = { PAWN, WHITE };
    }

    board[0][0] = board[0][7] = { ROOK,   BLACK };
    board[7][0] = board[7][7] = { ROOK,   WHITE };
    board[0][1] = board[0][6] = { KNIGHT, BLACK };
    board[7][1] = board[7][6] = { KNIGHT, WHITE };
    board[0][2] = board[0][5] = { BISHOP, BLACK };
    board[7][2] = board[7][5] = { BISHOP, WHITE };
    board[0][3] = { QUEEN, BLACK };
    board[7][3] = { QUEEN, WHITE };
    board[0][4] = { KING,  BLACK };
    board[7][4] = { KING,  WHITE };
}

char ChessBoard::getpiecechar(Piece p) {
    if (p.type == EMPTY) return '.';

    char c;
    switch (p.type) {
    case PAWN:   c = 'p'; break;
    case QUEEN:  c = 'q'; break;
    case KING:   c = 'k'; break;
    case ROOK:   c = 'r'; break;
    case KNIGHT: c = 'n'; break;
    case BISHOP: c = 'b'; break;
    default:     c = '?';
    }

    return (p.color == WHITE) ? (char)toupper(c) : c;
}

void ChessBoard::print() {
    cout << "  0 1 2 3 4 5 6 7\n";
    for (int i = 0; i < 8; i++) {
        cout << i << " ";
        for (int j = 0; j < 8; j++)
            cout << getpiecechar(board[i][j]) << " ";
        cout << "\n";
    }
}

void ChessBoard::saveGame(string filename) {
    ofstream file(filename);

    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            file << (int)board[i][j].type << " " << (int)board[i][j].color << "\n";
        }
    }

    file << (enp ? 1 : 0) << "\n";
    file << enpr << "\n";
    file << enpc << "\n";
    file << (whiteKingMoved ? 1 : 0) << "\n";
    file << (blackKingMoved ? 1 : 0) << "\n";
    file << (whiteRookAMoved ? 1 : 0) << "\n";
    file << (whiteRookHMoved ? 1 : 0) << "\n";
    file << (blackRookAMoved ? 1 : 0) << "\n";
    file << (blackRookHMoved ? 1 : 0) << "\n";

    file.close();
}

void ChessBoard::loadGame(string filename) {
    ifstream file(filename);
    int pieceType, color;

    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            file >> pieceType >> color;
            board[i][j] = { (PieceType)pieceType, (Color)color };
        }
    }

    int enpValue;
    file >> enpValue;
    file >> enpr;
    file >> enpc;
    enp = (enpValue != 0);

    int whiteKingMovedValue = 0;
    int blackKingMovedValue = 0;
    int whiteRookAMovedValue = 0;
    int whiteRookHMovedValue = 0;
    int blackRookAMovedValue = 0;
    int blackRookHMovedValue = 0;

    file >> whiteKingMovedValue;
    file >> blackKingMovedValue;
    file >> whiteRookAMovedValue;
    file >> whiteRookHMovedValue;
    file >> blackRookAMovedValue;
    file >> blackRookHMovedValue;

    whiteKingMoved = (bool)whiteKingMovedValue;
    blackKingMoved = (bool)blackKingMovedValue;
    whiteRookAMoved = (bool)whiteRookAMovedValue;
    whiteRookHMoved = (bool)whiteRookHMovedValue;
    blackRookAMoved = (bool)blackRookAMovedValue;
    blackRookHMoved = (bool)blackRookHMovedValue;

    file.close();
}

bool ChessBoard::isInside(int x, int y) {
    return x >= 0 && x < 8 && y >= 0 && y < 8;
}

vector<Move> ChessBoard::getKnightMoves(int x, int y) {
    vector<Move> moves;
    Color myColor = board[x][y].color;

    int dx[] = { -2,-2,-1,-1,+1,+1,+2,+2 };
    int dy[] = { -1,+1,-2,+2,-2,+2,-1,+1 };

    for (int i = 0; i < 8; i++) {
        int nx = x + dx[i], ny = y + dy[i];
        if (isInside(nx, ny) && board[nx][ny].color != myColor)
            moves.push_back({ x, y, nx, ny, EMPTY });
    }

    return moves;
}

vector<Move> ChessBoard::getRookMoves(int x, int y) {
    vector<Move> moves;
    Color myColor = board[x][y].color;

    int dx[] = { -1, 1, 0, 0 };
    int dy[] = { 0, 0,-1, 1 };

    for (int i = 0; i < 4; i++) {
        int nx = x + dx[i], ny = y + dy[i];

        while (isInside(nx, ny)) {
            if (board[nx][ny].type == EMPTY) {
                moves.push_back({ x, y, nx, ny, EMPTY });
            }
            else {
                if (board[nx][ny].color != myColor)
                    moves.push_back({ x, y, nx, ny, EMPTY });
                break;
            }

            nx += dx[i];
            ny += dy[i];
        }
    }

    return moves;
}

vector<Move> ChessBoard::getBishopMoves(int x, int y) {
    vector<Move> moves;
    Color myColor = board[x][y].color;

    int dx[] = { -1,-1, 1, 1 };
    int dy[] = { -1, 1,-1, 1 };

    for (int i = 0; i < 4; i++) {
        int nx = x + dx[i], ny = y + dy[i];

        while (isInside(nx, ny)) {
            if (board[nx][ny].type == EMPTY) {
                moves.push_back({ x, y, nx, ny, EMPTY });
            }
            else {
                if (board[nx][ny].color != myColor)
                    moves.push_back({ x, y, nx, ny, EMPTY });
                break;
            }

            nx += dx[i];
            ny += dy[i];
        }
    }

    return moves;
}

vector<Move> ChessBoard::getQueenMoves(int x, int y) {
    vector<Move> moves;

    vector<Move> r = getRookMoves(x, y);
    vector<Move> b = getBishopMoves(x, y);

    moves.insert(moves.end(), r.begin(), r.end());
    moves.insert(moves.end(), b.begin(), b.end());

    return moves;
}

void ChessBoard::helperPromotion(vector<Move>& moveprom, int x, int y, int nx, int ny) {
    moveprom.push_back({ x, y, nx, ny, QUEEN });
    moveprom.push_back({ x, y, nx, ny, ROOK });
    moveprom.push_back({ x, y, nx, ny, BISHOP });
    moveprom.push_back({ x, y, nx, ny, KNIGHT });
}

vector<Move> ChessBoard::getPawnMoves(int x, int y) {
    vector<Move> moves;
    Color myColor = board[x][y].color;
    int dir = (myColor == WHITE) ? -1 : 1;

    int nx = x + dir, ny = y;

    if (isInside(nx, ny) && board[nx][ny].type == EMPTY) {
        if ((myColor == WHITE && nx == 0) || (myColor == BLACK && nx == 7))
            helperPromotion(moves, x, y, nx, ny);
        else
            moves.push_back({ x, y, nx, ny, EMPTY });

        int nx2 = x + 2 * dir;
        if (((myColor == WHITE && x == 6) || (myColor == BLACK && x == 1))
            && isInside(nx2, ny) && board[nx2][ny].type == EMPTY)
            moves.push_back({ x, y, nx2, ny, EMPTY });
    }

    int dcap[] = { -1, 1 };

    for (int d : dcap) {
        int cx = x + dir, cy = y + d;

        if (isInside(cx, cy) && board[cx][cy].type != EMPTY && board[cx][cy].color != myColor) {
            if ((myColor == WHITE && cx == 0) || (myColor == BLACK && cx == 7))
                helperPromotion(moves, x, y, cx, cy);
            else
                moves.push_back({ x, y, cx, cy, EMPTY });
        }
    }

    if (enp) {
        for (int d : dcap) {
            if (abs(y - enpc) == 1 && y + d == enpc) {
                if (myColor == WHITE && x == enpr && enpr == 3)
                    moves.push_back({ x, y, enpr - 1, enpc, EMPTY });

                if (myColor == BLACK && x == enpr && enpr == 4)
                    moves.push_back({ x, y, enpr + 1, enpc, EMPTY });
            }
        }
    }

    return moves;
}
vector<Move> ChessBoard::getKingMoves(int x, int y) { // defines king movement, including castling, because this source file was missing the function tail
    vector<Move> moves; // stores every pseudo-legal king move generated from this square
    Color myColor = board[x][y].color; // reads the king color so friendly pieces are not captured
    int dx[] = { -1,-1,-1, 0, 0, 1, 1, 1 }; // lists row offsets for the eight normal king directions
    int dy[] = { -1, 0, 1,-1, 1,-1, 0, 1 }; // lists column offsets for the eight normal king directions
    for (int i = 0; i < 8; i++) { // checks each normal king direction exactly once
        int nx = x + dx[i], ny = y + dy[i]; // computes the destination square for this king step
        if (isInside(nx, ny) && board[nx][ny].color != myColor) // allows the king step only if it stays on board and does not land on a friendly piece
            moves.push_back({ x, y, nx, ny, EMPTY }); // records the normal king move without promotion
    } // ends normal king move generation before castling checks
    static bool checkingCastlingSquares = false; // prevents recursive castling generation while enemy moves are used as an attack map
    if (checkingCastlingSquares) return moves; // returns only normal king moves during attack checks so castling is not treated as an attack
    auto isSquareUnderAttack = [&](int row, int col, Color enemyColor) { // creates a local helper for testing whether castling path squares are attacked
        bool previousCheckingCastlingSquares = checkingCastlingSquares; // remembers the guard so this helper can restore it after the scan
        checkingCastlingSquares = true; // disables nested castling generation while building the enemy attack list
        vector<Move> enemyMoves = getAllMoves(enemyColor); // gathers enemy pseudo-moves so any matching destination marks an attacked square
        checkingCastlingSquares = previousCheckingCastlingSquares; // restores the guard to its prior value after collecting enemy moves
        for (const Move& enemyMove : enemyMoves) { // scans all enemy moves looking for the target square
            if (enemyMove.toX == row && enemyMove.toY == col) return true; // reports an attack when an enemy move lands on the requested square
        } // finishes checking enemy moves for this square
        return false; // reports the square safe when no enemy move targets it
    }; // ends the local attack helper required for castling validation
    Color enemyColor = (myColor == WHITE) ? BLACK : WHITE; // determines which side attacks the king's castling path
    bool canWhiteCastleKingside = myColor == WHITE && x == 7 && y == 4 && !whiteKingMoved && !whiteRookHMoved && board[7][7].type == ROOK && board[7][7].color == WHITE && board[7][5].type == EMPTY && board[7][6].type == EMPTY && !isSquareUnderAttack(7, 4, enemyColor) && !isSquareUnderAttack(7, 5, enemyColor) && !isSquareUnderAttack(7, 6, enemyColor); // checks every white kingside castling condition before adding the move
    if (canWhiteCastleKingside) { // adds white kingside castling only when all required conditions pass
        moves.push_back({ 7, 4, 7, 6, EMPTY }); // encodes white kingside castling as the king moving two columns
    } // ends white kingside castling generation
    bool canWhiteCastleQueenside = myColor == WHITE && x == 7 && y == 4 && !whiteKingMoved && !whiteRookAMoved && board[7][0].type == ROOK && board[7][0].color == WHITE && board[7][1].type == EMPTY && board[7][2].type == EMPTY && board[7][3].type == EMPTY && !isSquareUnderAttack(7, 4, enemyColor) && !isSquareUnderAttack(7, 3, enemyColor) && !isSquareUnderAttack(7, 2, enemyColor); // checks every white queenside castling condition before adding the move
    if (canWhiteCastleQueenside) { // adds white queenside castling only when all required conditions pass
        moves.push_back({ 7, 4, 7, 2, EMPTY }); // encodes white queenside castling as the king moving two columns
    } // ends white queenside castling generation
    bool canBlackCastleKingside = myColor == BLACK && x == 0 && y == 4 && !blackKingMoved && !blackRookHMoved && board[0][7].type == ROOK && board[0][7].color == BLACK && board[0][5].type == EMPTY && board[0][6].type == EMPTY && !isSquareUnderAttack(0, 4, enemyColor) && !isSquareUnderAttack(0, 5, enemyColor) && !isSquareUnderAttack(0, 6, enemyColor); // checks every black kingside castling condition before adding the move
    if (canBlackCastleKingside) { // adds black kingside castling only when all required conditions pass
        moves.push_back({ 0, 4, 0, 6, EMPTY }); // encodes black kingside castling as the king moving two columns
    } // ends black kingside castling generation
    bool canBlackCastleQueenside = myColor == BLACK && x == 0 && y == 4 && !blackKingMoved && !blackRookAMoved && board[0][0].type == ROOK && board[0][0].color == BLACK && board[0][1].type == EMPTY && board[0][2].type == EMPTY && board[0][3].type == EMPTY && !isSquareUnderAttack(0, 4, enemyColor) && !isSquareUnderAttack(0, 3, enemyColor) && !isSquareUnderAttack(0, 2, enemyColor); // checks every black queenside castling condition before adding the move
    if (canBlackCastleQueenside) { // adds black queenside castling only when all required conditions pass
        moves.push_back({ 0, 4, 0, 2, EMPTY }); // encodes black queenside castling as the king moving two columns
    } // ends black queenside castling generation
    return moves; // returns normal king moves plus any legal castling moves
} // ends getKingMoves
vector<Move> ChessBoard::getAllMoves(Color player) { // defines pseudo-legal move collection for one side
    vector<Move> allMoves; // stores every pseudo-legal move found for the requested player
    for (int x = 0; x < 8; x++) { // scans each board row for pieces belonging to the player
        for (int y = 0; y < 8; y++) { // scans each board column in the current row
            if (board[x][y].type == EMPTY || board[x][y].color != player) continue; // skips empty squares and opponent pieces
            vector<Move> pieceMoves; // stores moves for the current piece before appending them to the full list
            switch (board[x][y].type) { // chooses the movement generator that matches the piece type
            case PAWN:   pieceMoves = getPawnMoves(x, y);   break; // generates pawn moves for pawns
            case ROOK:   pieceMoves = getRookMoves(x, y);   break; // generates rook moves for rooks
            case KNIGHT: pieceMoves = getKnightMoves(x, y); break; // generates knight moves for knights
            case BISHOP: pieceMoves = getBishopMoves(x, y); break; // generates bishop moves for bishops
            case QUEEN:  pieceMoves = getQueenMoves(x, y);  break; // generates queen moves for queens
            case KING:   pieceMoves = getKingMoves(x, y);   break; // generates king moves for kings
            default: continue; // ignores unexpected piece values without changing move generation
            } // ends the piece-type dispatch
            allMoves.insert(allMoves.end(), pieceMoves.begin(), pieceMoves.end()); // appends this piece's moves to the complete move list
        } // ends scanning columns for this row
    } // ends scanning the board for player pieces
    return allMoves; // returns every pseudo-legal move found for the requested player
} // ends getAllMoves
void ChessBoard::makeMove(Move move) { // defines move execution for real moves and search simulations
    redoStack = stack<BoardState>(); // clear redo history because a new move creates a new branch
    // Save state
    BoardState state; // creates a snapshot so undoMove can restore the current position later
    for (int i = 0; i < 8; i++) // copies each board row into the undo snapshot
        for (int j = 0; j < 8; j++) // copies each board column into the undo snapshot
            state.board[i][j] = board[i][j]; // saves this board cell before the move changes it
    state.enp = enp; // saves the en passant flag for undo
    state.enpr = enpr; // saves the en passant row for undo
    state.enpc = enpc; // saves the en passant column for undo
    state.whiteKingMoved = whiteKingMoved; // saves white king moved state so undo restores castling rights
    state.blackKingMoved = blackKingMoved; // saves black king moved state so undo restores castling rights
    state.whiteRookAMoved = whiteRookAMoved; // saves white queenside rook moved state so undo restores castling rights
    state.whiteRookHMoved = whiteRookHMoved; // saves white kingside rook moved state so undo restores castling rights
    state.blackRookAMoved = blackRookAMoved; // saves black queenside rook moved state so undo restores castling rights
    state.blackRookHMoved = blackRookHMoved; // saves black kingside rook moved state so undo restores castling rights
    history.push(state); // pushes the snapshot onto undo history before applying the move
    int x = move.fromX, y = move.fromY; // stores the starting square for clearer move execution
    int nx = move.toX, ny = move.toY; // stores the destination square for clearer move execution
    Piece movingPiece = board[x][y]; // captures the moving piece before its original square is cleared
    bool isCastlingMove = movingPiece.type == KING && x == nx && (ny == y + 2 || ny == y - 2); // detects castling by the king moving exactly two columns sideways
    bool prevEnp = enp; // saves the prior en passant flag for en passant capture checks
    int  prevEnpr = enpr; // saves the prior en passant row for en passant capture checks
    int  prevEnpc = enpc; // saves the prior en passant column for en passant capture checks
    enp = false; // clears en passant by default because only a fresh two-square pawn move re-enables it
    enpr = -1; // clears the en passant row when no new target exists
    enpc = -1; // clears the en passant column when no new target exists
    // En passant capture
    if (movingPiece.type == PAWN && prevEnp) { // checks whether a pawn can capture the previous en passant target
        if (movingPiece.color == WHITE && nx == prevEnpr - 1 && ny == prevEnpc) // detects white en passant capture landing square
            board[prevEnpr][prevEnpc] = { EMPTY, NONE }; // removes the captured black pawn from its original square
        if (movingPiece.color == BLACK && nx == prevEnpr + 1 && ny == prevEnpc) // detects black en passant capture landing square
            board[prevEnpr][prevEnpc] = { EMPTY, NONE }; // removes the captured white pawn from its original square
    } // ends en passant capture handling
    // Set en passant target
    if (movingPiece.type == PAWN) { // checks whether the moving piece can create a new en passant target
        if (movingPiece.color == WHITE && x == 6 && nx == 4) { enp = true; enpr = 4; enpc = ny; } // records white's two-square pawn move target
        if (movingPiece.color == BLACK && x == 1 && nx == 3) { enp = true; enpr = 3; enpc = ny; } // records black's two-square pawn move target
    } // ends en passant target setup
    if (movingPiece.type == KING && movingPiece.color == WHITE) whiteKingMoved = true; // blocks future white castling once the white king moves
    if (movingPiece.type == KING && movingPiece.color == BLACK) blackKingMoved = true; // blocks future black castling once the black king moves
    if (x == 7 && y == 0) whiteRookAMoved = true; // blocks white queenside castling once the original queenside rook square moves
    if (x == 7 && y == 7) whiteRookHMoved = true; // blocks white kingside castling once the original kingside rook square moves
    if (x == 0 && y == 0) blackRookAMoved = true; // blocks black queenside castling once the original queenside rook square moves
    if (x == 0 && y == 7) blackRookHMoved = true; // blocks black kingside castling once the original kingside rook square moves
    if (isCastlingMove && movingPiece.color == WHITE && nx == 7 && ny == 6) { // handles white kingside castling rook movement
        board[7][5] = board[7][7]; // moves the white kingside rook beside the castled king
        board[7][7] = { EMPTY, NONE }; // clears the rook's original kingside square
        whiteRookHMoved = true; // records that white's kingside rook has moved during castling
    } // ends white kingside castling rook movement
    if (isCastlingMove && movingPiece.color == WHITE && nx == 7 && ny == 2) { // handles white queenside castling rook movement
        board[7][3] = board[7][0]; // moves the white queenside rook beside the castled king
        board[7][0] = { EMPTY, NONE }; // clears the rook's original queenside square
        whiteRookAMoved = true; // records that white's queenside rook has moved during castling
    } // ends white queenside castling rook movement
    if (isCastlingMove && movingPiece.color == BLACK && nx == 0 && ny == 6) { // handles black kingside castling rook movement
        board[0][5] = board[0][7]; // moves the black kingside rook beside the castled king
        board[0][7] = { EMPTY, NONE }; // clears the rook's original kingside square
        blackRookHMoved = true; // records that black's kingside rook has moved during castling
    } // ends black kingside castling rook movement
    if (isCastlingMove && movingPiece.color == BLACK && nx == 0 && ny == 2) { // handles black queenside castling rook movement
        board[0][3] = board[0][0]; // moves the black queenside rook beside the castled king
        board[0][0] = { EMPTY, NONE }; // clears the rook's original queenside square
        blackRookAMoved = true; // records that black's queenside rook has moved during castling
    } // ends black queenside castling rook movement
    // Place piece (handle promotion)
    board[nx][ny] = (move.promotion != EMPTY) ? Piece{ move.promotion, movingPiece.color } : movingPiece; // places the moved piece or its promoted replacement on the destination
    board[x][y] = { EMPTY, NONE }; // clears the moving piece's original square after the move
} // ends makeMove
void ChessBoard::undoMove() { // defines undo by restoring the previous BoardState
    if (history.empty()) return; // does nothing when there is no earlier state to restore
    // Save current state to redoStack before undoing, so redo can restore it
    BoardState current; // creates a snapshot of the current position for redoMove
    for (int i = 0; i < 8; i++) // copies every board row into the redo snapshot
        for (int j = 0; j < 8; j++) // copies every board column into the redo snapshot
            current.board[i][j] = board[i][j]; // copy each cell of the board
    current.enp = enp; // save en passant flag
    current.enpr = enpr; // save en passant row
    current.enpc = enpc; // save en passant column
    current.whiteKingMoved = whiteKingMoved; // saves white king moved state so redo can restore castling rights
    current.blackKingMoved = blackKingMoved; // saves black king moved state so redo can restore castling rights
    current.whiteRookAMoved = whiteRookAMoved; // saves white queenside rook moved state so redo can restore castling rights
    current.whiteRookHMoved = whiteRookHMoved; // saves white kingside rook moved state so redo can restore castling rights
    current.blackRookAMoved = blackRookAMoved; // saves black queenside rook moved state so redo can restore castling rights
    current.blackRookHMoved = blackRookHMoved; // saves black kingside rook moved state so redo can restore castling rights
    redoStack.push(current); // push current state onto redo stack
    BoardState prev = history.top(); // reads the previous position that undo should restore
    history.pop(); // removes the restored position from undo history
    for (int i = 0; i < 8; i++) // restores each row from the previous state
        for (int j = 0; j < 8; j++) // restores each column from the previous state
            board[i][j] = prev.board[i][j]; // restores this board cell from undo history
    enp = prev.enp; // restores en passant flag from undo history
    enpr = prev.enpr; // restores en passant row from undo history
    enpc = prev.enpc; // restores en passant column from undo history
    whiteKingMoved = prev.whiteKingMoved; // restores white king moved state so castling rights undo correctly
    blackKingMoved = prev.blackKingMoved; // restores black king moved state so castling rights undo correctly
    whiteRookAMoved = prev.whiteRookAMoved; // restores white queenside rook moved state after undo
    whiteRookHMoved = prev.whiteRookHMoved; // restores white kingside rook moved state after undo
    blackRookAMoved = prev.blackRookAMoved; // restores black queenside rook moved state after undo
    blackRookHMoved = prev.blackRookHMoved; // restores black kingside rook moved state after undo
} // ends undoMove
void ChessBoard::redoMove() { // defines redo by replaying the latest state saved by undoMove
    if (redoStack.empty()) return; // If there is nothing to redo, do nothing
    BoardState current; // creates a snapshot of the current position so redo can be undone again
    for (int i = 0; i < 8; i++) // copies every row of the current board into undo history
        for (int j = 0; j < 8; j++) // copies every column of the current board into undo history
            current.board[i][j] = board[i][j]; // copy each board cell
    current.enp = enp; // save en passant flag
    current.enpr = enpr; // save en passant row
    current.enpc = enpc; // save en passant column
    current.whiteKingMoved = whiteKingMoved; // saves white king moved state so undo works after redo
    current.blackKingMoved = blackKingMoved; // saves black king moved state so undo works after redo
    current.whiteRookAMoved = whiteRookAMoved; // saves white queenside rook moved state so undo works after redo
    current.whiteRookHMoved = whiteRookHMoved; // saves white kingside rook moved state so undo works after redo
    current.blackRookAMoved = blackRookAMoved; // saves black queenside rook moved state so undo works after redo
    current.blackRookHMoved = blackRookHMoved; // saves black kingside rook moved state so undo works after redo
    history.push(current); // push to history so undo works after redo
    BoardState next = redoStack.top(); // get the state to restore
    redoStack.pop(); // remove it from the redo stack
    for (int i = 0; i < 8; i++) // restores every board row from the redo state
        for (int j = 0; j < 8; j++) // restores every board column from the redo state
            board[i][j] = next.board[i][j]; // restore each cell
    enp = next.enp; // restores en passant flag from the redo state
    enpr = next.enpr; // restores en passant row from the redo state
    enpc = next.enpc; // restores en passant column from the redo state
    whiteKingMoved = next.whiteKingMoved; // restores white king castling-right state from redo
    blackKingMoved = next.blackKingMoved; // restores black king castling-right state from redo
    whiteRookAMoved = next.whiteRookAMoved; // restores white queenside rook castling-right state from redo
    whiteRookHMoved = next.whiteRookHMoved; // restores white kingside rook castling-right state from redo
    blackRookAMoved = next.blackRookAMoved; // restores black queenside rook castling-right state from redo
    blackRookHMoved = next.blackRookHMoved; // restores black kingside rook castling-right state from redo
} // ends redoMove
bool ChessBoard::isKingInCheck(Color kingColor) { // checks whether the requested king is currently attacked
    int kx = -1, ky = -1; // starts with no king found so the scan can locate it
    for (int x = 0; x < 8 && kx == -1; x++) // scans rows until the king is found
        for (int y = 0; y < 8 && kx == -1; y++) // scans columns until the king is found
            if (board[x][y].color == kingColor && board[x][y].type == KING) // identifies the requested side's king
                kx = x, ky = y; // stores the king coordinates for attack checks
    if (kx == -1) return false; // treats a missing king as not in check to preserve existing behavior
    Color enemy = (kingColor == WHITE) ? BLACK : WHITE; // determines which side's attacks matter
    for (int x = 0; x < 8; x++) { // scans every row for enemy pieces
        for (int y = 0; y < 8; y++) { // scans every column for enemy pieces
            if (board[x][y].color != enemy) continue; // skips non-enemy pieces because they cannot check this king
            vector<Move> moves; // stores pseudo-moves for this enemy piece
            switch (board[x][y].type) { // chooses the movement generator for the enemy piece
            case PAWN:   moves = getPawnMoves(x, y);   break; // checks pawn attacks
            case ROOK:   moves = getRookMoves(x, y);   break; // checks rook attacks
            case KNIGHT: moves = getKnightMoves(x, y); break; // checks knight attacks
            case BISHOP: moves = getBishopMoves(x, y); break; // checks bishop attacks
            case QUEEN:  moves = getQueenMoves(x, y);  break; // checks queen attacks
            case KING:   moves = getKingMoves(x, y);   break; // checks king attacks
            default: continue; // ignores unexpected piece values
            } // ends enemy piece move generation
            for (const auto& m : moves) // scans each enemy move for a king capture square
                if (m.toX == kx && m.toY == ky) return true; // reports check when an enemy move reaches the king
        } // ends column scan for enemy attacks
    } // ends board scan for enemy attacks
    return false; // reports no check when no enemy move attacks the king
} // ends isKingInCheck
vector<Move> ChessBoard::getLegalMoves(Color player) { // filters pseudo-legal moves down to moves that do not leave the king in check
    stack<BoardState> savedRedoStack = redoStack; // preserves user redo history while this function simulates moves
    vector<Move> allMoves = getAllMoves(player); // gathers all pseudo-legal moves for the player
    vector<Move> legalMoves; // stores only moves that survive the king safety test
    for (const Move& m : allMoves) { // tests each pseudo-legal move one by one
        makeMove(m); // temporarily applies the move so the king safety check can inspect the result
        if (!isKingInCheck(player)) // keeps only moves that do not leave the player's king attacked
            legalMoves.push_back(m); // records the move as legal
        undoMove(); // restores the board after the temporary move
    } // ends legal move filtering
    redoStack = savedRedoStack; // restores user redo history after internal simulations changed it
    return legalMoves; // returns all legal moves for the requested player
} // ends getLegalMoves
bool ChessBoard::isCheckmate(Color player) { // checks whether the player is in check with no legal escape
    return isKingInCheck(player) && getLegalMoves(player).empty(); // preserves existing checkmate logic
} // ends isCheckmate
bool ChessBoard::isStalemate(Color player) { // checks whether the player has no legal move while not in check
    return !isKingInCheck(player) && getLegalMoves(player).empty(); // preserves existing stalemate logic
} // ends isStalemate
int ChessBoard::evaluateBoard() { // evaluates material balance for the AI search
    int score = 0; // starts the score at equal material
    for (int x = 0; x < 8; x++) { // scans every board row for material
        for (int y = 0; y < 8; y++) { // scans every board column for material
            Piece p = board[x][y]; // reads the piece on this square
            int value = 0; // starts this square's material value at zero
            switch (p.type) { // chooses a material value from the piece type
            case PAWN:   value = 1;  break; // values pawns at one point
            case KNIGHT: value = 3;  break; // values knights at three points
            case BISHOP: value = 3;  break; // values bishops at three points
            case ROOK:   value = 5;  break; // values rooks at five points
            case QUEEN:  value = 9;  break; // values queens at nine points
            case KING:   value = 90; break; // values kings highly so the search strongly prefers king safety
            default: continue; // ignores empty squares and unexpected values
            } // ends material lookup
            score += (p.color == WHITE) ? value : -value; // adds white material and subtracts black material
        } // ends column material scan
    } // ends board material scan
    return score; // returns the material score used by minimax
} // ends evaluateBoard
int ChessBoard::minimax(int depth, Color player, int alpha, int beta) { // searches moves recursively using minimax with alpha-beta pruning
    stack<BoardState> savedRedoStack = redoStack; // preserves user redo history while minimax simulates moves
    if (depth == 0) { // stops recursion when the requested search depth is reached
        int score = evaluateBoard(); // evaluates the leaf position exactly as before
        redoStack = savedRedoStack; // restores redo history before returning from the search leaf
        return score; // returns the evaluated leaf score
    } // ends depth-zero base case
    vector<Move> moves = getLegalMoves(player); // gathers legal moves for the side to move
    if (moves.empty()) { // handles checkmate and stalemate terminal positions
        int terminalScore = isKingInCheck(player) ? ((player == WHITE) ? -100000 : 100000) : 0; // preserves existing terminal scoring
        redoStack = savedRedoStack; // restores redo history before returning terminal score
        return terminalScore; // returns checkmate or stalemate score
    } // ends terminal-position handling
    Color next = (player == WHITE) ? BLACK : WHITE; // switches the side to move for the next ply
    if (player == WHITE) { // maximizes score for white
        int best = -1000000; // starts white's best score below any expected result
        for (const Move& m : moves) { // tries each legal white move
            makeMove(m); // temporarily applies this move for recursive search
            best = max(best, minimax(depth - 1, next, alpha, beta)); // keeps the best score white can force
            undoMove(); // restores the board after the temporary search move
            alpha = max(alpha, best); // raises alpha after finding a better maximizing line
            if (alpha >= beta) break; // prunes when black already has a better alternative
        } // ends white move search
        redoStack = savedRedoStack; // restores redo history after white search simulations
        return best; // returns white's best score
    } // ends white maximizing branch
    else { // minimizes score for black
        int best = 1000000; // starts black's best score above any expected result
        for (const Move& m : moves) { // tries each legal black move
            makeMove(m); // temporarily applies this move for recursive search
            best = min(best, minimax(depth - 1, next, alpha, beta)); // keeps the best score black can force
            undoMove(); // restores the board after the temporary search move
            beta = min(beta, best); // lowers beta after finding a better minimizing line
            if (alpha >= beta) break; // prunes when white already has a better alternative
        } // ends black move search
        redoStack = savedRedoStack; // restores redo history after black search simulations
        return best; // returns black's best score
    } // ends black minimizing branch
} // ends minimax
Move ChessBoard::getBestMove(Color player, int depth) { // chooses the AI move by searching legal moves
    stack<BoardState> savedRedoStack = redoStack; // preserves user redo history while AI move search simulates moves
    vector<Move> moves = getLegalMoves(player); // gathers legal candidate moves for the AI side
    if (moves.empty()) { // handles positions with no legal AI move
        redoStack = savedRedoStack; // restores redo history before returning a default move
        return Move{}; // returns an empty move when no legal move exists
    } // ends no-move handling
    Move bestMove = moves[0]; // initializes the best move with the first legal candidate
    int  bestVal = (player == WHITE) ? -1000000 : 1000000; // initializes the comparison score based on maximizing or minimizing side
    Color next = (player == WHITE) ? BLACK : WHITE; // identifies the opponent for the recursive search
    for (const Move& m : moves) { // searches each candidate move
        makeMove(m); // temporarily applies the candidate move
        int val = minimax(depth - 1, next, -1000000, 1000000); // scores the candidate move with minimax
        undoMove(); // restores the board after scoring the candidate
        if ((player == WHITE && val > bestVal) || (player == BLACK && val < bestVal)) { // checks whether this candidate is better for the side to move
            bestVal = val; // records the improved score
            bestMove = m; // records the improved move
        } // ends best-move update
    } // ends candidate search
    redoStack = savedRedoStack; // restores redo history after AI search simulations
    return bestMove; // returns the best move found by the search
} // ends getBestMove
