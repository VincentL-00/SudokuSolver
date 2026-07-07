/*
File: SudokuSolver.hpp
Name: Vincent Lee
Description: SudokuSolver header file defines the members of SudokuSolver which includes constructors, accessors, mutators and struct Location.
Date of creation: 4/23/2023
*/
#ifndef SUDOKU_SOLVER_HPP_
#define SUDOKU_SOLVER_HPP_

#include <string>


//We define Location within the Sudoku namespace.
//To use Location, you must specify the namespace Sudoku::Location
//Just like you do when using the standard namespace std::
namespace Sudoku
{ 
  struct Location
  {
    int row;
    int col;
  };
}

class SudokuSolver
{
public:

  //Default Constructor
  SudokuSolver();

  //Parameterized Constructor
  SudokuSolver(std::string input_file);

  /**
    @pre: the puzzle has been initialized with a valid configuration
    @post: returns true if the current puzzle configuration is solvable; false otherwise.
    @return: a boolean value indicating whether the current puzzle configuration is solvable or not.
  */
  bool isPuzzleSolvable() const;

  /**
    @post: sets the solvability flag of the puzzle to true.
  */
  void setSolvable();

  /**
    @pre: the puzzle has been initialized with a valid configuration
    @post: returns a pointer to a 2D array of integers representing the current state of the puzzle.
    @return: a pointer to a 2D array of integers representing the current state of the puzzle.
  */
  int** getPuzzleNumbers() const;

  /**
    @pre: the puzzle has been initialized with a valid configuration
    @post: sets the current state of the puzzle to the specified 2D integer array.
    @param: a pointer to a 2D integer array representing the new state of the puzzle.
  */
  void setPuzzleNumbers(int** puzzle);

  //Utility Functions

  /**
    @pre: the Sudoku puzzle has been initialized with a valid configuration.
    @post: returns the location of the next empty cell in the puzzle, if one exists.
    @return: a Sudoku::Location object representing the row and column indices of the next empty cell in the puzzle.
    If no empty cells exist, the Location object returned will have a value of (-1,-1).
  */
  Sudoku::Location returnNextEmpty() const;

  /**
    @pre: the Sudoku puzzle has been initialized with a valid configuration.
    @post: returns true if the given value can be legally placed at the specified location in the puzzle; false otherwise.
    @param: value: the integer value to be placed in the cell at the specified location.
    location: a Sudoku::Location object representing the row and column indices of the cell to be checked.
    @return: a boolean value indicating whether the given value can be legally placed at the specified location in the puzzle.
  */
  bool checkLegalValue(int value, Sudoku::Location location) const;

  /**
    @pre: the Sudoku puzzle has been initialized with a valid configuration.
    @post: displays the current state of the Sudoku puzzle on the console.
  */
  void display() const;

  /**
    @pre: the SudokuSolver object has been initialized with a valid puzzle configuration.
    @post: recursively determines whether the given Sudoku puzzle is solvable or not.
    @param: a 2D integer array representing the Sudoku puzzle.
    @return: a boolean value indicating whether the given Sudoku puzzle is solvable or not.
  */
  bool solvable(int** puzzle);

private:
  int** puzzle_;
  bool is_solvable_;
};

#endif
