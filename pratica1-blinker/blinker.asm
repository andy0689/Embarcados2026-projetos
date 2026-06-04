ORG 0000H ; Endereco de inicializacao do vetor de reset
MAIN:
    MOV P1, #00H    ; Forca o nivel logico baixo  no Port 1 (Acende os Leds)
    ACALL DELAY     ; Invoca a sub-rotina de atraso  de tempo
    MOV P1, #0FFH   ; Forca o nivel logico alto no Port 1 (Apaga os LEDs)
    ACALL DELAY     ; Invoca a sub-rotina de atraso de tempo
    SJMP MAIN       ; Desvio incondicional para reiniciar o ciclo de piscagem

;--- Sub-rotina de Atraso Temporal (Delay) ---
DELAY:
    MOV R0, #255 ; Carrega o registrador de 1a o externo
DL1:MOV R1, #255 ; Carrega o registrador de 1a o interno
DL2:DJNZ R1, DL2 ; Decrementa R1 e salta para DL2 ate que R1 = 0
    DJNZ R0, DL1 ; Decrementa R0 e salta para DL1 ate que R0 = 0
    RET			 ; Retorna para a instrucao subsequente ao acall
END              ; Diretiva de finalizacao de compilacao
