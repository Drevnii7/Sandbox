#pragma once

#include <Windows.h>
#include <cstdlib>

#define IS_CONSOLE false
#define CONSOLE_X 128
#define CONSOLE_Y 64

namespace draw
{
    enum EColor : WORD
    {
        Black = 0,
        Blue = 1,
        Green = 2,
        Cyan = 3,
        Red = 4,
        Magenta = 5,
        Brown = 6,
        LightGray = 7,
        DarkGray = 8,
        LightBlue = 9,
        LightGreen = 10,
        LightCyan = 11,
        LightRed = 12,
        LightMagenta = 13,
        Yellow = 14,
        White = 15
    };

    void SetChar(char c, int x, int y, EColor color);

    void Clear();
}