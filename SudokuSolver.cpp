/*
File: SudokuSolver.cpp
Name: Vincent Lee
Description: SudokuSolver source file that defines and implements the member functions of SudokuSolver.hpp. It includes a default constructor that initalizes a 2D array that assigns 0s
and accessors and mutators and recursion algorithm and fully solves sudoku.
Date of creation: 4/23/2023
*/
#include "SudokuSolver.hpp"
#include <iostream>
#include <fstream>
#include <vector>
#include <sstream>

//Default Constructor
SudokuSolver::SudokuSolver() : is_solvable_{false}{
    //Create a 9x9 array to hold the puzzle numbers
    puzzle_ = new int*[9];
    for (int i = 0; i < 9; i++)
        puzzle_[i] = new int[9];
    
    //Assign 0s
    for (int i = 0; i < 9; i++)
        for (int j = 0; j < 9; j++)
            puzzle_[i][j] = 0;
}

//Parameterized Constructor
SudokuSolver::SudokuSolver(std::string input_file) : is_solvable_(false){
    //Creates a 9x9 array
    puzzle_ = new int*[9];
    for (int i = 0; i < 9; i++){
        puzzle_[i] = new int[9];
    }

    /*std::vector<std::string> s;
    std::vector<char> parse;
    std::string numbers,line;

    //Opens the input file
    std::ifstream input(input_file);

    while(getline(input, numbers)){
        s.push_back(numbers);
        //std::cout << numbers << std::endl;
    }

    for(int i = 0; i < s.size(); i++){
        for(int j = 0; j < s[i].length(); j++){
            line = s[i];
            if(line[j] != ','){
                parse.push_back(s[i][j]);
            }
        }
    }

    int sIndex = 0;

    //Reads the input file #s
    for (int i = 0; i < 9; i++){
        for (int j = 0; j < 9; j++){
            puzzle_[i][j] = std::stoi(std::string(1, parse[sIndex]));
            std::cout << parse[sIndex] << " ";
            sIndex++;
        }
        std::cout << std::endl;
    }*/

    std::ifstream input(input_file);

    std::string line, num;
    int i = 0;
    while (getline(input, line)){
        std::stringstream linestream(line);
        int j = 0;
        while (getline(linestream, num, ',')){
            puzzle_[i][j] = std::stoi(num);
            j++;
        }
        i++;
    }

    input.close();

    is_solvable_ = solvable(puzzle_);
}

/**
    @pre: the puzzle has been initialized with a valid configuration
    @post: returns true if the current puzzle configuration is solvable; false otherwise.
    @return: a boolean value indicating whether the current puzzle configuration is solvable or not.
*/
bool SudokuSolver::isPuzzleSolvable() const{
    return is_solvable_;
}

/**
    @post: sets the solvability flag of the puzzle to true.
*/
void SudokuSolver::setSolvable(){
    is_solvable_ = true;
}

/**
    @pre: the puzzle has been initialized with a valid configuration
    @post: returns a pointer to a 2D array of integers representing the current state of the puzzle.
    @return: a pointer to a 2D array of integers representing the current state of the puzzle.
*/
int** SudokuSolver::getPuzzleNumbers() const{
    return puzzle_;
}

/**
    @pre: the puzzle has been initialized with a valid configuration
    @post: sets the current state of the puzzle to the specified 2D integer array.
    @param: a pointer to a 2D integer array representing the new state of the puzzle.
*/
void SudokuSolver::setPuzzleNumbers(int** puzzle){
    puzzle_ = puzzle;
}

/**
    @pre: the Sudoku puzzle has been initialized with a valid configuration.
    @post: returns the location of the next empty cell in the puzzle, if one exists.
    @return: a Sudoku::Location object representing the row and column indices of the next empty cell in the puzzle.
    If no empty cells exist, the Location object returned will have a value of (-1,-1).
*/
Sudoku::Location SudokuSolver::returnNextEmpty() const{
    Sudoku::Location next_empty = {-1, -1};

    for (int row = 0; row < 9; row++)
        for (int col = 0; col < 9; col++)
            if (puzzle_[row][col] == 0){
                next_empty = {row, col};
                return next_empty;
            }
    return next_empty;
}

/**
    @pre: the Sudoku puzzle has been initialized with a valid configuration.
    @post: returns true if the given value can be legally placed at the specified location in the puzzle; false otherwise.
    @param: value: the integer value to be placed in the cell at the specified location.
    location: a Sudoku::Location object representing the row and column indices of the cell to be checked.
    @return: a boolean value indicating whether the given value can be legally placed at the specified location in the puzzle.
*/
bool SudokuSolver::checkLegalValue(int value, Sudoku::Location location) const{
    //Checks if the value is in the row
    for (int col = 0; col < 9; col++){
        if (puzzle_[location.row][col] == value){
            return false;
        }
    }

    //Checks if the value is in the column
    for (int row = 0; row < 9; row++){
        if (puzzle_[row][location.col] == value){
            return false;
        }
    }

    //Checks if the value exists 
    int box_start_row = (location.row / 3) * 3;
    int box_start_col = (location.col / 3) * 3;
    for (int row = box_start_row; row < box_start_row + 3; row++){
        for (int col = box_start_col; col < box_start_col + 3; col++){
            if (puzzle_[row][col] == value){
                return false;
            }
        }
    }
    return true;
}

/**
    @pre: the Sudoku puzzle has been initialized with a valid configuration.
    @post: displays the current state of the Sudoku puzzle on the console.
*/
void SudokuSolver::display() const{
    for (int i = 0; i < 9; i++){
        if (i > 0 && i % 3 == 0){
            std::cout << "- - - - - - - - - - - -" << std::endl;
        }

        for (int j = 0; j < 9; j++){
            if (j > 0 && j % 3 == 0){
                std::cout << " | ";
            }
            if (puzzle_[i][j] == 0){
                std::cout << "X ";
            } else{
            std::cout << puzzle_[i][j] << " ";
            }
        }
        std::cout << std::endl;
    }
}

/**
    @pre: the SudokuSolver object has been initialized with a valid puzzle configuration.
    @post: recursively determines whether the given Sudoku puzzle is solvable or not.
    @param: a 2D integer array representing the Sudoku puzzle.
    @return: a boolean value indicating whether the given Sudoku puzzle is solvable or not.
*/
bool SudokuSolver::solvable(int** puzzle){
    Sudoku::Location next = returnNextEmpty();
    if (next.row == -1 && next.col == -1)
        return true;

    for (int i = 1; i <= 9; i++){
        if (checkLegalValue(i,next) && (puzzle[next.row][next.col] = i, solvable(puzzle))){
                return true;
            }
        puzzle[next.row][next.col] = 0;
    }   
    return false;
}