#ifndef VIEW_H
#define VIEW_H

#include "Model.h"
#include <string>

// ============================================================
// View 类 —— 负责命令行界面的所有输出显示
// 职责：
//   1. 显示欢迎信息和游戏说明
//   2. 渲染 3x3 棋盘（带行列坐标标注）
//   3. 提示当前玩家输入
//   4. 显示游戏结果（胜负/平局）
//   5. 显示错误提示信息
//   6. 显示游戏模式选择菜单
// ============================================================
class View {
public:
    View();

    // --- 界面显示 ---

    // 显示游戏欢迎界面和使用说明
    void showWelcome() const;

    // 显示游戏模式选择菜单
    void showGameModeMenu() const;

    // 渲染当前棋盘状态到命令行
    void displayBoard(const Model& model) const;

    // 提示当前玩家进行输入
    void promptCurrentPlayer(const Model& model) const;

    // 显示游戏结果
    void displayResult(GameState state) const;

    // 显示错误信息（如无效输入）
    void displayError(const std::string& message) const;

    // 显示分隔线
    void displaySeparator() const;

    // 提示玩家是否再来一局
    void promptPlayAgain() const;

    // 显示当前游戏模式信息
    void displayGameMode(PlayerType p1, PlayerType p2) const;

private:
    // 将棋子枚举转换为显示字符
    static char pieceToChar(Piece piece);
};

#endif // VIEW_H
