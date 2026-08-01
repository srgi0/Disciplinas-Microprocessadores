VARIAVEIS UDATA_ACS 0	    ; Adiciona, a partir do endereço 0 da memória, uma
;variável 'a' de 8bits e uma 'contagem' também de 8bits após o endereço de 'a'.
  a RES 1
  contagem RES 1	    ; Variável para a contagem dos bits de valor 1 da
;variável 'a'.
RES_VECT  CODE    0x0000    ; Processor reset vector.
    GOTO    START	    ; Leva o PC para o START (linha 10).
MAIN_PROG CODE		    ; Let linker place main program.
START
    BTFSC a,0		    ; Testa o bit 0 da variável 'a' e pula o próximo 
;comando caso o mesmo seja 0.
    incf contagem,f	    ; Incrementa em 1 o valor presente na variável 
;'contagem' e coloca esse valor na própria variável.
    BTFSC a,1		    ; Testa o bit 1 da variável 'a' e pula o próximo
;comando caso o mesmo seja 0.
    incf contagem,f	    ; Incrementa em 1 o valor presente na variável
;'contagem' e coloca esse valor na própria variável.
    BTFSC a,2		    ; Testa o bit 2 da variável 'a' e pula o próximo
;comando caso o mesmo seja 0.
    incf contagem,f	    ; Incrementa em 1 o valor presente na variável
;'contagem' e coloca esse valor na própria variável.
    BTFSC a,3		    ; Testa o bit 3 da variável 'a' e pula o próximo
;comando caso o mesmo seja 0.
    incf contagem,f	    ; Incrementa em 1 o valor presente na variável
;'contagem' e coloca esse valor na própria variável.
    BTFSC a,4		    ; Testa o bit 4 da variável 'a' e pula o próximo
;comando caso o mesmo seja 0.
    incf contagem,f	    ; Incrementa em 1 o valor presente na variável
;'contagem' e coloca esse valor na própria variável.
    BTFSC a,5		    ; Testa o bit 5 da variável 'a' e pula o próximo 
;comando caso o mesmo seja 0.
    incf contagem,f	    ; Incrementa em 1 o valor presente na variável
;'contagem' e coloca esse valor na própria variável.
    BTFSC a,6		    ; Testa o bit 6 da variável 'a' e pula o próximo
;comando caso o mesmo seja 0.
    incf contagem,f	    ; Incrementa em 1 o valor presente na variável
;'contagem' e coloca esse valor na própria variável.
    BTFSC a,7		    ; Testa o bit 7 da variável 'a' e pula o próximo
;comando caso o mesmo seja 0.
    incf contagem,f	    ; Incrementa em 1 o valor presente na variável
;'contagem' e coloca esse valor na própria variável.
    GOTO $		    ; Loop infinito.
; Os valor da variável a (entrada) fica de acordo com os parâmetros da
;especificação da finalidade do código.
    END