#include <gtest/gtest.h>

#include "felis/types.h"

using namespace felis;

TEST(Types, OtherColour) {
    EXPECT_EQ(~WHITE, BLACK);
    EXPECT_EQ(~BLACK, WHITE);
}

TEST(Types, SquareNumbers) {
    EXPECT_EQ(A1, 0);
    EXPECT_EQ(H1, 7);
    EXPECT_EQ(A2, 8);
    EXPECT_EQ(E4, 28);
    EXPECT_EQ(H8, 63);
}

TEST(Types, SquareFileAndRankRoundTrip) {
    EXPECT_EQ(make_square(FILE_E, RANK_4), E4);
    EXPECT_EQ(file_of(E4), FILE_E);
    EXPECT_EQ(rank_of(E4), RANK_4);

    // every square splits into a file and rank that make the same square again
    for (int i = 0; i < 64; i++) {
        auto s = Square(i);
        EXPECT_EQ(make_square(file_of(s), rank_of(s)), s);
    }
}

TEST(Types, PieceColourAndTypeRoundTrip) {
    EXPECT_EQ(make_piece(BLACK, KNIGHT), BLACK_KNIGHT);
    EXPECT_EQ(colour_of(BLACK_KNIGHT), BLACK);
    EXPECT_EQ(type_of(BLACK_KNIGHT), KNIGHT);
    EXPECT_EQ(colour_of(WHITE_KING), WHITE);
    EXPECT_EQ(type_of(WHITE_KING), KING);

    // every piece splits into a colour and type that make the same piece again
    for (int i = 0; i < 12; i++) {
        auto p = Piece(i);
        EXPECT_EQ(make_piece(colour_of(p), type_of(p)), p);
    }
}
