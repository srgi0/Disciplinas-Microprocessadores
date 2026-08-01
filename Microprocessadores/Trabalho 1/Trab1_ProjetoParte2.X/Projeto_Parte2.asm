; N = 6
#include "p18f4550.inc"	  ; Inclui na leitura do programa as configurações de
;programação do PIC18F4550.
i equ 0x00		  ; Declara variável de 8 bits na proxição de memória 0.
CONFIG  FOSC = XT_XT          ; Oscillator Selection bits (XT oscillator) 
CONFIG  WDT = OFF             ; Watchdog desabilitado
CONFIG  LVP = OFF             ; Single-Supply ICSP disabled
RES_VECT  CODE    0x0000            ; processor reset vector
    GOTO    START                   ; go to beginning of program
; TODO ADD INTERRUPTS HERE IF USED
MAIN_PROG CODE                      ; let linker place main program
START
    movlw b'00011111'		   ; Coloca o número binário 00001111 no
;acumulador W.
    movwf TRISD			    ; Copia o valor que está no acumulador W
;para a variável TRISD, que controla o sentido das portas D, entrada ou saída 
;(0 para saída e 1 para entrada). 
LOOP
    movlw b'10000000'
    movwf PORTD
;bsf PORTD,7			    ; Seta o valor da porta 7 de D.
;bcf PORTD,6			    ; Reseta o valor da porta 6 de D.
;bcf PORTD,5			    ; Reseta o valor da porta 6 de D.
    call LOOP2			    ; Vai para o endereço do PC onde está LOOP2, 
;guardando a posição na pilha. 
    movlw b'01000000'
    movwf PORTD
;bcf PORTD,7			    ; Seta o valor da porta 7 de D.
;bsf PORTD,6			    ; Reseta o valor da porta 6 de D.
    call LOOP2			    ; Vai para o endereço do PC onde está LOOP2,
;guardando a posição na pilha.
    movlw b'00100000'
    movwf PORTD
;bcf PORTD,6			    ; Reseta o valor da porta 6 de D.
;bsf PORTD,5			    ; Reseta o valor da porta 6 de D.
    call LOOP2			    ; Vai para o endereço do PC onde está LOOP2,
;guardando a posição na pilha.
;bsf PORTD,7			    ; Seta o valor da porta 7 de D.
;bcf PORTD,5			    ; Reseta o valor da porta 6 de D.
GOTO LOOP			    ; Vai para o endereço do PC onde está LOOP,
;sem guardar a posição na pilha.
LOOP2    
    movlw .100		; 1µs
    movwf i		; 1µs
T700
    nop			; 1µs
    nop			; 1µs
    nop			; 1µs
    nop			; 1µs
    decfsz i		; 1µs
    goto T700		; 2µs
    return		; Retorna para o endereço do PC guardado na pilha.
GOTO $			; loop forever
    END