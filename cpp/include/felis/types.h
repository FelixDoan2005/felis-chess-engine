#pragma once

namespace felis {

// side to move, also used as an array index: pieces[WHITE]
enum Colour : int { WHITE, BLACK };

// the other side: ~WHITE == BLACK
constexpr Colour operator~(Colour c) {
    return Colour(c ^ 1);
}

enum PieceType : int { PAWN, KNIGHT, BISHOP, ROOK, QUEEN, KING };

// colour and type together, white first: BLACK_PAWN = 6
enum Piece : int {
    WHITE_PAWN,
    WHITE_KNIGHT,
    WHITE_BISHOP,
    WHITE_ROOK,
    WHITE_QUEEN,
    WHITE_KING,
    BLACK_PAWN,
    BLACK_KNIGHT,
    BLACK_BISHOP,
    BLACK_ROOK,
    BLACK_QUEEN,
    BLACK_KING,
    NO_PIECE
};

// a1 = 0 ... h8 = 63, rank by rank: square = rank * 8 + file
// clang-format off
enum Square : int {
    A1, B1, C1, D1, E1, F1, G1, H1,
    A2, B2, C2, D2, E2, F2, G2, H2,
    A3, B3, C3, D3, E3, F3, G3, H3,
    A4, B4, C4, D4, E4, F4, G4, H4,
    A5, B5, C5, D5, E5, F5, G5, H5,
    A6, B6, C6, D6, E6, F6, G6, H6,
    A7, B7, C7, D7, E7, F7, G7, H7,
    A8, B8, C8, D8, E8, F8, G8, H8,
    NO_SQUARE
};
// clang-format on

// file = column, rank = row

enum File : int { FILE_A, FILE_B, FILE_C, FILE_D, FILE_E, FILE_F, FILE_G, FILE_H };

enum Rank : int { RANK_1, RANK_2, RANK_3, RANK_4, RANK_5, RANK_6, RANK_7, RANK_8 };

constexpr Square make_square(File f, Rank r) {
    return Square(f + r * 8);
}

constexpr File file_of(Square s) {
    return File(s % 8);
}

constexpr Rank rank_of(Square s) {
    return Rank(s / 8);
}

constexpr Piece make_piece(Colour c, PieceType pt) {
    return Piece(6 * c + pt);
}

constexpr Colour colour_of(Piece p) {
    return Colour(p / 6);
}

constexpr PieceType type_of(Piece p) {
    return PieceType(p % 6);
}

} // namespace felis
