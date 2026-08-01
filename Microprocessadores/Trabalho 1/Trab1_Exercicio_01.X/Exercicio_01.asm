VARIAVEIS UDATA_ACS 0		 ; Adiciona, a partir do endereço 0 da memória, 
;uma variável de 8 bits A, logo na próxima  posição de memória,
; uma variável de 8 bits a e assim sucessivamente até a variável c.
  A RES 1			    ;  AAAA AAAA  aaaa aaaa
  a RES 1			    ; +
  B RES 1			    ;  BBBB BBBB  bbbb bbbb
  b RES 1			    ; ---------------------
  C RES 1			    ;  CCCC CCCC  cccc cccc
  c RES 1

RES_VECT  CODE    0x0000            ; processor reset vector
    GOTO    START                   ; Leva o PC para o START (linha 9).

MAIN_PROG CODE                      ; let linker place main program

START
    MOVF a,w	; Copia o valor da variável 'a' para o registrador (W).
    ADDWF b,w	; Soma o valor da variável 'b' com o valor do registrador (W) e 
;coloca o resultado no registrador (W).
    MOVWF c	; Copia o valor do registrador 'W' para a variável 'c'.
    
    MOVF A,w	; Copia o valor da variável 'A' para o registrador (W).
    ADDWF B,w	; Soma o valor da variável 'B' com o valor do registrador (W) e 
;coloca o resultado no registrador (W).
    MOVWF C	; Copia o valor do registrador 'W' para a variável 'C'.
    
    GOTO $                          ; loop forever
 
; Os valores das variáveis A, a, B e b (entradas) ficam de acordo com os
;parâmetros da especificação da finalidade do código.    
    END