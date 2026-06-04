EN equ P1.2
      RS equ P1.3

      ; Memória para armazenar os dígitos
      DIGITO1 equ 30h
      DIGITO2 equ 31h
      DIGITO3 equ 32h
      DIGITO4 equ 33h

      org 0
      clr RS
      
main:
      lcall initDisplay     
      lcall entryModeSet    
      lcall displayOnOff    

inicio:
      lcall clearDisplay
      lcall msg_enter_pin   
      lcall goToSecondLine  
      
      ; --- Leitura dos 4 dígitos ---
      lcall scanKey
      mov DIGITO1, R7
      mov A, #'*'           
      lcall escrever_dado
      
      lcall scanKey
      mov DIGITO2, R7
      mov A, #'*'
      lcall escrever_dado

      lcall scanKey
      mov DIGITO3, R7
      mov A, #'*'
      lcall escrever_dado

      lcall scanKey
      mov DIGITO4, R7
      mov A, #'*'
      lcall escrever_dado

      ; --- Validação ---
      lcall validar_senha   
      
      ; --- DELAY DE ESPERA (Para conseguir ler a mensagem) ---
      lcall espera_leitura
      
      sjmp inicio           

; --- LÓGICA DE VALIDAÇÃO ---
validar_senha:
      mov DPTR, #senha_correta
      mov A, #0
      movc A, @A+DPTR
      cjne A, DIGITO1, senha_errada
      mov A, #1
      movc A, @A+DPTR
      cjne A, DIGITO2, senha_errada
      mov A, #2
      movc A, @A+DPTR
      cjne A, DIGITO3, senha_errada
      mov A, #3
      movc A, @A+DPTR
      cjne A, DIGITO4, senha_errada

senha_certa:
      lcall clearDisplay
      mov A, #'A'
      lcall escrever_dado
      mov A, #'c'
      lcall escrever_dado
      mov A, #'c'
      lcall escrever_dado
      mov A, #'e'
      lcall escrever_dado
      mov A, #'s'
      lcall escrever_dado
      mov A, #'s'
      lcall escrever_dado
      mov A, #' '
      lcall escrever_dado
      mov A, #'G'
      lcall escrever_dado
      mov A, #'r'
      lcall escrever_dado
      mov A, #'a'
      lcall escrever_dado
      mov A, #'n'
      lcall escrever_dado
      mov A, #'t'
      lcall escrever_dado
      mov A, #'e'
      lcall escrever_dado
      mov A, #'d'
      lcall escrever_dado
      ret

senha_errada:
      lcall clearDisplay
      mov A, #'A'
      lcall escrever_dado
      mov A, #'c'
      lcall escrever_dado
      mov A, #'c'
      lcall escrever_dado
      mov A, #'e'
      lcall escrever_dado
      mov A, #'s'
      lcall escrever_dado
      mov A, #'s'
      lcall escrever_dado
      mov A, #' '
      lcall escrever_dado
      mov A, #'D'
      lcall escrever_dado
      mov A, #'e'
      lcall escrever_dado
      mov A, #'n'
      lcall escrever_dado
      mov A, #'i'
      lcall escrever_dado
      mov A, #'e'
      lcall escrever_dado
      mov A, #'d'
      lcall escrever_dado
      ret

; --- ROTINA DE ESPERA ---
espera_leitura:
      mov R5, #100
loop_espera:
      lcall longerDelay
      djnz R5, loop_espera
      ret

escrever_dado:
      setb RS
      lcall sendCharacter
      ret

msg_enter_pin:
      clr RS
      mov A, #'E'
      lcall escrever_dado
      mov A, #'n'
      lcall escrever_dado
      mov A, #'t'
      lcall escrever_dado
      mov A, #'e'
      lcall escrever_dado
      mov A, #'r'
      lcall escrever_dado
      mov A, #' '
      lcall escrever_dado
      mov A, #'P'
      lcall escrever_dado
      mov A, #'i'
      lcall escrever_dado
      mov A, #'n'
      lcall escrever_dado
      mov A, #3Ah
      lcall escrever_dado
      ret

senha_correta:
      DB '1', '2', '3', '4'

; =========================================================
; ROTINAS DE HARDWARE (SEM ALTERAÇÕES)
; =========================================================
initDisplay:
      clr P1.7
      clr P1.6
      setb P1.5
      clr P1.4
      lcall clock
      lcall delay
      lcall clock
      setb P1.7
      lcall clock
      lcall delay
      ret

entryModeSet:
      clr P1.7
      clr P1.6
      clr P1.5
      clr P1.4
      lcall clock
      setb P1.6
      setb P1.5
      lcall clock
      lcall delay
      ret

displayOnOff:
      clr P1.7
      clr P1.6
      clr P1.5
      clr P1.4
      lcall clock
      setb P1.7
      setb P1.6
      setb P1.5
      setb P1.4
      lcall clock
      lcall delay
      ret

clearDisplay:
      clr RS
      mov A, #01h
      lcall sendCharacter
      lcall longerDelay
      setb RS
      ret

goToSecondLine:
      clr RS
      mov A, #0C0h
      lcall sendCharacter
      setb RS
      ret

scanKey:
      clr P0.3
      lcall Icode0
      setb P0.3
      jb F0, done_s
      clr P0.2
      lcall Icode1
      setb P0.2
      jb F0, done_s
      clr P0.1
      lcall Icode2
      setb P0.1
      jb F0, done_s
      clr P0.0
      lcall Icode3
      setb P0.0
      jb F0, done_s
      sjmp scanKey
done_s:
      clr F0
      ret

Icode0:
      jnb P0.4, Key3
      jnb P0.5, Key2
      jnb P0.6, Key1
      ret
Icode1:
      jnb P0.4, Key6
      jnb P0.5, Key5
      jnb P0.6, Key4
      ret
Icode2:
      jnb P0.4, Key9
      jnb P0.5, Key8
      jnb P0.6, Key7
      ret
Icode3:
      jnb P0.4, KeyHashtag
      jnb P0.5, Key0
      jnb P0.6, KeyStar
      ret

Key1: jnb P0.6, $
      acall debounce
      mov R7, #'1'
      setb F0
      ret
Key2: jnb P0.5, $
      acall debounce
      mov R7, #'2'
      setb F0
      ret
Key3: jnb P0.4, $
      acall debounce
      mov R7, #'3'
      setb F0
      ret
Key4: jnb P0.6, $
      acall debounce
      mov R7, #'4'
      setb F0
      ret
Key5: jnb P0.5, $
      acall debounce
      mov R7, #'5'
      setb F0
      ret
Key6: jnb P0.4, $
      acall debounce
      mov R7, #'6'
      setb F0
      ret
Key7: jnb P0.6, $
      acall debounce
      mov R7, #'7'
      setb F0
      ret
Key8: jnb P0.5, $
      acall debounce
      mov R7, #'8'
      setb F0
      ret
Key9: jnb P0.4, $
      acall debounce
      mov R7, #'9'
      setb F0
      ret
Key0: jnb P0.5, $
      acall debounce
      mov R7, #'0'
      setb F0
      ret
KeyStar: jnb P0.6, $
      acall debounce
      mov R7, #'*'
      setb F0
      ret
KeyHashtag: jnb P0.4, $
      acall debounce
      mov R7, #'#'
      setb F0
      ret

sendCharacter:
      mov C, ACC.7
      mov P1.7, C
      mov C, ACC.6
      mov P1.6, C
      mov C, ACC.5
      mov P1.5, C
      mov C, ACC.4
      mov P1.4, C
      lcall clock
      mov C, ACC.3
      mov P1.7, C
      mov C, ACC.2
      mov P1.6, C
      mov C, ACC.1
      mov P1.5, C
      mov C, ACC.0
      mov P1.4, C
      lcall clock
      lcall delay
      ret

debounce:
      mov R0, #200  
d_lp: 
      mov R1, #250
      djnz R1, $
      djnz R0, d_lp
      ret

clock:
      setb EN
      clr EN
      ret

delay:
      mov R1, #50
      djnz R1, $
      ret	

longerDelay:
      mov R3, #50
L1:   mov R4, #250
L2:   djnz R4, L2
      djnz R3, L1
      ret	

END