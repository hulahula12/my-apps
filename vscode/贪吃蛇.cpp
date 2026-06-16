#include <iostream>
#include <conio.h>
#include <windows.h>
#include <deque>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <string>

using namespace std;

const int WIDTH = 20;
const int HEIGHT = 20;
enum Direction { UP = 0, DOWN, LEFT, RIGHT };

void gotoxy(int x, int y) {
    COORD coord = { (SHORT)x, (SHORT)y };
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

void hideCursor() {
    CONSOLE_CURSOR_INFO cursorInfo;
    GetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &cursorInfo);
    cursorInfo.bVisible = false;
    SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &cursorInfo);
}

void setColor(int color) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}

int main() {
    // 设置控制台编码为 UTF-8，解决中文乱码
    SetConsoleOutputCP(65001);

    // 增大控制台缓冲区，防止显示内容过多时滚动导致坐标错乱
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    GetConsoleScreenBufferInfo(hConsole, &csbi);
    COORD bufferSize = { (SHORT)(csbi.dwSize.X >= 50 ? csbi.dwSize.X : 50),
                         (SHORT)(csbi.dwSize.Y >= 35 ? csbi.dwSize.Y : 35) };
    SetConsoleScreenBufferSize(hConsole, bufferSize);

    srand((unsigned int)time(0));
    hideCursor();

    deque<pair<int, int>> snake;
    vector<vector<bool>> occupied(HEIGHT, vector<bool>(WIDTH, false));
    Direction dir = RIGHT;
    int foodRow, foodCol;
    int score = 0;
    int speed = 200;
    bool gameOver = false;

    for (int i = 2; i >= 0; i--) {
        snake.push_front({ HEIGHT / 2, WIDTH / 2 - i });
        occupied[HEIGHT / 2][WIDTH / 2 - i] = true;
    }

    do {
        foodRow = rand() % HEIGHT;
        foodCol = rand() % WIDTH;
    } while (occupied[foodRow][foodCol]);

    system("cls");

    // 绘制上边框
    setColor(7);
    cout << "  +";
    for (int i = 0; i < WIDTH; i++) cout << "=";
    cout << "+" << endl;

    // 绘制游戏区域
    for (int r = 0; r < HEIGHT; r++) {
        cout << "  |";
        for (int c = 0; c < WIDTH; c++) {
            if (occupied[r][c])
                cout << "O";
            else
                cout << " ";
        }
        cout << "|" << endl;
    }

    // 绘制下边框
    cout << "  +";
    for (int i = 0; i < WIDTH; i++) cout << "=";
    cout << "+";

    // 放置食物
    gotoxy(foodCol + 3, foodRow + 1);
    setColor(12);
    cout << "@";
    setColor(7);

    // 分数提示
    gotoxy(0, HEIGHT + 2);
    cout << "  分数: " << score;
    gotoxy(0, HEIGHT + 3);
    cout << "  操作: W(上) S(下) A(左) D(右)  按Q退出";

    // 倒计时，给玩家准备时间
    for (int i = 3; i >= 1; i--) {
        gotoxy(0, HEIGHT + 4);
        cout << "  " << i << " 秒后开始...";
        Sleep(1000);
    }
    gotoxy(0, HEIGHT + 4);
    cout << "                     ";  // 清除倒计时

    // 清空输入缓冲区，防止残留按键干扰
    while (_kbhit()) _getch();

    // 游戏循环
    while (!gameOver) {
        if (_kbhit()) {
            int key = _getch();
            // 处理方向键（扩展键前缀 0xE0 或 0x00）
            if (key == 0xE0 || key == 0x00) {
                key = _getch();
                switch (key) {
                    case 72: if (dir != DOWN)  dir = UP;    break;  // 上箭头
                    case 80: if (dir != UP)    dir = DOWN;  break;  // 下箭头
                    case 75: if (dir != RIGHT) dir = LEFT;  break;  // 左箭头
                    case 77: if (dir != LEFT)  dir = RIGHT; break;  // 右箭头
                }
            } else {
                // 处理 WASD 和 Q 键
                if (key == 'w' || key == 'W') {
                    if (dir != DOWN) dir = UP;
                } else if (key == 's' || key == 'S') {
                    if (dir != UP) dir = DOWN;
                } else if (key == 'a' || key == 'A') {
                    if (dir != RIGHT) dir = LEFT;
                } else if (key == 'd' || key == 'D') {
                    if (dir != LEFT) dir = RIGHT;
                } else if (key == 'q' || key == 'Q') {
                    gameOver = true;
                    break;
                }
            }
        }

        pair<int, int> head = snake.back();
        int newRow = head.first;
        int newCol = head.second;
        if (dir == UP)    newRow--;
        if (dir == DOWN)  newRow++;
        if (dir == LEFT)  newCol--;
        if (dir == RIGHT) newCol++;

        // 保存蛇尾位置——蛇尾即将被移除（除非吃到食物，
        // 但食物不会出现在蛇尾位置），新蛇头可以走到蛇尾位置
        pair<int, int> tail = snake.front();

        if (newRow < 0 || newRow >= HEIGHT || newCol < 0 || newCol >= WIDTH) {
            gameOver = true;
            break;
        }
        if (occupied[newRow][newCol] &&
            !(newRow == tail.first && newCol == tail.second)) {
            gameOver = true;
            break;
        }

        snake.push_back({ newRow, newCol });
        occupied[newRow][newCol] = true;

        gotoxy(newCol + 3, newRow + 1);
        setColor(10);
        cout << "O";
        setColor(7);

        if (newRow == foodRow && newCol == foodCol) {
            score += 10;
            gotoxy(0, HEIGHT + 2);
            cout << "  分数: " << score << "  ";
            if (speed > 50) speed -= 10;

            do {
                foodRow = rand() % HEIGHT;
                foodCol = rand() % WIDTH;
            } while (occupied[foodRow][foodCol]);

            gotoxy(foodCol + 3, foodRow + 1);
            setColor(12);
            cout << "@";
            setColor(7);
        } else {
            auto tail = snake.front();
            snake.pop_front();
            occupied[tail.first][tail.second] = false;
            gotoxy(tail.second + 3, tail.first + 1);
            cout << " ";
        }

        Sleep(speed);
    }

    // 游戏结束画面
    gotoxy(0, HEIGHT + 5);
    setColor(14);
    cout << "  +--------------------+" << endl;
    cout << "  |   游 戏 结 束 !   |" << endl;
    cout << "  |   最终分数: " << score;
    for (size_t i = 0; i + to_string(score).length() < 5; i++) cout << " ";
    cout << "  |" << endl;
    cout << "  +--------------------+" << endl;
    setColor(7);
    cout << endl << "  按任意键退出..." << endl;
    _getch();

    return 0;
}
