#include <REGX52.H>
#include <intrins.h>
#include "glcd.h"

void glcd_delay_ms(unsigned int ms) {
    unsigned int i, j;
    for(i=0; i<ms; i++) for(j=0; j<120; j++);
}

void GLCD_Enable() {
    EN = 1;
    _nop_(); _nop_();
    EN = 0;
}

void GLCD_Command(unsigned char cmd) {
    RS = 0; RW = 0;
    GlcdDataBus = cmd;
    GLCD_Enable();
    glcd_delay_ms(2); // Mantém estável o controlador do Proteus
}

void GLCD_Data(unsigned char dat) {
    RS = 1; RW = 0;
    GlcdDataBus = dat;
    GLCD_Enable();
    _nop_(); _nop_();
}

void GLCD_SetAddress(unsigned char x, unsigned char y) {
    if(y < 32) {
        GLCD_Command(0x80 | y);     
        GLCD_Command(0x80 | x);     
    } else {
        GLCD_Command(0x80 | (y-32)); 
        GLCD_Command(0x88 | x);     
    }
}

void GLCD_Clear() {
    unsigned char i, j;
    GLCD_Command(0x34); 
    for(i=0; i<32; i++) {
        GLCD_Command(0x80 | i); 
        GLCD_Command(0x80);      
        for(j=0; j<32; j++) { 
            GLCD_Data(0x00); 
        }
    }
    GLCD_Command(0x36); 
}

void GLCD_Init() {
    PSB = 1; 
    RST = 0; glcd_delay_ms(30); RST = 1; glcd_delay_ms(30); 
    
    GLCD_Command(0x30); 
    GLCD_Command(0x0C); 
    GLCD_Command(0x01); 
    glcd_delay_ms(10);
    
    GLCD_Command(0x36); 
    glcd_delay_ms(5);
    GLCD_Clear();
}