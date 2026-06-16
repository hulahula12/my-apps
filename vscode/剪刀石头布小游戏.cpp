#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

int main() {
    system("chcp 65001 > nul");  // 让控制台用 UTF-8 显示中文
    srand(time(0));
    const char* choices[3] = {"石头", "剪刀", "布"};
    int userScore = 0, comScore = 0, rounds = 0;
    
    cout << "=========================================\n";
    cout << "       * 剪刀石头布 *\n";
    cout << "=========================================\n";
    cout << "0=石头 1=剪刀 2=布\n";
    cout << "谁先赢3局谁获胜！\n\n";
    
    while (userScore < 3 && comScore < 3) {
        rounds++;
        cout << "\n--- 第 " << rounds << " 局 ---\n";
        cout << "请出拳 (0/1/2): ";
        int user, com = rand() % 3;
        cin >> user;
        
        if (user < 0 || user > 2) {
            cout << "无效输入！请输入 0, 1 或 2\n";
            continue;
        }
        
        cout << "你出了: " << choices[user] << "\n";
        cout << "电脑出了: " << choices[com] << "\n";
        
        int result = (user - com + 3) % 3;
        if (result == 0) {
            cout << ">>> 平局！\n";
        } else if (result == 1) {
            cout << ">>> 你输了！\n";
            comScore++;
        } else {
            cout << ">>> 你赢了！\n";
            userScore++;
        }
        
        cout << "比分: 你 " << userScore << " vs 电脑 " << comScore << "\n";
    }
    
    cout << "\n=========================================\n";
    if (userScore > comScore) {
        cout << "? 你最终获胜！?\n";
    } else {
        cout << "? 电脑获胜！\n";
    }
    cout << "=========================================\n";
    
    return 0;
}