;userlib.asm - Nana and Justin - Project D
 .global _syscall

_syscall:
 push bp
 mov bp,sp
 mov ax,[bp+4]
 mov bx,[bp+6]
 mov cx,[bp+8]
 mov dx,[bp+10]
 int #0x21
 pop bp
 ret

;void enableInterrupts()
;call at the beginning of programs. allows timer preemption
	.global _enableInterrupts
_enableInterrupts:
	sti
	ret
