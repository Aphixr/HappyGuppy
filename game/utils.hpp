#pragma once

enum class Color : unsigned { White, Black };
enum class PieceType : unsigned { Pawn, Knight, Bishop, Rook, Queen, King };
enum class Castle : unsigned { Short, Long };

// represents move data
// castling is represented as a king moving two squares to the left or right
// castling short is 3-1 or 59-57, castling long is 3-5 or 59-61
// en passant is represented as a pawn moving diagonally once
// en passant is from the 5th/4th rank (32..39)/(24..31) to the 6th/3rd rank (40..47)/(16-23)
// promotion is represented with the derived struct below
struct Move
{
    Color color { };
    PieceType pieceType { };
    unsigned from { };
    unsigned to { };
};

// default promotion is to queen
struct MovePromotion : Move
{
    PieceType pieceType { PieceType::Pawn };
    PieceType promoteTo { PieceType::Queen };
};

// overloading operator ^= to switch players (black and white)
// example: turn ^= 1
inline Color& operator^=(Color& a, unsigned b)
{
    return a = static_cast<Color>((unsigned)a ^ b);
}

// overloading operator ^ to get the opposite player
// example: color ^ 1
inline Color operator^(Color& a, unsigned b)
{
    return static_cast<Color>((unsigned)a ^ b);
}
