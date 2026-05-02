#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <ctime>
#include <cstdlib>
#include <cctype>

using namespace std;

/*====================================================
                    CELL CLASS
====================================================*/
class Cell {
private:
    int value;
    bool isFixed;

    vector<int> rowHints;
    vector<int> colHints;
    vector<int> boxHints;
    vector<int> consolidatedHints;

public:
    Cell() {
        value = 0;
        isFixed = false;
    }

    int getValue() const { return value; }
    bool getFixed() const { return isFixed; }

    void setValue(int v) { value = v; }
    void setFixed(bool f) { isFixed = f; }

    void setRowHints(vector<int> h) { rowHints = h; }
    void setColHints(vector<int> h) { colHints = h; }
    void setBoxHints(vector<int> h) { boxHints = h; }

    vector<int> getRowHints() { return rowHints; }
    vector<int> getColHints() { return colHints; }
    vector<int> getBoxHints() { return boxHints; }
    vector<int> getConsolidatedHints() { return consolidatedHints; }

    void refreshConsolidatedHints() {

        consolidatedHints.clear();

        for (int x : rowHints) {
            if (find(colHints.begin(), colHints.end(), x) != colHints.end() &&
                find(boxHints.begin(), boxHints.end(), x) != boxHints.end()) {
                consolidatedHints.push_back(x);
            }
        }
    }
};

/*====================================================
                SUDOKU BOARD CLASS
====================================================*/
class SudokuBoard {
private:
    Cell grid[9][9];
    Cell originalGrid[9][9];
    int solution[9][9];

private:

    bool isSafe(int board[9][9], int r, int c, int num) {

        for (int i = 0; i < 9; i++) {
            if (board[r][i] == num) return false;
            if (board[i][c] == num) return false;
        }

        int sr = r - r % 3;
        int sc = c - c % 3;

        for (int i = sr; i < sr + 3; i++)
            for (int j = sc; j < sc + 3; j++)
                if (board[i][j] == num)
                    return false;

        return true;
    }

    bool solve(int board[9][9]) {

        for (int r = 0; r < 9; r++) {
            for (int c = 0; c < 9; c++) {

                if (board[r][c] == 0) {

                    int nums[9] = {1,2,3,4,5,6,7,8,9};

                    for (int i = 0; i < 9; i++)
                        swap(nums[i], nums[rand() % 9]);

                    for (int i = 0; i < 9; i++) {

                        if (isSafe(board, r, c, nums[i])) {
                            board[r][c] = nums[i];

                            if (solve(board))
                                return true;

                            board[r][c] = 0;
                        }
                    }
                    return false;
                }
            }
        }
        return true;
    }

    vector<int> missingInRow(int row) {
        bool used[10] = {false};

        for (int c = 0; c < 9; c++)
            used[grid[row][c].getValue()] = true;

        vector<int> res;
        for (int i = 1; i <= 9; i++)
            if (!used[i]) res.push_back(i);

        return res;
    }

    vector<int> missingInCol(int col) {
        bool used[10] = {false};

        for (int r = 0; r < 9; r++)
            used[grid[r][col].getValue()] = true;

        vector<int> res;
        for (int i = 1; i <= 9; i++)
            if (!used[i]) res.push_back(i);

        return res;
    }

    vector<int> missingInBox(int row, int col) {
        bool used[10] = {false};

        int sr = row - row % 3;
        int sc = col - col % 3;

        for (int r = sr; r < sr + 3; r++)
            for (int c = sc; c < sc + 3; c++)
                used[grid[r][c].getValue()] = true;

        vector<int> res;
        for (int i = 1; i <= 9; i++)
            if (!used[i]) res.push_back(i);

        return res;
    }

    void recalculateRowHints(int row) {
        vector<int> hints = missingInRow(row);

        for (int c = 0; c < 9; c++)
            if (grid[row][c].getValue() == 0)
                grid[row][c].setRowHints(hints);
    }

    void recalculateColHints(int col) {
        vector<int> hints = missingInCol(col);

        for (int r = 0; r < 9; r++)
            if (grid[r][col].getValue() == 0)
                grid[r][col].setColHints(hints);
    }

    void recalculateBoxHints(int row, int col) {
        vector<int> hints = missingInBox(row, col);

        int sr = row - row % 3;
        int sc = col - col % 3;

        for (int r = sr; r < sr + 3; r++)
            for (int c = sc; c < sc + 3; c++)
                if (grid[r][c].getValue() == 0)
                    grid[r][c].setBoxHints(hints);
    }

    void refreshAll() {
        for (int r = 0; r < 9; r++)
            for (int c = 0; c < 9; c++)
                grid[r][c].refreshConsolidatedHints();
    }

public:

    void generatePuzzle() {

        int temp[9][9] = {0};

        solve(temp);

        for (int r = 0; r < 9; r++)
            for (int c = 0; c < 9; c++)
                solution[r][c] = temp[r][c];

        int remove = 50;

        while (remove--) {
            int r = rand() % 9;
            int c = rand() % 9;
            temp[r][c] = 0;
        }

        for (int r = 0; r < 9; r++) {
            for (int c = 0; c < 9; c++) {

                grid[r][c].setValue(temp[r][c]);
                grid[r][c].setFixed(temp[r][c] != 0);
                originalGrid[r][c] = grid[r][c];
            }
        }

        for (int i = 0; i < 9; i++) {
            recalculateRowHints(i);
            recalculateColHints(i);
        }

        for (int r = 0; r < 9; r += 3)
            for (int c = 0; c < 9; c += 3)
                recalculateBoxHints(r, c);

        refreshAll();
    }

    bool translate(string addr, int &row, int &col) {

        if (addr.length() != 2) return false;

        col = toupper(addr[0]) - 'A';
        row = addr[1] - '1';

        return row >= 0 && row < 9 && col >= 0 && col < 9;
    }

    void printBoard() {

        cout << "\n      A B C   D E F   G H I\n";

        for (int r = 0; r < 9; r++) {

            if (r % 3 == 0)
                cout << "    -------------------------\n";

            cout << r + 1 << "   ";

            for (int c = 0; c < 9; c++) {

                if (c % 3 == 0) cout << "| ";

                int v = grid[r][c].getValue();
                cout << (v ? to_string(v) : "_") << " ";
            }

            cout << "|\n";
        }

        cout << "    -------------------------\n";
    }

    void reactiveUpdate(int row, int col) {

        recalculateRowHints(row);
        recalculateColHints(col);
        recalculateBoxHints(row, col);
        refreshAll();
    }

    bool placeAnswer(int row, int col, int val) {

        if (grid[row][col].getFixed()) {
            cout << "Cannot edit fixed cell.\n";
            return false;
        }

        vector<int> hints = grid[row][col].getConsolidatedHints();

        if (find(hints.begin(), hints.end(), val) != hints.end()) {
            grid[row][col].setValue(val);
            reactiveUpdate(row, col);
            cout << "Correct!\n";
            return true;
        }

        cout << "Wrong!\n";
        return false;
    }

    void checkCell(int row, int col) {

        cout << "\nRow Hints: ";
        for (int x : grid[row][col].getRowHints()) cout << x << " ";

        cout << "\nColumn Hints: ";
        for (int x : grid[row][col].getColHints()) cout << x << " ";

        cout << "\nBox Hints: ";
        for (int x : grid[row][col].getBoxHints()) cout << x << " ";

        cout << "\nConsolidated: ";
        for (int x : grid[row][col].getConsolidatedHints()) cout << x << " ";

        cout << endl;
    }

    bool isSolved() {

        for (int r = 0; r < 9; r++)
            for (int c = 0; c < 9; c++)
                if (grid[r][c].getValue() != solution[r][c])
                    return false;

        return true;
    }

    void resetPuzzle() {

        for (int r = 0; r < 9; r++)
            for (int c = 0; c < 9; c++)
                grid[r][c] = originalGrid[r][c];

        generatePuzzle();
    }
};

/*====================================================
                GAME MANAGER
====================================================*/
class GameManager {
private:
    SudokuBoard board;
    int mistakes = 0;

public:

    void start() {

        board.generatePuzzle();

        int choice;

        do {

            board.printBoard();
            cout << "     MENU     ";
            cout << "\n1. Answer Cell";
            cout << "\n2. Check Cell";
            cout << "\n3. Reset";
            cout << "\n4. Exit";
            cout << "\nChoice: ";
            cin >> choice;

            if (choice == 1) {

                string addr;
                int val, r, c;

                cout << "Cell (A1): ";
                cin >> addr;

                cout << "Value: ";
                cin >> val;

                if (board.translate(addr, r, c)) {

                    if (!board.placeAnswer(r, c, val))
                        mistakes++;

                    if (mistakes >= 3) {
                        cout << "GAME OVER\n";
                        return;
                    }

                    if (board.isSolved()) {
                        cout << "CONGRATULATIONS!\n";
                        return;
                    }
                }
            }

            else if (choice == 2) {

                string addr;
                int r, c;

                cout << "Cell (A1): ";
                cin >> addr;

                if (board.translate(addr, r, c))
                    board.checkCell(r, c);
            }

            else if (choice == 3) {
                board.resetPuzzle();
                mistakes = 0;
            }

        } while (choice != 4);

        cout << "Exit Game\n";
    }
};

/*====================================================
                    MAIN
====================================================*/
int main() {
    
    cout << " === Welcome To SUDOKU === " << endl;

    srand(time(0));

    GameManager game;
    game.start();

    return 0;
}

