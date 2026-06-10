#include <iostream>
#include <string>
#include <cctype>
#include <ctime>
#include <fstream>

using namespace std;

// ============================================================================
// Core Data Structures & Models
// ============================================================================

class Question {
private:
    string questionText;
    string choiceA;
    string choiceB;
    string choiceC;
    string choiceD;
    char correctAnswer;

public:
    Question() {}

    Question(string q, string a, string b, string c, string d, char ans) {
        questionText = q;
        choiceA = a;
        choiceB = b;
        choiceC = c;
        choiceD = d;
        correctAnswer = ans;
    }

    void setQuestionData(string q, string a, string b, string c, string d, char ans) {
        questionText = q;
        choiceA = a;
        choiceB = b;
        choiceC = c;
        choiceD = d;
        correctAnswer = ans;
    }

    string getQuestionText() { return questionText; }
    string getA() { return choiceA; }
    string getB() { return choiceB; }
    string getC() { return choiceC; }
    string getD() { return choiceD; }
    char getAnswer() { return correctAnswer; }
};

class Player {
private:
    string name;
    int score;

public:
    Player(string n) {
        name = n;
        score = 0;
    }
    void addScore() { score++; }
    int getScore() { return score; }
    string getName() { return name; }
};


// ============================================================================
// Verification Logic & Performance Tracking
// ============================================================================

struct Result {
    string question;
    char userAns;
    char correctAns;
    bool answered = false;  
    bool correct = false;
};

void checkAndRecordAnswer(Question questions[], Result history[], int index, char userAns, Player &player) {
    char correctAns = questions[index].getAnswer();
    bool isCorrect = (userAns == correctAns);

    history[index].question = questions[index].getQuestionText();
    history[index].userAns = userAns;
    history[index].correctAns = correctAns;
    history[index].answered = true;
    history[index].correct = isCorrect;

    if (isCorrect) {
        player.addScore();
    }
}


// ============================================================================
// External Storage Connections & File Handling
// ============================================================================

void loadQuestions(Question questions[], int &count, string category) {
    ifstream inputFile("questions.txt");

    if (!inputFile.is_open()) {
        cout << "questions.txt not found.\n";
        return;
    }

    count = 0;
    string line;
    string currentCategory = "";
    bool correctCategory = false;

    while (getline(inputFile, line)) {
        if (line.empty())
            continue;

        if (line[0] == '[' && line.back() == ']') {
            currentCategory = line.substr(1, line.length() - 2);
            correctCategory = (currentCategory == category);
            continue;
        }

        if (correctCategory) {
            string qText = line;
            string opt1, opt2, opt3, opt4;
            char correct;

            getline(inputFile, opt1);
            getline(inputFile, opt2);
            getline(inputFile, opt3);
            getline(inputFile, opt4);

            inputFile >> correct;
            inputFile.ignore();

            questions[count].setQuestionData(
                qText, opt1, opt2, opt3, opt4, correct
            );
            count++;
        }
    }
    inputFile.close();
}

void saveHighScore(string playerName, int score) {
    ofstream outputFile("highscores.txt", ios::app);
    if (outputFile.is_open()) {
        outputFile << playerName << " " << score << "/5" << endl;
        outputFile.close();
    }
}

void showHighScores() {
    ifstream inputFile("highscores.txt");
    string name;
    string score;
    if (inputFile.is_open()) {
        cout << "\n===== HIGH SCORES =====\n";
        while (inputFile >> name >> score) {
            cout << name << " : " << score << endl;
        }
        inputFile.close();
    }
    else {
        cout << "\nNo high scores recorded yet.\n";
    }
}


// ============================================================================
// Input Validation Controls & Time Limits
// ============================================================================

int getValidChoice(int min, int max) {
    int choice;
    while (true) {
        cout << "Enter your choice (" << min << "-" << max << "): ";
        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n'); 
            cout << "Invalid input! Please enter a number.\n";
        } else if (choice < min || choice > max) {
            cout << "Out of range. Try again.\n";
        } else {
            return choice;
        }
    }
}

char getValidAnswer() {
    char ans;
    while (true) {
        cout << "Your answer (A, B, C, or D): ";
        cin >> ans;
        ans = toupper(ans);
        if (ans == 'A' || ans == 'B' || ans == 'C' || ans == 'D') {
            return ans;
        }
        cout << "Invalid answer! Please enter A, B, C, or D.\n";
    }
}

bool isTimeExceeded(time_t start, int limitSeconds) {
    time_t now = time(0);
    return difftime(now, start) >= limitSeconds;
}


// ============================================================================
// User Interface Layouts & Menu Visuals
// ============================================================================

void displayGameHeader() {
    cout << "\n*** QUIZ MASTER SYSTEM ***" << endl;
}

void displayMainInterfaceMenu() {
    cout << "\n--- MENU ---" << endl;
    cout << "1. Start New Quiz" << endl;
    cout << "2. View High Scores" << endl;
    cout << "3. Exit" << endl;
}


// ============================================================================
// Main Integration & Game Loop
// ============================================================================

int main() {
    displayGameHeader();
    
    string name;
    cout << "Enter your name: ";
    getline(cin, name);
    Player currentPlayer(name);

    int menuOption;
    do {
        displayMainInterfaceMenu();
        menuOption = getValidChoice(1, 3); 

        switch (menuOption) {
            case 1: { 
                int categoryChoice;
                cout << "\nChoose a Topic:\n1. Mathematics\n2. Science\n3. Technology\n";
                categoryChoice = getValidChoice(1, 3);

                Question activeQuestions[5];
                int fileLoadedCount = 0;
                string selectedCategory;

                if (categoryChoice == 1) selectedCategory = "Mathematics";
                else if (categoryChoice == 2) selectedCategory = "Science";
                else selectedCategory = "Technology";

                loadQuestions(activeQuestions, fileLoadedCount, selectedCategory);

                if (fileLoadedCount == 0) {
                    cout << "\nNo questions found in questions.txt\n";
                    break;
                }

                Result sessionHistory[5];
                time_t startTime = time(0);
                const int timeLimit = 7 * 60; // 7 minutes time restriction

                for (int i = 0; i < fileLoadedCount && i < 5; i++) {
                    if (isTimeExceeded(startTime, timeLimit)) {
                        cout << "\nTime is up!\n";
                        break;
                    }

                    cout << "\nQ" << i + 1 << ": " << activeQuestions[i].getQuestionText() << endl;
                    cout << "A. " << activeQuestions[i].getA()
                         << "\nB. " << activeQuestions[i].getB()
                         << "\nC. " << activeQuestions[i].getC()
                         << "\nD. " << activeQuestions[i].getD() << endl;

                    char ans = getValidAnswer();
                    checkAndRecordAnswer(activeQuestions, sessionHistory, i, ans, currentPlayer);
                }

                cout << "\n--- RESULT ---\n";
                cout << currentPlayer.getName() << " : " << currentPlayer.getScore() << "/5\n";

                saveHighScore(currentPlayer.getName(), currentPlayer.getScore());
                break;
            }
            case 2: 
                showHighScores();
                break;

            case 3: 
                cout << "\nGoodbye, " << currentPlayer.getName() << "!\n";
                break;
        }
    } while (menuOption != 3);

    return 0;
}