
function opt_CMP_LTEQ(i: integer): Boolean;
var c: cardinal;
    tmp: string;
begin

    Result := true;

// -----------------------------------------------------------------------------
//				      LTEQ.
// -----------------------------------------------------------------------------

    if lab_a(i+11) and										//@			; 11

       bne(i+5) and										// bne @+		; 5

       lda_a(i) and										// lda K+3		; 0	CARDINAL <=
       cmp_im(i+1) and										// cmp #		; 1
       bne(i+2) and										// bne @+		; 2
       lda_a(i+3) and										// lda K+2		; 3
       cmp_im(i+4) and										// cmp #		; 4
//       bne(i+5) and										// bne @+		; 5
       lda_a(i+6) and										// lda K+1		; 6
       cmp_im(i+7) and										// cmp #		; 7
       bne(i+8) and										// bne @+		; 8
       lda_a(i+9) and										// lda K		; 9
       cmp_im(i+10) and										// cmp #		; 10
//       lab_a(i+11) and									//@			; 11
       bcc_a(i+12) and										// bcc @+		; 12
       jne(i+13) and										// jne l_		; 13
       lab_a(i+14) then 									//@			; 14
     begin
      c := GetDWORD(i+10, i+7, i+4, i+1);

      if c = 0 then begin
       listing[i+1] := '';
       listing[i+2] := listing[i+13];

       listing[i+4] := '';
       listing[i+5] := listing[i+13];

       listing[i+7] := '';
       listing[i+8] := listing[i+13];

       listing[i+10] := '';
       listing[i+11] := '';
       listing[i+12] := '';

       listing[i+14] := '';

       exit(false);
      end else
      if c < $FFFFFFFF then begin

        inc(c);

	listing[i+1] := #9'cmp #' + HexByte(byte(c shr 24));

	listing[i+4] := #9'cmp #' + HexByte(byte(c shr 16));

	listing[i+7] := #9'cmp #' + HexByte(byte(c shr 8));

	if c and $ff = 0 then begin
	 listing[i+8] := #9'sne';

	 listing[i+10] := '';
	 listing[i+11] := '';
	end else
	 listing[i+10] := #9'cmp #' + HexByte(byte(c));

	listing[i+12] := '';
	listing[i+13] := #9'jcs ' + GetARG(i+13);
	listing[i+14] := '';

	exit(false);
      end else begin
	listing[i]    := '';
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

	exit(false);
      end;

     end;


    if lab_a(i+5) and										//@			; 5

       cmp_im(i+1) and										// cmp #		; 1

       (SKIP(i-1) = false) and
       lda_a(i) and										// lda K+1		; 0	WHILE WORD <=
//       cmp_im(i+1) and									// cmp #		; 1
       bne(i+2) and										// bne @+		; 2
       lda_a(i+3) and										// lda K		; 3
       cmp_im(i+4) and										// cmp #		; 4
//       lab_a(i+5) and										//@			; 5
       jcc(i+6) and										// jcc l_		; 6
       jeq(i+7) then										// jeq l_		; 7
     begin
      c := GetWORD(i+4, i+1);

      if (c > 0) and (c < $FFFF) then begin
       inc(c);

       listing[i+1] := #9'cmp #' + HexByte(byte(c shr 8));
       listing[i+2] := listing[i+6];

       if c and $FF <> 0 then
         listing[i+4] := #9'cmp #' + HexByte(byte(c))
       else begin
         listing[i+3] := '';				// cmp #$00 -> SEC -> dead code
         listing[i+4] := '';

         listing[i+6] := '';
       end;

       listing[i+5] := '';

       listing[i+7] := '';

       exit(false);
      end;

     end;


    if lab_a(i+5) and										//@			; 5

       cmp_im(i+1) and										// cmp #		; 1

       (SKIP(i-1) = false) and
       lda_a(i) and										// lda K+1		; 0	WORD <=
//       cmp_im(i+1) and									// cmp #		; 1
       bne(i+2) and										// bne @+		; 2
       lda_a(i+3) and										// lda K		; 3
       cmp_im(i+4) and										// cmp #		; 4
//       lab_a(i+5) and										//@			; 5
       bcc_a(i+6) and										// bcc @+		; 6
       jne(i+7) and										// jne l_		; 7
       lab_a(i+8) then 										//@			; 8
     begin
      c := GetWORD(i+4, i+1);

      if c = 0 then begin
       listing[i+1] := '';
       listing[i+2] := listing[i+7];

       listing[i+4] := '';
       listing[i+5] := '';
       listing[i+6] := '';

       listing[i+8] := '';

       exit(false);
      end else
      if c < $FFFF then begin
        inc(c);

	listing[i+1] := #9'cmp #' + HexByte(byte(c shr 8));

	if c and $FF = 0 then begin
	 listing[i+2] := #9'sne';

	 listing[i+4] := '';
	 listing[i+5] := '';
	end else
	 listing[i+4] := #9'cmp #' + HexByte(byte(c));

	listing[i+6] := '';
	listing[i+7] := #9'jcs ' + GetARG(i+7);
	listing[i+8] := '';

	exit(false);
      end else begin
	listing[i]   := '';
	listing[i+1] := '';
	listing[i+2] := '';
	listing[i+3] := '';
	listing[i+4] := '';
	listing[i+5] := '';
	listing[i+6] := '';
	listing[i+7] := '';
	listing[i+8] := '';

	exit(false);
      end;

     end;


    if lab_a(i+9) and 										//@			; 9

       bne(i+2) and										// bne @+		; 2

       (SKIP(i-1) = false) and
       lda(i) and										// lda K+1		; 0	BOOL := WORD <=  ->  WORD >=
       cmp(i+1) and (cmp_im(i+1) = false) and							// cmp W+1		; 1
//       bne(i+2) and										// bne @+		; 2
       lda(i+3) and										// lda K		; 3
       cmp(i+4) and (cmp_im(i+4) = false) and							// cmp W		; 4
       lab_a(i+5) and										//@			; 5
       bcc_a(i+6) and										// bcc @+		; 6
       beq_a(i+7) and										// beq @+		; 7
       dey(i+8) then										// dey			; 8
//       lab_a(i+9) then 									//@			; 9
      begin
 	tmp := GetARG(i);

	listing[i]   := #9'lda ' + GetARG(i+1);
	listing[i+1] := #9'cmp ' + tmp;

	tmp := GetARG(i+3);

	listing[i+3] := #9'lda ' + GetARG(i+4);
	listing[i+4] := #9'cmp ' + tmp;

	listing[i+6] := #9'bcs @+';
	listing[i+7] := '';

	exit(false);
      end;


    if lab_a(i+9) and 										//@			; 9

       bne(i+2) and										// bne @+		; 2

       (SKIP(i-1) = false) and
       lda(i) and										// lda K+1		; 0	BOOL := WORD <=  ->  WORD >=
       cmp_im(i+1) and										// cmp #		; 1
//       bne(i+2) and										// bne @+		; 2
       lda(i+3) and										// lda K		; 3
       cmp_im(i+4) and										// cmp #		; 4
       lab_a(i+5) and										//@			; 5
       bcc_a(i+6) and										// bcc @+		; 6
       beq_a(i+7) and										// beq @+		; 7
       dey(i+8) and										// dey			; 8
//       lab_a(i+9) and 									//@			; 9
       tya(i+10) and										// tya			; 10
       (sta(i+11) or and_ora_eor(i+11)) and							// sta|and|ora|eor	; 11
												//			; 12
       (dex(i+13) = false) then									//~dex			; 13
      begin
        c := GetWORD(i+4, i+1);

	if c = 0 then begin
	  listing[i+1] := '';
	  listing[i+2] := '';
	  listing[i+3] := #9'ora ' + GetARG(i+3);
	  listing[i+4] := '';

	  listing[i+6] := '';

     	  exit(false);
	end else

	if c < $FFFF then begin
	  inc(c);

	  listing[i+1] := #9'cmp #' + HexByte(byte(c shr 8));

	  listing[i+4] := #9'cmp #' + HexByte(byte(c));

	  listing[i+7] := '';

     	  exit(false);
	end;

      end;


    if lab_a(i+4) and										//@			; 4

       cmp_im(i+1) and										// cmp #		; 1

       (SKIP(i-1) = false) and
       lda_a(i) and										// lda K		; 0	BYTE <=
//       cmp_im(i+1) and									// cmp #		; 1
       bcc_a(i+2) and										// bcc @+		; 2
       jne(i+3) then										// jne l_		; 3
//       lab_a(i+4) then									//@			; 4
     begin
      c := GetBYTE(i+1);

      if c = 0 then begin
       listing[i+2] := '';

       listing[i+4] := '';

       exit(false);
      end else
      if c < $FF then begin
        inc(c);

	listing[i+1] := #9'cmp #' + HexByte(byte(c));

	listing[i+2] := '';
	listing[i+3] := #9'jcs ' + GetARG(i+3);
	listing[i+4] := '';

	exit(false);
      end else begin
	listing[i]   := '';
	listing[i+1] := '';
	listing[i+2] := '';
	listing[i+3] := '';
	listing[i+4] := '';

	exit(false);
      end;

     end;


    if jeq(i+3) and										// jeq			; 3

       (SKIP(i-1) = false) and									//				BYTE <=  ->  BYTE >=
       lda_a(i) and										// lda			; 0
       cmp(i+1) and (cmp_im(i+1) = false) and							// cmp			; 1
       jcc(i+2) then										// jcc			; 2
//       jeq(i+3) then										// jeq			; 3
      begin
       listing[i+2] := #9'cmp ' + GetARG(i);
       listing[i+1] := #9'lda ' + GetARG(i+1);
       listing[i]   := '';

       listing[i+3] := #9'jcs ' + GetARG(i+3);

       exit(false);
      end;


    if lab_a(i+5) and										//@			; 5

       bcc(i+2) and										// bcc @+		; 2

       (SKIP(i-1) = false) and									//				BOOL := BYTE <=  ->  BYTE >=
       lda(i) and										// lda			; 0
       cmp(i+1) and 										// cmp			; 1
//       bcc(i+2) and										// bcc @+		; 2
       beq(i+3) and										// beq @+		; 3
       dey(i+4) and										// dey			; 4
//       lab_a(i+5) and										//@			; 5
       (sty(i+6) or tya(i+6)) then								// sty|tya		; 6
      begin
       listing[i+2] := #9'cmp ' + GetARG(i);
       listing[i+1] := #9'lda ' + GetARG(i+1);
       listing[i]   := '';

       listing[i+3] := #9'bcs @+';

       exit(false);
      end;


// -----------------------------------------------------------------------------
// 				     SHORTINT
// -----------------------------------------------------------------------------

    if ENDL(i+8) and										// .ENDL		; 8
       bmi(i+9) and										// bmi @+		; 9
       beq(i+10) and										// beq @+		; 10
       dey(i+11) and										// dey			; 11
       lab_a(i+12) and										//@			; 12
       (sty(i+13) or tya(i+13)) and								// sty|tya		; 13

       LOCAL(i) and										// .LOCAL		; 0	SHORTINT <= $XX
       lda_a(i+1) and										// lda E		; 1
       sub_im(i+2) and										// sub #		; 2
       (listing[i+3] = #9'beq L5') and								// beq L5		; 3
       (listing[i+4] = #9'bvc L5') and								// bvc L5		; 4
       eor_im_ff(i+5) and									// eor #$FF		; 5
       ora_im_1(i+6) and									// ora #$01		; 6
       (listing[i+7] = 'L5') then								//L5			; 7
      begin
        c := GetBYTE(i+2);

	if c = 0 then begin
	 listing[i+4] := listing[i+1];
	 listing[i+5] := '';
	 listing[i+6] := '';
	 listing[i+7] := '';
	 listing[i+8] := '';
	end else
	if c = $80 then begin
	 listing[i+4] := listing[i+1];
	 listing[i+5] := #9'cmp #$80';
	 listing[i+6] := #9'beq @+';
	 listing[i+7] := '';
	 listing[i+8] := '';
	 listing[i+9] := '';
	 listing[i+10]:= '';
	end else
	if c = $7F then begin
	 listing[i+4] := '';
	 listing[i+5] := '';
	 listing[i+6] := '';
	 listing[i+7] := '';
	 listing[i+8] := '';
	 listing[i+9] := '';
	 listing[i+10]:= '';
	 listing[i+11]:= '';
	 listing[i+12]:= '';
	end else begin
	 inc(c);

	 listing[i+4] := listing[i+1];
	 listing[i+5] := #9'sub #' + HexByte(byte(c));
	 listing[i+6] := #9'svc';
	 listing[i+7] := #9'eor #$80';
	 listing[i+8] := #9'bmi @+';
	 listing[i+9] := '';
	 listing[i+10]:= '';
	end;

	listing[i] := '';
	listing[i+1] := '';
	listing[i+2] := '';
	listing[i+3] := '';

	exit(false);
      end;


    if ENDL(i+8) and										// .ENDL		; 8
       bmi(i+9) and										// bmi @+		; 9
       beq(i+10) and										// beq @+		; 10
       dey(i+11) and										// dey			; 11
       lab_a(i+12) and										//@			; 12
       (sty(i+13) or tya(i+13)) and								// sty|tya		; 13

       LOCAL(i) and										// .LOCAL		; 0	SHORTINT_0 <= SHORTINT_1  ->  SHORTINT_1 >= SHORTINT_0
       lda_a(i+1) and										// lda A		; 1
       sub(i+2) and (sub_im(i+2) = false) and							// sub B		; 2
       (listing[i+3] = #9'beq L5') and								// beq L5		; 3
       (listing[i+4] = #9'bvc L5') and								// bvc L5		; 4
       eor_im_ff(i+5) and									// eor #$FF		; 5
       ora_im_1(i+6) and									// ora #$01		; 6
       (listing[i+7] = 'L5') then								//L5			; 7

      begin
	tmp := GetARG(i+1);

	listing[i+1] := #9'lda ' + GetARG(i+2);
	listing[i+2] := #9'sub ' + tmp;

	listing[i+9]  := #9'bpl @+';
	listing[i+10] := '';

	exit(false);
      end;


// -----------------------------------------------------------------------------
// 				     SMALLINT
// -----------------------------------------------------------------------------

    if ENDL(i+15) and										// .ENDL		; 15
       bmi_a(i+16) and										// bmi @+		; 16
       beq_a(i+17) and										// beq @+		; 17
       dey(i+18) and										// dey			; 18
       lab_a(i+19) and										//@			; 19
       (sty(i+20) or tya(i+20)) and								// sty|tya		; 20

       LOCAL(i) and										// .LOCAL		; 0	SMALLINT <= #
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
       (listing[i+12] = #9'eor #$FF') and							// eor #$FF		; 12
       ora_im_1(i+13) and									// ora #$01		; 13
       (listing[i+14] = 'L5') then								//L5			; 14
      begin
        c := GetWORD(i+5, i+2);

        if c = 0 then begin
	  listing[i+10] := '';
	  listing[i+11] := '';
	  listing[i+12] := '';
	  listing[i+13] := '';
	  listing[i+14] := listing[i+1];
	  listing[i+15] := #9'bmi @+';
	  listing[i+16] := #9'ora ' + GetARG(i+4);
	  listing[i+17] := #9'seq';
        end else
        if c = $8000 then begin
	  listing[i+10] := '';
	  listing[i+11] := '';
	  listing[i+12] := '';
	  listing[i+13] := listing[i+1];
	  listing[i+14] := #9'cmp #$80';
	  listing[i+15] := #9'bne @+';
	  listing[i+16] := listing[i+4];
	  listing[i+17] := #9'seq';
	  listing[i+18] := '@';
	  listing[i+19] := #9'dey';
        end else
        if c = $7FFF then begin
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
        end else begin
          inc(c);

	  listing[i+10] := listing[i+4];
	  listing[i+11] := #9'cmp #' + HexByte(byte(c));
	  listing[i+12] := listing[i+1];
	  listing[i+13] := #9'sbc #' + HexByte(byte(c shr 8));
	  listing[i+14] := #9'svc';
	  listing[i+15] := #9'eor #$80';
	  listing[i+16] := #9'bmi @+';
	  listing[i+17] := '';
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
       bmi_a(i+16) and										// bmi @+		; 16
       beq_a(i+17) and										// beq @+		; 17
       dey(i+18) and										// dey			; 18
       lab_a(i+19) and										//@			; 19
       (sty(i+20) or tya(i+20)) and								// sty|tya		; 20

       LOCAL(i) and										// .LOCAL		; 0	SMALLINT_0 <= SMALLINT_1 -> SMALLINT_1 >= SMALLINT_0
       lda(i+1) and										// lda E+1		; 1
       sub(i+2) and 										// sub 			; 2
       bne_L4(i+3) and										// bne L4		; 3
       lda(i+4) and										// lda E		; 4
       cmp(i+5) and (cmp_im(i+5) = false) and							// cmp 			; 5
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
	listing[i+11] := #9'lda ' + GetARG(i+5);
	listing[i+12] := #9'cmp ' + GetARG(i+4);
	listing[i+13] := #9'lda ' + GetARG(i+2);
	listing[i+14] := #9'sbc ' + GetARG(i+1);
	listing[i+15] := #9'svc';
	listing[i+16] := #9'eor #$80';
	listing[i+17] := #9'bpl @+';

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
	listing[i+10] := '';

	exit(false);
      end;


// -----------------------------------------------------------------------------
// 				     INTEGER
// -----------------------------------------------------------------------------

    if ENDL(i+22) and										// .ENDL		; 22
       bmi_a(i+23) and										// bmi @+		; 23
       beq_a(i+24) and										// beq @+		; 24
       dey(i+25) and										// dey			; 25
       lab_a(i+26) and										//@			; 26
       (sty(i+27) or tya(i+27)) and								// sty|tya		; 27

       LOCAL(i) and										// .LOCAL		; 0	INTEGER <= #
       lda_a(i+1) and										// lda E+3		; 1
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
	c := GetDWORD(i+11, i+8, i+5,  i+2);

        if c = 0 then begin
	  listing[i]   := listing[i+1];
	  listing[i+1] := #9'bmi @+';
	  listing[i+2] := #9'ora ' + GetARG(i+4);
	  listing[i+3] := #9'ora ' + GetARG(i+7);
	  listing[i+4] := #9'ora ' + GetARG(i+10);
	  listing[i+5] := #9'seq';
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
	  listing[i+23] := '';
	  listing[i+24] := '';

	  exit(false);
	end else
	if c = $80000000 then begin
	  listing[i]   := listing[i+1];
	  listing[i+1] := #9'eor #$80';
	  listing[i+2] := #9'ora ' + GetARG(i+4);
	  listing[i+3] := #9'ora ' + GetARG(i+7);
	  listing[i+4] := #9'ora ' + GetARG(i+10);
	  listing[i+5] := #9'beq @+';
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
	  listing[i+23] := '';
	  listing[i+24] := '';

	  exit(false);
	end else
	if c = $7FFFFFFF then begin
	  listing[i] := #9'lda #$00';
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
	  listing[i+23] := '';

	  exit(false);
        end else begin

	 if (i > 0) and ldy_1(i-1) and
	    tya(i+27) and
	    (jeq(i+28) or jne(i+28)) then
	 begin
	  listing[i-1] := '';

	  if jeq(i+28) then begin
           listing[i+23] := #9'smi';
       	   listing[i+24] := #9'jne ' + GetARG(i+28);
	  end else begin
       	   listing[i+23] := #9'jmi ' + GetARG(i+28);
           listing[i+24] := #9'jeq ' + GetARG(i+28);
	  end;

          listing[i+25] := '';
          listing[i+26] := '';
          listing[i+27] := '';
          listing[i+28] := '';

	  exit(false);
	 end;

	end;

      end;


    if ENDL(i+22) and										// .ENDL		; 22
       bmi_a(i+23) and										// bmi @+		; 23
       beq_a(i+24) and										// beq @+		; 24
       dey(i+25) and										// dey			; 25
       lab_a(i+26) and										//@			; 26
       tya(i+27) and										// tya			; 27
       (jeq(i+28) or jne(i+28)) and								// jeq|jne		; 28

       LOCAL(i) and										// .LOCAL		; 0	INTEGER <=
       lda_a(i+1) and										// lda E+3		; 1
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

	if jeq(i+28) then begin
          listing[i+23] := #9'smi';
       	  listing[i+24] := #9'jne ' + GetARG(i+28);
	end else begin
       	  listing[i+23] := #9'jmi ' + GetARG(i+28);
          listing[i+24] := #9'jeq ' + GetARG(i+28);
	end;

	rm_ldy_1(i);

        listing[i+25] := '';
        listing[i+26] := '';
        listing[i+27] := '';
        listing[i+28] := '';

	exit(false);
      end;


end;		// function
