#include <SFML/Graphics.hpp>
#include <time.h>
#include "pieces.h"
#include "functionality.h"
#include "utils.h"

using namespace sf;

int main()
{
    srand(time(0));
    RenderWindow window(VideoMode(720, 480), title);

    Texture obj1, obj2, obj3, obj5, obj6;
    obj1.loadFromFile("img/tiles.png");
    obj2.loadFromFile("img/background.png");
    obj3.loadFromFile("img/shadow.png");
    obj5.loadFromFile("img/paused.png");
    obj6.loadFromFile("img/gameover.png");

    sf::Font font;
    font.loadFromFile("arial.ttf");

    Sprite sprite(obj1), background(obj2), shadow(obj3), paused(obj5), GameOver(obj6);

    int current_level = 1;

    float timer = 0, delay = 0.5, total_time = 0, bomb_time = 0;

    bool rotate = false, pause = false, hardDrop = false;

    Board board;

    
    for (int i = 0; i < 12; i++)
    {
        board.nextPiece[i][0] = 0;
        board.nextPiece[i][1] = 0;
    }

    
    for (int i = 0; i < 4; i++)
    {
        board.colors[i] = 1 + rand() % 7;
        board.point_1[i][0] = Piece::BLOCKS[rand() % 7][i] % 2;
        board.point_1[i][1] = Piece::BLOCKS[rand() % 7][i] / 2;
        board.nextPiece[i][0] = Piece::BLOCKS[rand() % 7][i] % 2;
        board.nextPiece[i][1] = Piece::BLOCKS[rand() % 7][i] / 2;
    }

    Piece* fallingPiece = new NormalPiece(&board);

    Clock clock;

    while (window.isOpen())
    {
        float time = clock.getElapsedTime().asSeconds();
        clock.restart();

        if ((!pause) && (!board.gameOver()))
        {
            timer += time;
            total_time += time;
            bomb_time += time;
        }

        Event e;
        while (window.pollEvent(e))
        {
            if (e.type == Event::Closed)
                window.close();

            if (e.type == Event::KeyPressed)
            {
                if (pause)
                {
                    if (e.key.code == Keyboard::E)
                        window.close();
                }
                else if (!board.gameOver())
                {
                    if (e.key.code == Keyboard::Up)
                        rotate = true;
                    else if (e.key.code == Keyboard::Left)
                        fallingPiece->move(-1);
                    else if (e.key.code == Keyboard::Right)
                        fallingPiece->move(1);
                    else if (e.key.code == Keyboard::Space)
                        hardDrop = true;
                }

                if (e.key.code == Keyboard::P)
                    pause = !pause;
            }
        }

        if (Keyboard::isKeyPressed(Keyboard::Down))
            delay = 0.05;

        if ((!pause) && (!board.gameOver()))
        {
            fallingPiece->fall(timer, delay, bomb_time, hardDrop, board.nextPiece);
            board.showShadow(board.shadowPiece);
            board.clearLines();

            if (!fallingPiece->bomb)
            {
                fallingPiece->rotate(rotate);
            }
        }

        rotate = false;
        if (!hardDrop)
            delay = 0.5;
        else
            delay = 0;

        if (total_time >= (current_level * 60))
            current_level++;

        int temp = current_level;
        while (temp > 1)
        {
            delay /= 2;
            temp--;
        }

        int minutes = total_time / 60;
        int seconds = total_time - (minutes * 60);
        std::string new_time = std::to_string(minutes) + " : " + std::to_string(seconds);

        sf::Text TotalTime, score, lines, level;
        TotalTime.setFont(font);
        TotalTime.setFillColor(sf::Color::Red);
        TotalTime.setStyle(sf::Text::Bold);
        TotalTime.setCharacterSize(30);

        score = lines = level = TotalTime;

        TotalTime.setString(new_time);
        score.setString(std::to_string(board.current_score));
        lines.setString(std::to_string(board.lines_cleared));
        level.setString(std::to_string(current_level));

        level.setPosition(560.f, 240.f);
        TotalTime.setPosition(560.f, 380.f);
        score.setPosition(560.f, 170.f);
        lines.setPosition(560.f, 310);

        window.clear(Color::Black);

        if ((!board.gameOver()) && (!pause))
        {
            window.draw(background);

            for (int i = 0; i < M; i++)
            {
                for (int j = 0; j < N; j++)
                {
                    if (board.gameGrid[i][j] == 0)
                        continue;
                    sprite.setTextureRect(IntRect(board.gameGrid[i][j] * 18, 0, 18, 18));
                    sprite.setPosition(j * 18, i * 18);
                    sprite.move(28, 31);
                    window.draw(sprite);
                }
            }

            for (int i = 0; i < 4; i++)
            {
                sprite.setTextureRect(IntRect(board.colors[0] * 18, 0, 18, 18));
                sprite.setPosition((board.point_1[i][0]) * 18, board.point_1[i][1] * 18);
                sprite.move(28, 31);
                window.draw(sprite);
            }

            int opacity = 150;
            if (fallingPiece->bomb)
                opacity /= 4;

            for (int i = 0; i < 4; i++)
            {
                shadow.setTextureRect(IntRect(board.colors[0] * 18, 0, 18, 18));
                shadow.setPosition((board.shadowPiece[i][0]) * 18, board.shadowPiece[i][1] * 18);
                shadow.setColor(sf::Color(250, 250, 250, opacity));
                shadow.move(28, 31);
                window.draw(shadow);
            }

            for (int i = 0; i < 4; i++)
            {
                sprite.setTextureRect(IntRect(board.colors[1] * 18, 0, 18, 18));
                sprite.setPosition(board.nextPiece[i][0] * 18, board.nextPiece[i][1] * 18);
                sprite.move(360, 170);
                window.draw(sprite);
            }

            for (int i = 0; i < 4; i++)
            {
                sprite.setTextureRect(IntRect(board.colors[2] * 18, 0, 18, 18));
                sprite.setPosition(board.nextPiece[i + 4][0] * 18, board.nextPiece[i + 4][1] * 18);
                sprite.move(360, 260);
                window.draw(sprite);
            }

            for (int i = 0; i < 4; i++)
            {
                sprite.setTextureRect(IntRect(board.colors[3] * 18, 0, 18, 18));
                sprite.setPosition(board.nextPiece[i + 8][0] * 18, board.nextPiece[i + 8][1] * 18);
                sprite.move(360, 350);
                window.draw(sprite);
            }

            window.draw(score);
            window.draw(TotalTime);
            window.draw(level);
            window.draw(lines);
        }
        else if ((pause) && (!board.gameOver()))
        {
            window.draw(paused);
        }
        else if (board.gameOver())
        {
            window.draw(GameOver);

            level.setCharacterSize(50);
            score.setCharacterSize(50);
            lines.setCharacterSize(50);
            TotalTime.setCharacterSize(50);
            level.setPosition(510.f, 400.f);
            TotalTime.setPosition(480.f, 300.f);
            score.setPosition(170.f, 400.f);
            lines.setPosition(170.f, 300.f);

            window.draw(score);
            window.draw(TotalTime);
            window.draw(level);
            window.draw(lines);
        }
        window.display();
    }

    delete fallingPiece;
    return 0;
}
