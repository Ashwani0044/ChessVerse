// # include <iostream>
// # include "chess/Piece.hpp"
// using namespace std;

// int main() {

//     Chess::Piece whiteKnight (
//         Chess::PieceType::Knight,
//         Chess::Color::White
//     );

//     Chess::Piece emptySquare;

//     cout<<"Is whiteKnight empty? "<<whiteKnight.isEmpty()<<"\n";

//     cout << "Is emptySquare empty? "<< emptySquare.isEmpty() << '\n';

//     return 0;
// }

#include <iostream>
#include "chess/Board.hpp"
#include "chess/Move.hpp"

int main() {

    Chess::Board board;

    std::cout << "Welcome to ChessVerse!\n";
    board.displayBoard();

    // Create two squares: e2 and e4
    Chess::Square from(6, 4);
    Chess::Square to(4, 4);

    // Create a move from e2 to e4
    Chess::Move move(from, to);

    std::cout << "\nTesting Move:\n";

    std::cout << "Starting square: "
              << move.from.row << ", "
              << move.from.col << '\n';

    std::cout << "Destination square: "
              << move.to.row << ", "
              << move.to.col << '\n';

    std::cout << "Is starting square valid? "
              << move.from.isValid() << '\n';

    std::cout << "Is destination square valid? "
              << move.to.isValid() << '\n';

    return 0;
}