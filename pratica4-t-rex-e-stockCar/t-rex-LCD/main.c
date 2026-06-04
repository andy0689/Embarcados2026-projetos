#include <reg51.h>
#include <stdlib.h>
#include <intrins.h>
#include <stdio.h>

// --- Hardware do LCD ---
sbit RS = P1^3;
sbit EN = P1^2;

// --- TECLADO ---
sbit LINHA_PULA    = P0^3; 
sbit LINHA_ABAIXA  = P0^2; 
sbit COLUNA_COMUM  = P0^6; 

// --- Variáveis de Jogo ---
unsigned int score = 0;
unsigned int delay_jogo = 150;
unsigned char dino_estado = 0; 
unsigned char obs_x = 15;
unsigned char obs_tipo = 0;    
char txt_score[6]; 
unsigned int tempo_inatividade = 0;

// Variáveis de controle
bit flag_pula = 0;
bit flag_abaixa = 0;
bit algum_botao_pressionado = 0;

// --- Bitmaps ---
unsigned char code figuras[3][8] = {
    {0x07, 0x05, 0x07, 0x1F, 0x17, 0x16, 0x0A, 0x0A}, //Dino normal
    {0x04, 0x05, 0x15, 0x15, 0x17, 0x1C, 0x04, 0x04}, // Cacto (indice 1)
    {0x00, 0x00, 0x00, 0x0E, 0x1F, 0x1F, 0x0A, 0x0A}  
}; // Dino abaixado (indice 2)

// --- Funções do LCD ---
void delay_ms(unsigned int ms) {
    unsigned int i, j;
    for(i=0; i<ms; i++) for(j=0; j<120; j++);
}

void lcd_cmd(unsigned char cmd) {
    P1 = (P1 & 0x0F) | (cmd & 0xF0);
    RS = 0; EN = 1; _nop_(); EN = 0; delay_ms(2);
    P1 = (P1 & 0x0F) | (cmd << 4);
    RS = 0; EN = 1; _nop_(); EN = 0; delay_ms(2);
}

void lcd_data(unsigned char dat) {
    P1 = (P1 & 0x0F) | (dat & 0xF0);
    RS = 1; EN = 1; _nop_(); EN = 0; delay_ms(2);
    P1 = (P1 & 0x0F) | (dat << 4);
    RS = 1; EN = 1; _nop_(); EN = 0; delay_ms(2);
}

void carregar_graficos() {
    unsigned char i, j;
    lcd_cmd(0x40);
    for(i=0; i<3; i++) for(j=0; j<8; j++) lcd_data(figuras[i][j]);
}

void ler_teclado() {
    P0 = 0xFF; 
    algum_botao_pressionado = 0; 

    // Botão Sobe
    LINHA_PULA = 0;
    if (COLUNA_COMUM == 0) {
        algum_botao_pressionado = 1; 
        if (!flag_pula) { 
            dino_estado = 1; 
            flag_pula = 1; 
        }
    } else {
        flag_pula = 0; 
    }
    LINHA_PULA = 1;

    // Botão Desce
    LINHA_ABAIXA = 0;
    if (COLUNA_COMUM == 0) {
        algum_botao_pressionado = 1; 
        if (!flag_abaixa) {
            dino_estado = 2; 
            flag_abaixa = 1;
        }
    } else {
        flag_abaixa = 0;
    }
    LINHA_ABAIXA = 1;
}

void desenhar() {
    unsigned char noite = 0;
    unsigned char k;

    if (score >= 100) {
        noite = !(((score - 100) / 50) % 2); 
    }

    sprintf(txt_score, "%03u", score);
    lcd_cmd(0x80 + 13); 
    for(k=0; k<3; k++) lcd_data(txt_score[k]);

    if (obs_x < 15) {
        lcd_cmd(0x80 + obs_x + 1); lcd_data(noite ? '*' : ' ');
        lcd_cmd(0xC0 + obs_x + 1); lcd_data(noite ? '=' : '.');
    }

    if (dino_estado == 1) { 
        lcd_cmd(0x80); lcd_data(0);
        lcd_cmd(0xC0); lcd_data(noite ? '=' : '.');
    } else if (dino_estado == 2) { 
        lcd_cmd(0xC0); lcd_data(2);
        lcd_cmd(0x80); lcd_data(noite ? '*' : ' ');
    } else { 
        lcd_cmd(0xC0); lcd_data(0);
        lcd_cmd(0x80); lcd_data(noite ? '*' : ' ');
    }

    if (obs_tipo == 0) { 
        lcd_cmd(0xC0 + obs_x); lcd_data(1);
    } else { 
        lcd_cmd(0x80 + obs_x); lcd_data('v');
    }
}

void main() {
    P0 = 0xFF; 
    lcd_cmd(0x02); lcd_cmd(0x28); lcd_cmd(0x0C); lcd_cmd(0x01);
    carregar_graficos();
    
    while(1) {
        ler_teclado();

        // --- LÓGICA DE PENALIDADE  ---
        if (algum_botao_pressionado) {
            // Peso da penalidade por ciclo
            tempo_inatividade++; 
            if (tempo_inatividade >= 5) { // Diminuí o limite para ser mais rápido
                if (score >= 5) score -= 5; 
                tempo_inatividade = 0;      
            }
        } else {
            tempo_inatividade = 0; 
        }

        // Movimentação
        if (obs_x > 0) {
            obs_x--;
        } else {
            lcd_cmd(0x80); lcd_data(' ');
            lcd_cmd(0xC0); lcd_data('.');
            obs_x = 15;
            obs_tipo = rand() % 2;
            score += 10;
            if (score % 50 == 0 && delay_jogo > 30) delay_jogo -= 30; 
        }

        if (obs_x == 0) {
            if (obs_tipo == 0 && dino_estado != 1) goto MORREU;
            if (obs_tipo == 1 && dino_estado != 2) goto MORREU;
        }

        desenhar();
        
        
        delay_ms(delay_jogo);

        continue;

        MORREU:
            lcd_cmd(0x01);
            lcd_cmd(0x80 + 3);
            lcd_data('G'); lcd_data('A'); lcd_data('M'); lcd_data('E');
            lcd_data(' '); lcd_data('O'); lcd_data('V'); lcd_data('E'); lcd_data('R');
            while(1); 
    }
}