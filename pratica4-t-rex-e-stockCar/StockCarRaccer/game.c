#include <REGX52.H>
#include <stdlib.H>
#include <intrins.H>  
#include "glcd.h"
#include "game.h"

extern void GLCD_Command(unsigned char cmd);
extern void GLCD_Data(unsigned char dat);
extern void GLCD_Clear(void);

#define ROAD_WIDTH 38  
#define MAX_OBSTACLES 2

// --- VARIÁVEIS GLOBAIS ---
unsigned char idata roadLeft[64];

unsigned char carY = 52; 
unsigned char obstacleX[MAX_OBSTACLES]; 
unsigned char obstacleY[MAX_OBSTACLES]; 
unsigned char obstacleFaixa[MAX_OBSTACLES]; 
volatile bit gameOver = 0;
unsigned char jogo_velocidade = 6; 

unsigned char contador_curva = 0; 
unsigned char fase_tracejado = 0;
unsigned int score = 0;
bit modo_noite = 0; 
unsigned char invulnerabilidade_inicial = 0; 

unsigned int semente_aleatoria = 12345;

volatile unsigned char faixa_atual = 1; 
bit btn_dir_liberado = 1;
bit btn_esq_liberado = 1;

// PINAGEM
sbit BTN_FISICO_P03 = P0^3;  
sbit BTN_FISICO_P02 = P0^2;  
sbit COL_COMUM      = P0^6;  

// --- SPRITES ---
unsigned char code SPRITE_JOGADOR[8] = {0x18, 0x42, 0x18, 0x3C, 0x18, 0x42, 0x3C, 0x00};
unsigned char code SPRITE_INIMIGO[8] = {0x00, 0x3C, 0x42, 0x18, 0x3C, 0x18, 0x42, 0x18};

unsigned char code FONTE_PERFEITA[10][8] = {
    {0x3C, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x3C},
    {0x18, 0x38, 0x18, 0x18, 0x18, 0x18, 0x18, 0x7E},
    {0x3C, 0x66, 0x06, 0x0C, 0x18, 0x30, 0x60, 0x7E},
    {0x3C, 0x66, 0x06, 0x1C, 0x06, 0x06, 0x66, 0x3C},
    {0x0C, 0x1C, 0x3C, 0x6C, 0x6C, 0x7E, 0x0C, 0x0C},
    {0x7E, 0x60, 0x60, 0x7C, 0x06, 0x06, 0x66, 0x3C},
    {0x3C, 0x66, 0x60, 0x7C, 0x66, 0x66, 0x66, 0x3C},
    {0x7E, 0x66, 0x06, 0x0C, 0x18, 0x18, 0x18, 0x18},
    {0x3C, 0x66, 0x66, 0x3C, 0x66, 0x66, 0x66, 0x3C},
    {0x3C, 0x66, 0x66, 0x3E, 0x06, 0x06, 0x66, 0x3C} 
};

unsigned char code TEXTO_BATEU[5][8] = {
    {0x7C, 0x66, 0x66, 0x7C, 0x66, 0x66, 0x66, 0x7C},
    {0x3C, 0x66, 0x66, 0x7E, 0x66, 0x66, 0x66, 0x66},
    {0x7E, 0x18, 0x18, 0x18, 0x18, 0x18, 0x18, 0x18},
    {0x7E, 0x60, 0x60, 0x7C, 0x60, 0x60, 0x60, 0x7E},
    {0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x3C} 
};

void game_delay_ms(unsigned int ms) {
    unsigned int i, j;
    for(i=0; i<ms; i++) for(j=0; j<120; j++);
}

unsigned char Obter_Faixa_Segura() {
    semente_aleatoria = (semente_aleatoria * 32719 + 3) % 32749;
    return (unsigned char)(semente_aleatoria % 3);
}

void Game_Init() {
    unsigned char y;
    gameOver = 0;
    faixa_atual = 1; 
    carY = 52; 
    contador_curva = 0;
    fase_tracejado = 0;
    score = 0;      
    modo_noite = 0; 
    btn_dir_liberado = 1;
    btn_esq_liberado = 1;
    invulnerabilidade_inicial = 30; 
    
    for(y=0; y<64; y++) roadLeft[y] = 45; 
    
    obstacleY[0] = 0;   obstacleFaixa[0] = 0;
    obstacleY[1] = 24;  obstacleFaixa[1] = 2;
    
    COL_COMUM = 1;
    P0 = 0xFF; 
}

void Read_Buttons() {
    P0 = 0xFF; 
    _nop_();
    
    COL_COMUM = 1; _nop_();
    COL_COMUM = 0; _nop_(); _nop_();

    if (BTN_FISICO_P03 == 0) {
        _nop_(); 
        if (BTN_FISICO_P03 == 0) { 
            if (btn_dir_liberado) {
                if (faixa_atual < 2) faixa_atual++;
                btn_dir_liberado = 0; 
            }
        }
    } else {
        btn_dir_liberado = 1; 
    }
    
    if (BTN_FISICO_P02 == 0) {
        _nop_();
        if (BTN_FISICO_P02 == 0) { 
            if (btn_esq_liberado) {
                if (faixa_atual > 0) faixa_atual--;
                btn_esq_liberado = 0; 
            }
        }
    } else {
        btn_esq_liberado = 1; 
    }

    COL_COMUM = 1;
}

bit Any_Button_Pressed() {
    bit pressed = 0;
    P0 = 0xFF;
    COL_COMUM = 0;
    _nop_(); _nop_();
    if(BTN_FISICO_P03 == 0 || BTN_FISICO_P02 == 0) {
        pressed = 1;
    }
    COL_COMUM = 1;
    return pressed;
}

void Update_Track() {
    unsigned char y, desvio;
    unsigned int bloco_atual;
    
    for(y=63; y>0; y--) roadLeft[y] = roadLeft[y-1];
    
    fase_tracejado = (fase_tracejado + 1) & 3;
    contador_curva++;
    semente_aleatoria += contador_curva;

    if(contador_curva > 35) { 
        contador_curva = 0;
        desvio = Obter_Faixa_Segura();
        if(desvio == 0 && roadLeft[0] < 50)      roadLeft[0] += 3; 
        else if(desvio == 1 && roadLeft[0] > 38) roadLeft[0] -= 3; 
    }

    if (!gameOver) {
        score++;
        
        // --- MODIFICAÇÃO DO FAROL DE 100 EM 100 ---
        // Ex: Score 0-100 -> bloco_atual = 0 (Par -> Noite Desativada)
        // Ex: Score 101-200 -> bloco_atual = 1 (Ímpar -> Noite Ativada)
        bloco_atual = score / 100;
        if ((bloco_atual % 2) != 0) {
            modo_noite = 1; // Liga o farol nos blocos ímpares
        } else {
            modo_noite = 0; // Desliga o farol nos blocos pares
        }
    }
}

void Move_Obstacles() {
    unsigned char i;
    for(i=0; i<MAX_OBSTACLES; i++) {
        if(obstacleY[i] < 64) {
            obstacleY[i]++; 
        } else {
            obstacleY[i] = 0;  
            obstacleFaixa[i] = Obter_Faixa_Segura(); 
        }
    }
}

void Check_Collision() {
    unsigned char i;
    if(gameOver) return;
    
    if(invulnerabilidade_inicial > 0) {
        invulnerabilidade_inicial--;
        return;
    }

    for(i=0; i<MAX_OBSTACLES; i++) {
        if(obstacleY[i] >= 46 && obstacleY[i] <= 58) {
            if(obstacleFaixa[i] == faixa_atual) {
                gameOver = 1; 
            }
        }
    }
}

void Draw_Game() {
    unsigned char y, x, i, spriteY;
    unsigned char left_byte, right_byte;
    unsigned int buffer_shift;
    unsigned int temp_score;
    unsigned char digitos[4];
    bit desenha_linha;
    
    unsigned char x_f_esq, x_f_dir;
    unsigned char bit_i, mask;
    unsigned char pos_pixel_objeto;

    temp_score = score;
    digitos[0] = temp_score / 1000; temp_score %= 1000;
    digitos[1] = temp_score / 100;  temp_score %= 100;
    digitos[2] = temp_score / 10;
    digitos[3] = temp_score % 10;

    for(y = 0; y < 64; y++) {
        if(gameOver) return; 

        GLCD_SetAddress(0, y);
        left_byte = roadLeft[y] / 8;
        right_byte = (roadLeft[y] + ROAD_WIDTH) / 8;
        desenha_linha = (((y + fase_tracejado) % 8) < 4);
        
        for(x = 0; x < 16; x++) {
            unsigned char data_to_send = 0x00;
            
            if(desenha_linha) {
                if(x == left_byte)  data_to_send |= (0x80 >> (roadLeft[y] % 8));
                if(x == right_byte) data_to_send |= (0x80 >> ((roadLeft[y] + ROAD_WIDTH) % 8));
            }
            
            if(y >= carY && y < (carY + 8)) {
                spriteY = y - carY;
                pos_pixel_objeto = roadLeft[y] + 3 + (faixa_atual * 11);
                
                buffer_shift = (unsigned int)SPRITE_JOGADOR[spriteY] << 8;
                buffer_shift = buffer_shift >> (pos_pixel_objeto % 8);
                
                if(x == (pos_pixel_objeto / 8))     data_to_send |= (unsigned char)(buffer_shift >> 8);
                if(x == ((pos_pixel_objeto / 8) + 1)) data_to_send |= (unsigned char)(buffer_shift & 0xFF);
            }
            
            for(i = 0; i < MAX_OBSTACLES; i++) {
                if(obstacleFaixa[i] <= 2) {
                    if(y >= obstacleY[i] && y < (obstacleY[i] + 8)) {
                        spriteY = y - obstacleY[i];
                        pos_pixel_objeto = roadLeft[y] + 3 + (obstacleFaixa[i] * 11);
                        
                        buffer_shift = (unsigned int)SPRITE_INIMIGO[spriteY] << 8;
                        buffer_shift = buffer_shift >> (pos_pixel_objeto % 8);
                        
                        if(x == (pos_pixel_objeto / 8))     data_to_send |= (unsigned char)(buffer_shift >> 8);
                        if(x == ((pos_pixel_objeto / 8) + 1)) data_to_send |= (unsigned char)(buffer_shift & 0xFF);
                    }
                }
            }

            if(modo_noite && (y >= 38) && (y < carY)) {
                unsigned char abertura = (carY - y) / 2;
                unsigned char pos_carro_lanterna = roadLeft[y] + 3 + (faixa_atual * 11);
                x_f_esq = pos_carro_lanterna - abertura;
                x_f_dir = pos_carro_lanterna + 6 + abertura;
                
                if(((x * 8) + 7 >= x_f_esq) && ((x * 8) <= x_f_dir)) {
                    mask = 0;
                    for(bit_i = 0; bit_i < 8; bit_i++) {
                        unsigned char px = (x * 8) + bit_i;
                        if((px >= x_f_esq) && (px <= x_f_dir))  mask |= (0x80 >> bit_i);
                    }
                    data_to_send |= mask;
                }
            }

            if(y >= 1 && y < 9 && x < 4) {
                data_to_send |= FONTE_PERFEITA[digitos[x]][y - 1];
            }
            
            GLCD_Data(data_to_send);
        }
    }
}

void Delay_Game() {
    unsigned char t;
    for(t = 0; t < jogo_velocidade; t++) {
        if(gameOver) return; 
        Read_Buttons();        
        game_delay_ms(10); 
    }
}

void Tela_Bateu() {
    unsigned char y, x;
    for(y = 0; y < 64; y++) {
        GLCD_SetAddress(0, y);
        for(x = 0; x < 16; x++) GLCD_Data(0x00);
    }
    game_delay_ms(15);

    for(y = 0; y < 64; y++) {
        GLCD_SetAddress(0, y);
        for(x = 0; x < 16; x++) {
            unsigned char byte_texto = 0x00;
            if(y >= 28 && y < 36 && x >= 5 && x <= 9) {
                byte_texto = TEXTO_BATEU[x - 5][y - 28];
            }
            GLCD_Data(byte_texto);
        }
    }
}

void Game_Update() {
    if(gameOver) return;

    Update_Track();
    Move_Obstacles();
    Check_Collision();

    if(gameOver) {
        Tela_Bateu(); 
        game_delay_ms(800); 
        
        while(Any_Button_Pressed() == 1) { _nop_(); }
        while(Any_Button_Pressed() == 0) { _nop_(); }
        
        GLCD_Clear(); 
        game_delay_ms(15);
        return; 
    }

    Draw_Game(); 
    Delay_Game(); 
}