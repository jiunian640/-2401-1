#include "View.h"
#include <iostream>
#include <iomanip>

// ============================================================
// 构造函数
// ============================================================
View::View() {
}

// ============================================================
// 显示欢迎界面和使用说明
// ============================================================
void View::showWelcome() const {
    displaySeparator();
    std::cout << "       欢迎来到井字棋游戏 (Tic-Tac-Toe) !" << std::endl;
    displaySeparator();
    std::cout << std::endl;
    std::cout << "  游戏规则：" << std::endl;
    std::cout << "  - 棋盘为 3x3 的方格" << std::endl;
    std::cout << "  - 玩家 X 先手，玩家 O 后手，轮流落子" << std::endl;
    std::cout << "  - 任意一方在横向、纵向或对角线上形成连续三个" << std::endl;
    std::cout << "    相同棋子即获胜" << std::endl;
    std::cout << "  - 棋盘填满且无人获胜则判定为平局" << std::endl;
    std::cout << std::endl;
    std::cout << "  操作说明：" << std::endl;
    std::cout << "  - 输入行号 (0-2) 和列号 (0-2) 来落子" << std::endl;
    std::cout << "    例如：输入 \"1 1\" 表示在中间位置落子" << std::endl;
    std::cout << std::endl;
    displaySeparator();
}

// ============================================================
// 显示游戏模式选择菜单
// ============================================================
void View::showGameModeMenu() const {
    displaySeparator();
    std::cout << "  请选择游戏模式：" << std::endl;
    std::cout << "  1. 双人对战 (PvP)" << std::endl;
    std::cout << "  2. 人机对战 (Player vs AI) - 玩家执X，AI执O" << std::endl;
    std::cout << "  请输入选择 (1 或 2): ";
}

// ============================================================
// 渲染当前棋盘状态到命令行
// 棋盘格式示例：
//     0   1   2
//   +---+---+---+
// 0 | X | O |   |
//   +---+---+---+
// 1 |   | X |   |
//   +---+---+---+
// 2 |   |   | O |
//   +---+---+---+
// ============================================================
void View::displayBoard(const Model& model) const {
    const auto& board = model.getBoard();

    std::cout << std::endl;
    // 打印列号
    std::cout << "    ";
    for (int j = 0; j < 3; j++) {
        std::cout << " " << j << " ";
        if (j < 2) std::cout << " ";
    }
    std::cout << std::endl;

    // 打印棋盘内容
    for (int i = 0; i < 3; i++) {
        // 打印行分隔线
        std::cout << "  +---+---+---+" << std::endl;
        // 打印行内容
        std::cout << i << " ";
        for (int j = 0; j < 3; j++) {
            std::cout << "| " << pieceToChar(board[i][j]) << " ";
        }
        std::cout << "|" << std::endl;
    }
    // 打印底部边框
    std::cout << "  +---+---+---+" << std::endl;
    std::cout << std::endl;
}

// ============================================================
// 提示当前玩家进行输入
// ============================================================
void View::promptCurrentPlayer(const Model& model) const {
    Piece player = model.getCurrentPlayer();
    PlayerType type = model.getCurrentPlayerType();

    if (type == PlayerType::AI_SIMPLE) {
        std::cout << "  AI (" << pieceToChar(player) << ") 正在思考..." << std::endl;
    }
    else {
        std::cout << "  玩家 " << pieceToChar(player) << " 的回合，请输入行号和列号 (0-2): ";
    }
}

// ============================================================
// 显示游戏结果
// ============================================================
void View::displayResult(GameState state) const {
    displaySeparator();
    switch (state) {
    case GameState::X_WINS:
        std::cout << "  *** 恭喜！玩家 X 获胜！***" << std::endl;
        break;
    case GameState::O_WINS:
        std::cout << "  *** 恭喜！玩家 O 获胜！***" << std::endl;
        break;
    case GameState::DRAW:
        std::cout << "  *** 平局！棋盘已满，无人获胜。***" << std::endl;
        break;
    default:
        break;
    }
    displaySeparator();
}

// ============================================================
// 显示错误信息
// ============================================================
void View::displayError(const std::string& message) const {
    std::cout << "  [错误] " << message << std::endl;
}

// ============================================================
// 显示分隔线
// ============================================================
void View::displaySeparator() const {
    std::cout << "========================================" << std::endl;
}

// ============================================================
// 提示玩家是否再来一局
// ============================================================
void View::promptPlayAgain() const {
    std::cout << std::endl;
    std::cout << "  是否再来一局？(y/n): ";
}

// ============================================================
// 显示当前游戏模式信息
// ============================================================
void View::displayGameMode(PlayerType p1, PlayerType p2) const {
    std::cout << std::endl;
    if (p1 == PlayerType::HUMAN && p2 == PlayerType::HUMAN) {
        std::cout << "  游戏模式：双人对战 (PvP)" << std::endl;
    }
    else if (p1 == PlayerType::HUMAN && p2 == PlayerType::AI_SIMPLE) {
        std::cout << "  游戏模式：人机对战 (Player vs AI)" << std::endl;
    }
    else if (p1 == PlayerType::AI_SIMPLE && p2 == PlayerType::AI_SIMPLE) {
        std::cout << "  游戏模式：AI 对战 (AI vs AI)" << std::endl;
    }
    else if (p1 == PlayerType::AI_SIMPLE) {
        std::cout << "  游戏模式：AI 先手 vs 玩家" << std::endl;
    }
    std::cout << "  玩家 X: " << (p1 == PlayerType::AI_SIMPLE ? "AI" : "人类") << std::endl;
    std::cout << "  玩家 O: " << (p2 == PlayerType::AI_SIMPLE ? "AI" : "人类") << std::endl;
    std::cout << std::endl;
}

// ============================================================
// 私有方法：将棋子枚举转换为显示字符
// ============================================================
char View::pieceToChar(Piece piece) {
    switch (piece) {
    case Piece::X:    return 'X';
    case Piece::O:    return 'O';
    case Piece::EMPTY: return ' ';
    default:          return ' ';
    }
}
