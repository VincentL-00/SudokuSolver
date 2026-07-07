#include "SudokuSolver.hpp"
#include <iostream>

int main()
{
    SudokuSolver solver("puzzle1.csv");
    //solver.display();

    // Check if the puzzle is solvable
    if (!solver.isPuzzleSolvable()) {
        std::cout << "The puzzle is not solvable." << std::endl;
        solver.display();
        return 0;
    }

    if (solver.isPuzzleSolvable()) {
        std::cout << "The puzzle has been solved:" << std::endl;
        solver.display();
    } else {
        std::cout << "The puzzle could not be solved." << std::endl;
    }
    return 0;
}