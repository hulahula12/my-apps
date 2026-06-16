#include <iostream>
#include <conio.h>
#include <windows.h>
#include <vector>
#include <ctime>
#include <iomanip>

using namespace std;

class SnakeGame {
private:
    static const int width = 40;
    static const int height = 20;
    vector<pair<int, int>> snake;
    pair<int, int> food;
    pair<int, int> bonusFood;
    bool bonusActive;
    int bonusTimer;
    int score;
    int level;
    int speed;
    char direction;
    char lastDirection;
    bool gameOver;
    bool paused;
    int foodsEaten;
    int highScore;

    void gotoxy(int x, int y) {
        COORD pos = {(short)x, (short)y};
        SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), pos);
    }

    void hidecursor() {
        CONSOLE_CURSOR_INFO cursorInfo;
        cursorInfo.bVisible = FALSE;
        cursorInfo.dwSize = 1;
        SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &cursorInfo);
    }

    void setColor(int color) {
        SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
    }

    void drawBorder() {
        setColor(11);
        for (int i = 0; i < width + 2; i++) cout << "■";
        cout << endl;
        for (int i = 0; i < height; i++) {
            setColor(11);
            cout << "■";
            setColor(7);
            for (int j = 0; j < width; j++) cout << " ";
            setColor(11);
            cout << "■" << endl;
        }
        for (int i = 0; i < width + 2; i++) cout << "■";
        setColor(7);
    }

    void spawnFood() {
        bool validPosition = false;
        while (!validPosition) {
            food.first = rand() % width + 1;
            food.second = rand() % height + 1;
            validPosition = true;
            for (auto& segment : snake) {
                if (segment.first == food.first && segment.second == food.second) {
                    validPosition = false;
                    break;
                }
            }
        }
        if (bonusActive && (food.first == bonusFood.first && food.second == bonusFood.second)) {
            spawnFood();
        }
    }

    void spawnBonusFood() {
        bool validPosition = false;
        while (!validPosition) {
            bonusFood.first = rand() % width + 1;
            bonusFood.second = rand() % height + 1;
            validPosition = true;
            for (auto& segment : snake) {
                if (segment.first == bonusFood.first && segment.second == bonusFood.second) {
                    validPosition = false;
                    break;
                }
            }
        }
        bonusActive = true;
        bonusTimer = 30;
    }

    void drawSnake() {
        for (size_t i = 0; i < snake.size(); i++) {
            gotoxy(snake[i].first, snake[i].second);
            if (i == 0) {
                setColor(10);
                cout << "●";
            } else if (i == snake.size() - 1) {
                setColor(2);
                cout << "○";
            } else {
                setColor(12);
                cout << "●";
            }
        }
    }

    void drawFood() {
        gotoxy(food.first, food.second);
        setColor(14);
        cout << "★";

        if (bonusActive) {
            gotoxy(bonusFood.first, bonusFood.second);
            setColor(13);
            cout << "◎";
        }
    }

    void clearSnakeTail(pair<int, int> tail) {
        gotoxy(tail.first, tail.second);
        cout << " ";
    }

    void drawUI() {
        gotoxy(width + 4, 2);
        setColor(15);
        cout << "+==============+";
        gotoxy(width + 4, 3);
        cout << "|    SNAKE     |";
        gotoxy(width + 4, 4);
        cout << "+==============+";
        gotoxy(width + 4, 5);
        setColor(14);
        cout << "  Score: " << setw(6) << score;
        gotoxy(width + 4, 6);
        setColor(12);
        cout << "  Level: " << level;
        gotoxy(width + 4, 7);
        setColor(11);
        cout << "  Speed: " << speed;
        gotoxy(width + 4, 8);
        setColor(13);
        cout << "  Best:  " << highScore;
        gotoxy(width + 4, 9);
        cout << "+==============+";
        gotoxy(width + 4, 11);
        setColor(7);
        cout << " Controls:";
        gotoxy(width + 4, 12);
        cout << " Arrow Keys";
        gotoxy(width + 4, 13);
        cout << " P Pause";
        gotoxy(width + 4, 14);
        cout << " R Restart";
        gotoxy(width + 4, 15);
        cout << " ESC Quit";
    }

    void drawPauseScreen() {
        gotoxy(width / 2 - 5, height / 2);
        setColor(14);
        cout << "=== PAUSED ===" << endl;
        gotoxy(width / 2 - 7, height / 2 + 1);
        cout << "Press P to continue" << endl;
    }

    void drawGameOver() {
        for (int i = 0; i < height + 2; i++) {
            gotoxy(0, i);
            for (int j = 0; j < width + 2; j++) {
                setColor(4);
                cout << "X";
            }
        }

        gotoxy(width / 2 - 8, height / 2 - 3);
        setColor(12);
        cout << "=======================";
        gotoxy(width / 2 - 6, height / 2 - 1);
        setColor(14);
        cout << "  Game Over! ";
        gotoxy(width / 2 - 6, height / 2 + 1);
        setColor(15);
        cout << "  Score: " << score;
        gotoxy(width / 2 - 6, height / 2 + 3);
        if (score > highScore) {
            setColor(13);
            cout << "★ NEW RECORD! ★";
        }
        gotoxy(width / 2 - 8, height / 2 + 5);
        setColor(11);
        cout << "Press R to restart  ESC to quit";
    }

    void showStartScreen() {
        system("cls");
        setColor(10);
        cout << R"(
        ========================
           ____    _            ____                             
          | __ )  (_) _ __    / ___|  _ __   __ _  _ __  ____ 
          |  _ \  | || '_ \  | |  _  | '__| / _` || '__||_  /
          | |_) | | || | | | | |_| | | |   | (_| || |    / / 
          |____/  |_||_| |_|  \____| |_|    \__,_||_|   /___|
                                                        
                    ========================
        )" << endl;
        setColor(14);
        cout << setw(width / 2 + 18) << "Welcome to Snake Game!" << endl << endl;
        setColor(11);
        cout << setw(width / 2 + 10) << "How to Play:" << endl;
        setColor(7);
        cout << "  • Use Arrow Keys to move" << endl;
        cout << "  • Eat ★ to grow and score" << endl;
        cout << "  • Avoid walls and yourself!" << endl;
        cout << "  • Level up every 10 foods" << endl;
        cout << "  • ◎ is bonus food (2x points)!" << endl << endl;
        setColor(13);
        cout << setw(width / 2 + 12) << "Press any key to start..." << endl;
        _getch();
    }

    void init() {
        snake.clear();
        snake.push_back({width / 2, height / 2});
        for (int i = 1; i < 3; i++) {
            snake.push_back({snake[0].first - i, snake[0].second});
        }
        direction = 'R';
        lastDirection = 'R';
        score = 0;
        level = 1;
        speed = 100;
        gameOver = false;
        paused = false;
        foodsEaten = 0;
        bonusActive = false;
        bonusTimer = 0;
        spawnFood();
    }

    void update() {
        lastDirection = direction;

        pair<int, int> head = snake[0];
        switch (direction) {
            case 'U': head.second--; break;
            case 'D': head.second++; break;
            case 'L': head.first--; break;
            case 'R': head.first++; break;
        }

        if (head.first <= 0 || head.first > width || head.second <= 0 || head.second > height) {
            gameOver = true;
            if (score > highScore) highScore = score;
            return;
        }

        for (size_t i = 0; i < snake.size(); i++) {
            if (head.first == snake[i].first && head.second == snake[i].second) {
                gameOver = true;
                if (score > highScore) highScore = score;
                return;
            }
        }

        snake.insert(snake.begin(), head);

        if (head.first == food.first && head.second == food.second) {
            score += 10 * level;
            foodsEaten++;
            if (foodsEaten % 10 == 0 && level < 10) {
                level++;
                speed = max(30, 100 - (level - 1) * 10);
            }
            if (rand() % 5 == 0 && !bonusActive) {
                spawnBonusFood();
            }
            spawnFood();
        } else if (bonusActive && head.first == bonusFood.first && head.second == bonusFood.second) {
            score += 25 * level;
            bonusActive = false;
        } else {
            clearSnakeTail(snake.back());
            snake.pop_back();
        }

        if (bonusActive) {
            bonusTimer--;
            if (bonusTimer <= 0) {
                gotoxy(bonusFood.first, bonusFood.second);
                cout << " ";
                bonusActive = false;
            }
        }
    }

    void input() {
        if (_kbhit()) {
            char key = _getch();
            if (key == -32 || key == 0) {
                key = _getch();
                switch (key) {
                    case 72: if (lastDirection != 'D') direction = 'U'; break;
                    case 80: if (lastDirection != 'U') direction = 'D'; break;
                    case 75: if (lastDirection != 'R') direction = 'L'; break;
                    case 77: if (lastDirection != 'L') direction = 'R'; break;
                }
            } else {
                switch (key) {
                    case 'p':
                    case 'P':
                        paused = !paused;
                        break;
                    case 'r':
                    case 'R':
                        if (gameOver) {
                            gameOver = false;
                            init();
                            drawBorder();
                            drawUI();
                        }
                        break;
                    case 27:
                        exit(0);
                }
            }
        }
    }

public:
    SnakeGame() {
        highScore = 0;
        srand(time(NULL));
        SetConsoleOutputCP(65001);
        SetConsoleCP(65001);
    }

    void run() {
        showStartScreen();

        while (true) {
            init();
            system("cls");
            hidecursor();
            drawBorder();
            drawUI();
            drawSnake();
            drawFood();

            while (!gameOver) {
                input();
                if (paused) {
                    drawPauseScreen();
                    Sleep(100);
                    continue;
                }
                update();
                if (!gameOver) {
                    drawSnake();
                    drawFood();
                    drawUI();
                }
                Sleep(speed);
            }

            drawGameOver();

            while (true) {
                if (_kbhit()) {
                    char key = _getch();
                    if (key == 'r' || key == 'R') break;
                    if (key == 27) return;
                }
                Sleep(50);
            }
        }
    }
};

int main() {
    SnakeGame game;
    game.run();
    return 0;
}