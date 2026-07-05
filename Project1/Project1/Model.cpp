#include "Model.h"
#include <iostream>

// ============================================================
// 构造函数：初始化 3x3 空棋盘，玩家X先手
// ============================================================
Model::Model()
    : board_(3, std::vector<Piece>(3, Piece::EMPTY)),
    currentPlayer_(Piece::X),
    player1Type_(PlayerType::HUMAN),
    player2Type_(PlayerType::HUMAN),
    turnCount_(0) {
}

// ============================================================
// 在指定位置落子
// 参数：row(0-2), col(0-2)
// 返回：成功落子返回 true，位置已占用或越界返回 false
// ============================================================
bool Model::placePiece(int row, int col) {
    // 边界检查
    if (row < 0 || row >= 3 || col < 0 || col >= 3) {
        return false;
    }
    // 位置非空则不可落子
    if (board_[row][col] != Piece::EMPTY) {
        return false;
    }

    // 执行落子
    board_[row][col] = currentPlayer_;
    turnCount_++;

    // 如果当前玩家没有获胜，则切换到对方
    if (!checkWin(currentPlayer_)) {
        switchPlayer();
    }

    return true;
}

// ============================================================
// 获取指定位置的棋子
// ============================================================
Piece Model::getPiece(int row, int col) const {
    if (row < 0 || row >= 3 || col < 0 || col >= 3) {
        return Piece::EMPTY;
    }
    return board_[row][col];
}

// ============================================================
// 获取棋盘的只读引用
// ============================================================
const std::vector<std::vector<Piece>>& Model::getBoard() const {
    return board_;
}

// ============================================================
// 判断指定位置是否为空
// ============================================================
bool Model::isEmpty(int row, int col) const {
    if (row < 0 || row >= 3 || col < 0 || col >= 3) {
        return false;
    }
    return board_[row][col] == Piece::EMPTY;
}

// ============================================================
// 获取当前游戏状态（每次调用都会重新检测）
// ============================================================
GameState Model::getGameState() const {
    // 检查玩家X是否获胜
    if (checkWin(Piece::X)) {
        return GameState::X_WINS;
    }
    // 检查玩家O是否获胜
    if (checkWin(Piece::O)) {
        return GameState::O_WINS;
    }
    // 棋盘已满且无人获胜 → 平局
    if (isBoardFull()) {
        return GameState::DRAW;
    }
    // 游戏继续
    return GameState::PLAYING;
}

// ============================================================
// 获取当前玩家棋子
// ============================================================
Piece Model::getCurrentPlayer() const {
    return currentPlayer_;
}

// ============================================================
// 获取当前玩家类型
// ============================================================
PlayerType Model::getCurrentPlayerType() const {
    return (currentPlayer_ == Piece::X) ? player1Type_ : player2Type_;
}

// ============================================================
// 判断棋盘是否已满
// ============================================================
bool Model::isBoardFull() const {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board_[i][j] == Piece::EMPTY) {
                return false;
            }
        }
    }
    return true;
}

// ============================================================
// AI 自动选择第一个可落子的空格（简单AI策略）
// ============================================================
bool Model::aiPlaceFirstAvailable() {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board_[i][j] == Piece::EMPTY) {
                return placePiece(i, j);
            }
        }
    }
    return false;
}

// ============================================================
// 重置游戏到初始状态
// ============================================================
void Model::reset() {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            board_[i][j] = Piece::EMPTY;
        }
    }
    currentPlayer_ = Piece::X;
    turnCount_ = 0;
}

// ============================================================
// 获取当前回合数
// ============================================================
int Model::getTurnCount() const {
    return turnCount_;
}

// ============================================================
// 设置玩家类型（1=玩家1, 2=玩家2）
// ============================================================
void Model::setPlayerType(int playerNum, PlayerType type) {
    if (playerNum == 1) {
        player1Type_ = type;
    }
    else if (playerNum == 2) {
        player2Type_ = type;
    }
}

// ============================================================
// 获取指定玩家类型
// ============================================================
PlayerType Model::getPlayerType(int playerNum) const {
    return (playerNum == 1) ? player1Type_ : player2Type_;
}

// ============================================================
// 私有方法：检查指定棋子是否获胜
// ============================================================
bool Model::checkWin(Piece piece) const {
    // 检查所有行
    for (int i = 0; i < 3; i++) {
        if (checkRow(i, piece)) return true;
    }
    // 检查所有列
    for (int j = 0; j < 3; j++) {
        if (checkCol(j, piece)) return true;
    }
    // 检查两条对角线
    if (checkDiagonal(piece)) return true;

    return false;
}

// ============================================================
// 私有方法：检查第 row 行是否全部为 piece
// ============================================================
bool Model::checkRow(int row, Piece piece) const {
    return board_[row][0] == piece &&
        board_[row][1] == piece &&
        board_[row][2] == piece;
}

// ============================================================
// 私有方法：检查第 col 列是否全部为 piece
// ============================================================
bool Model::checkCol(int col, Piece piece) const {
    return board_[0][col] == piece &&
        board_[1][col] == piece &&
        board_[2][col] == piece;
}

// ============================================================
// 私有方法：检查两条对角线是否全部为 piece
// ============================================================
bool Model::checkDiagonal(Piece piece) const {
    // 主对角线 (0,0)-(1,1)-(2,2)
    bool mainDiag = board_[0][0] == piece &&
        board_[1][1] == piece &&
        board_[2][2] == piece;
    // 副对角线 (0,2)-(1,1)-(2,0)
    bool antiDiag = board_[0][2] == piece &&
        board_[1][1] == piece &&
        board_[2][0] == piece;

    return mainDiag || antiDiag;
}

// ============================================================
// 私有方法：切换当前玩家
// ============================================================
void Model::switchPlayer() {
    currentPlayer_ = (currentPlayer_ == Piece::X) ? Piece::O : Piece::X;
}
