#include<iostream>
using namespace std;

int validMove(int sudoku[9][9], int row, int col, int val) {
    // Check if 'value' is not in the given row and column
    for (int x = 0; x < 9; x++) {
        if (sudoku[row][x] == val || sudoku[x][col] == val) {
            return 0; 
        }
    }
    // Check if 'val' is not in the corresponding 3x3 box
    int r = row - row % 3, c = col - col % 3;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (sudoku[i + r][j + c] == val) {
                return 0; 
            }
        }
    }
    return 1;
}

int UserFillSudoku(int (&copySu)[9][9]) {
    cout << "Enter row (1-9): ";
    int row, col, val;
    cin >> row;
    cout << "Enter column (1-9): ";
    cin >> col;
    cout << "Enter value (1-9) at location "<< row << ", " << col << ">: ";
    cin >> val;
    cout << endl;
    if (validMove(copySu, row-1, col-1, val)) {
        copySu[row-1][col-1] = val;
        cout << copySu[row-1][col-1]; // Fill the cell with the value
        return 1; // Move was successful
    } else {
        cout << "Invalid move! Try again." << endl;
        return 0; // Move was not successful
    }
}

void printpuzzle(int sudoku[9][9]) {
    for (int i = 0; i < 9; i++) {
        if (i % 3 == 0) {
            cout << "+-------+-------+-------+" << endl; // Print horizontal line after every 3 rows
        }
        for (int j = 0; j < 9; j++) {
            if (j % 3 == 0) {
                cout << "| "; // Print vertical line after every 3 columns
            }
            if (sudoku[i][j] != 0) {
                cout << sudoku[i][j] << " "; // Print the number if it's not zero
            } else {
                cout << "  "; // Print a dot if the number is zero (empty cell)
            }
        }
        cout << "|"; // Close the row with a vertical line
        cout << endl;
    }
    cout << "+-------+-------+-------+" << endl; // Print the bottom line of the Sudoku grid
}

void deleteValue(int (&sudoku)[9][9], int (&copySu)[9][9] ) {
    int row, col;
    cout << "Enter row (1-9): ";
    cin >> row;
    cout << "Enter column (1-9): ";
    cin >> col;
    if (sudoku[row - 1][col - 1] != 0){
        cout << "Can Not Change Original Value ! " << endl;
    }
    else if (copySu[row - 1][col - 1] == 0) {
        cout << "This Place is already null" << endl;
    }
    else {
        copySu[row - 1][col - 1] = 0; // Delete the value by setting it to 0
    }
   
}

void updateValue(int (&sudoku)[9][9], int (&copySu)[9][9]) {
    int row, col, val;
    cout << "Enter row (1-9): ";
    cin >> row;
    cout << "Enter column (1-9): ";
    cin >> col;
    cout << "Enter new value (1-9) at location "<< row << ", " << col << ">: ";
    cin >> val;
    if (sudoku[row - 1][col - 1] != 0) {
        cout << "Can Not Change Original Value ! " << endl;
    }
    else if (copySu[row - 1][col - 1] != 0) {
        copySu[row - 1][col - 1] = val; // Update the value
        cout << "Updated value at (" << row << ", " << col << ") to " << val << endl;
    } else {
        cout << "This Place is already null" << endl;
    }
}

void displayMenu() {
    cout << "press : m Sudoku Solver Menu:" << endl;
    cout << "press : p Print Sudoku Puzzle" << endl;
    cout << "press : f Fill Value in Sudoku" << endl;
    cout << "press : d Delete the filled value" << endl;
    cout << "press : u Update the filled value" << endl;
    cout << "press : e Exit Sudoku Solver" << endl;
}

bool checkWin(int copySu[9][9]) {
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            if (copySu[i][j] == 0) {
                return false;
            }
        }
    }
    return true;
}


int main() {
    int sudoku[9][9] = {
        {5, 3, 0, 0, 7, 0, 0, 0, 0},
        {6, 0, 0, 1, 9, 5, 0, 0, 0},
        {0, 9, 8, 0, 0, 0, 0, 6, 0},
        {8, 0, 0, 0, 6, 0, 0, 0, 3},
        {4, 0, 0, 8, 0, 3, 0, 0, 1},
        {7, 0, 0, 0, 2, 0, 0, 0, 6},
        {0, 6, 0, 0, 0, 2, 8, 4, 3},
        {2, 8, 7, 4, 1, 9, 6, 5, 0}, 
        {3, 1, 4, 6, 8, 5, 0, 0, 0}  
    };
    int copySu[9][9]; 
    for (int i = 0; i < 9; ++i) {
        for (int j = 0; j < 9; ++j) {
            copySu[i][j] = sudoku[i][j];
        }
    }


    cout << "Welcome to Sudoku Solver!" << endl;
    displayMenu();
    printpuzzle(copySu);
    char choice;
    bool gameRunning=true;
    while (gameRunning)  {
        cout << "Enter your choice: ";
        cin >> choice;
        switch (choice) {
            case 'p':
                printpuzzle(copySu);
                break;

            case 'f':
                UserFillSudoku(copySu);
                cout << "Updated Sudoku Puzzle:" << endl;
                printpuzzle(copySu);
                break;

            case 'm':
                displayMenu(); 
                break; 
                
            case 'e':
                cout << "Exiting..." << endl; 
                gameRunning = false;
                break;

            case 'd':
                deleteValue(sudoku,copySu);
                break;
            case 'u':
                updateValue(sudoku,copySu);
                cout << "Updated Sudoku Puzzle:" << endl;
                printpuzzle(copySu);
                 break;

            default:
                cout << "Invalid choice! Please try again." << endl;
        }
        if (checkWin(copySu)) {
            cout << "You have completed the Sudoku!" << endl;
            cout << "you won the game" << endl;
            break; 
        } 
    }
    
    cout << "Final Your Sudoku Puzzle is :" << endl;
    printpuzzle(copySu);   
    return 0;
}

