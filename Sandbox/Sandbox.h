#pragma once

#include "Draw.h"

#include <map>
#include <unordered_map>

using POS = int16_t;
using BLOCKID = uint8_t;

struct Block
{
    char Symbol = '?';
    draw::EColor Color = draw::EColor::Magenta;

    bool IsGravity = false;
    bool IsInverseGravity = false;
    bool IsFluid = false;

    Block() = default;
    Block(char InSymbol, draw::EColor InColor, bool InIsGravity, bool InIsInverseGravity, bool InIsFluid)
    {
        Symbol    = InSymbol;
        Color     = InColor;
        IsGravity = InIsGravity;
        IsInverseGravity = InIsInverseGravity;
        IsFluid   = InIsFluid;
    }

    bool IsValid()
    {
        return !(Symbol == '?' && Color == draw::EColor::Magenta);
    }
};

class World
{
public:
    std::unordered_map<BLOCKID, Block> Blocks;

    void AddBlock(BLOCKID InBlockId, Block InBlock);
    Block GetBlock(BLOCKID InBlockId);

    std::map<POS, std::map<POS, BLOCKID>> Map;


    POS map_size_x = CONSOLE_X;
    POS map_size_y = CONSOLE_Y;

    POINT MousePos;
    POINT MousePosLast;
    int MouseDivide = 20;

    bool HasBlock(POS InX, POS InY);
    BLOCKID GetBlock(POS InX, POS InY);
    void SetBlock(POS InX, POS InY, BLOCKID InBlock);
    void RemoveBlock(POS InX, POS InY);
    void MoveBlock(POS InX, POS InY, POS InX2, POS InY2);

    void Init();
    void Tick();
    void Draw();
    void Clear();
};
