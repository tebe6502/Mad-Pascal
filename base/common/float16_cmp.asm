
// ----------------------------------------------------------------
// changes: 2022-12-17 ; 2023-10-08 ; 2026-12-30
// ----------------------------------------------------------------

.proc	@F16_EQ				; FUNCTION

A	= :EAX
B	= :EAX+2

	lda A
	cmp #1		; C = 1, gdy młodszy bajt <> 0
	lda A+1
	and #$7F	; nie zmienia C
	adc #$83	; C = 1, gdy (a and $7fff) > $7c00
	bcs _false

	lda B
	cmp #1
	lda B+1
	and #$7F
	adc #$83
	bcs _false

/*
	lda A+1
_
	and #$7F
	cmp #$7C
	bne @+

	lda A
;	cmp #$00
	bne l_1005x
@
	seq
	bcs l_1005x

	lda B+1
	and #$7F
	cmp #$7C
	bne @+
	lda B
;	cmp #$00
	bne l_1005x
	beq l_1005
@
	bcc l_1005
	beq l_1005
l_1005x
*/

	lda A
	ora B
	bne l_1026
	lda A+1
	ora B+1
	and #$7F
	beq _true

l_1026
	lda A+1
	cmp B+1
	bne _false
	lda A
	cmp B
	bne _false
_true
	lda #1
	rts				; exit

_false
	lda #$00
	rts				; exit
.endp


// ----------------------------------------------------------------
// changes: 2022-12-17 ; 2023-03-08
// ----------------------------------------------------------------


.proc	@F16_GT				; FUNCTION

A	= :EAX
B	= :EAX+2

	lda A+1
_
	ora B+1
	and #$7F
	bne l_0F34

	lda A
	ora B
	bne l_0F34

	lda #$01
	rts				; exit

l_0F34

	lda A
	cmp #1		; C = 1, gdy młodszy bajt <> 0
	lda A+1
	and #$7F	; nie zmienia C
	adc #$83	; C = 1, gdy (a and $7fff) > $7c00
	bcs _false

	lda B
	cmp #1
	lda B+1
	and #$7F
	adc #$83
	bcs _false

/*
	lda A+1
	and #$7F
	cmp #$7C
	bne @+
	lda A
;	cmp #$00
	bne l_0F5Fx
@
	seq
	bcs l_0F5Fx

	lda B+1
	and #$7F
	cmp #$7C
	bne @+
	lda B
;	cmp #$00
	bne l_0F5Fx
	beq l_0F5F
@
	bcc l_0F5F
	beq l_0F5F
l_0F5Fx
*/

l_0F5F

	lda A+1
	bmi l_0F7B

	lda B+1
	bpl l_0F91

	lda #$01
	rts				; exit

l_0F91
;	lda B+1
	cmp A+1
	bne @+
	lda B
	cmp A
@
	bcs _false

	lda #1
	rts				; exit

l_0F7B
	ldy B+1
	bmi l_0FC2

_false
	lda #$00
	rts				; exit

l_0FC2
;	lda A+1
	and #$7F
	sta B+1

;	lda B+1
	tya
	and #$7F

	cmp B+1
	bne @+
	lda A
	cmp B
@
	bcs _false

	lda #1
	rts				; exit
.endp


// ----------------------------------------------------------------
// changes: 2022-12-17
// ----------------------------------------------------------------


.proc	@F16_GTE			; FUNCTION

A	= :EAX
B	= :EAX+2

	lda A+1
_
	ora B+1
	and #$7F
	bne l_0E6D

	lda A
	ora B
	bne l_0E6D

	lda #$01
	rts				; exit

_false
	lda #$00
	rts				; exit

l_0E6D

	lda A
	cmp #1		; C = 1, gdy młodszy bajt <> 0
	lda A+1
	and #$7F	; nie zmienia C
	adc #$83	; C = 1, gdy (a and $7fff) > $7c00
	bcs _false

	lda B
	cmp #1
	lda B+1
	and #$7F
	adc #$83
	bcs _false

/*
	lda A+1
	and #$7F
	cmp #$7C
	bne @+

	lda A
;	cmp #$00
	bne l_0E98x
@
	seq
	bcs l_0E98x

	lda B+1
	and #$7F
	cmp #$7C
	bne @+
	lda B
;	cmp #$00
	bne l_0E98x
	beq l_0E98
@
	bcc l_0E98
	beq l_0E98
*/


l_0E98
	lda A+1
	bmi l_0EB4

	lda B+1
	bpl l_0ECA
	
	lda #$01
	rts				; exit
l_0ECA

	lda A+1
	cmp B+1
	bne @+
	lda A
	cmp B
@
	lda #$00
	rol @

	rts				; exit

l_0EB4
	ldy B+1
	bmi l_0EFB
	
	lda #$00
	rts				; exit
l_0EFB

;	lda A+1
	and #$7F
	sta B+1

;	lda B+1
	tya
	and #$7F

	cmp B+1
	bne @+
	lda B
	cmp A
@
	lda #$00
	rol @

	rts				; exit
.endp
