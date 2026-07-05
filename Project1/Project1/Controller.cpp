#include "Controller.h"
#include <iostream>
#include <cstdlib>
#include <limits>

// ============================================================
// 构造函数
// ============================================================
Controller::Controller() {
}

// ============================================================
// 启动游戏主循环
// 流程：欢迎界面 → 选择模式 → 游戏循环 → 再来一局？
// ============================================================
void Controller::run() {
    // 显示欢迎界面
    view_.showWelcome();

    // 选择游戏模式
    selectGameMode();

    // 游戏主循环：至少玩一局，之后可重新开始
    do {
        // 重置游戏状态
        model_.reset();

        // 执行一局完整游戏
        playOneGame();

    } while (askPlayAgain());

    std::cout << std::endl;
    std::cout << "  感谢游玩，再见！" << std::endl;
    view_.displaySeparator();
}

// ============================================================
// 游戏模式选择流程
// ============================================================
void Controller::selectGameMode() {
    int choice = 0;
    bool validInput = false;

    while (!validInput) {
        view_.showGameModeMenu();

        if (std::cin >> choice) {
            switch (choice) {
            case 1:
                // 双人对战模式
                model_.setPlayerType(1, PlayerType::HUMAN);
                model_.setPlayerType(2, PlayerType::HUMAN);
                validInput = true;
                break;
            case 2:
                // 人机对战模式：玩家执 X（先手），AI 执 O
                model_.setPlayerType(1, PlayerType::HUMAN);
                model_.setPlayerType(2, PlayerType::AI_SIMPLE);
                validInput = true;
                break;
            default:
                view_.displayError("无效的选择，请输入 1 或 2。");
                break;
            }
        }
        else {
            // 输入失败（非数字或EOF）
            if (std::cin.eof()) {
                std::cout << std::endl;
                std::cout << "  检测到输入结束，游戏退出。" << std::endl;
                view_.displaySeparator();
                exit(0);
            }
            // 清除错误状态并丢弃无效数据
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            view_.displayError("无效的输入，请输入数字 1 或 2。");
        }
    }

    std::cout << std::endl;
}

// ============================================================
// 执行一局完整游戏
// 流程：显示棋盘 → 提示输入 → 落子 → 判断状态 → 循环
// ============================================================
void Controller::playOneGame() {
    // 显示游戏模式
    view_.displayGameMode(model_.getPlayerType(1), model_.getPlayerType(2));

    // 主游戏循环
    while (model_.getGameState() == GameState::PLAYING) {
        // 显示当前棋盘
        view_.displayBoard(model_);

        // 处理当前回合
        handleTurn();
    }

    // 显示最终棋盘
    view_.displayBoard(model_);

    // 显示游戏结果
    view_.displayResult(model_.getGameState());
}

// ============================================================
// 处理当前回合的落子操作
// 区分人类玩家和 AI 玩家的操作
// ============================================================
void Controller::handleTurn() {
    PlayerType currentType = model_.getCurrentPlayerType();

    if (currentType == PlayerType::AI_SIMPLE) {
        // AI 回合：自动落子
        view_.promptCurrentPlayer(model_);
        model_.aiPlaceFirstAvailable();
        std::cout << "  AI 已落子。" << std::endl;
    }
    else {
        // 人类回合：读取输入
        int row, col;
        bool success = false;

        while (!success) {
            view_.promptCurrentPlayer(model_);

            if (readPlayerInput(row, col)) {
                // 检查输入范围是否合法
                if (row < 0 || row > 2 || col < 0 || col > 2) {
                    view_.displayError("行号和列号必须在 0-2 范围内，请重新输入。");
                }
                // 尝试落子
                else if (!model_.placePiece(row, col)) {
                    view_.displayError("该位置已被占用，请选择其他位置。");
                }
                else {
                    success = true;
                }
            }
            else {
                view_.displayError("无效的输入格式，请输入两个数字（例如：1 1）。");
            }
        }
    }
}

// ============================================================
// 从命令行读取玩家输入的行号和列号
// 返回 true 表示成功读取两个有效整数
// 返回 false 表示输入无效
// ============================================================
bool Controller::readPlayerInput(int& row, int& col) {
    if (std::cin >> row >> col) {
        return true;
    }

    // 检测到 EOF（输入结束，如管道关闭），优雅退出
    if (std::cin.eof()) {
        std::cout << std::endl;
        std::cout << "  检测到输入结束，游戏退出。" << std::endl;
        view_.displaySeparator();
        exit(0);
    }

    // 输入失败时清除错误状态，丢弃当前行的无效数据
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    return false;
}

// ============================================================
// 确认是否再来一局
// ============================================================
bool Controller::askPlayAgain() {
    char choice;
    view_.promptPlayAgain();

    // 检测 EOF
    if (!(std::cin >> choice)) {
        return false;
    }

    // 处理大小写输入
    return (choice == 'y' || choice == 'Y');
}
