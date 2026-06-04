#ifndef GLCD_H
#define GLCD_H

#include <REGX52.H>

#define GlcdDataBus P3

sbit RS  = P2^0;
sbit RW  = P2^1;
sbit EN  = P2^2;
sbit PSB = P2^3;
sbit RST = P2^5;

void GLCD_Enable();
void GLCD_Command(unsigned char cmd);
void GLCD_Data(unsigned char dat);
void GLCD_Init();
void GLCD_Clear();
void GLCD_SetAddress(unsigned char x, unsigned char y);
void GLCD_DrawPixel(unsigned char x, unsigned char y);
void GLCD_ClearPixel(unsigned char x, unsigned char y);
void GLCD_DrawRoad(unsigned char left, unsigned char right, unsigned char y);
void GLCD_DrawCar(unsigned char x, unsigned char y);
void GLCD_DrawObstacle(unsigned char x, unsigned char y);

#endif