#include "board.hpp"

using namespace std::literals;

Board::Board()
    : m_bitboards { }
    , m_colorBitboards { }
    , m_turn { Color::White }
    , m_hasCastled { false, false }
    , m_canEnPassant { false }
{
}

Board::Board(uint64_t position[12])
    : m_bitboards { position[0], position[1], position[2], position[3], position[4], position[5], position[6], position[7], position[8], position[9], position[10], position[11] }
    , m_colorBitboards { position[0] | position[1] | position[2] | position[3] | position[4] | position[5], position[6] | position[7] | position[8] | position[9] | position[10] | position [11] }
    , m_turn { Color::White }
    , m_hasCastled { false, false }
    , m_canEnPassant { false }
{
}

// public move
void Board::move(Color color, PieceType pieceType, unsigned from, unsigned to)
{
    move((int)color, (int)pieceType, from, to);
    
    // update turn
    m_turn ^= 1;
}

// private move
// TODO: make en passant work
void Board::move(int color, int pieceType, unsigned from, unsigned to)
{
#ifdef SAFE_MODE
    if (from >= 64)
        throw std::invalid_argument { "From index out of bounds: "s + std::to_string(from) };
    if (to >= 64)
        throw std::invalid_argument { "To index out of bounds"s + std::to_string(to) };
    if ((m_bitboards[toBitboardIndex(color, pieceType)] & (1ULL << from)) ^ (1ULL << from))
        throw std::invalid_argument {
            "There is no color-"s + std::to_string(color) + " piece-" + std::to_string(pieceType) + " at "s + std::to_string(from) };
    if (m_colorBitboards[(int)color] & (1ULL << to))
        throw std::invalid_argument {
            "Cannot move color-" + std::to_string(color) + " piece-" + std::to_string(pieceType) + " to color-" + std::to_string(color) + " occupied square at " + std::to_string(to) };
#endif

    uint64_t fromMask { 1ULL << from };
    uint64_t toMask { 1ULL << to };
    uint64_t moveMask { fromMask | toMask };

    unsigned other { (unsigned)color ^ 1 };

    // move the piece on the specified bitboard
    m_bitboards[toBitboardIndex(color, pieceType)] ^= moveMask;

    // update bitboard for this color
    m_colorBitboards[color] ^= moveMask;

    // check if `to` location captures opponent piece
    // update bitboards if true
    if (m_colorBitboards[other] & toMask)
    {
        for (size_t i { other * 6 }; i < other * 6 + 6; i++)
        {
            if (m_bitboards[i] & toMask)
            {
                m_bitboards[i] &= ~toMask;
                m_colorBitboards[other] &= ~toMask;
                break;
            }
        }
    }
}

// public promotion move
void Board::movePromotion(Color color, unsigned from, unsigned to, PieceType promoteTo)
{
#ifdef SAFE_MODE
    if (promoteTo == PieceType::Pawn || promoteTo == PieceType::King)
        throw std::invalid_argument { "Cannot promote pawn to pawn or king" };
#endif

    move((int)color, (int)PieceType::Pawn, from, to);

    // remove moved pawn from board
    m_bitboards[toBitboardIndex(color, PieceType::Pawn)] &= ~(1ULL << to);

    // replace pawn with promotion
    m_bitboards[toBitboardIndex(color, promoteTo)] ^= 1ULL << to;

    // update turn
    m_turn ^= 1;
}

// public castle move
void Board::moveCastle(Color color, Castle castle)
{
#ifdef SAFE_MODE
    if (m_hasCastled[(int)color])
        throw std::invalid_argument { "Already castled" };
#endif

    int colorAsInt { (int)color };

    if (castle == Castle::Short)
    {
        move(colorAsInt, (int)PieceType::King, (colorAsInt * 56) + 3, (colorAsInt * 56) + 1);
        move(colorAsInt, (int)PieceType::Rook, (colorAsInt * 56), (colorAsInt * 56) + 2);
    }
    else // (castle == Castle::Long)
    {
        move(colorAsInt, (int)PieceType::King, (colorAsInt * 56) + 3, (colorAsInt * 56) + 5);
        move(colorAsInt, (int)PieceType::Rook, (colorAsInt * 56) + 7, (colorAsInt * 56) + 4);
    }

    m_hasCastled[colorAsInt] = true;
    
    // update turn
    m_turn ^= 1;
}

std::string Board::getBoardAsString() const
{
    std::string str ( 64, '.' );
    for (size_t i { 0 }; i < 12; i++)
    {
        for (size_t j { 0 }; j < 64; j++)
        {
            if (!(m_bitboards[i] & (1ULL << (63 - j))))
                continue;
            
            switch (i)
            {
                case 0:  str[j] = 'P'; break;
                case 1:  str[j] = 'N'; break;
                case 2:  str[j] = 'B'; break;
                case 3:  str[j] = 'R'; break;
                case 4:  str[j] = 'Q'; break;
                case 5:  str[j] = 'K'; break;
                case 6:  str[j] = 'p'; break;
                case 7:  str[j] = 'n'; break;
                case 8:  str[j] = 'b'; break;
                case 9:  str[j] = 'r'; break;
                case 10: str[j] = 'q'; break;
                case 11: str[j] = 'k'; break;
            }
        }
    }
    for (size_t i { 64 }; i > 0; i -= 8)
    {
        str.insert(i, "\n");
    }
    return str;
}

uint64_t Board::startingPosition[12]
{
    0b11111111ULL << 8,
    0b01000010ULL,
    0b00100100ULL,
    0b10000001ULL,
    0b00010000ULL,
    0b00001000ULL,
    0b11111111ULL << 48,
    0b01000010ULL << 56,
    0b00100100ULL << 56,
    0b10000001ULL << 56,
    0b00010000ULL << 56,
    0b00001000ULL << 56,
};

Board Board::startingBoard { Board::startingPosition };
