#pragma once

#include <cstdint>
#include <cstddef>
#include <cmath>
#include <string>
#include <vector>

#include <iostream>
#include <stdexcept>

#include "../init.hpp"
#include "utils.hpp"

using namespace std::literals;

// represents a board state/position
// includes piece location, turn, castling allowed, en passant allowed
class Board final
{

    public:

        // creates an empty board
        // use copy ctor on Board::startingBoard to create board from starting position
        Board();

        // create board from a custom position
        Board(uint64_t position[12]);

        // move a piece
        void move(Color color, PieceType pieceType, unsigned from, unsigned to);

        // promote a pawn
        void movePromotion(Color color, unsigned from, unsigned to, PieceType promoteTo);

        // castle
        void moveCastle(Color color, Castle castle);

        // get whose turn is it
        Color getTurn() const;

        // get all possible moves for the current turn
        std::vector<Move> getLegalMoves() const;

        uint64_t getPieces(Color color, PieceType type) const;

        uint64_t getWhitePawns() const;

        uint64_t getWhiteKnights() const;

        uint64_t getWhiteBishops() const;

        uint64_t getWhiteRooks() const;

        uint64_t getWhiteQueens() const;

        uint64_t getWhiteKing() const;

        uint64_t getBlackPawns() const;

        uint64_t getBlackKnights() const;

        uint64_t getBlackBishops() const;

        uint64_t getBlackRooks() const;

        uint64_t getBlackQueens() const;

        uint64_t getBlackKing() const;

        uint64_t getAllWhitePieces() const;

        uint64_t getAllBlackPieces() const;

        uint64_t getAllPieces() const;

        std::string getBoardAsString() const;

        static uint64_t startingPosition[12];

        static Board startingBoard;

        // file = column, rank = row
        // 0 = A file, 7 = H file
        // 0 = 1st rank, 7 = 8th rank
        static uint64_t toBitIndex(uint8_t file, uint8_t rank);

        // coordinates using lettered files and numbered ranks
        // e.g. g3 -> 18
        static uint64_t toBitIndex(std::string_view coords);

    private:

        // access using m_colorBitboards[toBitboardIndex(color, pieceType)]
        uint64_t m_bitboards[12];

        // access using m_colorBitboards[(int)color]
        uint64_t m_colorBitboards[2];

        // whose turn is it
        // note: turn is updated only in public (not private) move methods
        Color m_turn;

        // access using m_colorBitboard[(int)color]
        bool m_hasCastled[2];

        // indicates whether the current player (indicated by m_turn) can en passant
        bool m_canEnPassant;
        
        void move(int color, int pieceType, unsigned from, unsigned to);

        // abcdefgh files
        static std::string s_coordsLetters;

        static size_t toBitboardIndex(Color color, PieceType pieceType);

        static size_t toBitboardIndex(int color, int pieceType);

        static size_t toBitboardIndex(int color, PieceType pieceType);

};

inline std::string Board::s_coordsLetters { "abcdefgh" };

inline Color Board::getTurn() const
{
    return m_turn;
}

inline uint64_t Board::getPieces(Color color, PieceType pieceType) const
{
    return m_bitboards[((int)color * 6) + (int)pieceType];
}

inline uint64_t Board::getWhitePawns() const
{
    return m_bitboards[0];
}

inline uint64_t Board::getWhiteKnights() const
{
    return m_bitboards[1];
}

inline uint64_t Board::getWhiteBishops() const
{
    return m_bitboards[2];
}

inline uint64_t Board::getWhiteRooks() const
{
    return m_bitboards[3];
}

inline uint64_t Board::getWhiteQueens() const
{
    return m_bitboards[4];
}

inline uint64_t Board::getWhiteKing() const
{
    return m_bitboards[5];
}

inline uint64_t Board::getBlackPawns() const
{
    return m_bitboards[6];
}

inline uint64_t Board::getBlackKnights() const
{
    return m_bitboards[7];
}

inline uint64_t Board::getBlackBishops() const
{
    return m_bitboards[8];
}

inline uint64_t Board::getBlackRooks() const
{
    return m_bitboards[9];
}

inline uint64_t Board::getBlackQueens() const
{
    return m_bitboards[10];
}

inline uint64_t Board::getBlackKing() const
{
    return m_bitboards[11];
}

inline uint64_t Board::getAllWhitePieces() const
{
    return m_bitboards[0] | m_bitboards[1] | m_bitboards[2] | m_bitboards[3] | m_bitboards[4] | m_bitboards[5];
}

inline uint64_t Board::getAllBlackPieces() const
{
    return m_bitboards[6] | m_bitboards[7] | m_bitboards[8] | m_bitboards[9] | m_bitboards[10] | m_bitboards[11];
}

inline uint64_t Board::getAllPieces() const
{
    return getAllWhitePieces() | getAllBlackPieces();
}

inline uint64_t Board::toBitIndex(uint8_t file, uint8_t rank)
{
    return (rank * 8ULL) + (7ULL - file);
}

inline uint64_t Board::toBitIndex(std::string_view coords)
{
    return (std::stoull(coords[1] + ""s) * 8ULL - 8) + (7ULL - Board::s_coordsLetters.find(coords[0]));
}

inline size_t Board::toBitboardIndex(Color color, PieceType pieceType)
{
    return ((int)color * 6) + (int)pieceType;
}

inline size_t Board::toBitboardIndex(int color, int pieceType)
{
    return (color * 6) + pieceType;
}

inline size_t Board::toBitboardIndex(int color, PieceType pieceType)
{
    return (color * 6) + (int)pieceType;
}
