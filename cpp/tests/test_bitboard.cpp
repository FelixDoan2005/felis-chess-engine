#include <gtest/gtest.h>

#include "felis/bitboard.h"

using namespace felis;

// an empty board, written as a Bitboard so the comparisons have matching types
constexpr Bitboard EMPTY = 0;

TEST(Bitboard, SquareHasOnlyItsOwnBit) {
    EXPECT_EQ(square_bb(A1), Bitboard{1});
    EXPECT_EQ(square_bb(H8), Bitboard{1} << 63);

    // every square has exactly one bit, and it is the right one
    for (int i = 0; i < 64; i++) {
        auto s = Square(i);
        EXPECT_EQ(count_squares(square_bb(s)), 1);
        EXPECT_EQ(lsb(square_bb(s)), s);
    }
}

TEST(Bitboard, FilesAndRanks) {
    EXPECT_EQ(file_bb(FILE_A), FILE_A_BB);
    EXPECT_EQ(file_bb(FILE_H), 0x8080808080808080ULL);
    EXPECT_EQ(rank_bb(RANK_1), RANK_1_BB);
    EXPECT_EQ(rank_bb(RANK_2), 0xFF00ULL);
    EXPECT_EQ(rank_bb(RANK_8), 0xFF00000000000000ULL);

    // every square is on its own file and rank, and on no other
    for (int i = 0; i < 64; i++) {
        auto s = Square(i);
        EXPECT_NE(file_bb(file_of(s)) & square_bb(s), EMPTY);
        EXPECT_NE(rank_bb(rank_of(s)) & square_bb(s), EMPTY);
        EXPECT_EQ(file_bb(file_of(s)) & rank_bb(rank_of(s)), square_bb(s));
    }
}

TEST(Bitboard, CountSquares) {
    EXPECT_EQ(count_squares(EMPTY), 0);
    EXPECT_EQ(count_squares(FILE_A_BB), 8);
    EXPECT_EQ(count_squares(square_bb(B1) | square_bb(G1)), 2);
    EXPECT_EQ(count_squares(~EMPTY), 64);
}

TEST(Bitboard, PopLsbVisitsEverySquareInOrder) {
    Bitboard knights = square_bb(B1) | square_bb(G1) | square_bb(C6);

    EXPECT_EQ(lsb(knights), B1);
    EXPECT_EQ(pop_lsb(knights), B1);
    EXPECT_EQ(pop_lsb(knights), G1);
    EXPECT_EQ(pop_lsb(knights), C6);
    EXPECT_EQ(knights, EMPTY);
}

TEST(Bitboard, ShiftMovesOneStep) {
    EXPECT_EQ(shift(square_bb(E4), NORTH), square_bb(E5));
    EXPECT_EQ(shift(square_bb(E4), SOUTH), square_bb(E3));
    EXPECT_EQ(shift(square_bb(E4), EAST), square_bb(F4));
    EXPECT_EQ(shift(square_bb(E4), WEST), square_bb(D4));
    EXPECT_EQ(shift(square_bb(E4), NORTH_EAST), square_bb(F5));
    EXPECT_EQ(shift(square_bb(E4), NORTH_WEST), square_bb(D5));
    EXPECT_EQ(shift(square_bb(E4), SOUTH_EAST), square_bb(F3));
    EXPECT_EQ(shift(square_bb(E4), SOUTH_WEST), square_bb(D3));
}

TEST(Bitboard, ShiftNeverWrapsRoundTheEdge) {
    // off the sides: h4 east would wrap to a5, a5 west would wrap to h4
    EXPECT_EQ(shift(square_bb(H4), EAST), EMPTY);
    EXPECT_EQ(shift(square_bb(A5), WEST), EMPTY);
    EXPECT_EQ(shift(square_bb(H4), NORTH_EAST), EMPTY);
    EXPECT_EQ(shift(square_bb(A4), NORTH_WEST), EMPTY);
    EXPECT_EQ(shift(square_bb(H4), SOUTH_EAST), EMPTY);
    EXPECT_EQ(shift(square_bb(A4), SOUTH_WEST), EMPTY);

    // off the top and bottom
    EXPECT_EQ(shift(square_bb(E8), NORTH), EMPTY);
    EXPECT_EQ(shift(square_bb(E1), SOUTH), EMPTY);

    // a whole edge file moving off the board leaves nothing
    EXPECT_EQ(shift(file_bb(FILE_H), EAST), EMPTY);
    EXPECT_EQ(shift(file_bb(FILE_A), WEST), EMPTY);
}
