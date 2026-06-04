#include <reg51.h>
#include <stdlib.h>
#include <intrins.h>

// --- Hardware ---
#define DATA P3
sbit RS  = P2^0; sbit RW  = P2^1; sbit EN  = P2^2;
sbit PSB = P2^3; sbit RST = P2^5;
sbit BTN_PULA = P0^3; sbit BTN_ABAIXA = P0^2; sbit COL_COMUM = P0^6;

// --- Variáveis ---
unsigned int score = 0;
unsigned char dino_y = 7, dino_y_ant = 7;
unsigned char obs_x = 7, obs_tipo = 0;
unsigned char v_delay = 18; 
unsigned char clima_atual = 0; 

// CONTADORES PARA TOLERÂNCIA
unsigned char tempo_pula = 0;
unsigned char tempo_abaixa = 0;
#define LIMITE_TOLERANCIA 5 

// Sprites
code unsigned char b_dino[8]    = {0x07, 0x05, 0x07, 0x1F, 0x17, 0x16, 0x0A, 0x0A};
code unsigned char b_cacto[8]   = {0x04, 0x15, 0x15, 0x15, 0x1F, 0x04, 0x04, 0x04};
code unsigned char b_passaro[8] = {0x00, 0x00, 0xC3, 0x66, 0x3C, 0x18, 0x00, 0x00};
code unsigned char num[10][8]   = {{0x3E,0x41,0x41,0x41,0x3E,0x00,0x00,0x00},{0x08,0x18,0x28,0x08,0x08,0x00,0x00,0x00},{0x3E,0x01,0x3E,0x20,0x3E,0x00,0x00,0x00},{0x3E,0x01,0x3E,0x01,0x3E,0x00,0x00,0x00},{0x22,0x22,0x3E,0x02,0x02,0x00,0x00,0x00},{0x3E,0x20,0x3E,0x01,0x3E,0x00,0x00,0x00},{0x3E,0x20,0x3E,0x32,0x3E,0x00,0x00,0x00},{0x3E,0x02,0x04,0x08,0x10,0x00,0x00,0x00},{0x3E,0x49,0x49,0x49,0x3E,0x00,0x00,0x00},{0x3E,0x22,0x3E,0x02,0x3E,0x00,0x00,0x00}};

void delay_ms(unsigned int ms) {
    unsigned int i, j;
    for(i=0; i<ms; i++) for(j=0; j<120; j++);
}

void lcd_cmd(unsigned char c) { RS = 0; RW = 0; DATA = c; EN = 1; _nop_(); EN = 0; delay_ms(3); }
void lcd_dat(unsigned char d) { RS = 1; RW = 0; DATA = d; EN = 1; _nop_(); EN = 0; delay_ms(1); }

void set_pos(unsigned char x, unsigned char y) {
    if(y < 32) { lcd_cmd(0x80 | y); lcd_cmd(0x80 | x); }
    else       { lcd_cmd(0x80 | (y-32)); lcd_cmd(0x88 | x); }
}

void faxina_geral() {
    unsigned char i, j;
    lcd_cmd(0x34); 
    for(i=0; i<32; i++) {
        lcd_cmd(0x80 | i); lcd_cmd(0x80);
        for(j=0; j<32; j++) { lcd_dat(0x00); }
    }
    lcd_cmd(0x36); 
}

void desenhar_chao() {
    unsigned char t;
    for(t=0; t<8; t++) { set_pos(t, 63); lcd_dat(0xFF); lcd_dat(0xFF); }
}

void desenhar_noite() {
    unsigned char i;
    for(i=0; i<40; i++) {
        set_pos(i % 6, (i * 17) % 60); 
        lcd_dat(0x01); lcd_dat(0x00);
    }
}

// Limpa de forma cirúrgica os elementos da noite sem dar flash ou piscar a tela
void limpar_noite() {
    unsigned char i;
    for(i=0; i<40; i++) {
        set_pos(i % 6, (i * 17) % 60); 
        lcd_dat(0x00); lcd_dat(0x00);
    }
}

void atualizar_score() {
    unsigned char i, c, d, u;
    c = (score/100)%10; d = (score/10)%10; u = score%10;
    for(i=0; i<8; i++) {
        set_pos(6, i); lcd_dat(0x00); lcd_dat(num[c][i]);
        set_pos(7, i); lcd_dat(num[d][i]); lcd_dat(num[u][i]);
    }
}

void draw_obj(unsigned char x, unsigned char y_bloco, unsigned char code *fig, bit apagar) {
    unsigned char i, d;
    for(i=0; i<8; i++) {
        set_pos(x, (y_bloco * 8) + i);
        if(apagar) {
            d = ((y_bloco * 8) + i == 63) ? 0xFF : 0x00;
            lcd_dat(d); lcd_dat(d);
        } else {
            d = fig[i];
            if((y_bloco * 8) + i == 63) d |= 0xFF;
            lcd_dat(d); lcd_dat(0x00);
        }
    }
}

void main() {
    unsigned char t, fase, k;
    PSB = 1; RST = 0; delay_ms(50); RST = 1; delay_ms(50);
    
    // Inicializa a tela em modo texto base
    lcd_cmd(0x30); lcd_cmd(0x0C); lcd_cmd(0x01); delay_ms(20);
    
    // --- LIMPEZA DE MEMÓRIA COMPLETA DE ANTECEDÊNCIA ---
    lcd_cmd(0x36);      // Garante que o modo gráfico está ligado
    delay_ms(10);
    faxina_geral();     // Apaga todos os resíduos de jogos anteriores da GDRAM
    delay_ms(10);
    
    desenhar_chao();    // Desenha o cenário no display limpo de verdade

    while(1) {
        if (score >= 100) {
            fase = (score / 50) % 2;
            if (fase == 0) {
                if (clima_atual == 0) { desenhar_noite(); clima_atual = 1; }
            } else {
                
                if (clima_atual == 1) { limpar_noite(); clima_atual = 0; }
            }
        }

        if (dino_y != dino_y_ant) { draw_obj(0, dino_y_ant, b_dino, 1); dino_y_ant = dino_y; }
        draw_obj(obs_x, 4, b_passaro, 1);
        draw_obj(obs_x, 7, b_cacto, 1);

        if (obs_x > 0) obs_x--;
        else { 
            obs_x = 7; obs_tipo = rand() % 2; score += 10; 
            if (score % 50 == 0 && v_delay > 4) v_delay -= 1; 
        }

        if (obs_x == 0) {
            if (obs_tipo == 0 && dino_y == 7) goto MORREU;
            if (obs_tipo == 1 && dino_y == 4) goto MORREU;
        }

        draw_obj(0, dino_y, b_dino, 0); 
        if (obs_tipo == 0) draw_obj(obs_x, 7, b_cacto, 0);
        else               draw_obj(obs_x, 4, b_passaro, 0);

        atualizar_score();

        // Estrutura dinâmica para os botões e tempo
        for(t=0; t < v_delay; t++) {
            for(k=0; k<10; k++) {
                P0 = 0xFF; 
                
                BTN_PULA = 0;
                if (COL_COMUM == 0) { 
                    dino_y = 4; 
                    tempo_pula++; 
                    if (tempo_pula > LIMITE_TOLERANCIA) {
                        if (score > 0) score--; 
                        atualizar_score();
                    }
                } else {
                    tempo_pula = 0;
                }
                BTN_PULA = 1;

                BTN_ABAIXA = 0;
                if (COL_COMUM == 0) { 
                    dino_y = 7; 
                    tempo_abaixa++; 
                    if (tempo_abaixa > LIMITE_TOLERANCIA) {
                        if (score > 0) score--; 
                        atualizar_score();
                    }
                } else {
                    tempo_abaixa = 0; 
                }
                BTN_ABAIXA = 1;

                delay_ms(1); 
            }
        }
        continue;

        MORREU:
            lcd_cmd(0x30); delay_ms(20); lcd_cmd(0x01); delay_ms(50);
            lcd_cmd(0x91); lcd_dat('G'); lcd_dat('A'); lcd_dat('M'); lcd_dat('E');
            lcd_dat(' '); lcd_dat('O'); lcd_dat('V'); lcd_dat('E'); lcd_dat('R');
            while(1);
    }
}