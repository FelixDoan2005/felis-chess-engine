#pragma once

#include <bit>
#include <cstdint>

#include "felis/types.h"

namespace felis {

// one bit per square: bit 0 = a1 ... bit 63 = h8
using Bitboard = std::uint64_t;

// whole files and ranks: every square on the a-file, every square on rank 1
constexpr Bitboard FILE_A_BB = 0x0101010101010101ULL;
constexpr Bitboard RANK_1_BB = 0xFFULL;

// only the bit for square s
constexpr Bitboard square_bb(Square s) {
    return Bitboard(1) << s;
}

// every square on file f
constexpr Bitboard file_bb(File f) {
    return FILE_A_BB << f;
}

// every square on rank r
constexpr Bitboard rank_bb(Rank r) {
    return RANK_1_BB << r * 8;
}

// how many squares are set: count_squares(white_pawns) = pawns left
constexpr int count_squares(Bitboard b) {
    return std::popcount(b);
}

// the lowest set square: lsb(white_knights) = B1 if knights are on b1 and g1
constexpr Square lsb(Bitboard b) {
    return Square(std::countr_zero(b));
}

// return the lowest set square and switch it off in b, to loop over every piece
constexpr Square pop_lsb(Bitboard& b) {
    Square s = lsb(b);
    b &= b - 1;
    return s;
}

// how far a square number moves for one step: north = up one rank
enum Direction : int {
    NORTH = 8,
    SOUTH = -8,
    EAST = 1,
    WEST = -1,
    NORTH_EAST = 9,
    NORTH_WEST = 7,
    SOUTH_EAST = -7,
    SOUTH_WEST = -9
};

// move every bit one step in direction d, without wrapping round the edge
constexpr Bitboard shift(Bitboard b, Direction d) {
    // squares that would fall off the side and wrap onto the next rank
    Bitboard not_a = ~file_bb(FILE_A);
    Bitboard not_h = ~file_bb(FILE_H);

    switch (d) {
    case NORTH:
        return b << 8;
    case SOUTH:
        return b >> 8;
    case EAST:
        return (b & not_h) << 1;
    case WEST:
        return (b & not_a) >> 1;
    case NORTH_EAST:
        return (b & not_h) << 9;
    case NORTH_WEST:
        return (b & not_a) << 7;
    case SOUTH_EAST:
        return (b & not_h) >> 7;
    case SOUTH_WEST:
        return (b & not_a) >> 9;
    }
    // never reached: every direction returns above
    return 0;
}

} // namespace felis
