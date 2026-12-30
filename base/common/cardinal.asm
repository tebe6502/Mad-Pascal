
/*
	imulCARD
	@imulECX
	@CARDINAL.DIV
	@CARDINAL.MOD
*/

;
; changes: 2023-04-22 ; 2026-12-30
;

;---------------------------------------------------------------------------

.proc	imulCARD

	jsr @iniEAX_ECX_CARD

	jmp @imulECX
.endp


;---------------------------------------------------------------------------
; *** MUL32: 32-bit multiply
; EAX * ECX -> ZTMP8-ZTMP11
.proc	@imulECX

	lda #0
	sta :ZTMP10
	sta :ZTMP9
	sta :ZTMP8

	ldy #32
MUL320	lsr :ZTMP10
	ror :ZTMP9
	ror :ZTMP8
	ror @
	ror :eax+3
	ror :eax+2
	ror :eax+1
	ror :eax
	bcc MUL321
	clc
	adc :ecx
	pha
	lda :ecx+1
	adc :ZTMP8
	sta :ZTMP8
	lda :ecx+2
	adc :ZTMP9
	sta :ZTMP9
	lda :ecx+3
	adc :ZTMP10
	sta :ZTMP10
	pla
MUL321	dey
       	bpl MUL320

	rts
.endp


;---------------------------------------------------------------------------
; *** UDIV32: 32-bit unsigned division
; input: dividend at ZTMP0-ZTMP3
;        divisor at ZTMP4-ZTMP7
; output: result at ZTMP0-ZTMP3
;         remainder at ZTMP8-ZTMP11
; X,Y preserved


.proc	@CARDINAL

DIV	.local
A	= :EAX
B	= :ECX
	.endl

MOD	.local
A	= :EAX
B	= :ECX

RESULT	= :EAX+4
	.endl

	mva :ecx ecx0
	sta ecx0_
	mva :ecx+1 ecx1
	sta ecx1_
	mva :ecx+2 ecx2
	sta ecx2_
	mva :ecx+3 ecx3

	LDA #0
	sta :eax+4
	sta :eax+5
	sta :eax+6
	sta :eax+7

	LDY #32
	jmp UDIV321
	
UDIV320	DEY
	BEQ stop
UDIV321
	ASL :eax
	ROL :eax+1
	ROL :eax+2
	ROL :eax+3
	ROL :eax+4
	ROL :eax+5
	ROL :eax+6
	ROL :eax+7
			;do a subtraction
	LDA :eax+4
	CMP ecx0: #0
	LDA :eax+5
	SBC ecx1: #0
	LDA :eax+6
	SBC ecx2: #0
	LDA :eax+7
	SBC ecx3: #0
	BCC UDIV320
 			;overflow, do the subtraction again, this time store the result
	STA :eax+7	;we have the high byte already

	LDA :eax+4
	SBC ecx0_: #0	;byte 0
	STA :eax+4
	LDA :eax+5
	SBC ecx1_: #0
	STA :eax+5	;byte 1
	LDA :eax+6
	SBC ecx2_: #0
	STA :eax+6	;byte 2

	INC :eax	;set result bit

	DEY
	BEQ stop

	JMP UDIV321
stop
	rts
.endp



/*
.proc	@CARDINAL		; Claude Sonnet 5.6

DIV	.local
A	= :EAX
B	= :ECX
	.endl

MOD	.local
A	= :EAX
B	= :ECX

RESULT	= :EAX+4
	.endl

.macro	div8			; dzielnik 8-bit, reszta w A
	ldy #8
loop
	asl :1
	rol @
	bcs sub
	cmp :ecx
	bcc next
sub
	sbc :ecx
	inc :1
next
	dey
	bne loop
.endm

.macro	div32			; pełny dzielnik, A = :eax+4
	ldy #8
loop
	asl :1
	rol @
	sta :eax+4
	rol :eax+5
	rol :eax+6
	rol :eax+7
	cmp :ecx
	lda :eax+5
	sbc :ecx+1
	lda :eax+6
	sbc :ecx+2
	lda :eax+7
	sbc :ecx+3
	bcc next

	sta :eax+7
	lda :eax+4
	sbc :ecx
	sta :eax+4
	lda :eax+5
	sbc :ecx+1
	sta :eax+5
	lda :eax+6
	sbc :ecx+2
	sta :eax+6
	inc :1
next
	lda :eax+4
	dey
	bne loop
.endm

	lda #0
	sta :eax+4
	sta :eax+5
	sta :eax+6
	sta :eax+7

	lda :ecx+1
	ora :ecx+2
	ora :ecx+3
	jne big

	ldy :eax+3		; A = 0
	jne s3
	ldy :eax+2
	jne s2
	ldy :eax+1
	jne s1
	jmp s0
s3	div8 :eax+3
s2	div8 :eax+2
s1	div8 :eax+1
s0	div8 :eax
	sta :eax+4
	rts

big				; A <> 0
	lda #0
	ldy :eax+3
	jne b3
	ldy :eax+2
	jne b2
	ldy :eax+1
	jne b1
	jmp b0
b3	div32 :eax+3
b2	div32 :eax+2
b1	div32 :eax+1
b0	div32 :eax
	rts
.endp
*/


/*
;---------------------------------------------------------------------------
; Ullrich von Bassewitz, 2009-11-04
;
; CC65 runtime: 32by16 => 16 unsigned division
;
;---------------------------------------------------------------------------
; 32by16 division. Divide ptr1:ptr2 by ptr3. Result is in ptr1, remainder
; in sreg.
;
;   lhs         rhs           result      result also in    remainder
; -----------------------------------------------------------------------
;   ptr1:ptr2   ptr3          ax          ptr1              sreg
;

.proc	@idivEAX_CX

MOD

ptr1	= :eax
ptr2	= :eax+2
ptr3	= :ecx
sreg	= :ztmp

	LDA #0
	STA sreg
	STA sreg+1
	STA sreg+2
	STA sreg+3
	brk
        ldy     #32

L0:     asl     ptr1
        rol     ptr1+1
        rol     ptr2
        rol     ptr2+1
        rol     @
        rol     sreg+1

        sta	sreg
        cmp     ptr3
        lda     sreg+1
        sbc     ptr3+1
        bcc     L1

        sta     sreg+1
        lda	sreg
        sbc     ptr3
        sta	sreg
        inc     ptr1

L1:     lda	sreg
        dey
        bne     L0

        rts
.endp
*/
