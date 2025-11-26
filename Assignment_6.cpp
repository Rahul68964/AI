#include <iostream>
#include <vector>
using namespace std;

const int N = 8;

// Function to print the solution
void printSolution(int board[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            cout << (board[i][j] ? "Q " : ". ");
        }
        cout << endl;
    }
    cout << endl;
}

// Check if a queen can be placed at board[row][col]
bool isSafe(int board[N][N], int row, int col) {
    // Check row on left side
    for (int i = 0; i < col; i++) {
        if (board[row][i])
            return false;
    }
    
    // Check upper diagonal on left side
    for (int i = row, j = col; i >= 0 && j >= 0; i--, j--) {
        if (board[i][j])
            return false;
    }
    
    // Check lower diagonal on left side
    for (int i = row, j = col; i < N && j >= 0; i++, j--) {
        if (board[i][j])
            return false;
    }
    
    return true;
}

// Recursive function to solve N Queens problem using backtracking
bool solveNQueensUtil(int board[N][N], int col) {
    // Base case: If all queens are placed
    if (col >= N) {
        printSolution(board);
        return true;
    }
    
    // Try placing queen in all rows one by one
    for (int i = 0; i < N; i++) {
        if (isSafe(board, i, col)) {
            // Place queen
            board[i][col] = 1;
            
            // Recur to place rest of the queens
            if (solveNQueensUtil(board, col + 1))
                return true;
            
            // If placing queen doesn't lead to solution, backtrack
            board[i][col] = 0;
        }
    }
    
    return false;
}


    
int main() {
    int board[N][N] = {0};
    
    if (!solveNQueensUtil(board, 0)) {
        cout << "Solution does not exist" << endl;
    }
}
