#pragma once

#include "Chess.hpp"
#include "Chess_Piece.hpp"
#include "Pawn.hpp"
#include "Rook.hpp"
#include "Knight.hpp"
#include "Bishop.hpp"
#include "King.hpp"
#include "Queen.hpp"
#include "Player.hpp"
#include <iostream>
#include <string>
#include <memory>
using namespace std;

enum ChessState {
    PICK, DIRECTION
};

enum Chess_PieceState{
    PAWN, ROOK, KING, QUEEN, BISHOP, KNIGHT
};

enum ChessCoordinates{
    NORTH, EAST, SOUTH, WEST, NE, NW, SE, SW
};

class FSM{
    public:
        ChessState state;
        ChessState currentState;
        Chess_PieceState second_state;
        ChessCoordinates third_state;

        Chess* chess = nullptr;
        Player* cpuPlayer = nullptr;
        int cpuPlayerNumber = 2;

        FSM(){}
        FSM(Chess* c, Player* p, int num) : chess(c), cpuPlayer(p), cpuPlayerNumber(num) {}
        void pick_piece(Chess_PieceState pick);
        bool isPicked(Chess_PieceState picking);
        bool pick_coordinate(Chess_Piece* chess_piece, string coord, int playerNumber);
        void update();
        void setCPU(Chess_PieceState ss) { second_state = ss; }
        Chess_Piece* findPieceBySymbol(std::string symbol);
};