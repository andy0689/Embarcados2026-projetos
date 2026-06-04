EN equ P1.2
      RS equ P1.3

      org 0
      clr RS
      
main:
      mov R6, #0            ; Inicializa contador em 0
      lcall initDisplay     
      lcall entryModeSet    
      lcall displayOnOff    
      lcall clearDisplay    

loop:
      ; --- VERIFICA A TRAVA ---
      cjne R6, #12, continuar ; Se o contador chegou em 12, trava
      sjmp trava              

continuar:
      lcall scanKey         ; Espera tecla
      
      setb RS               
      mov A, R7             
      lcall sendCharacter   
      
      inc R6                ; Soma 1 ao contador
      sjmp loop             

trava:
      sjmp trava            ; Fica parado aqui quando atingir o limite

; --- INICIALIZAÇÃO (LINHA POR LINHA) ---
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

; --- VARREDURA ---
scanKey:
      clr P0.3
      lcall Icode0
      setb P0.3
      jb F0, done
      
      clr P0.2
      lcall Icode1
      setb P0.2
      jb F0, done
      
      clr P0.1
      lcall Icode2
      setb P0.1
      jb F0, done
      
      clr P0.0
      lcall Icode3
      setb P0.0
      jb F0, done
      sjmp scanKey
done:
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

; --- TECLAS ---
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

; --- ENVIO (4-BITS) ---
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
d_loop:
      mov R1, #250
      djnz R1, $
      djnz R0, d_loop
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
      mov R1, #250
L1_D: mov R2, #250
L2_D: djnz R2, L2_D
      djnz R1, L1_D
      ret	

END
