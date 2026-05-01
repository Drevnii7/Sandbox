#include "Draw.h"
#include <type_traits>

float lerp(float t, float a, float b) {
    return a + (b - a) * t;
}

HWND hwnd = GetConsoleWindow();
HDC dc = GetDC(hwnd);

COLORREF EColorToRGB(draw::EColor color)
{
    switch (color) 
    {
    case draw::EColor::Black:         return RGB(0, 0, 0);
    case draw::EColor::Blue:          return RGB(0, 0, 128);
    case draw::EColor::Green:         return RGB(0, 128, 0);
    case draw::EColor::Cyan:          return RGB(0, 128, 128);
    case draw::EColor::Red:           return RGB(128, 0, 0);
    case draw::EColor::Magenta:       return RGB(128, 0, 128);
    case draw::EColor::Brown:         return RGB(128, 128, 0);
    case draw::EColor::LightGray:     return RGB(192, 192, 192);
    case draw::EColor::DarkGray:      return RGB(128, 128, 128);
    case draw::EColor::LightBlue:     return RGB(0, 0, 255);
    case draw::EColor::LightGreen:    return RGB(0, 255, 0);
    case draw::EColor::LightCyan:     return RGB(0, 255, 255);
    case draw::EColor::LightRed:      return RGB(255, 0, 0);
    case draw::EColor::LightMagenta:  return RGB(255, 0, 255);
    case draw::EColor::Yellow:        return RGB(255, 255, 0);
    case draw::EColor::White:         return RGB(255, 255, 255);
    default:            return RGB(0, 0, 0);
    }
}



//https://ci-plus-plus-snachala.ru/?p=4342
// топовый урок по рисованию в консоли
void draw::SetChar(char c, int x, int y, EColor color)
{
    if (IS_CONSOLE)
    {
        HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

        COORD pos = { (SHORT)x, (SHORT)y };
        SetConsoleCursorPosition(hConsole, pos);

        SetConsoleTextAttribute(hConsole, (WORD)color);
        WriteConsoleA(hConsole, &c, 1, NULL, NULL);

        SetConsoleTextAttribute(hConsole, 0x07);
    }
    else
    {
        RECT rc;
        GetClientRect(hwnd, &rc);

        int pixelsize = rc.bottom / CONSOLE_Y;

        COLORREF rgbColor = EColorToRGB(color);

        if (c == 'x')
        {
            float Lerp = float(y) / float(CONSOLE_Y);
            rgbColor = RGB(lerp(Lerp, 25, 255), 0, 0);
        }
        if (c == '.')
        {
            float Lerp = float(y) / float(CONSOLE_Y);
            rgbColor = RGB(lerp(Lerp, 25, 255), lerp(Lerp, 25, 255), lerp(Lerp, 25, 255));
        }

        HBRUSH brush = CreateSolidBrush(rgbColor);

        SelectObject(dc, brush);

        Rectangle(dc, x * pixelsize, y * pixelsize, (x + 1) * pixelsize, (y + 1) * pixelsize);

        DeleteObject(brush);
    }
}

void draw::Clear()
{
    if (IS_CONSOLE)
    {
        system("cls");
    }
    else
    {
        RECT clientRect;
        GetClientRect(hwnd, &clientRect); 

        HBRUSH brush = CreateSolidBrush(RGB(0, 0, 0));
        
        FillRect(dc, &clientRect, brush);

        DeleteObject(brush);
    }
}