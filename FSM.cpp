#include <iostream>
#include <cmath>
#include <cstdlib>
#include <vector>
#include "FSM.hpp"
using namespace std;

void FSM::pick_piece(Chess_PieceState pick){
    if (pick == Chess_PieceState::PAWN){
        setCPU(Chess_PieceState::PAWN);
    } else if (pick == Chess_PieceState::BISHOP){
        setCPU(Chess_PieceState::BISHOP);
    } else if (pick == Chess_PieceState::ROOK){
        setCPU(Chess_PieceState::ROOK);
    } else if (pick == Chess_PieceState::KING){
        setCPU(Chess_PieceState::KING);
    } else if (pick == Chess_PieceState::QUEEN){
        setCPU(Chess_PieceState::QUEEN);
    } else if (pick == Chess_PieceState::KNIGHT){
        setCPU(Chess_PieceState::KNIGHT);
    }
}

bool FSM::isPicked(Chess_PieceState picking){
    pick_piece(picking);
    state = DIRECTION;
    return true;
}

bool FSM::pick_coordinate(Chess_Piece* chess_piece, string coord, int playerNumber) {
    if (state == DIRECTION && chess != nullptr && chess_piece != nullptr) {
        if (coord.length() == 2 && coord[0] >= 'A' && coord[0] <= 'H' && coord[1] >= '1' && coord[1] <= '8') {
            bool move = chess->moveChess_Piece_To_Coordinate(chess_piece, coord, playerNumber);
            return move;
        }
    }
    return false;
}

Chess_Piece* FSM::findPieceBySymbol(string symbol) {
    if (cpuPlayer == nullptr) return nullptr;

    vector<Chess_Piece*> matches;
    const vector<Chess_Piece*> pieces = cpuPlayer->getChess_Pieces();
    for (size_t i = 0; i < pieces.size(); i++) {
        if (pieces[i] != nullptr && pieces[i]->getSymbol() == symbol) {
            matches.push_back(pieces[i]);
        }
    }

    if (matches.empty()) return nullptr;
    return matches[rand() % matches.size()];
}

void FSM::update(){
    int cpuPlayerNumber = 2;
    bool hasMoved = false;
    int attempts = 0;
    while (!hasMoved && attempts < 200){
        attempts++;
        Chess_Piece* pawn_pick = findPieceBySymbol("P");
        Chess_Piece* rook_pick = findPieceBySymbol("R");
        Chess_Piece* king_pick = findPieceBySymbol("K");
        Chess_Piece* queen_pick = findPieceBySymbol("Q"); 
        Chess_Piece* bishop_pick = findPieceBySymbol("B");
        Chess_Piece* knight_pick = findPieceBySymbol("S");
        
        state = PICK;
        second_state = static_cast<Chess_PieceState>(rand() % 6); //for picking a chess piece
        third_state = static_cast<ChessCoordinates>(rand() % 8); //for picking a coordinate
        switch(state){
            case PICK: {
                switch(second_state){
                    case PAWN:{
                        if (isPicked(PAWN)){
                            switch(state){
                                case DIRECTION: {
                                    if (pawn_pick != nullptr){
                                        if (third_state == ChessCoordinates::NORTH || third_state == ChessCoordinates::SOUTH){
                                            string currentCoord = pawn_pick->getCoordinate();
                                            for (char col = 'A'; col <= 'H' && !hasMoved; col++) {
                                                for (char row = '1'; row <= '8' && !hasMoved; row++) {
                                                    int colDiff = col - currentCoord[0];
                                                    int rowDiff = row - currentCoord[1];

                                                    bool isNorth = (third_state == ChessCoordinates::NORTH && colDiff == 0 && rowDiff > 0 && rowDiff <= 2);
                                                    bool isSouth = (third_state == ChessCoordinates::SOUTH && colDiff == 0 && rowDiff < 0 && rowDiff >= -2);
                                                
                                                    if (isNorth || isSouth){
                                                        string targetCoord = "";
                                                        targetCoord += col;
                                                        targetCoord += row;
                                                        hasMoved = pick_coordinate(pawn_pick, targetCoord, cpuPlayerNumber);
                                                    }
                                                }
                                            }
                                        } else if (third_state == ChessCoordinates::NE || third_state == ChessCoordinates::NW || third_state == ChessCoordinates::SE || third_state == ChessCoordinates::SW){
                                            string currentCoord = pawn_pick->getCoordinate();
                                            for (char col = 'A'; col <= 'H' && !hasMoved; col++) {
                                                for (char row = '1'; row <= '8' && !hasMoved; row++) {
                                                    int colDiff = col - currentCoord[0];
                                                    int rowDiff = row - currentCoord[1];

                                                    if (abs(colDiff) != 1 || abs(rowDiff) != 1) {
                                                        continue;
                                                    }

                                                    bool isNE = (third_state == ChessCoordinates::NE && colDiff == 1 && rowDiff == 1);
                                                    bool isNW = (third_state == ChessCoordinates::NW && colDiff == -1 && rowDiff == 1);
                                                    bool isSE = (third_state == ChessCoordinates::SE && colDiff == 1 && rowDiff == -1);
                                                    bool isSW = (third_state == ChessCoordinates::SW && colDiff == -1 && rowDiff == -1);

                                                    if (isNE || isNW || isSE || isSW) {
                                                        string targetCoord = "";
                                                        targetCoord += col;
                                                        targetCoord += row;
                                                        hasMoved = pick_coordinate(pawn_pick, targetCoord, cpuPlayerNumber);
                                                    }
                                                }
                                            }
                                        }
                                    }
                                    break;
                                } default:
                                    break;
                            }
                        }
                        break;
                    } case ROOK: {
                        if (isPicked(ROOK)){
                            switch(state){
                                case DIRECTION: {
                                    if (rook_pick != nullptr) {
                                        if (third_state == ChessCoordinates::NORTH || third_state == ChessCoordinates::EAST){
                                            string currentCoord = rook_pick->getCoordinate();
                                            for (char col = 'A'; col <= 'H' && !hasMoved; col++){
                                                for (char row = '1'; row <= '8' && !hasMoved; row++){
                                                    int colDiff = col - currentCoord[0];
                                                    int rowDiff = row - currentCoord[1];

                                                    if (colDiff == 0 && rowDiff == 0){
                                                        continue;
                                                    }

                                                    bool isNorth = (third_state == ChessCoordinates::NORTH && colDiff == 0 && rowDiff > 0);
                                                    bool isEast = (third_state == ChessCoordinates::EAST && colDiff > 0 && rowDiff == 0);

                                                    if (isNorth || isEast){
                                                        string targetCoord = "";
                                                        targetCoord += col;
                                                        targetCoord += row;
                                                        hasMoved = pick_coordinate(rook_pick, targetCoord, cpuPlayerNumber);
                                                    }
                                                }
                                            }
                                        } else if (third_state == ChessCoordinates::SOUTH || third_state == ChessCoordinates::WEST){
                                            string currentCoord = rook_pick->getCoordinate();
                                            for (char col = 'A'; col <= 'H' && !hasMoved; col++){
                                                for (char row = '1'; row <= '8' && !hasMoved; row++){
                                                    int colDiff = col - currentCoord[0];
                                                    int rowDiff = row - currentCoord[1];

                                                    if (colDiff == 0 && rowDiff == 0){
                                                        continue;
                                                    }

                                                    bool isSouth = (third_state == ChessCoordinates::SOUTH && colDiff == 0 && rowDiff < 0);
                                                    bool isWest = (third_state == ChessCoordinates::WEST && colDiff < 0 && rowDiff == 0);

                                                    if (isSouth || isWest){
                                                        string targetCoord = "";
                                                        targetCoord += col;
                                                        targetCoord += row;
                                                        hasMoved = pick_coordinate(rook_pick, targetCoord, cpuPlayerNumber);
                                                    }
                                                }
                                            }
                                        }
                                    }
                                    break;
                                } default:
                                    break;
                            }
                        }
                        break;
                    } case KING: {
                        if (isPicked(KING)){
                            switch(state){
                                case DIRECTION:{
                                    if (king_pick != nullptr){
                                        string currentCoord = king_pick->getCoordinate();
                                        for (char col = 'A'; col <= 'H' && !hasMoved; col++) {
                                            for (char row = '1'; row <= '8' && !hasMoved; row++) {
                                                int colDiff = col - currentCoord[0];
                                                int rowDiff = row - currentCoord[1];

                                                if (abs(colDiff) > 1 || abs(rowDiff) > 1 || (colDiff == 0 && rowDiff == 0)) {
                                                    continue;
                                                }

                                                bool isNorth = (third_state == ChessCoordinates::NORTH && colDiff == 0  && rowDiff == 1);
                                                bool isSouth = (third_state == ChessCoordinates::SOUTH && colDiff == 0  && rowDiff == -1);
                                                bool isEast = (third_state == ChessCoordinates::EAST  && colDiff == 1  && rowDiff == 0);
                                                bool isWest = (third_state == ChessCoordinates::WEST  && colDiff == -1 && rowDiff == 0);
                                                bool isNE = (third_state == ChessCoordinates::NE    && colDiff == 1  && rowDiff == 1);
                                                bool isNW = (third_state == ChessCoordinates::NW    && colDiff == -1 && rowDiff == 1);
                                                bool isSE = (third_state == ChessCoordinates::SE    && colDiff == 1  && rowDiff == -1);
                                                bool isSW = (third_state == ChessCoordinates::SW    && colDiff == -1 && rowDiff == -1);

                                                if (isNorth || isSouth || isEast || isWest || isNE || isNW || isSE || isSW) {
                                                    string targetCoord = "";
                                                    targetCoord += col;
                                                    targetCoord += row;
                                                    hasMoved = pick_coordinate(king_pick, targetCoord, cpuPlayerNumber);
                                                }                         
                                            }
                                        }
                                    }
                                    break;
                                } default:
                                    break;
                            } 
                        }
                        break;
                    } case QUEEN: {
                        if (isPicked(QUEEN)){
                            switch(state){
                                case DIRECTION:{
                                    if (queen_pick != nullptr){
                                        string currentCoord = queen_pick->getCoordinate();
                                        for (char col = 'A'; col <= 'H' && !hasMoved; col++){
                                            for (char row = '1'; row <= '8' && !hasMoved; row++){
                                                int colDiff = col - currentCoord[0];
                                                int rowDiff = row - currentCoord[1];

                                                if (colDiff == 0 && rowDiff == 0){
                                                    continue;
                                                }

                                                bool isDiagonal = (abs(colDiff) == abs(rowDiff));
                                        
                                                bool isNorth = (third_state == ChessCoordinates::NORTH && colDiff == 0 && rowDiff > 0);
                                                bool isSouth = (third_state == ChessCoordinates::SOUTH && colDiff == 0 && rowDiff < 0);
                                                bool isEast = (third_state == ChessCoordinates::EAST  && colDiff > 0 && rowDiff == 0);
                                                bool isWest = (third_state == ChessCoordinates::WEST  && colDiff < 0 && rowDiff == 0);

                                                bool isNE = (third_state == ChessCoordinates::NE && isDiagonal && colDiff > 0 && rowDiff > 0);
                                                bool isNW = (third_state == ChessCoordinates::NW && isDiagonal && colDiff < 0 && rowDiff > 0);
                                                bool isSE = (third_state == ChessCoordinates::SE && isDiagonal && colDiff > 0 && rowDiff < 0);
                                                bool isSW = (third_state == ChessCoordinates::SW && isDiagonal && colDiff < 0 && rowDiff < 0);

                                                if (isNorth || isSouth || isEast || isWest || isNE || isNW || isSE || isSW) {
                                                    string targetCoord = "";
                                                    targetCoord += col;
                                                    targetCoord += row;
                                                    hasMoved = pick_coordinate(queen_pick, targetCoord, cpuPlayerNumber);
                                                }
                                            }
                                        }
                                    }
                                    break;
                                } default:
                                    break;
                            }
                        }
                        break;
                    } case BISHOP: {
                        if (isPicked(BISHOP)){
                            switch(state){
                                case DIRECTION:{
                                    if (bishop_pick != nullptr){
                                        string currentCoord = bishop_pick->getCoordinate();
                                        for (char col = 'A'; col <= 'H' && !hasMoved; col++){
                                            for (char row = '1'; row <= '8' && !hasMoved; row++){
                                                int colDiff = col - currentCoord[0];
                                                int rowDiff = row - currentCoord[1];

                                                if (colDiff == 0 && rowDiff == 0){
                                                    continue;
                                                }

                                                bool isDiagonal = (abs(colDiff) == abs(rowDiff));

                                                bool isNE = (third_state == ChessCoordinates::NE && isDiagonal && colDiff > 0 && rowDiff > 0);
                                                bool isNW = (third_state == ChessCoordinates::NW && isDiagonal && colDiff < 0 && rowDiff > 0);
                                                bool isSE = (third_state == ChessCoordinates::SE && isDiagonal && colDiff > 0 && rowDiff < 0);
                                                bool isSW = (third_state == ChessCoordinates::SW && isDiagonal && colDiff < 0 && rowDiff < 0);
                                    
                                                if (isNE || isNW || isSE || isSW){
                                                    string targetCoord = "";
                                                    targetCoord += col;
                                                    targetCoord += row;
                                                    hasMoved = pick_coordinate(bishop_pick, targetCoord, cpuPlayerNumber);
                                                }
                                            }
                                        }
                                    }
                                    break;
                                } default:
                                    break;
                            }
                        }
                        break;
                    } case KNIGHT: {
                        if (isPicked(KNIGHT)){
                            switch(state){
                                case DIRECTION: { //Reference from Gemini
                                    if (knight_pick != nullptr){
                                        string currentCoord = knight_pick->getCoordinate();

                                        for (char col = 'A'; col <= 'H' && !hasMoved; col++) {
                                            for (char row = '1'; row <= '8' && !hasMoved; row++) {
                                                int colDiff = col - currentCoord[0];
                                                int rowDiff = row - currentCoord[1];

                            
                                                bool isLShape = (abs(colDiff) == 2 && abs(rowDiff) == 1) || 
                                                            (abs(colDiff) == 1 && abs(rowDiff) == 2);

                                                if (!isLShape) {
                                                    continue;
                                                }

                                                bool isNorth = (third_state == ChessCoordinates::NORTH && colDiff == 1  && rowDiff == 2);
                                                bool isNW = (third_state == ChessCoordinates::NW    && colDiff == -1 && rowDiff == 2);
                                                bool isSouth = (third_state == ChessCoordinates::SOUTH && colDiff == -1 && rowDiff == -2);
                                                bool isSE = (third_state == ChessCoordinates::SE    && colDiff == 1  && rowDiff == -2);
                                                bool isEast = (third_state == ChessCoordinates::EAST  && colDiff == 2  && rowDiff == -1);
                                                bool isNE = (third_state == ChessCoordinates::NE    && colDiff == 2  && rowDiff == 1);
                                                bool isWest = (third_state == ChessCoordinates::WEST  && colDiff == -2 && rowDiff == 1);
                                                bool isSW = (third_state == ChessCoordinates::SW    && colDiff == -2 && rowDiff == -1);

                                                if (isNorth || isNW || isSouth || isSE || isEast || isNE || isWest || isSW) {
                                                    string targetCoord = "";
                                                    targetCoord += col;
                                                    targetCoord += row;
                                                    hasMoved = pick_coordinate(knight_pick, targetCoord, cpuPlayerNumber);
                                                }
                                            }
                                        }
                                    }
                                    break;
                                } default:
                                    break;
                            }
                        }
                        break;
                    } default:
                        break;
                }
                break;
            } default:
                break;
        }
    }
}