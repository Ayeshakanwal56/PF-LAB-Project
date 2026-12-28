// ============================================================================
// PART 1: QUESTION MANAGEMENT (Dynamic Memory & File Handling)
// ============================================================================

struct Question {
    string questionText;
    string options[4];
    char correctAnswer; // 'A', 'B', 'C', or 'D'
};

Question* questions = nullptr;
int questionCount = 0;
int capacity = 10;

// Doubles the dynamic array size when full
void resizeArray(Question*& questions, int& capacity) {
    int newCapacity = capacity * 2;
    Question* temp = new Question[newCapacity];

    for (int i = 0; i < capacity; i++) {
        temp[i] = questions[i];
    }

    delete[] questions;
    questions = temp;
    capacity = newCapacity;
}

// Validates that the correct answer is A, B, C, or D
bool validAnswer(char answer) {
    return answer == 'A' || answer == 'B' ||
           answer == 'C' || answer == 'D';
}

// Adds a new MCQ to the dynamic array
void addQuestion(Question*& questions, int& count, int& capacity,
                 string qText, string opts[4], char corr) {
    if (count == capacity) {
        resizeArray(questions, capacity);
    }

    questions[count].questionText = qText;
    for (int i = 0; i < 4; i++) {
        questions[count].options[i] = opts[i];
    }
    questions[count].correctAnswer = corr;
    count++;
}

// Writes all stored questions to questions.txt
void saveQuestions(Question* questions, int count) {
    ofstream file("questions.txt");
    if (!file) {
        statusMessage = "Error: Could not open questions.txt!";
        return;
    }

    file << count << endl;
    for (int i = 0; i < count; i++) {
        file << quoted(questions[i].questionText) << endl;
        for (int j = 0; j < 4; j++) {
            file << quoted(questions[i].options[j]) << endl;
        }
        file << questions[i].correctAnswer << endl;
    }

    file.close();
    statusMessage = "Questions saved to questions.txt!";
}

// Loads questions from questions.txt when the program starts
void loadQuestions(Question*& questions, int& count, int& capacity) {
    ifstream file("questions.txt");
    if (!file) {
        loadDefaultQuestions();
        return;
    }

    int fileCount;
    if (!(file >> fileCount) || fileCount <= 0) {
        file.close();
        loadDefaultQuestions();
        return;
    }

    int allocCap = (fileCount > 10) ? fileCount : 10;
    Question* temp = new Question[allocCap];

    for (int i = 0; i < fileCount; i++) {
        if (!(file >> quoted(temp[i].questionText))) {
            delete[] temp;
            loadDefaultQuestions();
            return;
        }
        for (int j = 0; j < 4; j++) {
            if (!(file >> quoted(temp[i].options[j]))) {
                delete[] temp;
                loadDefaultQuestions();
                return;
            }
        }
        if (!(file >> temp[i].correctAnswer) || !validAnswer(temp[i].correctAnswer)) {
            delete[] temp;
            loadDefaultQuestions();
            return;
        }
    }

    delete[] questions;
    questions = temp;
    count = fileCount;
    capacity = allocCap;
    file.close();
}

// Loads 10 starter MCQs if questions.txt does not exist yet
void loadDefaultQuestions() {
    string defaultOpts[10][4] = {
        {"float", "int", "char", "bool"},
        {"for", "while", "do-while", "None"},
        {"0", "1", "-1", "2"},
        {"=", "!=", ">=", "=="},
        {"break", "return", "continue", "void"},
        {"int", "float", "bool", "char"},
        {"/", "*", "+", "%"},
        {"Memory address", "Text only", "File name", "Loop count"},
        {"class", "int", "struct", "return"},
        {"Iteration", "Recursion", "Selection", "Compilation"}
    };
    const char* defaultTexts[10] = {
        "Which type stores whole numbers in C++?",
        "Which loop runs at least once?",
        "What is the first index of an array?",
        "Which operator checks equality?",
        "Which keyword returns a value?",
        "Which type stores true or false?",
        "Which operator gives the remainder?",
        "What does a pointer store?",
        "Which keyword defines a structure?",
        "A function calling itself is called?"
    };
    char defaultAns[10] = {'B', 'C', 'A', 'D', 'B', 'C', 'D', 'A', 'C', 'B'};

    for (int i = 0; i < 10; i++) {
        addQuestion(questions, questionCount, capacity, defaultTexts[i], defaultOpts[i], defaultAns[i]);
    }
    saveQuestions(questions, questionCount);
}

// Displays stored questions in the Admin GUI screen
void displayQuestions(Question* questions, int count) {
    DrawText(TextFormat("Stored Questions (%d Total)", count), 60, 105, 30, DARKBLUE);

    if (count == 0) {
        DrawText("No questions available!", 60, 180, 28, RED);
        return;
    }

    int y = 155;
    int endIdx = (viewOffset + 3 < count) ? viewOffset + 3 : count;
    for (int i = viewOffset; i < endIdx; i++) {
        DrawRectangle(60, y, 880, 130, LIGHTGRAY);
        DrawText(TextFormat("Q%d: %s", i + 1, questions[i].questionText.c_str()), 75, y + 10, 22, BLACK);
        DrawText(TextFormat("A) %s   B) %s", questions[i].options[0].c_str(), questions[i].options[1].c_str()),
                 75, y + 45, 20, DARKGRAY);
        DrawText(TextFormat("C) %s   D) %s", questions[i].options[2].c_str(), questions[i].options[3].c_str()),
                 75, y + 72, 20, DARKGRAY);
        DrawText(TextFormat("Correct: %c", questions[i].correctAnswer), 75, y + 100, 20, DARKGREEN);
        y += 145;
    }
}
// ============================================================================
// PART 2: QUIZ ATTEMPT & CHECKING (Raylib GUI Quiz Engine)
// ============================================================================

int* answers = nullptr;
int currentQuestion = 0;
int correctCount = 0, incorrectCount = 0, unansweredCount = 0;
int score = 0;

// Resets previous answers and starts a fresh quiz attempt
void startQuiz() {
    if (questionCount == 0) {
        statusMessage = "No questions available! Ask Admin to add questions first.";
        return;
    }

    delete[] answers;
    answers = new int[questionCount];

    currentQuestion = 0;
    correctCount = 0;
    incorrectCount = 0;
    unansweredCount = 0;
    score = 0;
    resultSaved = false;

    for (int i = 0; i < questionCount; i++) {
        answers[i] = -1; // -1 means unanswered
    }
    screen = 1;
}

// Compares student's selected answers against the correct answers
void checkAnswer() {
    correctCount = 0;
    incorrectCount = 0;
    unansweredCount = 0;

    for (int i = 0; i < questionCount; i++) {
        int correctIdx = questions[i].correctAnswer - 'A'; // Converts 'A'-'D' to 0-3
        if (answers[i] == -1)
            unansweredCount++;
        else if (answers[i] == correctIdx)
            correctCount++;
        else
            incorrectCount++;
    }
}

// Calculates final score (1 mark per correct answer)
void calculateScore() {
    checkAnswer();
    score = correctCount;
}

// Quiz GUI Screen inside main loop (screen == 1)
else if (screen == 1) {
    DrawText(TextFormat("Question %d / %d", currentQuestion + 1, questionCount), 60, 115, 30, DARKBLUE);
    DrawText(questions[currentQuestion].questionText.c_str(), 60, 170, 30, BLACK);

    for (int i = 0; i < 4; i++) {
        Rectangle option = {60, (float)(240 + i * 85), 880, 68};
        if (click && CheckCollisionPointRec(mouse, option))
            answers[currentQuestion] = i;

        DrawRectangleRec(option, (answers[currentQuestion] == i) ? SKYBLUE : LIGHTGRAY);
        DrawText(TextFormat("%c. %s", 'A' + i, questions[currentQuestion].options[i].c_str()),
                 90, 258 + i * 85, 28, BLACK);
    }
    // Previous & Next/Submit button navigation
}
// ============================================================================
// PART 3: MAIN MENU & RESULTS (Navigation & Saving Results)
// ============================================================================

int screen = 0; // 0=Main Menu, 1=Quiz, 2=Result, 3=Admin Menu, 4=Add Q, 5=View Q
bool resultSaved = false;
string statusMessage = "";

// Appends the student's quiz result to results.txt
void saveResult() {
    ofstream file("results.txt", ios::app);
    if (!file) {
        statusMessage = "Error: Could not open results.txt!";
        return;
    }

    file << "Total Questions: " << questionCount
         << " | Correct: " << correctCount
         << " | Incorrect: " << incorrectCount
         << " | Unanswered: " << unansweredCount
         << " | Score: " << score << "/" << questionCount << endl;

    file.close();
    resultSaved = true;
}

// Displays the final score breakdown and Try Again / Main Menu buttons
void displayResult(Vector2 mouse, bool click) {
    DrawText("Quiz Result", 380, 130, 44, DARKBLUE);
    DrawText(TextFormat("Total Score: %d / %d", score, questionCount), 140, 220, 42, DARKBLUE);
    DrawText(TextFormat("Correct: %d", correctCount), 140, 310, 34, DARKGREEN);
    DrawText(TextFormat("Incorrect: %d", incorrectCount), 140, 365, 34, RED);
    DrawText(TextFormat("Unanswered: %d", unansweredCount), 140, 420, 34, DARKGRAY);

    if (resultSaved) {
        DrawText("Result saved to results.txt successfully!", 140, 485, 24, DARKGREEN);
    }

    Rectangle retryBtn = {140, 550, 300, 75};
    DrawRectangleRec(retryBtn, BLUE);
    DrawText("Try Again", 215, 572, 30, WHITE);
    if (click && CheckCollisionPointRec(mouse, retryBtn)) {
        startQuiz();
    }

    Rectangle menuBtn = {520, 550, 320, 75};
    DrawRectangleRec(menuBtn, DARKBLUE);
    DrawText("Main Menu", 595, 572, 30, WHITE);
    if (click && CheckCollisionPointRec(mouse, menuBtn)) {
        statusMessage = "";
        screen = 0;
    }
}

// Main Menu connecting Student, Admin, and Exit options
void mainMenu(Vector2 mouse, bool click) {
    DrawText("Welcome to Quiz & Examination System", 130, 150, 38, DARKBLUE);
    DrawText(TextFormat("Loaded Question Bank: %d MCQs", questionCount), 310, 210, 26, DARKGRAY);

    Rectangle studentBtn = {280, 290, 440, 80};
    DrawRectangleRec(studentBtn, BLUE);
    DrawText("1. Student (Attempt Quiz)", 315, 315, 30, WHITE);
    if (click && CheckCollisionPointRec(mouse, studentBtn)) {
        statusMessage = "";
        startQuiz();
    }

    Rectangle adminBtn = {280, 400, 440, 80};
    DrawRectangleRec(adminBtn, DARKGREEN);
    DrawText("2. Admin (Manage Questions)", 300, 425, 30, WHITE);
    if (click && CheckCollisionPointRec(mouse, adminBtn)) {
        statusMessage = "";
        screen = 3;
    }

    Rectangle exitBtn = {280, 510, 440, 80};
    DrawRectangleRec(exitBtn, MAROON);
    DrawText("3. Save & Exit", 390, 535, 30, WHITE);
    if (click && CheckCollisionPointRec(mouse, exitBtn)) {
        saveQuestions(questions, questionCount);
        delete[] questions;
        delete[] answers;
        CloseWindow();
        exit(0);
    }

    if (!statusMessage.empty()) {
        DrawText(statusMessage.c_str(), 180, 630, 24, RED);
    }
}
