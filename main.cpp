#include <iostream>
#include <string>
using namespace std;
const string RESET  = "\033[0m";
const string RED    = "\033[31m";
const string GREEN  = "\033[32m";
const string YELLOW = "\033[33m";
const string PINK   = "\033[35m";
const string CYAN   = "\033[36m";
 
struct Question {
    string answer;
    string hint1, hint2, hint3, hint4;
};
string toLower(string s) {
    for (int i = 0; i < s.length(); i++) {
        s[i] = tolower(s[i]);
    }
    return s;
}

void computerGuesses() {
    int low = 1;
    int high = 100;
    int tries = 0;
    bool finished = false;
    string answer;

        cout << endl << CYAN << "=== Computer Guesses ===" << RESET << endl;
    cout << "Think of a number between" <<RED<<" 1 and  100" <<RESET << endl;

    while (finished == false) {
        int guess = (low + high) / 2;
        tries++;

        cout << "Is it " << guess << "? (higher / lower / correct): ";
        getline(cin, answer);
        answer = toLower(answer);

        if (answer == "correct") {
             cout << GREEN << "I got it in " << tries << " tries!" << RESET << endl;
            finished = true;
        } else if (answer == "higher") {
            low = guess + 1;
        } else if (answer == "lower") {
            high = guess - 1;
        } else {
            cout << "Please write higher, lower or correct" << endl;
            tries--;
        }

        if (low > high && finished == false) {
         cout << RED << "You are cheating!" << RESET << endl;
        
            finished = true;
        }
    }
}
void whoAmI() {
    Question questions[6] = {
        {"2 Salah", "Real person", "Football", "Liverpool", "Egypt"},
        {"Cristiano Ronaldo", "Real person", "Football", "Portugal", "Real Madrid"},
        {"Batman", "Hero", "Mask", "Night & bat", "Gotham"},
        {"Spider-Man", "Hero", "Mask", "Spider", "Webs"},
        {"SpongeBob", "Cartoon", "Undersea", "Pineapple", "Yellow"},
        {"Mickey Mouse", "Cartoon", "No mask", "Round ears", "Disney"}
    };
    string playAgain = "yes";
    int totalPoints = 0;

    cout << endl << GREEN << "=== Who Am I ===" << RESET << endl;

    while (toLower(playAgain) == "yes") {
        int index = rand() % 6;
        string hints[4] = {
            questions[index].hint1,
            questions[index].hint2,
            questions[index].hint3,
            questions[index].hint4
        };
        int points = 4;
        bool won = false;

        cout << "\n=== New Character ===\n";

        for (int hintNumber = 0; hintNumber < 4; hintNumber++) {
            cout << "Hint " << hintNumber + 1 << ": " << hints[hintNumber] << "\n";
            cout << YELLOW << "Points: " << points << RESET << " | Your guess: ";
            string guess;
            getline(cin, guess);

            if (toLower(guess) == toLower(questions[index].answer)) {
                cout << GREEN << "You won! You got " << points << " points." << RESET << "\n";
                totalPoints += points;
                won = true;
                break;
            }
            cout << RED << "Wrong!" << RESET << "\n";
            points--;
        }

        if (!won) {
            cout << RED << "You lost! The character was: " << questions[index].answer << RESET << "\n";
        }

        cout << "Do you want to guess a new character? (yes/no): ";
        cin >> playAgain;
        cin.ignore();
    }

    cout << "\nGame over! Total points: " << totalPoints << "\n";
}
void xoGame() {

    char board[3][3] = {
        {'1', '2', '3'},
        {'4', '5', '6'},
        {'7', '8', '9'}
    };

    char player = 'X';
    int choice;
    bool win = false;

    cout << endl << PINK << "=== XO Game ===" << RESET << endl;

    for (int turn = 0; turn < 9; turn++) {

        // Display board
        cout << "\n";

        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {

                if (board[i][j] == 'X')
                    cout << CYAN << board[i][j] << RESET;
                else if (board[i][j] == 'O')
                    cout << PINK << board[i][j] << RESET;
                else
                    cout << board[i][j];

                if (j < 2)
                    cout << " | ";
            }

            cout << endl;

            if (i < 2)
                cout << "--+---+--" << endl;
        }

        // Player turn
        cout << "\nPlayer " << player << ", choose a position (1-9): ";
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << RED << "Invalid input! Try again." << RESET << endl;
            turn--;
            continue;
        }

        // Check position
        if (choice < 1 || choice > 9) {
            cout << RED << "Invalid choice! Try again." << RESET << endl;
            turn--;
            continue;
        }

        int row = (choice - 1) / 3;
        int col = (choice - 1) % 3;

        if (board[row][col] == 'X' || board[row][col] == 'O') {
            cout << RED << "Position already taken! Try again." << RESET << endl;
            turn--;
            continue;
        }

        board[row][col] = player;

        // Check winner
        if ((board[0][0] == player && board[0][1] == player && board[0][2] == player) ||
            (board[1][0] == player && board[1][1] == player && board[1][2] == player) ||
            (board[2][0] == player && board[2][1] == player && board[2][2] == player) ||

            (board[0][0] == player && board[1][0] == player && board[2][0] == player) ||
            (board[0][1] == player && board[1][1] == player && board[2][1] == player) ||
            (board[0][2] == player && board[1][2] == player && board[2][2] == player) ||

            (board[0][0] == player && board[1][1] == player && board[2][2] == player) ||
            (board[0][2] == player && board[1][1] == player && board[2][0] == player)) {

            win = true;
            break;
        }

        // Switch player
        if (player == 'X')
            player = 'O';
        else
            player = 'X';
    }

    // Display final board
    cout << "\n";

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {

            if (board[i][j] == 'X')
                cout << CYAN << board[i][j] << RESET;
            else if (board[i][j] == 'O')
                cout << PINK << board[i][j] << RESET;
            else
                cout << board[i][j];

            if (j < 2)
                cout << " | ";
        }

        cout << endl;

        if (i < 2)
            cout << "--+---+--" << endl;
    }

    // Display result
    if (win)
        cout << GREEN << "\nPlayer " << player << " Wins!" << RESET << endl;
    else
        cout << YELLOW << "\nIt's a Draw!" << RESET << endl;
}

void quickMath() {
    int score = 0;

    cout << endl << RED << "=== Quick Math ===" << RESET << endl;

    for (int i = 1; i <= 5; i++) {
        int a = rand() % 50 + 1;
        int b = rand() % 50 + 1;
        int op = rand() % 3;
        int result = 0;
        char sign = '+';

        switch (op) {
            case 0:
                sign = '+';
                result = a + b;
                break;
            case 1:
                if (b > a) {
                    int temp = a;
                    a = b;
                    b = temp;
                }
                sign = '-';
                result = a - b;
                break;
            case 2:
                a = rand() % 10 + 1;
                b = rand() % 12 + 1;
                sign = '*';
                result = a * b;
                break;
        }

        int userAnswer;
        cout << "Question " << i << ": " << a << " " << sign << " " << b << " = ";
        cin >> userAnswer;
        cin.ignore();

        if (userAnswer == result) {
            cout << GREEN << "Correct!" << RESET << endl;
            score++;
        } else {
            cout << RED << "Wrong! The answer is " << result << RESET << endl;
        }
    }

    cout << "You got " << score << " out of 5" << endl;
}

int main() {
    srand(time(0));
    int choice = -1;

    while (choice != 0) {
        cout << endl;
        cout << "=== C++ ARCADE ===" << endl;
        cout << CYAN   << "1. Computer Guesses" << RESET << endl;
        cout << GREEN  << "2. Who Am I" << RESET << endl;
        cout << PINK   << "3. XO" << RESET << endl;
        cout << YELLOW << "4. Number Memory" << RESET << endl;
        cout << RED    << "5. Quick Math" << RESET << endl;
        cout << "0. Exit" << endl;
        cout << "Choose: ";
        cin >> choice;
        cin.ignore();
                
                
                switch (choice) {
            case 1:
                computerGuesses();
                break;
            case 5:
                quickMath();
                break;
           
             case 2:
                whoAmI();
                break;
                case 4:
               cout << "Game " << choice << " coming soon" << endl;
                 break;

               case 3:
               xoGame();
                 break;
    
            case 0:
                cout << "Bye!" << endl;
                break;
            default:
                cout << "Invalid choice" << endl;
        }
    }

    return 0;
}