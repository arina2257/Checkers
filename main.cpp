
#include <SFML/Graphics.hpp>
#include <optional>
#include <vector>
#include <cmath>
#include <string>

#include "Checkers.h"

using namespace std;

const int WINDOW_SIZE = 800;
const int CELL_SIZE = 100;

// Координаты кнопки
const int BUTTON_X = 275;
const int BUTTON_Y = 420;
const int BUTTON_WIDTH = 250;
const int BUTTON_HEIGHT = 55;

int main()
{
    sf::RenderWindow window(
        sf::VideoMode({800, 800}),
        "Russian Checkers"
    );

    Checkers game;

    // Загрузка шрифта
    sf::Font font;
    bool fontLoaded = font.openFromFile(
        "C:/Windows/Fonts/arial.ttf"
    );

    int selectedRow = -1;
    int selectedCol = -1;

    vector<Move> possibleMoves;

    // Проверка координат доски
    auto insideBoard = [](int row, int col)
    {
        return row >= 0 && row < 8 &&
               col >= 0 && col < 8;
    };

    // Сброс выбора шашки
    auto clearSelection = [&]()
    {
        selectedRow = -1;
        selectedCol = -1;
        possibleMoves.clear();
    };

    // Основной игровой цикл
    while (window.isOpen())
    {
        // Обработка событий
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                window.close();
            }

            if (const auto* mouse =
                event->getIf<sf::Event::MouseButtonPressed>())
            {
                if (mouse->button != sf::Mouse::Button::Left)
                    continue;

                // Если игра закончилась
                if (game.isGameOver())
                {
                    int mouseX = mouse->position.x;
                    int mouseY = mouse->position.y;

                    // Проверяем нажатие кнопки
                    if (mouseX >= BUTTON_X &&
                        mouseX <= BUTTON_X + BUTTON_WIDTH &&
                        mouseY >= BUTTON_Y &&
                        mouseY <= BUTTON_Y + BUTTON_HEIGHT)
                    {
                        game = Checkers();
                        clearSelection();
                    }

                    continue;
                }

                int col = mouse->position.x / CELL_SIZE;
                int row = mouse->position.y / CELL_SIZE;

                if (!insideBoard(row, col))
                    continue;

                const auto& board = game.getBoard();

                bool moved = false;

                // Проверяем конечную клетку хода
                for (const Move& move : possibleMoves)
                {
                    if (move.path.empty())
                        continue;

                    Position destination = move.path.back();

                    if (destination.row == row &&
                        destination.col == col)
                    {
                        game.makeMove(move);
                        clearSelection();
                        moved = true;
                        break;
                    }
                }

                if (moved)
                    continue;

                // Выбираем свою шашку
                int piece = board[row][col];

                if (piece != 0 &&
                    ((piece > 0) == game.isWhiteTurn()))
                {
                    selectedRow = row;
                    selectedCol = col;

                    possibleMoves =
                        game.getLegalMovesFrom(row, col);
                }
                else
                {
                    clearSelection();
                }
            }
        }

        // Получаем актуальное игровое поле
        const auto& board = game.getBoard();

        // Обновляем заголовок окна
        window.setTitle(
            "Russian Checkers - " + game.getMessage()
        );

        window.clear();

        // Рисуем доску
        for (int row = 0; row < 8; row++)
        {
            for (int col = 0; col < 8; col++)
            {
                sf::RectangleShape cell({100.f, 100.f});

                cell.setPosition({
                    static_cast<float>(col * CELL_SIZE),
                    static_cast<float>(row * CELL_SIZE)
                });

                if ((row + col) % 2 == 0)
                    cell.setFillColor(sf::Color(240, 217, 181));
                else
                    cell.setFillColor(sf::Color(120, 75, 45));

                // Выбранная шашка
                if (row == selectedRow && col == selectedCol)
                {
                    cell.setFillColor(sf::Color(230, 190, 60));
                }

                // Возможные клетки хода
                for (const Move& move : possibleMoves)
                {
                    if (move.path.empty())
                        continue;

                    Position destination = move.path.back();

                    if (destination.row == row &&
                        destination.col == col)
                    {
                        cell.setFillColor(sf::Color(120, 180, 100));
                    }
                }

                window.draw(cell);

                // Рисуем шашку
                int pieceValue = board[row][col];

                if (pieceValue != 0)
                {
                    float x = col * CELL_SIZE + 50.f;
                    float y = row * CELL_SIZE + 50.f;

                    bool white = pieceValue > 0;
                    bool king = std::abs(pieceValue) == 2;

                    // Тень
                    sf::CircleShape shadow(39.f);
                    shadow.setOrigin({39.f, 39.f});
                    shadow.setPosition({x + 3.f, y + 4.f});
                    shadow.setFillColor(sf::Color(45, 30, 20, 130));
                    window.draw(shadow);

                    // Внешний край
                    sf::CircleShape border(39.f);
                    border.setOrigin({39.f, 39.f});
                    border.setPosition({x, y});

                    border.setFillColor(
                        white
                        ? sf::Color(100, 75, 50)
                        : sf::Color(25, 25, 25)
                    );

                    window.draw(border);

                    // Основная часть шашки
                    sf::CircleShape piece(34.f);
                    piece.setOrigin({34.f, 34.f});
                    piece.setPosition({x, y});

                    piece.setFillColor(
                        white
                        ? sf::Color(245, 235, 210)
                        : sf::Color(55, 55, 55)
                    );

                    window.draw(piece);

                    // Внутренний круг
                    sf::CircleShape detail(27.f);
                    detail.setOrigin({27.f, 27.f});
                    detail.setPosition({x, y});

                    detail.setFillColor(
                        white
                        ? sf::Color(225, 210, 180)
                        : sf::Color(75, 75, 75)
                    );

                    window.draw(detail);

                    // Обозначение дамки
                    if (king)
                    {
                        sf::CircleShape crown(19.f);
                        crown.setOrigin({19.f, 19.f});
                        crown.setPosition({x, y});
                        crown.setFillColor(sf::Color::Transparent);
                        crown.setOutlineThickness(4.f);
                        crown.setOutlineColor(
                            sf::Color(230, 180, 40)
                        );

                        window.draw(crown);

                        // Три золотые точки
                        for (int i = -1; i <= 1; i++)
                        {
                            sf::CircleShape dot(4.f);
                            dot.setOrigin({4.f, 4.f});
                            dot.setPosition({
                                x + i * 12.f,
                                y
                            });
                            dot.setFillColor(
                                sf::Color(255, 215, 70)
                            );

                            window.draw(dot);
                        }
                    }
                }
            }
        }

        // Отображение результата игры и кнопки
        if (game.isGameOver())
        {
            // Полупрозрачная подложка
            sf::RectangleShape resultBox({500.f, 190.f});
            resultBox.setPosition({150.f, 305.f});
            resultBox.setFillColor(
                sf::Color(20, 20, 20, 230)
            );

            window.draw(resultBox);

            if (fontLoaded)
            {
                // Текст победителя или ничьей
                const string& message = game.getMessage();

                sf::String resultString = sf::String::fromUtf8(
                    message.begin(),
                    message.end()
                );

                sf::Text resultText(
                    font,
                    resultString,
                    36
                );

                resultText.setFillColor(sf::Color::White);

                auto bounds = resultText.getLocalBounds();

                resultText.setOrigin({
                    bounds.position.x + bounds.size.x / 2.f,
                    bounds.position.y + bounds.size.y / 2.f
                });

                resultText.setPosition({400.f, 365.f});

                window.draw(resultText);
            }

            // Кнопка "Новая игра"
            sf::RectangleShape newGameButton({
                static_cast<float>(BUTTON_WIDTH),
                static_cast<float>(BUTTON_HEIGHT)
            });

            newGameButton.setPosition({
                static_cast<float>(BUTTON_X),
                static_cast<float>(BUTTON_Y)
            });

            newGameButton.setFillColor(
                sf::Color(210, 170, 80)
            );

            newGameButton.setOutlineThickness(2.f);
            newGameButton.setOutlineColor(
                sf::Color(245, 225, 180)
            );

            window.draw(newGameButton);

            // Надпись на кнопке
            if (fontLoaded)
            {
                string buttonLabel = "Новая игра";

                sf::String buttonString = sf::String::fromUtf8(
                    buttonLabel.begin(),
                    buttonLabel.end()
                );

                sf::Text buttonText(
                    font,
                    buttonString,
                    26
                );

                buttonText.setFillColor(
                    sf::Color(35, 30, 20)
                );

                auto bounds = buttonText.getLocalBounds();

                buttonText.setOrigin({
                    bounds.position.x + bounds.size.x / 2.f,
                    bounds.position.y + bounds.size.y / 2.f
                });

                buttonText.setPosition({
                    BUTTON_X + BUTTON_WIDTH / 2.f,
                    BUTTON_Y + BUTTON_HEIGHT / 2.f
                });

                window.draw(buttonText);
            }
        }

        window.display();
    }

    return 0;
}
