
#include "Checkers.h"

#include <algorithm>
#include <cstdlib>
#include <sstream>

// Проверка: находится ли клетка внутри доски
bool Checkers::inside(int row, int col) {
    return row >= 0 && row < 8 && col >= 0 && col < 8;
}

// Проверка: является ли вторая шашка противником первой
bool Checkers::isEnemy(int first, int second) {
    return first * second < 0;
}

// Превращение обычной шашки в дамку
int Checkers::promoteIfNeeded(int piece, int row) {
    if (piece == 1 && row == 0) return 2;
    if (piece == -1 && row == 7) return -2;
    return piece;
}

// Создание начальной позиции
Checkers::Checkers() {
    for (int row = 0; row < 8; row++) {
        for (int col = 0; col < 8; col++) {
            board[row][col] = 0;

            if ((row + col) % 2 == 1) {
                if (row < 3) board[row][col] = -1;
                if (row > 4) board[row][col] = 1;
            }
        }
    }

    message = "Ход белых";
    positionHistory.push_back(positionKey(board, whiteTurn));
}

// Получение игрового поля
const std::array<std::array<int, 8>, 8>& Checkers::getBoard() const {
    return board;
}

// Чей сейчас ход
bool Checkers::isWhiteTurn() const {
    return whiteTurn;
}

// Завершена ли игра
bool Checkers::isGameOver() const {
    return gameOver;
}

// Текстовое сообщение
const std::string& Checkers::getMessage() const {
    return message;
}

// Создание ключа позиции для проверки повторений
std::string Checkers::positionKey(const Board& currentBoard, bool whiteToMove) {
    std::ostringstream result;

    for (const auto& row : currentBoard) {
        for (int piece : row) {
            result << piece << ",";
        }
    }

    result << (whiteToMove ? "W" : "B");
    return result.str();
}

// Поиск всех возможных взятий
void Checkers::generateCaptures(
    const Board& currentBoard,
    int startRow, int startCol,
    int row, int col, int piece,
    std::vector<Position> path,
    std::vector<Position> captured,
    std::vector<Move>& result
) const {

    const int directions[4][2] = {
        {-1, -1}, {-1, 1},
        {1, -1}, {1, 1}
    };

    bool foundCapture = false;

    for (const auto& direction : directions) {
        int dr = direction[0];
        int dc = direction[1];

        int r = row + dr;
        int c = col + dc;

        if (std::abs(piece) == 1) {
            // Обычная шашка: перепрыгивает через соседнюю шашку
            int landRow = row + 2 * dr;
            int landCol = col + 2 * dc;

            if (!inside(landRow, landCol) || !inside(r, c))
                continue;

            if (isEnemy(piece, currentBoard[r][c]) &&
                currentBoard[landRow][landCol] == 0) {

                foundCapture = true;

                Board nextBoard = currentBoard;
                nextBoard[row][col] = 0;
                nextBoard[r][c] = 0;

                int newPiece = promoteIfNeeded(piece, landRow);
                nextBoard[landRow][landCol] = newPiece;

                auto nextPath = path;
                nextPath.push_back({landRow, landCol});

                auto nextCaptured = captured;
                nextCaptured.push_back({r, c});

                // Продолжаем искать взятия.
                // Если шашка превратилась в дамку,
                // дальнейшие взятия выполняются по правилам дамки.
                generateCaptures(
                    nextBoard,
                    startRow, startCol,
                    landRow, landCol, newPiece,
                    nextPath, nextCaptured, result
                );
            }
        }
        else {
            // Дамка: ищет первую шашку на диагонали
            while (inside(r, c) && currentBoard[r][c] == 0) {
                r += dr;
                c += dc;
            }

            if (!inside(r, c) || !isEnemy(piece, currentBoard[r][c]))
                continue;

            int enemyRow = r;
            int enemyCol = c;

            int landRow = enemyRow + dr;
            int landCol = enemyCol + dc;

            // Дамка может приземлиться на любую свободную клетку
            while (inside(landRow, landCol) &&
                   currentBoard[landRow][landCol] == 0) {

                foundCapture = true;

                Board nextBoard = currentBoard;
                nextBoard[row][col] = 0;
                nextBoard[enemyRow][enemyCol] = 0;
                nextBoard[landRow][landCol] = piece;

                auto nextPath = path;
                nextPath.push_back({landRow, landCol});

                auto nextCaptured = captured;
                nextCaptured.push_back({enemyRow, enemyCol});

                generateCaptures(
                    nextBoard,
                    startRow, startCol,
                    landRow, landCol, piece,
                    nextPath, nextCaptured, result
                );

                landRow += dr;
                landCol += dc;
            }
        }
    }

    // Если продолжать взятие нельзя, сохраняем комбинацию
    if (!foundCapture && !captured.empty()) {
        result.push_back({
            startRow, startCol,
            path, captured, piece
        });
    }
}

// Получение всех разрешённых ходов текущего игрока
std::vector<Move> Checkers::getAllLegalMoves() const {
    std::vector<Move> captures;

    for (int row = 0; row < 8; row++) {
        for (int col = 0; col < 8; col++) {
            int piece = board[row][col];

            if (piece == 0) continue;
            if ((piece > 0) != whiteTurn) continue;

            generateCaptures(
                board, row, col,
                row, col, piece,
                {}, {}, captures
            );
        }
    }

    // Если есть взятия, обычные ходы запрещены
    if (!captures.empty()) return captures;

    std::vector<Move> moves;

    const int directions[4][2] = {
        {-1, -1}, {-1, 1},
        {1, -1}, {1, 1}
    };

    for (int row = 0; row < 8; row++) {
        for (int col = 0; col < 8; col++) {
            int piece = board[row][col];

            if (piece == 0) continue;
            if ((piece > 0) != whiteTurn) continue;

            for (const auto& direction : directions) {
                int dr = direction[0];
                int dc = direction[1];

                if (std::abs(piece) == 1) {
                    // Обычная шашка ходит только вперёд
                    if ((piece == 1 && dr != -1) ||
                        (piece == -1 && dr != 1))
                        continue;

                    int newRow = row + dr;
                    int newCol = col + dc;

                    if (inside(newRow, newCol) &&
                        board[newRow][newCol] == 0) {

                        int newPiece = promoteIfNeeded(piece, newRow);

                        moves.push_back({
                            row, col,
                            {{newRow, newCol}},
                            {},
                            newPiece
                        });
                    }
                }
                else {
                    // Дамка ходит на любое расстояние по диагонали
                    int newRow = row + dr;
                    int newCol = col + dc;

                    while (inside(newRow, newCol) &&
                           board[newRow][newCol] == 0) {

                        moves.push_back({
                            row, col,
                            {{newRow, newCol}},
                            {},
                            piece
                        });

                        newRow += dr;
                        newCol += dc;
                    }
                }
            }
        }
    }

    return moves;
}

// Получение возможных ходов выбранной шашки
std::vector<Move> Checkers::getLegalMovesFrom(int row, int col) const {
    std::vector<Move> result;

    if (!inside(row, col) || gameOver)
        return result;

    for (const Move& move : getAllLegalMoves()) {
        if (move.fromRow == row && move.fromCol == col) {
            result.push_back(move);
        }
    }

    return result;
}

// Выполнение хода
bool Checkers::makeMove(const Move& move) {
    if (gameOver) return false;

    auto legalMoves = getAllLegalMoves();

    // Указатель на найденный разрешённый ход
    const Move* legalMove = nullptr;

    for (const Move& legal : legalMoves) {
        if (legal.fromRow != move.fromRow ||
            legal.fromCol != move.fromCol ||
            legal.path.size() != move.path.size())
            continue;

        bool samePath = true;

        for (size_t i = 0; i < legal.path.size(); i++) {
            if (legal.path[i].row != move.path[i].row ||
                legal.path[i].col != move.path[i].col) {

                samePath = false;
                break;
            }
        }

        if (samePath) {
            legalMove = &legal;
            break;
        }
    }

    if (legalMove == nullptr) return false;

    int piece = board[legalMove->fromRow][legalMove->fromCol];
    int oldPiece = piece;

    board[legalMove->fromRow][legalMove->fromCol] = 0;

    // Удаляем побитые шашки
    for (const Position& position : legalMove->captured) {
        board[position.row][position.col] = 0;
    }

    // Перемещаем шашку на конечную клетку
    Position destination = legalMove->path.back();

    piece = legalMove->resultPiece;
    board[destination.row][destination.col] = piece;

    // Счётчик ходов без взятия
    if (!legalMove->captured.empty() || piece != oldPiece) {
        quietMoves = 0;
    }
    else {
        quietMoves++;
    }

    whiteTurn = !whiteTurn;

    std::string key = positionKey(board, whiteTurn);
    positionHistory.push_back(key);

    checkGameEnd();

    if (!gameOver) {
        message = whiteTurn ? "Ход белых" : "Ход чёрных";
    }

    return true;
}

// Проверка окончания игры
void Checkers::checkGameEnd() {
    int whiteCount = 0;
    int blackCount = 0;

    for (const auto& row : board) {
        for (int piece : row) {
            if (piece > 0) whiteCount++;
            if (piece < 0) blackCount++;
        }
    }

    if (whiteCount == 0) {
        gameOver = true;
        message = "Победили чёрные!";
        return;
    }

    if (blackCount == 0) {
        gameOver = true;
        message = "Победили белые!";
        return;
    }

    if (getAllLegalMoves().empty()) {
        gameOver = true;
        message = whiteTurn
            ? "Победили чёрные!"
            : "Победили белые!";
        return;
    }

    int repetitions = 0;
    std::string current = positionKey(board, whiteTurn);

    for (const std::string& position : positionHistory) {
        if (position == current) repetitions++;
    }

    if (repetitions >= 3) {
        gameOver = true;
        message = "Ничья: повторение позиции";
        return;
    }

    if (quietMoves >= 30) {
        gameOver = true;
        message = "Ничья: 30 ходов без взятия";
    }
}
