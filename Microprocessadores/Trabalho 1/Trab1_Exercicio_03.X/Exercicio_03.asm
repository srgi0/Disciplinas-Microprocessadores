VARIAVEIS UDATA_ACS 0		    ; Anota, a partir do endereço 0 da memória,
;uma variável 'A' de 8bits, uma 'B' de 8bits após o endereço de 'A' e uma 'C' de
;8bits após o endereço de 'B'.
    A RES 1
    B RES 1			    ;   0  0  0  0  A7 A6 A5 A4 (B)
    C RES 1			    ; +
				    ;   0  0  0  0  A3 A2 A1 A0 (A)
				    ;  ------------------------
				    ;  C7 C6 C5 C4  C3 C2 C1 C0
				    
RES_VECT  CODE    0x0000            ; processor reset vector
    GOTO    START                   ; go to beginning of program
MAIN_PROG CODE                      ; let linker place main program
START
; Considerando que sempre a variável C vai começar o programa valendo 0.
    BTFSC A,7		; Testa se o bit 7 da variável A é 0, caso sim, pula a
;próxima instrução.
    BSF B,3		; Seta o bit 3 da variável B para 1.
    BTFSC A,6		; Testa se o bit 6 da variável A é 0, caso sim, pula a 
;próxima instrução.
    BSF B,2		; Seta o bit 2 da variável B para 1.
    BTFSC A,5		; Testa se o bit 5 da variável A é 0, caso sim, pula a
;próxima instrução.
    BSF B,1		; Seta o bit 1 da variável B para 1.
    BTFSC A,4		; Testa se o bit 4 da variável A é 0, caso sim, pula a
;próxima instrução.
    BSF B,0		; Seta o bit 0 da variável B para 1.
    
    BCF A,7		; Seta o bit 7 da variável A para 0.
    BCF A,6		; Seta o bit 6 da variável A para 0.
    BCF A,5		; Seta o bit 5 da variável A para 0.
    BCF A,4		; Seta o bit 4 da variável A para 0.

    MOVF A,W	; Copia o valor presente na variável 'A' para o registrador W.
    ADDWF B,W	; Soma o valor presente na variável 'B' com o valor presente no
;registrador W e coloca o resultado no registrador W.
    MOVWF C	; Copia o valor presente no registrador W para a variável 'C'.
 
    GOTO $                          ; loop forever
; Os valores das variáveis A e B (entradas) ficam de acordo com os parâmetros da
;especificação da finalidade do código.
END