#include "Sandbox.h"
#include <iostream>
#include <algorithm> 
#include <random>
#include <WinUser.h>
#include <windows.h>
#include <string>
#include <set>

std::random_device rd;
std::mt19937 gen(rd());

int main()
{
    World* world = new World;

    world->Init();

    while (true)
    {
        world->Tick();
        world->Draw();
        Sleep(50);
    }
}

void World::AddBlock(BLOCKID InBlockId, Block InBlock)
{
    Blocks.emplace(InBlockId, InBlock);
}

Block World::GetBlock(BLOCKID InBlockId)
{
    if(!Blocks.contains(InBlockId))
        return Block();

    return Blocks[InBlockId];
}

bool World::HasBlock(POS InX, POS InY)
{
    return Map[InX].contains(InY);
}

BLOCKID World::GetBlock(POS InX, POS InY)
{
    if (!Map.contains(InX))
        return BLOCKID();

    if (!Map.at(InX).contains(InY))
        return BLOCKID();

    return Map.at(InX).at(InY);
}

void World::SetBlock(POS InX, POS InY, BLOCKID InBlock)
{
    Map[std::clamp(int(InX), 0, int(map_size_x) - 1)][std::clamp(int(InY), 0, int(map_size_y) - 1)] = InBlock;

}

void World::RemoveBlock(POS InX, POS InY)
{
    Map[InX].erase(InY);
}

void World::MoveBlock(POS InX, POS InY, POS InX2, POS InY2)
{
    if (!HasBlock(InX, InY)|| HasBlock(InX2, InY2))
        return;

    //if (InX2 < 0 || InX2 > map_size_x-1 || InY2 < 0 || InY2 > map_size_y-1)
    //    return;

    BLOCKID block = GetBlock(InX, InY);

    RemoveBlock(InX, InY);
    SetBlock(InX2, InY2, block);
}

void World::Init()
{
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, draw::EColor::Cyan);


    #define BLOCK_STONE 1
    AddBlock(1, Block('#', draw::EColor::Brown, false, false, false));

    #define BLOCK_WATER 2
    AddBlock(2, Block('~', draw::EColor::Cyan , true, false, true));

    #define BLOCK_GRASS 3
    AddBlock(3, Block('^', draw::EColor::Green, true, false, false));

    #define BLOCK_SNOW 4
    AddBlock(4, Block('*', draw::EColor::White, true, false, false));

    #define BLOCK_FIRE 5
    AddBlock(5, Block('x', draw::EColor::LightRed, true, false, true));

    #define BLOCK_STEAM 6
    AddBlock(6, Block('.', draw::EColor::LightGray, true, true, true));

    #define BLOCK_POWDER 7
    AddBlock(7, Block(':', draw::EColor::DarkGray, true, false, false));

    #define BLOCK_COUNT 7

    std::uniform_int_distribution<> heightDist(3, 8);
    for (POS x = 1; x < map_size_x-1; x++)
    {
        int groundY = map_size_y - heightDist(gen);

        for (POS y = groundY; y < map_size_y; y++)
        {
            SetBlock(map_size_x - x, map_size_y - y, (y == groundY) ? BLOCK_GRASS : BLOCK_STONE);
        }
    }

    std::uniform_int_distribution<> spawnDist(0, 100);
    for (POS x = 1; x < map_size_x-1; x++)
    {
        for (POS y = 0; y < 10; y++) 
        {
            if (spawnDist(gen) > 95) 
            {
                SetBlock(map_size_x - x, map_size_y - y, BLOCK_SNOW);
            }
        }
    }
}


void World::Tick()
{
    std::set<std::pair<POS, POS>> processedBlocks;

    std::vector<POS> xKeys;
    for (const auto& [x, col] : Map) {
        xKeys.push_back(x);
    }

    for (POS x : xKeys)
    {
        auto column = Map[x];

        for (const auto& [y, blockId] : column)
        {
            if (blockId == 0) continue;
            if (processedBlocks.count({ x, y }) > 0) continue;

            Block block = GetBlock(blockId);
            if (!block.IsValid()) continue;

            bool moved = false;

            if (block.IsGravity)
            {
                POS targetY = y;

                if (block.IsInverseGravity)
                {
                    targetY = y + 1;
                }
                else
                {
                    targetY = y - 1;
                }

                if (targetY >= 0 && targetY < map_size_y)
                {
                    if (!HasBlock(x, targetY))
                    {
                        if (block.IsInverseGravity)
                        {
                            if (std::uniform_int_distribution<>(0, 1)(gen) == 0)
                            {
                                MoveBlock(x, y, x, targetY);
                                moved = true;
                            }
                        }
                        else
                        {
                            MoveBlock(x, y, x, targetY);
                            moved = true;
                        }
                    }
                }
            }

            if (blockId == BLOCK_FIRE ) 
            {
                if (GetBlock(x, y - 1) == BLOCK_WATER)
                {
                    RemoveBlock(x, y);
                    RemoveBlock(x, y - 1);
                    SetBlock(x, y, BLOCK_STEAM);
                }
                else if (GetBlock(x, y - 1) == BLOCK_GRASS)
                {
                    RemoveBlock(x, y);
                    RemoveBlock(x, y - 1);
                }


                if (GetBlock(x, y + 1) == BLOCK_WATER)
                {
                    RemoveBlock(x, y);
                    RemoveBlock(x, y + 1);
                    SetBlock(x, y, BLOCK_STEAM);
                }
                else if (GetBlock(x, y + 1) == BLOCK_GRASS)
                {
                    RemoveBlock(x, y);
                    RemoveBlock(x, y + 1);
                }
                
            }
            if (blockId == BLOCK_POWDER)
            {
                if (GetBlock(x, y - 1) == BLOCK_FIRE ||
                    GetBlock(x, y + 1) == BLOCK_FIRE ||
                    GetBlock(x - 1, y) == BLOCK_FIRE ||
                    GetBlock(x + 1, y) == BLOCK_FIRE)
                {
                    for (int dx = -2; dx <= 2; dx++)
                    {
                        for (int dy = -2; dy <= 2; dy++)
                        {
                            if (std::uniform_int_distribution<>(0, 5)(gen) == 0)
                            {
                                SetBlock(x + dx, y + dy, BLOCK_STEAM);
                            }
                            else
                            {
                                RemoveBlock(x + dx, y + dy);
                            }
                        }
                    }
                        
                            
                    SetBlock(x, y, BLOCK_FIRE);
                }
            }
            if (blockId == BLOCK_GRASS && !HasBlock(x, y + 1)) {
                if (std::uniform_int_distribution<>(0, 300)(gen) == 0)
                    SetBlock(x, y + 1, BLOCK_GRASS);
            }



            if (!moved && block.IsFluid)
            {
                int dir = std::uniform_int_distribution<>(0, 1)(gen) == 0 ? -1 : 1;
                POS targetX = x + dir;

                if (targetX >= 0 && targetX < map_size_x)
                {
                    if (!HasBlock(targetX, y))
                    {
                        MoveBlock(x, y, targetX, y);
                        moved = true;
                    }
                }
            }

            if (moved)
            {
                processedBlocks.insert({ x, y });
            }
        }
    }

    std::vector<std::pair<int, int>> toRemove;
    for (auto const& [x, column] : Map)
    {
        for (auto const& [y, blockId] : column)
        {
            if (blockId == BLOCK_SNOW && std::uniform_int_distribution<>(0, 10)(gen) == 0) 
            {
                if (std::uniform_int_distribution<>(0, 10)(gen) == 0)
                {
                    SetBlock(x, y, BLOCK_WATER);
                }
                else
                {

                    toRemove.push_back({ x, y });
                }
            }
            if (blockId == BLOCK_FIRE && std::uniform_int_distribution<>(0, 60)(gen) == 0) {
                toRemove.push_back({ x, y });
            }
            if (blockId == BLOCK_STEAM && std::uniform_int_distribution<>(0, 20)(gen) == 0) {
                toRemove.push_back({ x, y });
            }
        }
    }
    for (auto const& [x, y] : toRemove) {
        RemoveBlock(x, y);
    }


    

    if (GetCursorPos(&MousePos))
    {
        draw::SetChar(' ', MousePosLast.x / MouseDivide, MousePosLast.y / MouseDivide, draw::EColor::Black);
        MousePosLast = MousePos;

        if (GetAsyncKeyState(VK_OEM_3) & 0x8000)
        {
            RemoveBlock(MousePos.x / MouseDivide, map_size_y - (MousePos.y / MouseDivide));
        }
        for (int i = 1; i <= BLOCK_COUNT; i++)
        {
            if (GetAsyncKeyState('1' + i - 1) & 0x8000)
            {
                SetBlock(MousePos.x / MouseDivide, map_size_y - (MousePos.y / MouseDivide), i);
            }
        }
    }
}

void World::Draw()
{
    draw::Clear();

    for (auto const& [x, column] : Map)
    {
        for (auto const& [y, blockId] : column)
        {
            Block block = GetBlock(blockId);
            draw::SetChar(block.Symbol, x, map_size_y - y, block.Color);
        }
    }

    if (GetCursorPos(&MousePos))
    {
        draw::SetChar('+', MousePosLast.x / MouseDivide, MousePosLast.y / MouseDivide, draw::EColor::White);
    }
}

void World::Clear()
{
    for (auto const& [x, column] : Map)
    {
        for (auto const& [y, block] : column)
        {
            draw::SetChar(' ', x, map_size_y - y, draw::EColor::Black);
        }
    }
}
