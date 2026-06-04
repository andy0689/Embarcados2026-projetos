#include <REGX52.H>
#include "glcd.h"
#include "game.h"

void main()
{
    GLCD_Init();

    GLCD_Clear();

    Game_Init();

    while(1)
    {
        Game_Update();
    }
}