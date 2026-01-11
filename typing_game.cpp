#include <iostream>
#include <ctime>
#include <cstdlib>
#include <string>
#include "rlutil.h"

using namespace std;
using namespace rlutil;

// ---------- 遊戲設定 ----------
const int TOTAL_ROUNDS = 10;
const int TIME_LIMIT_MS = 3000;

// ---------- 全域變數 ----------
int correctCount = 0;
int combo = 0;
int maxCombo = 0;
double totalReactionTime = 0;

// ---------- 隨機產生字母 ----------
char randomChar() {
    return 'A' + rand() % 26;
}

// ---------- 畫面繪製 ----------
void drawUI(int round, char target) {
    cls();
    gotoxy(10, 3);
    cout << "Typing Reaction Training Game";

    gotoxy(10, 5);
    cout << "Round: " << round << " / " << TOTAL_ROUNDS;

    gotoxy(10, 7);
    cout << "Type this letter:";

    setColor(YELLOW);
    gotoxy(20, 9);
    cout << target;
    setColor(WHITE);

    gotoxy(10, 12);
    cout << "Combo: " << combo;
}

// ---------- 主程式 ----------
int main() {
    srand(time(0));
    hidecursor();

    for (int round = 1; round <= TOTAL_ROUNDS; round++) {
        char target = randomChar();
        drawUI(round, target);

        clock_t start = clock();
        bool answered = false;

        while (!answered) {
            if (kbhit()) {
                char input = toupper(getkey());
                clock_t end = clock();

                double reactionTime =
                    (double)(end - start) / CLOCKS_PER_SEC;

                gotoxy(10, 14);

                if (input == target &&
                    reactionTime * 1000 <= TIME_LIMIT_MS) {

                    setColor(GREEN);
                    cout << "Correct!";
                    setColor(WHITE);

                    correctCount++;
                    combo++;
                    totalReactionTime += reactionTime;

                    if (combo > maxCombo)
                        maxCombo = combo;
                } else {
                    setColor(RED);
                    cout << "Wrong or Too Slow!";
                    setColor(WHITE);
                    combo = 0;
                }

                answered = true;
            }

            if ((clock() - start) * 1000 / CLOCKS_PER_SEC > TIME_LIMIT_MS) {
                gotoxy(10, 14);
                setColor(RED);
                cout << "Time Out!";
                setColor(WHITE);
                combo = 0;
                answered = true;
            }
        }

        msleep(1000);
    }

    // ---------- 結果畫面 ----------
    cls();
    gotoxy(10, 5);
    cout << "Game Over";

    gotoxy(10, 7);
    cout << "Correct Count: " << correctCount;

    gotoxy(10, 8);
    cout << "Accuracy: "
         << (correctCount * 100.0 / TOTAL_ROUNDS) << "%";

    if (correctCount > 0) {
        gotoxy(10, 9);
        cout << "Average Reaction Time: "
             << totalReactionTime / correctCount << " sec";
    }

    gotoxy(10, 10);
    cout << "Max Combo: " << maxCombo;

    gotoxy(10, 12);
    system("pause");
    return 0;
}
