#include <iostream>
#include <vector>

// Define the size of the Sudoku grid
const int GRID_SIZE = 9;

/**
 * @brief Prints the Sudoku grid to the console.
 * @param grid The 9x9 Sudoku grid.
 */
void printGrid(const std::vector<std::vector<int>>& grid) {
    for (int row = 0; row < GRID_SIZE; ++row) {
        if (row % 3 == 0 && row != 0) {
            std::cout << "-----------------------" << std::endl;
        }
        for (int col = 0; col < GRID_SIZE; ++col) {
            if (col % 3 == 0 && col != 0) {
                std::cout << "| ";
            }
            if (grid[row][col] == 0) {
                std::cout << ". ";
            } else {
                std::cout << grid[row][col] << " ";
            }
        }
        std::cout << std::endl;
    }
}

/**
 * @brief Checks if it's safe to place a number in a given cell.
 * @param grid The Sudoku grid.
 * @param row The row of the cell.
 * @param col The column of the cell.
 * @param num The number to check.
 * @return True if it's safe to place the number, false otherwise.
 */
bool isSafe(const std::vector<std::vector<int>>& grid, int row, int col, int num) {
    // Check if 'num' is not already present in the current row
    for (int x = 0; x < GRID_SIZE; ++x) {
        if (grid[row][x] == num) {
            return false;
        }
    }

    // Check if 'num' is not already present in the current column
    for (int x = 0; x < GRID_SIZE; ++x) {
        if (grid[x][col] == num) {
            return false;
        }
    }

    // Check if 'num' is not already present in the current 3x3 subgrid
    int startRow = row - row % 3;
    int startCol = col - col % 3;
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            if (grid[i + startRow][j + startCol] == num) {
                return false;
            }
        }
    }

    return true;
}

/**
 * @brief Finds an empty (unassigned) cell in the grid.
 * @param grid The Sudoku grid.
 * @param row Reference to store the row of the empty cell.
 * @param col Reference to store the column of the empty cell.
 * @return True if an unassigned location is found, false otherwise.
 */
bool findUnassignedLocation(const std::vector<std::vector<int>>& grid, int& row, int& col) {
    for (row = 0; row < GRID_SIZE; ++row) {
        for (col = 0; col < GRID_SIZE; ++col) {
            if (grid[row][col] == 0) {
                return true;
            }
        }
    }
    return false;
}

/**
 * @brief Solves the Sudoku puzzle using backtracking.
 * @param grid The Sudoku grid (will be modified).
 * @return True if a solution exists, false otherwise.
 */
bool solveSudoku(std::vector<std::vector<int>>& grid) {
    int row, col;

    // If there are no unassigned locations, we are done
    if (!findUnassignedLocation(grid, row, col)) {
        return true; // Success!
    }

    // Consider digits 1 to 9
    for (int num = 1; num <= 9; ++num) {
        // Check if it's safe to place the number in the current empty cell
        if (isSafe(grid, row, col, num)) {
            // Make a tentative assignment
            grid[row][col] = num;

            // Recursively attempt to solve the rest of the puzzle
            if (solveSudoku(grid)) {
                return true;
            }

            // If the recursive call failed, undo the current assignment (backtrack)
            grid[row][col] = 0;
        }
    }

    // This triggers backtracking
    return false;
}

int main() {
    // Example Sudoku puzzle. 0 represents an empty cell.
    std::vector<std::vector<int>> grid = {
        {5, 3, 0, 0, 7, 0, 0, 0, 0},
        {6, 0, 0, 1, 9, 5, 0, 0, 0},
        {0, 9, 8, 0, 0, 0, 0, 6, 0},
        {8, 0, 0, 0, 6, 0, 0, 0, 3},
        {4, 0, 0, 8, 0, 3, 0, 0, 1},
        {7, 0, 0, 0, 2, 0, 0, 0, 6},
        {0, 6, 0, 0, 0, 0, 2, 8, 0},
        {0, 0, 0, 4, 1, 9, 0, 0, 5},
        {0, 0, 0, 0, 8, 0, 0, 7, 9}
    };

    std::cout << "Unsolved Sudoku Puzzle:" << std::endl;
    printGrid(grid);
    std::cout << "\nSolving...\n" << std::endl;

    if (solveSudoku(grid)) {
        std::cout << "Solution Found:" << std::endl;
        printGrid(grid);
    } else {
        std::cout << "No solution exists for the given puzzle." << std::endl;
    }

    return 0;
}
