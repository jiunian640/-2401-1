#ifndef MODEL_H
#define MODEL_H

#include <string>
#include <vector>

// 棋子类型枚举
enum class Piece {
    EMPTY = ' ',
    X = 'X',
    O = 'O'
};

// 游戏状态枚举
enum class GameState {
    PLAYING,
    X_WINS,
    O_WINS,
    DRAW
};

// 玩家类型枚举（用于扩展人机对战）
enum class PlayerType {
    HUMAN,
    AI_SIMPLE   // 简单AI：选择第一个可落子的空格
};

// ============================================================
// Model 类 —— 负责核心游戏逻辑
// 职责：
//   1. 保存 3x3 棋盘状态
//   2. 管理当前回合与玩家信息
//   3. 判断胜负（横向、纵向、对角线）
//   4. 判断平局（棋盘填满无人获胜）
//   5. 处理落子请求并校验合法性
// ============================================================
class Model {
public:
    Model();

    // --- 棋盘操作 ---
    // 尝试在 (row, col) 落子，成功返回 true
    bool placePiece(int row, int col);

    // 获取指定位置的棋子
    Piece getPiece(int row, int col) const;

    // 获取完整棋盘的只读引用
    const std::vector<std::vector<Piece>>& getBoard() const;

    // 检查指定位置是否为空
    bool isEmpty(int row, int col) const;

    // --- 游戏状态查询 ---
    // 获取当前游戏状态（会自动检测胜负/平局）
    GameState getGameState() const;

    // 获取当前玩家棋子类型
    Piece getCurrentPlayer() const;

    // 获取当前玩家类型（人类/AI）
    PlayerType getCurrentPlayerType() const;

    // 棋盘是否已满
    bool isBoardFull() const;

    // AI 自动选择第一个可落子的空格
    bool aiPlaceFirstAvailable();

    // 重置游戏
    void reset();

    // 获取当前回合数
    int getTurnCount() const;

    // 设置玩家类型（P1 或 P2）
    void setPlayerType(int playerNum, PlayerType type);

    // 获取指定玩家的类型（1=P1, 2=P2）
    PlayerType getPlayerType(int playerNum) const;

private:
    std::vector<std::vector<Piece>> board_; // 3x3 棋盘
    Piece currentPlayer_;                     // 当前轮到的玩家
    PlayerType player1Type_;                 // 玩家1类型
    PlayerType player2Type_;                 // 玩家2类型
    int turnCount_;                          // 回合计数

    // 检查指定棋子是否获胜
    bool checkWin(Piece piece) const;

    // 检查行是否全部为同一棋子
    bool checkRow(int row, Piece piece) const;

    // 检查列是否全部为同一棋子
    bool checkCol(int col, Piece piece) const;

    // 检查对角线是否全部为同一棋子
    bool checkDiagonal(Piece piece) const;

    // 切换当前玩家
    void switchPlayer();
};

#endif // MODEL_H