/**
 * ============================================================
 *  井字棋游戏 (Tic-Tac-Toe) - 命令行版
 *  架构：MVC (Model-View-Controller)
 *
 *  Model      - 游戏核心逻辑（棋盘状态、胜负判断）
 *  View       - 命令行界面显示（棋盘渲染、提示信息）
 *  Controller - 游戏流程控制（输入处理、主循环）
 *
 *  编译环境：Windows + Visual Studio
 *  也可在 g++ / clang++ 等 C++11 及以上环境中编译运行
 *
 *  编译命令 (g++)：
 *    g++ -std=c++11 -o TicTacToe main.cpp Controller.cpp View.cpp Model.cpp
 *
 *  Visual Studio：
 *    创建空项目，将所有 .cpp 和 .h 文件添加到项目中，F5 编译运行
 * ============================================================
 */

#include "Controller.h"

int main() {
    // 创建控制器，启动游戏
    Controller controller;
    controller.run();

    return 0;
}