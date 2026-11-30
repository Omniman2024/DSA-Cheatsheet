// Rat-in-a-Maze
// T.C = O(4^{n^2})
// S.C = O(n^2)
#include <iostream>
#include <vector>
#include <string>

using namespace std;

bool isSafe(int newx, int newy, vector<vector<bool>> &vis, vector<vector<int>> &arr, int n) {
    if ((newx >= 0 && newx < n) && (newy >= 0 && newy < n) && 
        vis[newx][newy] != 1 && arr[newx][newy] == 1) {
        return true;
    }
    return false;
}

void solve(int x, int y, vector<vector<int>> &arr, int n, vector<string> &ans, vector<vector<bool>> &vis, string path) {
    if (x == n - 1 && y == n - 1) {
        ans.push_back(path);
        return;
    }
    vis[x][y] = 1;
    // Down
    if (isSafe(x + 1, y, vis, arr, n)) {
        solve(x + 1, y, arr, n, ans, vis, path + 'D');
    }
    // Left 
    if (isSafe(x, y - 1, vis, arr, n)) {
        solve(x, y - 1, arr, n, ans, vis, path + 'L');
    }
    // Right 
    if (isSafe(x, y + 1, vis, arr, n)) {
        solve(x, y + 1, arr, n, ans, vis, path + 'R');
    }
    // Up 
    if (isSafe(x - 1, y, vis, arr, n)) {
        solve(x - 1, y, arr, n, ans, vis, path + 'U');
    }
    // Backtrack: Unmark the current cell so other paths can visit it
    vis[x][y] = 0;
}

vector<string> searchMaze(vector<vector<int>> &arr, int n) {
    vector<string> ans;
    vector<vector<bool>> visited(n, vector<bool>(n, 0));
    string path = "";
    if (arr[0][0] == 0) {
        return ans;
    }
    solve(0, 0, arr, n, ans, visited, path);
    return ans;
}


/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// N-Queens problem
// T.C = O(n!)
// S.C = O(n)
#include <iostream>
#include <vector>

using namespace std;

void addSolution(vector<vector<int>> &board, vector<vector<int>> &ans, int n) {
    vector<int> temp;
    for(int i = 0; i < n; i++) {
        for(int j = 0; j < n; j++) {
            temp.push_back(board[i][j]);
        }
    }
    ans.push_back(temp);
}

bool isSafe(int row, int col, vector<vector<int>> &board, int n) {
    int x = row;
    int y = col;
    // checking to the left (row-wise)
    while(y >= 0) {
        if(board[x][y] == 1)
            return false;
        y--;
    }
    x = row;
    y = col;
    // checking to the upper left (diagonal-wise)
    while(x >= 0 && y >= 0) {
        if(board[x][y] == 1)
            return false;
        x--;
        y--;
    }
    x = row;
    y = col;
    // checking to the lower left (diagonal-wise)
    while(x < n && y >= 0) {
        if(board[x][y] == 1)
            return false; 
        x++;
        y--;
    }
    // we didn't check all 8 directions ans instead checked only 3 since:
    //     The Left-to-Right Execution Order:-
    // Our code processes the chessboard column by column, moving strictly from left to right (col = 0, then col = 1, then col = 2, and so on).
    // Because of this specific sequence, two things are guaranteed when we are standing at any given column:
    //     The Right Side is Empty: We haven't placed any queens in the columns to the right yet. Therefore, checking the right row, upper-right diagonal, or lower-right diagonal is completely pointless—there is nothing there to attack us!
    //     We only place ONE Queen per Column: Look at our recursive step. The moment we successfully place a queen in the current column, we immediately execute solve(col + 1, ...), moving to the next column. We never place a second queen in the same column. Therefore, checking straight up or straight down within our own column is also unnecessary.
    return true;
}

void solve(int col, vector<vector<int>> &ans, vector<vector<int>> &board, int n) {
    if(col == n) {
        addSolution(board, ans, n);
        return;
    }
    for(int row = 0; row < n; row++) {
        if(isSafe(row, col, board, n)) {
            board[row][col] = 1;
            solve(col + 1, ans, board, n);
            // backtracking step (unplace the queen)
            board[row][col] = 0;
        }
    }
}

vector<vector<int>> nQueens(int n) {
    vector<vector<int>> board(n, vector<int>(n, 0));
    vector<vector<int>> ans;
    solve(0, ans, board, n);

    return ans;
}

int main() {
    int n = 4;
    vector<vector<int>> solutions = nQueens(n);
    
    cout << "Total configurations for N = " << n << " is: " << solutions.size() << endl;
    return 0;
}


///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// N-Queens problem (optimized)
// T.C = O(n!)
// S.C = O(1)
#include <iostream>
#include <vector>
#include <unordered_map>

using namespace std;

void addSolution(vector<vector<int>> &board, vector<vector<int>> &ans, int n) {
    vector<int> temp;
    for(int i = 0; i < n; i++) {
        for(int j = 0; j < n; j++) {
            temp.push_back(board[i][j]);
        }
    }
    ans.push_back(temp);
}

void solve(int col, vector<vector<int>> &ans, vector<vector<int>> &board, int n,unordered_map<int, bool> &rowCheck, unordered_map<int, bool> &lowerDiagonalCheck, unordered_map<int, bool> &upperDiagonalCheck) {
    if(col == n) {
        addSolution(board, ans, n);
        return;
    }
    for(int row = 0; row < n; row++) {
        if(!rowCheck[row] && !lowerDiagonalCheck[row + col] && !upperDiagonalCheck[(n - 1) + (col - row)]) {
            
            board[row][col] = 1;
            rowCheck[row] = true;
            lowerDiagonalCheck[row + col] = true;
            upperDiagonalCheck[(n - 1) + (col - row)] = true;
            
            solve(col + 1, ans, board, n, rowCheck, lowerDiagonalCheck, upperDiagonalCheck);
            
            board[row][col] = 0;
            rowCheck[row] = false;
            lowerDiagonalCheck[row + col] = false;
            upperDiagonalCheck[(n - 1) + (col - row)] = false;
        }
    }
}

vector<vector<int>> nQueens(int n) {
    vector<vector<int>> board(n, vector<int>(n, 0));
    vector<vector<int>> ans;

    unordered_map<int, bool> rowCheck;
    unordered_map<int, bool> lowerDiagonalCheck;
    unordered_map<int, bool> upperDiagonalCheck; 

    solve(0, ans, board, n, rowCheck, lowerDiagonalCheck, upperDiagonalCheck);

    return ans;
}

int main() {
    int n = 4;
    vector<vector<int>> solutions = nQueens(n);
    
    cout << "Total configurations for N = " << n << " is: " << solutions.size() << endl;
    return 0;
}

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Sudoku-Solver 
// T.C = O(9^m)
// S.C = O(1)
#include <vector>

using namespace std;

bool isSafe(int row, int col, vector<vector<int>>& board, int val) {
    int n = board.size();
    for(int i = 0; i < n; i++) {
        if(board[row][i] == val) {
            return false;
        }
        if(board[i][col] == val) {
            return false;
        }
        if(board[3 * (row / 3) + i / 3][3 * (col / 3) + i % 3] == val) {
            return false;
        }
    }
    return true;
}
bool solve(vector<vector<int>>& board) {
    int n = board[0].size();
    for(int row = 0; row < n; row++) {
        for(int col = 0; col < n; col++) {
            if(board[row][col] == 0) {
                for(int val = 1; val <= 9; val++) {
                    if(isSafe(row, col, board, val)) {
                        board[row][col] = val;
                        bool aageSolutionPossible = solve(board);
                        if(aageSolutionPossible) {
                            return true;
                        } 
                        else {
                            board[row][col] = 0;
                        }
                    }
                }
                return false;
            }
        }
    }
    return true; 
}

void solveSudoku(vector<vector<int>>& sudoku) {
    solve(sudoku);
}