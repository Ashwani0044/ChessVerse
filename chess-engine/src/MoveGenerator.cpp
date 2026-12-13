#include "chess/MoveGenerator.hpp"

namespace Chess {

    namespace {

        std::vector<Move> generateSlidingMoves(
            const Board& board,
            Square position,
            PieceType expectedType,
            const int directions[][2],
            int directionCount
        ) {
            std::vector<Move> moves;
        
            if (!position.isValid()) {
                return moves;
            }
        
            Piece piece = board.getPiece(position.row, position.col);
        
            if (piece.type != expectedType) {
                return moves;
            }
        
            // Explore every allowed direction.
            for (int i = 0; i < directionCount; i++) {
        
                int row = position.row + directions[i][0];
                int col = position.col + directions[i][1];
        
                while (row >= 0 && row < 8 &&
                       col >= 0 && col < 8) {
        
                    Piece target = board.getPiece(row, col);
        
                    // Empty square: add the move and continue.
                    if (target.isEmpty()) {
        
                        moves.emplace_back(
                            position,
                            Square(row, col)
                        );
                    }
        
                    // Opponent piece: capture it and stop.
                    else if (target.color != piece.color) {
        
                        moves.emplace_back(
                            position,
                            Square(row, col)
                        );
        
                        break;
                    }
        
                    // Own piece: stop without capturing.
                    else {
                        break;
                    }
        
                    row += directions[i][0];
                    col += directions[i][1];
                }
            }

            return moves;
        }

        // Adds a pawn move, handling promotion when necessary.
        void addPawnMove(
            std::vector<Move>& moves,
            Square from,
            Square to,
            Color pawnColor
        ) {
            // White promotes on row 0; Black promotes on row 7.
            int promotionRow = (pawnColor == Color::White) ? 0 : 7;

            if (to.row == promotionRow) {

                // Generate all four promotion choices.
                moves.emplace_back(from, to, PieceType::Queen);
                moves.emplace_back(from, to, PieceType::Rook);
                moves.emplace_back(from, to, PieceType::Bishop);
                moves.emplace_back(from, to, PieceType::Knight);

            } else {
                moves.emplace_back(from, to);
            }
        }

    }

std::vector<Move> MoveGenerator::generatePawnMoves(
    const Board& board,
    Square position
) {
    std::vector<Move> moves;

    // Check whether the given square is valid.
    if (!position.isValid()) {
        return moves;
    }

    // Get the piece at the current position.
    Piece pawn = board.getPiece(position.row, position.col);

    // Only pawns can use this function.
    if (pawn.type != PieceType::Pawn) {
        return moves;
    }

    // White moves upward (-1), Black moves downward (+1).
    int direction = (pawn.color == Color::White) ? -1 : 1;

    // Determine the pawn's starting row.
    int startingRow = (pawn.color == Color::White) ? 6 : 1;

    // Calculate the square directly ahead.
    int nextRow = position.row + direction;

    // RULE 1: Move one square forward if it is empty.
    if (nextRow >= 0 && nextRow < 8) {

        Piece nextPiece = board.getPiece(nextRow, position.col);

        if (nextPiece.isEmpty()) {

            addPawnMove(
                moves,
                position,
                Square(nextRow, position.col),
                pawn.color
            );

            // RULE 2: Move two squares on the first move.
            int doubleRow = position.row + (2 * direction);

            if (position.row == startingRow) {

                Piece doublePiece = board.getPiece(
                    doubleRow,
                    position.col
                );

                if (doublePiece.isEmpty()) {
                    addPawnMove(
                        moves,
                        position,
                        Square(nextRow, position.col),
                        pawn.color
                    );
                }
            }
        }
    }

    // RULE 3: Capture diagonally.
    for (int colOffset : {-1, 1}) {

        int captureRow = position.row + direction;
        int captureCol = position.col + colOffset;

        // Check whether the diagonal square is inside the board.
        if (captureRow >= 0 && captureRow < 8 &&
            captureCol >= 0 && captureCol < 8) {

            Piece target = board.getPiece(captureRow, captureCol);

            // Capture only an opponent's piece.
            if (!target.isEmpty() && target.color != pawn.color) {

                addPawnMove(
                    moves,
                    position,
                    Square(captureRow, captureCol),
                    pawn.color
                );
            }
        }
    }

    return moves;
}


std::vector<Move> MoveGenerator::generateKnightMoves(
    const Board& board,
    Square position
) {
    std::vector<Move> moves;

    // Check whether the starting position is valid.
    if (!position.isValid()) {
        return moves;
    }

    // Get the knight at the given position.
    Piece knight = board.getPiece(position.row, position.col);

    // Only knights can use this function.
    if (knight.type != PieceType::Knight) {
        return moves;
    }

    // All eight possible L-shaped movements.
    const int rowOffsets[] = {
        -2, -2, -1, -1, 1, 1, 2, 2
    };

    const int colOffsets[] = {
        -1, 1, -2, 2, -2, 2, -1, 1
    };

    // Check all eight possible destinations.
    for (int i = 0; i < 8; i++) {

        int newRow = position.row + rowOffsets[i];
        int newCol = position.col + colOffsets[i];

        Square destination(newRow, newCol);

        // Ignore positions outside the board.
        if (!destination.isValid()) {
            continue;
        }

        Piece target = board.getPiece(newRow, newCol);

        // Move if the destination is empty or contains an opponent.
        if (target.isEmpty() || target.color != knight.color) {

            moves.emplace_back(position, destination);
        }
    }

    return moves;
}


std::vector<Move> MoveGenerator::generateBishopMoves(
    const Board& board,
    Square position
) {
    const int directions[4][2] = {
        {-1, -1},
        {-1, 1},
        {1, -1},
        {1, 1}
    };

    return generateSlidingMoves(
        board,
        position,
        PieceType::Bishop,
        directions,
        4
    );
}


std::vector<Move> MoveGenerator::generateRookMoves(
    const Board& board,
    Square position
) {
    const int directions[4][2] = {
        {-1, 0},
        {1, 0},
        {0, -1},
        {0, 1}
    };

    return generateSlidingMoves(
        board,
        position,
        PieceType::Rook,
        directions,
        4
    );
}

std::vector<Move> MoveGenerator::generateQueenMoves(
    const Board& board,
    Square position
) {
    const int directions[8][2] = {
        {-1, 0},
        {1, 0},
        {0, -1},
        {0, 1},
        {-1, -1},
        {-1, 1},
        {1, -1},
        {1, 1}
    };

    return generateSlidingMoves(
        board,
        position,
        PieceType::Queen,
        directions,
        8
    );
}

}




