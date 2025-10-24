#ifndef FUNCTIONALITY_H
#define FUNCTIONALITY_H

#include "pieces.h"
#include <cstdlib> 

const int M = 20; 
const int N = 10; 

class Board;

class Piece {
protected:
    int point_1[4][2];
    int point_2[4][2];
    int colors[4];
    bool bomb;
    Board* board;

public:
    Piece(Board* b) : bomb(false), board(b) {}
    virtual ~Piece() {}

    virtual void fall(float& timer, float delay, float& bomb_time, bool& hardDrop, int nextPiece[][2]) = 0;
    virtual void move(int delta_x);
    virtual void rotate(bool rotate_flag);

    friend class Board;
};

class NormalPiece : public Piece {
public:
    NormalPiece(Board* b) : Piece(b) {}
    void fall(float& timer, float delay, float& bomb_time, bool& hardDrop, int nextPiece[][2]) override;
};

class BombPiece : public Piece {
public:
    BombPiece(Board* b) : Piece(b) { bomb = true; }
    void fall(float& timer, float delay, float& bomb_time, bool& hardDrop, int nextPiece[][2]) override;
};

class Board {
private:
    int gameGrid[M][N] = {{0}};
    int nextPiece[12][2];
    int shadowPiece[4][2];
    int current_score = 0;
    int lines_cleared = 0;

public:
    Board() {}

    bool anamoly();
    bool shadowFinished(int shadowPiece[][2]);
    void showShadow(int shadowPiece[][2]);
    void clearLines();
    bool gameOver();

    friend class Piece;
    friend class NormalPiece;
    friend class BombPiece;
};



void Piece::move(int delta_x)
{
    if (delta_x)
    {
        for (int i = 0; i < 4; i++)
            point_1[i][0] += delta_x;

        if (!board->anamoly())
            for (int i = 0; i < 4; i++)
                point_1[i][0] -= delta_x;
    }
}

void Piece::rotate(bool rotate_flag)
{
    if (rotate_flag)
    {
        for (int i = 0; i < 4; i++)
        {
            point_2[i][0] = point_1[i][0];
            point_2[i][1] = point_1[i][1];

            int x_axis = point_1[i][1] - point_1[1][1];
            int y_axis = point_1[i][0] - point_1[1][0];

            point_1[i][0] = point_1[1][0] - x_axis;
            point_1[i][1] = point_1[1][1] + y_axis;
        }

        if (!board->anamoly())
        {
            for (int i = 0; i < 4; i++)
            {
                point_1[i][0] = point_2[i][0];
                point_1[i][1] = point_2[i][1];
            }
        }
    }
}


void NormalPiece::fall(float& timer, float delay, float& bomb_time, bool& hardDrop, int nextPiece[][2])
{
    static int count = 0;
    static int afterBomb = 5;
    static bool Bomb;

    if (timer > delay)
    {
        for (int i = 0; i < 4; i++)
        {
            point_2[i][0] = point_1[i][0];
            point_2[i][1] = point_1[i][1];
            point_1[i][1] += 1;
        }

        if (!board->anamoly())
        {
            int shape;

            if (Bomb)
            {
                count++;
            }

            if (bomb_time < 30)
            {
                shape = rand() % 7;
            }
            else
            {
                shape = 7;
                bomb_time = 0;
                Bomb = true;
            }

            if (count == 3)
            {
                bomb = true;
                Bomb = false;
                count = 0;
                afterBomb = 0;
            }
            else
            {
                bomb = false;
            }

            if (!bomb)
            {
                afterBomb++;
            }

            if ((afterBomb == 1) && (point_2[0][1] == (M - 1)))
            {
                board->gameGrid[point_2[0][1]][point_1[0][0]] = 0;
            }
            else if ((afterBomb == 1) && (board->gameGrid[point_2[0][1] + 1][point_1[0][0]] == colors[0]))
            {
                for (int i = 0; i < M; i++)
                {
                    for (int j = 0; j < N; j++)
                    {
                        board->gameGrid[i][j] = 0;
                    }
                }
            }
            else if (afterBomb == 1)
            {
                board->gameGrid[point_2[0][1]][point_1[0][0]] = 0;
                board->gameGrid[point_2[0][1] + 1][point_1[0][0]] = 0;
                board->gameGrid[point_2[0][1]][point_1[0][0] + 1] = 0;
                board->gameGrid[point_2[0][1] + 1][point_1[0][0] + 1] = 0;
            }
            else
            {
                for (int i = 0; i < 4; i++)
                {
                    board->gameGrid[point_2[i][1]][point_1[i][0]] = colors[0];
                }
            }

            colors[0] = colors[1];
            colors[1] = colors[2];
            colors[2] = colors[3];
            colors[3] = 1 + rand() % 7;

            for (int i = 0; i < 4; i++)
            {
                point_1[i][0] = nextPiece[i][0];
                point_1[i][1] = nextPiece[i][1];
                nextPiece[i][0] = nextPiece[i + 4][0];
                nextPiece[i][1] = nextPiece[i + 4][1];
                nextPiece[i + 4][0] = nextPiece[i + 8][0];
                nextPiece[i + 4][1] = nextPiece[i + 8][1];
                nextPiece[i + 8][0] = Piece::BLOCKS[shape][i] % 2;
                nextPiece[i + 8][1] = Piece::BLOCKS[shape][i] / 2;
            }

            if (bomb)
            {
                int col = rand() % (N - 1);
                for (int i = 0; i < 4; i++)
                {
                    point_1[i][0] += col;
                }
            }

            hardDrop = false;
        }
        timer = 0;
    }
}

void BombPiece::fall(float& timer, float delay, float& bomb_time, bool& hardDrop, int nextPiece[][2])
{

    NormalPiece::fall(timer, delay, bomb_time, hardDrop, nextPiece);
}



bool Board::anamoly()
{

    for (int i = 0; i < 4; i++)
    {
        int x = point_1[i][0];
        int y = point_1[i][1];
        if (x < 0 || x >= N || y >= M)
            return false;
        if (gameGrid[y][x])
            return false;
    }
    return true;
}

bool Board::shadowFinished(int shadowPiece[][2])
{
    for (int i = 0; i < 4; i++)
    {
        if (shadowPiece[i][1] >= M)
            return false;
        else if (gameGrid[shadowPiece[i][1]][shadowPiece[i][0]])
            return false;
    }
    return true;
}

void Board::showShadow(int shadowPiece[][2])
{
    for (int i = 0; i < 4; i++)
    {
        shadowPiece[i][0] = point_1[i][0];
        shadowPiece[i][1] = point_1[i][1];
    }

    while (shadowFinished(shadowPiece))
    {
        for (int i = 0; i < 4; i++)
        {
            shadowPiece[i][1] += 1;
        }
    }

    for (int i = 0; i < 4; i++)
    {
        shadowPiece[i][1] -= 1;
    }
}

void Board::clearLines()
{
    int checkRow = M - 1;
    int linesRemoved = 0;

    for (int row = M - 1; row >= 0; row--)
    {
        int blocksPresent = 0;
        for (int col = 0; col < N; col++)
        {
            if (gameGrid[row][col])
                blocksPresent++;
            gameGrid[checkRow][col] = gameGrid[row][col];
        }
        if (blocksPresent < N)
            checkRow--;
        else
            linesRemoved++;
    }

    if (linesRemoved == 1)
        current_score += 10;
    else if (linesRemoved == 2)
        current_score += 30;
    else if (linesRemoved == 3)
        current_score += 60;
    else if (linesRemoved >= 4)
        current_score += 100;

    lines_cleared += linesRemoved;
}

bool Board::gameOver()
{
    for (int column = 0; column < N; column++)
    {
        if (gameGrid[0][column] || gameGrid[1][column])
            return true;
    }
    return false;
}

#endif 
