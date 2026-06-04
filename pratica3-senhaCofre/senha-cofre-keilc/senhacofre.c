#include <reg51.h>

// Definição dos pinos conforme hardware
sbit EN = P1^2;
sbit RS = P1^3;

// Pinos de dados (P1.4 a P1.7 no modo 4 bits)
#define LCD_DATA P1 

// Teclado nas linhas P0.0-P0.3 e colunas P0.4-P0.6
sbit L0 = P0^3;
sbit L1 = P0^2;
sbit L2 = P0^1;
sbit L3 = P0^0;

sbit C0 = P0^6;
sbit C1 = P0^5;
sbit C2 = P0^4;

// Variáveis globais
char senha_correta[] = "1234";
char senha_digitada[4];

// --- Funções de Atraso ---
void delay(unsigned int t) {
    while(t--);
}

void longerDelay(unsigned int t) {
    unsigned int i, j;
    for(i=0; i<t; i++)
        for(j=0; j<125; j++);
}

// --- Funções do LCD ---
void clock() {
    EN = 1;
    delay(10); // Pequeno pulso de estabilização
    EN = 0;
}

void sendNibble(unsigned char n) {
    // Mantém os pinos baixos de P1 e envia o nibble alto para P1.4-P1.7
    LCD_DATA = (LCD_DATA & 0x0F) | (n & 0xF0);
    clock();
}

void sendByte(unsigned char valor, bit modo) {
    RS = modo; // 0 para comando, 1 para dado
    sendNibble(valor);      // Envia os 4 bits altos (nibble superior)
    sendNibble(valor << 4); // Envia os 4 bits baixos (nibble inferior)
    delay(100);
}

void initLCD() {
    longerDelay(50); // Aguarda o LCD ligar totalmente
    RS = 0;
    
    // Sequência de inicialização para modo 4 bits
    sendNibble(0x30); 
    longerDelay(5);
    sendNibble(0x30);
    delay(200);
    sendNibble(0x30);
    
    sendNibble(0x20);      // Define modo 4 bits
    sendByte(0x28, 0);     // 4 bits, 2 linhas, fonte 5x7
    sendByte(0x0C, 0);     // Display ON, Cursor OFF
    sendByte(0x06, 0);     // Incremento automático do cursor
    sendByte(0x01, 0);     // Clear Display
    longerDelay(15);       // Delay crucial após limpeza
}

void escreverTexto(char *str) {
    while(*str) {
        sendByte(*str++, 1);
    }
}

// --- Varredura do Teclado ---
char scanKey() {
    char teclas[4][3] = { {'1','2','3'}, {'4','5','6'}, {'7','8','9'}, {'*','0','#'} };
    int i;
    while(1) {
        for(i=0; i<4; i++) {
            P0 = 0xFF; // Reseta a porta
            // Ativa uma linha por vez (Lógica invertida/Pull-up)
            if(i==0) L0=0; else if(i==1) L1=0; else if(i==2) L2=0; else L3=0;
            
            // Verifica se alguma coluna foi aterrada
            if(C0 == 0) { longerDelay(20); while(C0==0); return teclas[i][0]; }
            if(C1 == 0) { longerDelay(20); while(C1==0); return teclas[i][1]; }
            if(C2 == 0) { longerDelay(20); while(C2==0); return teclas[i][2]; }
        }
    }
}

// --- Programa Principal ---
void main() {
    int i, erro;
    
    initLCD();
    
    while(1) {
        sendByte(0x01, 0);    // Comando para limpar o display
        longerDelay(20);      // Aumentado para 20 para garantir o primeiro caractere
        
        //Frase personalizada para a versão em C ---
        escreverTexto("Digite a senha:"); 
        
        sendByte(0xC0, 0);    // Posiciona o cursor na segunda linha (0x80 + 0x40)
        
        // Coleta os 4 dígitos
        for(i=0; i<4; i++) {
            senha_digitada[i] = scanKey();
            sendByte('*', 1); // Feedback visual de segurança
        }
        
        longerDelay(100);     // Pequena pausa antes de mostrar o resultado
        sendByte(0x01, 0);    // Limpa a tela para a mensagem final
        longerDelay(20);      // Delay vital para o "A" de Access não sumir
        
        // Lógica de comparação de strings
        erro = 0;
        for(i=0; i<4; i++) {
            if(senha_digitada[i] != senha_correta[i]) {
                erro = 1;
                break;
            }
        }
        
        // Exibição do resultado da validação
        if(erro == 0) {
            escreverTexto("Access Granted");
        } else {
            escreverTexto("Access Denied");
        }
        
        longerDelay(3000); // Exibe o resultado por 3 segundos antes de reiniciar
    }
}