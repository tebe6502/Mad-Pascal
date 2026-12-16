
function opt_CMP_LT_GTEQ(i: integer): Boolean;
var c: cardinal;
begin

    Result := true;

// -----------------------------------------------------------------------------
//				      LT.
//				      GTEQ.
// -----------------------------------------------------------------------------

    if lab_a(i+11) and										//@			; 11

       cmp_im_0(i+4) and									// cmp #$00		; 4

       lda_a(i) and {(lda_stack(i) = false) and}						// lda W+3		; 0	opt_080 | CARDINAL < 0 ; >= 0
       cmp_im_0(i+1) and									// cmp #$00		; 1
       bne(i+2) and										// bne @+		; 2
       lda_a(i+3) and										// lda W+2		; 3
//       cmp_im_0(i+4) and									// cmp #$00		; 4
       bne(i+5) and										// bne @+		; 5
       lda_a(i+6) and										// lda W+1		; 6
       cmp_im_0(i+7) and									// cmp #$00		; 7
       bne(i+8) and										// bne @+		; 8
       lda_a(i+9) and										// lda W		; 9
       cmp(i+10) and										// cmp			; 10
//       lab_a(i+11) and									//@			; 11
       (jcs(i+12) or jcc(i+12)) and								// jcc|jcs l_		; 12
       (SKIP(i+13) = false) then								//~SKIP			; 13
      begin

        if cmp_im_0(i+10) then begin
	listing[i]    := '';
	listing[i+1]  := '';
	listing[i+2]  := '';
	listing[i+3]  := '';
	listing[i+4]  := '';
	listing[i+5]  := '';
	listing[i+6]  := '';
	listing[i+7]  := '';
	listing[i+8]  := '';
	listing[i+9]  := '';
	listing[i+10] := '';
	listing[i+11] := '';

	if jcs(i+12) then
	 listing[i+12] := #9'jmp ' + GetARG(i+12)
	else
	 listing[i+12] := '';

	end else
	 if jcs(i+12) then begin
	  listing[i+1] := '';
	  listing[i+2] := #9'jne ' + GetARG(i+12);

	  listing[i+4] := '';
	  listing[i+5] := #9'jne ' + GetARG(i+12);

	  listing[i+7] := '';
	  listing[i+8] := #9'jne ' + GetARG(i+12);
	 end else begin
	  listing[i+1] := '';

	  listing[i+4] := '';

	  listing[i+7] := '';

	  listing[i+11] := listing[i+12];
	  listing[i+12] := '@';
	 end;

        exit(false);
      end;


    if lab_a(i+5) and										//@			; 5

       cmp_im(i+1) and										// cmp #		; 1

       (SKIP(i-1) = false) and
       lda_a(i) and										// lda W+1		; 0	WHILE WORD <
//       cmp_im(i+1) and									// cmp #		; 1
       bne(i+2) and										// bne @+		; 2
       lda_a(i+3) and										// lda W		; 3
       cmp_im_0(i+4) and									// cmp #$00		; 4
//       lab_a(i+5) and										//@			; 5
       jcc(i+6) and										// jcc l_		; 6
       (SKIP(i+7) = false) then									//~SKIP			; 7
      begin
	c := GetWORD(i+4, i+1);

	if c = 0 then begin
	 listing[i]    := '';
	 listing[i+1]  := '';
	 listing[i+2]  := '';
	end else
	 listing[i+2] := listing[i+6];

	listing[i+3]  := '';
	listing[i+4]  := '';
	listing[i+5]  := '';
	listing[i+6]  := '';

        exit(false);
      end;


    if lab_a(i+8) and										//@			; 8

       cmp_im_0(i+1) and									// cmp #		; 1

       (SKIP(i-1) = false) and
       lda_a(i) and										// lda W+1		; 0	WORD < 128
//       cmp_im_0(i+1) and									// cmp #$00		; 1
       bne(i+2) and										// bne @+		; 2
       lda_a(i+3) and										// lda W		; 3
       cmp_im_80(i+4) and									// cmp #$80		; 4
       lab_a(i+5) and										//@			; 5
       bcc(i+6) and										// bcc @+		; 6
       dey(i+7) then										// dey			; 7
//       lab_a(i+8) then									//@			; 8
      begin
	listing[i+4] := #9'and #$80';
	listing[i+5] := #9'ora ' + GetARG(i);
        listing[i+6] := #9'beq @+';

        listing[i] := '';
        listing[i+1] := '';
        listing[i+2] := '';

	exit(false);
      end;


    if lab_a(i+5) and										//@			; 5

       cmp_im_0(i+1) and									// cmp #$00		; 1

       (SKIP(i-1) = false) and
       lda_val(i) and										// lda W+1		; 0	opt_081 | WORD < 0 ; >= 0
//       cmp_im_0(i+1) and									// cmp #$00		; 1
       bne(i+2) and										// bne @+		; 2
       lda_a(i+3) and										// lda W		; 3
       cmp(i+4) and										// cmp 			; 4
//       lab_a(i+5) and										//@			; 5
       (jcs(i+6) or jcc(i+6)) and								// jcc|jcs l_		; 6
       (SKIP(i+7) = false) then									//~SKIP			; 7
      begin

	if cmp_im_0(i+4) then begin
	 listing[i]    := '';
	 listing[i+1]  := '';
	 listing[i+2]  := '';
	 listing[i+3]  := '';
	 listing[i+4]  := '';
	 listing[i+5]  := '';

	 if jcs(i+6) then
	  listing[i+6] := #9'jmp ' + GetARG(i+6)
	 else
	  listing[i+6] := '';

	end else
	 if jcs(i+6) then begin
	  listing[i+1] := '';
	  listing[i+2] := #9'jne ' + GetARG(i+6);
	 end else begin
	  listing[i+1] := '';

	  listing[i+5] := listing[i+6];
	  listing[i+6] := '@';
	 end;

	exit(false);
      end;


    if lab_a(i+8) and										//@			; 8

       cmp_im_0(i+4) and									// cmp #$00		; 4

       (SKIP(i-1) = false) and
       lda(i) and										// lda W+1		; 0	BOOL := WORD >= 0
       cmp_im_0(i+1) and									// cmp #$00		; 1
       bne(i+2) and										// bne @+		; 2
       lda(i+3) and										// lda W		; 3
//       cmp_im_0(i+4) and									// cmp #$00		; 4
       lab_a(i+5) and										//@			; 5
       bcs(i+6) and										// bcs @+		; 6
       dey(i+7) and										// dey			; 7
//       lab_a(i+8) and										//@			; 8
       tya(i+9) and										// tya			; 9
       (sta(i+10) or and_ora_eor(i+10)) and							// sta|and|ora|eor	; 10
												//			; 11
       (dex(i+12) = false) then									//~dex			; 12
      begin
	listing[i]    := '';
	listing[i+1]  := '';
	listing[i+2]  := '';
	listing[i+3]  := '';
	listing[i+4]  := '';
	listing[i+5]  := '';
	listing[i+6]  := '';
	listing[i+7]  := '';
	listing[i+8]  := '';

	exit(false);
      end;


    if lab_a(i+11) and										//@			; 11

       bne(i+5) and										// bne @+		; 5

       lda_a(i) and iy(i) and									// lda  ,y		; 0	BOOL := WORD >= 0
       sta_stack(i+1) and									// sta :STACKORIGIN	; 1
       ldy_1(i+2) and										// ldy #1		; 2
       lda_stack(i+3) and									// lda :STACKORIGIN	; 3
       cmp(i+4) and										// cmp			; 4
//       bne(i+5) and										// bne @+		; 5
       lda_a(i+6) and										// lda			; 6
       cmp(i+7) and										// cmp			; 7
       lab_a(i+8) and										//@			; 8
       bcs(i+9) and										// bcs @+		; 9
       dey(i+10) and										// dey			; 10
//       lab_a(i+11) and									//@			; 11
       tya(i+12) and										// tya			; 12
       (sta(i+13) or and_ora_eor(i+13)) then							// sta|and|ora|eor	; 13
     if argMatch(i+1, i+3) then
      begin
	listing[i+2] := '';

	listing[i+9] := #9'lda #$00';
	listing[i+10]:= #9'rol @';
	listing[i+11]:= '';
	listing[i+12]:= '';

	exit(false);
      end;


    if cmp_im_0(i+1) and									// cmp #$00		; 1

       (SKIP(i-1) = false) and
       lda_a(i) and										// lda			; 0	opt_082	| BYTE < 0 ; >= 0
//       cmp_im_0(i+1) and									// cmp #$00		; 1
       (jcs(i+2) or jcc(i+2)) and								// jcc|jcs l_		; 2
       (SKIP(i+3) = false) then									//~SKIP			; 3
      begin
	listing[i]   := '';
	listing[i+1] := '';

	if jcs(i+2) then
	 listing[i+2] := #9'jmp ' + GetARG(i+2)
	else
	 listing[i+2] := '';

	exit(false);
      end;


// -----------------------------------------------------------------------------
// 				     SHORTINT
// -----------------------------------------------------------------------------

    if ENDL(i+8) and										// .ENDL		; 8
       (bpl(i+9) or bmi(i+9)) and								// bpl|bmi		; 9
       dey(i+10) and										// dey			; 10
       lab_a(i+11) and										//@			; 11
       (sty(i+12) or tya(i+12)) and								// sty|tya		; 12

       LOCAL(i) and										// .LOCAL		; 0	SHORTINT >= $XX		BPL
       lda_a(i+1) and										// lda E		; 1	SHORTINT < $XX		BMI
       sub_im(i+2) and										// sub #		; 2
       (listing[i+3] = #9'beq L5') and								// beq L5		; 3
       (listing[i+4] = #9'bvc L5') and								// bvc L5		; 4
       eor_im_ff(i+5) and									// eor #$FF		; 5
       ora_im_1(i+6) and									// ora #$01		; 6
       (listing[i+7] = 'L5') then								//L5			; 7
      begin
 	c := GetBYTE(i+2);

	if c = 0 then begin
	 listing[i] := listing[i+1];
	 listing[i+1] := listing[i+9];
	 listing[i+2] := '';
	 listing[i+3] := '';
	 listing[i+4] := '';
	end else
	if bpl(i+9) and (c = $7F) then begin
	 listing[i] := listing[i+1];
	 listing[i+1] := #9'cmp #$7F';
	 listing[i+2] := #9'beq @+';
	 listing[i+3] := '';
	 listing[i+4] := '';
	end else
	if bmi(i+9) and (c = $80) then begin
	 listing[i] := #9'beq @+';
	 listing[i+1] := '';
	 listing[i+2] := '';
	 listing[i+3] := '';
	 listing[i+4] := '';
	end else begin
	 listing[i] := listing[i+1];
	 listing[i+1] := listing[i+2];
	 listing[i+2] := #9'svc';
	 listing[i+3] := #9'eor #$80';
	 listing[i+4] := listing[i+9];
	end;

	listing[i+5] := '';
	listing[i+6] := '';
	listing[i+7] := '';
	listing[i+8] := '';
	listing[i+9] := '';

	exit(false);
      end;


    if ENDL(i+8) and										// .ENDL		; 8
       (bpl(i+9) or bmi(i+9)) and								// bpl|bmi		; 9
       dey(i+10) and										// dey			; 10
       lab_a(i+11) and										//@			; 11
       (sty(i+12) or tya(i+12)) and								// sty|tya		; 12

       LOCAL(i) and										// .LOCAL		; 0	SHORTINT >= SHORTINT	BPL
       lda_a(i+1) and										// lda E		; 1	SHORTINT < SHORTINT	BMI
       sub(i+2) and (sub_im(i+2) = false) and							// sub 			; 2
       (listing[i+3] = #9'beq L5') and								// beq L5		; 3
       (listing[i+4] = #9'bvc L5') and								// bvc L5		; 4
       eor_im_ff(i+5) and									// eor #$FF		; 5
       ora_im_1(i+6) and									// ora #$01		; 6
       (listing[i+7] = 'L5') then								//L5			; 7
      begin
	listing[i] := listing[i+1];
	listing[i+1] := listing[i+2];
	listing[i+2] := #9'svc';
	listing[i+3] := #9'eor #$80';
	listing[i+4] := listing[i+9];
	listing[i+5] := '';
	listing[i+6] := '';
	listing[i+7] := '';
	listing[i+8] := '';
	listing[i+9] := '';

	exit(false);
      end;


// -----------------------------------------------------------------------------
// 				     SMALLINT
// -----------------------------------------------------------------------------


    if ENDL(i+15) and										// .ENDL		; 15
       bmi(i+16) and										// bmi			; 16
       dey(i+17) and										// dey			; 17
       lab_a(i+18) and										//@			; 18
       (sty(i+19) or tya(i+19)) and								// sty|tya		; 19

       LOCAL(i) and										// .LOCAL		; 0	SMALLINT < #		BMI
       lda_a(i+1) and										// lda E+1		; 1
       sub_im(i+2) and										// sub #		; 2
       bne_L4(i+3) and										// bne L4		; 3
       lda_a(i+4) and										// lda E		; 4
       cmp_im(i+5) and										// cmp #		; 5
       (listing[i+6] = #9'beq L5') and								// beq L5		; 6
       lda_im_0(i+7) and									// lda #$00		; 7
       (listing[i+8] = #9'adc #$FF') and							// adc #$FF		; 8
       ora_im_1(i+9) and									// ora #$01		; 9
       bne_L5(i+10) and										// bne L5		; 10
       (listing[i+11] = 'L4'#9'bvc L5') and							//L4 bvc L5		; 11
       eor_im_ff(i+12) and									// eor #$FF		; 12
       ora_im_1(i+13) and									// ora #$01		; 13
       (listing[i+14] = 'L5') then								//L5			; 14
      begin
        c := GetWORD(i+5, i+2);

	if c = 0 then begin
	 listing[i+10] := '';
	 listing[i+11] := '';
	 listing[i+12] := '';
	 listing[i+13] := '';
	 listing[i+14] := '';
	 listing[i+15] := listing[i+1];
	end else
	if smallint(c) <> Low(smallint) then begin
	 listing[i+10] := listing[i+4];
	 listing[i+11] := listing[i+5];
	 listing[i+12] := listing[i+1];
	 listing[i+13] := #9'sbc ' + GetARG(i+2);
	 listing[i+14] := #9'svc';
	 listing[i+15] := #9'eor #$80';
	end else begin
	 listing[i+10] := '';
	 listing[i+11] := '';
	 listing[i+12] := '';
	 listing[i+13] := '';
	 listing[i+14] := '';
	 listing[i+15] := '';
	 listing[i+16] := #9'beq @+';
	end;

	listing[i] := '';
	listing[i+1] := '';
	listing[i+2] := '';
	listing[i+3] := '';
	listing[i+4] := '';
	listing[i+5] := '';
	listing[i+6] := '';
	listing[i+7] := '';
	listing[i+8] := '';
	listing[i+9] := '';

	exit(false);
      end;


    if ENDL(i+15) and										// .ENDL		; 15
       bpl(i+16) and										// bpl			; 16
       dey(i+17) and										// dey			; 17
       lab_a(i+18) and										//@			; 18
       (sty(i+19) or tya(i+19)) and								// sty|tya		; 19

       LOCAL(i) and										// .LOCAL		; 0	SMALLINT >= #		BPL
       lda_a(i+1) and										// lda E+1		; 1
       sub_im(i+2) and										// sub #		; 2
       bne_L4(i+3) and										// bne L4		; 3
       lda_a(i+4) and										// lda E		; 4
       cmp_im(i+5) and										// cmp #		; 5
       (listing[i+6] = #9'beq L5') and								// beq L5		; 6
       lda_im_0(i+7) and									// lda #$00		; 7
       (listing[i+8] = #9'adc #$FF') and							// adc #$FF		; 8
       ora_im_1(i+9) and									// ora #$01		; 9
       bne_L5(i+10) and										// bne L5		; 10
       (listing[i+11] = 'L4'#9'bvc L5') and							//L4 bvc L5		; 11
       eor_im_ff(i+12) and									// eor #$FF		; 12
       ora_im_1(i+13) and									// ora #$01		; 13
       (listing[i+14] = 'L5') then								//L5			; 14
      begin
        c := GetWORD(i+5, i+2);

	if c = 0 then begin
	 listing[i+10] := '';
	 listing[i+11] := '';
	 listing[i+12] := '';
	 listing[i+13] := '';
	 listing[i+14] := '';
	 listing[i+15] := listing[i+1];
	end else begin
	 listing[i+10] := listing[i+4];
	 listing[i+11] := listing[i+5];
	 listing[i+12] := listing[i+1];
	 listing[i+13] := #9'sbc ' + GetARG(i+2);
	 listing[i+14] := #9'svc';
	 listing[i+15] := #9'eor #$80';
	end;

	listing[i] := '';
	listing[i+1] := '';
	listing[i+2] := '';
	listing[i+3] := '';
	listing[i+4] := '';
	listing[i+5] := '';
	listing[i+6] := '';
	listing[i+7] := '';
	listing[i+8] := '';
	listing[i+9] := '';

	exit(false);
      end;


    if ENDL(i+15) and										// .ENDL		; 15
       (bpl(i+16) or bmi(i+16)) and								// bpl|bmi		; 16
       dey(i+17) and										// dey			; 17
       lab_a(i+18) and										//@			; 18
       (sty(i+19) or tya(i+19)) and								// sty|tya		; 19

       LOCAL(i) and										// .LOCAL		; 0	SMALLINT < SMALLINT	BMI
       lda_a(i+1) and										// lda E+1		; 1	SMALLINT >= SMALLINT	BPL
       sub(i+2) and										// sub 			; 2
       bne_L4(i+3) and										// bne L4		; 3
       lda_a(i+4) and										// lda E		; 4
       cmp(i+5) and (cmp_im(i+5) = false) and							// cmp			; 5
       (listing[i+6] = #9'beq L5') and								// beq L5		; 6
       lda_im_0(i+7) and									// lda #$00		; 7
       (listing[i+8] = #9'adc #$FF') and							// adc #$FF		; 8
       ora_im_1(i+9) and									// ora #$01		; 9
       bne_L5(i+10) and										// bne L5		; 10
       (listing[i+11] = 'L4'#9'bvc L5') and							//L4 bvc L5		; 11
       eor_im_ff(i+12) and									// eor #$FF		; 12
       ora_im_1(i+13) and									// ora #$01		; 13
       (listing[i+14] = 'L5') then								//L5			; 14
      begin
	listing[i+10] := listing[i+4];
	listing[i+11] := listing[i+5];
	listing[i+12] := listing[i+1];
	listing[i+13] := #9'sbc ' + GetARG(i+2);
	listing[i+14] := #9'svc';
	listing[i+15] := #9'eor #$80';

	listing[i] := '';
	listing[i+1] := '';
	listing[i+2] := '';
	listing[i+3] := '';
	listing[i+4] := '';
	listing[i+5] := '';
	listing[i+6] := '';
	listing[i+7] := '';
	listing[i+8] := '';
	listing[i+9] := '';

	exit(false);
      end;


// -----------------------------------------------------------------------------
// 				     INTEGER
// -----------------------------------------------------------------------------

    if ENDL(i+22) and										// .ENDL		; 22
       (bpl(i+23) or bmi(i+23)) and								// bmi|bpl		; 23
       dey(i+24) and										// dey			; 24
       lab_a(i+25) and										//@			; 25
       (sty(i+26) or tya(i+26)) and								// sty|tya		; 26

       LOCAL(i) and										// .LOCAL		; 0	INTEGER < XXYYXXYY	BMI
       lda_a(i+1) and										// lda E+3		; 1	INTEGER >= XXYYXXYY	BPL
       sub_im(i+2) and										// sub #		; 2
       bne_L4(i+3) and										// bne L4		; 3
       lda_a(i+4) and										// lda E+2		; 4
       cmp_im(i+5) and										// cmp #		; 5
       bne_L1(i+6) and										// bne L1		; 6
       lda_a(i+7) and										// lda E+1		; 7
       cmp_im(i+8) and										// cmp #		; 8
       bne_L1(i+9) and										// bne L1		; 9
       lda_a(i+10) and										// lda E		; 10
       cmp_im(i+11) and										// cmp #		; 11
       (listing[i+12] = 'L1'#9'beq L5') and							//L1 beq L5		; 12
       (listing[i+13] = #9'bcs L3') and								// bcs L3		; 13
       lda_im_ff(i+14) and									// lda #$FF		; 14
       bne_L5(i+15) and										// bne L5		; 15
       (listing[i+16] = 'L3'#9'lda #$01') and							//L3 lda #$01		; 16
       bne_L5(i+17) and										// bne L5		; 17
       (listing[i+18] = 'L4'#9'bvc L5') and							//L4 bvc L5		; 18
       eor_im_ff(i+19) and									// eor #$FF		; 19
       ora_im_1(i+20) and									// ora #$01		; 20
       (listing[i+21] = 'L5') then								//L5			; 21
      begin
        c := GetDWORD(i+11, i+8, i+5, i+2);

	if c = 0 then begin
	 listing[i]   := '';

	 listing[i+2] := '';
	 listing[i+3] := '';
	 listing[i+4] := '';
	 listing[i+5] := '';
	 listing[i+6] := '';
	 listing[i+7] := '';
	 listing[i+8] := '';
	 listing[i+9] := '';
	 listing[i+10] := '';
	 listing[i+11] := '';
	 listing[i+12] := '';
	 listing[i+13] := '';
	 listing[i+14] := '';
	 listing[i+15] := '';
	 listing[i+16] := '';
	 listing[i+17] := '';
	 listing[i+18] := '';
	 listing[i+19] := '';
	 listing[i+20] := '';
	 listing[i+21] := '';
	 listing[i+22] := '';

 	 exit(false);
	end else
	if bpl(i+23) and (c = $80000000) then begin

// !!! always TRUE !!!

	 listing[i]   := '';
	 listing[i+1] := '';
	 listing[i+2] := '';
	 listing[i+3] := '';
	 listing[i+4] := '';
	 listing[i+5] := '';
	 listing[i+6] := '';
	 listing[i+7] := '';
	 listing[i+8] := '';
	 listing[i+9] := '';
	 listing[i+10] := '';
	 listing[i+11] := '';
	 listing[i+12] := '';
	 listing[i+13] := '';
	 listing[i+14] := '';
	 listing[i+15] := '';
	 listing[i+16] := '';
	 listing[i+17] := '';
	 listing[i+18] := '';
	 listing[i+19] := '';
	 listing[i+20] := '';
	 listing[i+21] := '';
	 listing[i+22] := #9'lda #$01';
	 listing[i+23] := #9'bne @+';

	 exit(false);
	end else
	if bmi(i+23) and (integer(c) = low(integer)) then begin
	 listing[i]   := '';
	 listing[i+1] := '';
	 listing[i+2] := '';
	 listing[i+3] := '';
	 listing[i+4] := '';
	 listing[i+5] := '';
	 listing[i+6] := '';
	 listing[i+7] := '';
	 listing[i+8] := '';
	 listing[i+9] := '';
	 listing[i+10] := '';
	 listing[i+11] := '';
	 listing[i+12] := '';
	 listing[i+13] := '';
	 listing[i+14] := '';
	 listing[i+15] := '';
	 listing[i+16] := '';
	 listing[i+17] := '';
	 listing[i+18] := '';
	 listing[i+19] := '';
	 listing[i+20] := '';
	 listing[i+21] := '';
	 listing[i+22] := '';
	 listing[i+23] := #9'beq @+';

	 exit(false);
	end else begin

	 if (i > 0) and ldy_1(i-1) and
	    tya(i+26) and
	    (jeq(i+27) or jne(i+27)) then
	 begin
	  listing[i-1] := '';

	  if jeq(i+27) then begin

	   if bpl(i+23) then
	    listing[i+23] := #9'jmi ' + GetARG(i+27)
	   else
	    listing[i+23] := #9'jpl ' + GetARG(i+27);

	  end else begin

	   if bpl(i+23) then
	    listing[i+23] := #9'jpl ' + GetARG(i+27)
	   else
	    listing[i+23] := #9'jmi ' + GetARG(i+27);

	  end;

          listing[i+24] := '';
          listing[i+25] := '';
          listing[i+26] := '';
          listing[i+27] := '';

	  exit(false);
	 end;

	end;

      end;


    if ENDL(i+22) and										// .ENDL		; 22
       (bpl(i+23) or bmi(i+23)) and								// bmi|bpl		; 23
       dey(i+24) and										// dey			; 24
       lab_a(i+25) and										//@			; 25
       tya(i+26) and										// tya			; 26
       (jeq(i+27) or jne(i+27)) and								// jeq|jne		; 27

       LOCAL(i) and										// .LOCAL		; 0	INTEGER < 		BMI
       lda_a(i+1) and										// lda E+3		; 1	INTEGER >= 		BPL
       sub(i+2) and {(sub_im(i+2) = false) and}							// sub			; 2
       bne_L4(i+3) and										// bne L4		; 3
       lda_a(i+4) and										// lda E+2		; 4
       cmp(i+5) and {(cmp_im(i+5) = false) and}							// cmp			; 5
       bne_L1(i+6) and										// bne L1		; 6
       lda_a(i+7) and										// lda E+1		; 7
       cmp(i+8) and {(cmp_im(i+8) = false) and}							// cmp			; 8
       bne_L1(i+9) and										// bne L1		; 9
       lda_a(i+10) and										// lda E		; 10
       cmp(i+11) and (cmp_im(i+11) = false) and							// cmp			; 11
       (listing[i+12] = 'L1'#9'beq L5') and							//L1 beq L5		; 12
       (listing[i+13] = #9'bcs L3') and								// bcs L3		; 13
       lda_im_ff(i+14) and									// lda #$FF		; 14
       bne_L5(i+15) and										// bne L5		; 15
       (listing[i+16] = 'L3'#9'lda #$01') and							//L3 lda #$01		; 16
       bne_L5(i+17) and										// bne L5		; 17
       (listing[i+18] = 'L4'#9'bvc L5') and							//L4 bvc L5		; 18
       eor_im_ff(i+19) and									// eor #$FF		; 19
       ora_im_1(i+20) and									// ora #$01		; 20
       (listing[i+21] = 'L5') then								//L5			; 21
      begin

	if jeq(i+27) then begin

	   if bpl(i+23) then
	    listing[i+23] := #9'jmi ' + GetARG(i+27)
	   else
	    listing[i+23] := #9'jpl ' + GetARG(i+27);

	end else begin

	   if bpl(i+23) then
	    listing[i+23] := #9'jpl ' + GetARG(i+27)
	   else
	    listing[i+23] := #9'jmi ' + GetARG(i+27);

	end;

	rm_ldy_1(i);

        listing[i+24] := '';
        listing[i+25] := '';
        listing[i+26] := '';
        listing[i+27] := '';

	exit(false);
      end;


end;		// function
