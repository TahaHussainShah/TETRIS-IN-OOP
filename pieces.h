#ifndef PIECES_H
#define PIECES_H

class Piece {
public:
    static const int BLOCKS[8][4];

    virtual void fall() = 0;
    virtual void move(int delta_x) = 0;
    virtual void rotate() = 0;
    virtual ~Piece() {}
};

const int Piece::BLOCKS[8][4] = {
    {0,2,4,6}, // Shape : I
    {2,4,5,7}, // Shape : Z
    {3,4,5,6}, // Shape : S
    {3,4,5,7}, // Shape : T
    {2,4,6,7}, // Shape : L
    {3,5,6,7}, // Shape : J
    {4,5,6,7}, // Shape : O
    {0}        // Bomb
};

#endif 