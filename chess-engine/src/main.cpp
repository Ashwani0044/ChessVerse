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

int main() {

    Chess::Board board;

    std::cout << "Welcome to ChessVerse!\n";

    std::cout << "\nInitial Chessboard:\n";

    board.displayBoard();

    return 0;
}