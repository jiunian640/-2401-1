#ifndef CONTROLLER_H
#define CONTROLLER_H

#include "Model.h"
#include "View.h"

// ============================================================
// Controller 类 —— 负责游戏流程控制
// 职责：
//   1. 初始化游戏（创建 Model 和 View 实例）
//   2. 读取玩家输入（行号、列号、模式选择等）
//   3. 调用 Model 的落子逻辑
//   4. 调用 View 刷新界面显示
//   5. 推动游戏主循环（开始→落子→判断→结束）
//   6. 处理游戏模式选择和重新开始
// ============================================================
class Controller {
public:
    Controller();

    // --- 游戏流程控制 ---

    // 启动游戏主循环
    void run();

private:
    Model model_;
    View view_;

    // --- 子流程 ---

    // 游戏模式选择流程
    void selectGameMode();

    // 执行一局完整游戏
    void playOneGame();

    // 处理当前回合的落子操作
    void handleTurn();

    // 从命令行读取玩家输入的行号和列号
    // 返回 true 表示成功读取有效输入
    bool readPlayerInput(int& row, int& col);

    // 确认是否再来一局
    bool askPlayAgain();
};

#endif // CONTROLLER_H
