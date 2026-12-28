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
/*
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
*/
