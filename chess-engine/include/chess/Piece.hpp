# ifndef CHESS_PIECE_HPP
# define CHESS_PIECE_HPP   


namespace Chess {
    enum class PieceType {
        None,
        Pawn,
        Knight, 
        Bishop,
        Rook,
        Queen,
        King
    };

    enum class Color {
        White,
        Black
    };

    struct Piece { // for an individual chess piece
        PieceType type;
        Color color;

        Piece() : type(PieceType::None), color(Color::White) {} // default constructor to create an empty piece

        Piece(PieceType t, Color c) : type(t), color(c) {}

        bool isEmpty() const { // checks whether the square is empty
            // const means this function cannot modify the object
            return type == PieceType::None;
        }
    };
}

# endif