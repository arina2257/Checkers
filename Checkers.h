
#pragma once

#include <array>
#include <string>
#include <vector>

// Координаты клетки
struct Position {
    int row;
    int col;
};

// Информация о ходе
struct Move {
    int fromRow;
    int fromCol;
    std::vector<Position> path;
    std::vector<Position> captured;
    int resultPiece;
};

// Основной класс игры
class Checkers {
public:
    Checkers();

    const std::array<std::array<int, 8>, 8>& getBoard() const;

    bool isWhiteTurn() const;
    bool isGameOver() const;

    const std::string& getMessage() const;

    std::vector<Move> getLegalMovesFrom(int row, int col) const;

    bool makeMove(const Move& move);

private:
    using Board = std::array<std::array<int, 8>, 8>;

    Board board{};

    bool whiteTurn = true;
    bool gameOver = false;

    std::string message;

    int quietMoves = 0;

    std::vector<std::string> positionHistory;

    std::vector<Move> getAllLegalMoves() const;

    void generateCaptures(
        const Board& currentBoard,
        int startRow, int startCol,
        int row, int col, int piece,
        std::vector<Position> path,
        std::vector<Position> captured,
        std::vector<Move>& result
    ) const;

    static bool inside(int row, int col);

    static bool isEnemy(int first, int second);

    static int promoteIfNeeded(int piece, int row);

    static std::string positionKey(
        const Board& board, bool whiteToMove
    );

    void checkGameEnd();
};
