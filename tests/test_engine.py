import os
import sys

sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))

from ui.chess_logic import Board, piece_moves, get_all_legal_moves
from engine.uci import set_position, move_to_uci

# The starting position written out by hand (row 0 = rank 8, column 0 = file a),
# so the test doesn't just compare the code's STARTING_POSITION with itself.
BACK_RANK = ["rook", "knight", "bishop", "queen", "king", "bishop", "knight", "rook"]
EXPECTED = (
    [["black_" + piece for piece in BACK_RANK]]
    + [["black_pawn"] * 8]
    + [[None] * 8 for _ in range(4)]
    + [["white_pawn"] * 8]
    + [["white_" + piece for piece in BACK_RANK]]
)


def test_every_square_of_the_starting_position():
    board = Board()
    for row in range(8):
        for col in range(8):
            square = "abcdefgh"[col] + str(8 - row)
            assert board.grid[row][col] == EXPECTED[row][col], f"wrong piece on {square}"


def test_starting_state():
    board = Board()
    assert board.turn == "white"
    assert board.white_king == (7, 4)
    assert board.black_king == (0, 4)
    assert board.en_passant_ts is None
    assert board.halfmove_clock == 0
    # Nothing has moved yet, so all four castling options are still open.
    assert not board.white_king_moved
    assert not board.white_rook_kingside_moved
    assert not board.white_rook_queenside_moved
    assert not board.black_king_moved
    assert not board.black_rook_kingside_moved
    assert not board.black_rook_queenside_moved


def legal_moves_after(moves):
    # every legal move after the game in moves, e.g. "e2e4 e7e5", as uci text
    board = set_position(["position", "startpos", "moves"] + moves.split())
    legal = []
    for move in get_all_legal_moves(board, piece_moves):
        legal.append(move_to_uci(board, move))
    return legal


def test_en_passant_cannot_leave_king_in_check():
    # black king h4, pawn g4, white rook a4, and white just played f2-f4.
    # gxf3 en passant takes both pawns off the 4th rank, so the rook
    # would check the king: illegal
    legal = legal_moves_after("a2a4 g7g5 a4a5 g5g4 a1a3 f7f6 a3a4 e8f7 b1c3 f7g6 "
                              "c3b1 g6h5 b1c3 h5h4 f2f4")
    assert "g4f3" not in legal


def test_en_passant_can_take_the_checking_pawn():
    # d2-d4 checks the black king on e5. exd3 en passant takes the pawn
    # giving check, so it's legal
    legal = legal_moves_after("g1h3 e7e5 h3g1 e5e4 g1h3 e8e7 h3g1 e7e6 g1h3 e6e5 d2d4")
    assert "e4d3" in legal
