#include <iostream>
using namespace std;
#define MAX 20
int board[MAX][MAX];
int n;

// Check if queen can be placed safely
bool isSafe(int row, int col) {
    // Check column
    for (int i = 0; i < row; i++)
        if (board[i][col])
            return false;
    // Check upper-left diagonal
    for (int i = row, j = col; i >= 0 && j >= 0; i--, j--)
        if (board[i][j])
            return false;
    // Check upper-right diagonal
    for (int i = row, j = col; i >= 0 && j < n; i--, j++)
        if (board[i][j])
            return false;
    return true;
}

// Backtracking function
bool solve(int row) {
    // If all queens placed
    if (row == n)
        return true;
    for (int col = 0; col < n; col++) {
        if (isSafe(row, col)) {
            board[row][col] = 1;
            if (solve(row + 1))
                return true;
            // Backtrack
            board[row][col] = 0;
        }
    }
    return false;
}

int main() {
    cout << "Enter value of N: ";
    cin >> n;
    // Initialize board
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            board[i][j] = 0;
    if (solve(0)) {
        cout << "\nSolution:\n";
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                cout << board[i][j] << " ";
            }
            cout << endl;
        }
    }
    else {
        cout << "No solution exists";
    }
    return 0;
}

/*
========================================================
         N-QUEENS PROBLEM - BACKTRACKING
========================================================

WHAT IS THE PROBLEM?
  Place N queens on an N x N chessboard such that NO two queens attack each other.
  In chess, a queen attacks in all 8 directions: row, column, and both diagonals.
  So no two queens can share the same row, column, or diagonal.

APPROACH: BACKTRACKING
  Try placing a queen in each column of the current row.
  If a placement is safe, place it and recurse to the next row.
  If placing the queen leads to no solution, BACKTRACK (remove it and try next column).
  This avoids exploring invalid branches early.

ALGORITHM - STEP BY STEP:
  Step 1: Start from row 0. Call solve(0).
  Step 2: For the current row, try placing a queen in each column (0 to n-1).
  Step 3: Call isSafe(row, col) to check if placement is valid:
            a) Check the column: no queen in any previous row in same column.
            b) Check upper-left diagonal: no queen going up-left.
            c) Check upper-right diagonal: no queen going up-right.
            (We only check ABOVE current row because lower rows are not yet filled.)
  Step 4: If safe: place queen (board[row][col] = 1), recurse to row+1.
  Step 5: If recursion succeeds (all rows filled): return true.
  Step 6: If recursion fails: BACKTRACK — remove queen (board[row][col] = 0),
          try next column.
  Step 7: If all columns fail for current row: return false (trigger backtrack above).
  Step 8: If solve(0) returns true, print the board. Else "No solution."

WHY ONLY CHECK ROWS ABOVE?
  We place queens row by row from top to bottom.
  At row r, rows 0 to r-1 already have queens; rows r+1 to n-1 are empty.
  So we only need to check conflicts with rows above.

EXAMPLE FOR N=4:
  Attempt to place in row 0:
    Col 0: Place. Go to row 1.
      Col 0: Conflict (same col). Col 1: Conflict (diagonal). Col 2: Safe. Place. Row 2.
        Col 0: Conflict. Col 1: Conflict. Col 2: Conflict. Col 3: Conflict -> Backtrack.
      Col 3: Safe. Place. Row 2.
        Col 0: Safe. Place. Row 3.
          Col 2: Safe. SOLUTION FOUND!
  Board:
    0 1 0 0
    0 0 0 1
    1 0 0 0
    0 0 1 0

TIME COMPLEXITY:  O(N!)
  In the worst case, we try N columns for row 0, N-1 for row 1, etc.
  Practically much faster due to pruning via isSafe.

SPACE COMPLEXITY: O(N^2)
  For the board array. Recursion depth is N (one call per row).

VIVA QUESTIONS & ANSWERS:
  Q: What is backtracking?
  A: Backtracking is a general algorithmic technique that incrementally builds
     candidates for a solution and abandons (backtracks) a candidate as soon
     as it determines it cannot possibly lead to a valid solution.
     It is essentially a DFS with pruning.

  Q: Why is isSafe only checking rows above the current row?
  A: Because we place queens row by row from top to bottom. Rows below the
     current row are all empty, so conflicts can only come from rows above.

  Q: What are the three checks in isSafe?
  A: 1. Same column check: no queen in any row above in the same column.
     2. Upper-left diagonal check: traverse up-left, no queen there.
     3. Upper-right diagonal check: traverse up-right, no queen there.
     (Row check is unnecessary since each row gets exactly one queen.)

  Q: What does backtracking physically do in this code?
  A: board[row][col] = 0 (undoes the placement). The loop then tries the
     next column. This "undoing" step is the essence of backtracking.

  Q: How many solutions exist for N-Queens?
  A: For N=1: 1, N=4: 2, N=8: 92 solutions. This code finds the FIRST solution.
     To find all solutions, we remove the early return true and keep iterating.

  Q: Difference between backtracking and brute force?
  A: Brute force tries ALL possible placements (N^N for N-Queens).
     Backtracking prunes invalid branches early, reducing actual work dramatically.

  Q: Is N-Queens NP-Hard?
  A: No. While no polynomial CLOSED FORM exists, the problem is in P —
     solutions can be found in polynomial time for finding one solution.
     However, counting ALL solutions is #P-Complete.

REAL-WORLD APPLICATIONS:
  1. Event / Exam Scheduling: Assign events to timeslots without conflict
     (like queens not sharing row/column/diagonal = events not sharing resources).
  2. School Timetable Scheduling: No teacher/class at same time in same room.
  3. Constraint Satisfaction Problems (CSPs): Framework used in AI and planning.
  4. Circuit board placement: Place components without electrical interference.

tc - O(N!)
sc - O(N^2)
*/
