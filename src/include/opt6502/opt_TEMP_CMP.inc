
// -----------------------------------------------------------------------------
// ===				      CMP.
// -----------------------------------------------------------------------------

procedure opt_TEMP_CMP;
var p: integer;
begin


   if lda(0) and cmpBuf(0, 6) and							// lda I		; 0
      cmp(1) and									// cmp			; 1
      SKIP(2) and									// SKIP			; 2
     											//			; 3
      opti(4) and									//; optimize 		; 4
     											//			; 5
//      lda(6) and									// lda I		; 6
      (SKIP(7) = false) then
    begin
     TemporaryBuf[6] := '~';

     p:=7;

     while cmp(p) and								/// cmp			; 7
        SKIP(p+1) and								/// SKIP		; 8
        cmpBuf(p+2, 0) and							/// lda I		; 9
        (SKIP(p+3) = false) do
       begin
	TemporaryBuf[p+2] := '~';

	inc(p, 3);
       end;

    end;


   if lda(0) and									// lda I		; 0
      cmp(1) and									// cmp			; 1
      SKIP(2) and									// SKIP			; 2
      cmpBuf(3, 0) and									// lda I		; 3
      (SKIP(4) = false) then
    begin
     TemporaryBuf[3] := '~';

     p:=4;

     while cmp(p) and								/// cmp			; 4
        SKIP(p+1) and								/// SKIP		; 5
        cmpBuf(p+2, 0) and							/// lda I		; 6
        (SKIP(p+3) = false) do
      begin
	TemporaryBuf[p+2] := '~';

	inc(p,3)
      end;

    end;


   if lda(0) and cmpBuf(0, 3) and							// lda I		; 0
      cmp(1) and									// cmp			; 1
      SKIP(2) and									// SKIP			; 2
//      lda(3) and									// lda I		; 3
      (jeq(4) or jne(4)) then								// jeq|jne		; 4
    begin
     TemporaryBuf[3] := #9'cmp #$00';
    end;


   if lda(0) and									// lda W		; 0
      cmp(1) and									// cmp			; 1
      SKIP(2) and									// SKIP			; 2
      											//			; 3
      opti(4) and									//; optimize 		; 4
      											//			; 5
      ldy(6) and									// ldy W		; 6
      lda(7) then									// lda 			; 7
    if argMatch(0, 6) then
    begin

     if (iy(0) = false) and (iy(1) = false) then begin
      TemporaryBuf[0] := #9'ldy ' + GetARG(0);
      TemporaryBuf[1] := #9'cpy ' + GetARG(1);

      TemporaryBuf[6] := '~';
     end else
      TemporaryBuf[6] := #9'tay';

    end;


    if (lda(0) or and_ora_eor(0) or add_sub(0) or adc_sbc(0)) and		// lda|and|ora|eor|add|sub|adc|sbc	; 0
       sta_stack(1) and								// sta :STACKORIGIN			; 1
       lda_stack(2) and								// lda :STACKORIGIN			; 2
       (SKIP(3) or asl_a(3) or (cmp(3) and (cmp_stack(3) = false))) then	// SKIP|cmp|asl @			; 3
     if argMatch(1, 2) then
      begin
	TemporaryBuf[1] := '~';
	TemporaryBuf[2] := '~';
      end;


    if sta(0) and (sta_stack(0) = false) and						// sta A		; 0	~:STACKORIGIN
       lda(1) and (lda_stack(1) = false) and						// lda A		; 1	~:STACKORIGIN
       SKIP(2) then									// SKIP			; 2
     if argMatch(0, 1) then
      begin
	TemporaryBuf[1] := '~';
      end;


   if lda(0) and									// lda W		; 0
      cmp(1) and									// cmp			; 1
      SKIP(2) and									// SKIP			; 2
      ldy(3) and									// ldy W		; 3
      lda(4) then									// lda 			; 4
    if argMatch(0, 3) then
    begin

     if (iy(0) = false) and (iy(1) = false) then begin
      TemporaryBuf[0] := #9'ldy ' + GetARG(0);
      TemporaryBuf[1] := #9'cpy ' + GetARG(1);

      TemporaryBuf[3] := '~';
     end else
      TemporaryBuf[3] := #9'tay';

    end;


    if lab_a(5) and									//@			; 5

       sta_stack(0) and									// sta :STACKORIGIN	; 0	SHORTINT < 0
       ldy_1(1) and 									// ldy #1		; 1
       lda_stack(2) and									// lda :STACKORIGIN	; 2
       bmi_a(3) and									// bmi @+		; 3
       dey(4) and									// dey			; 4
//       lab_a(5) and									//@			; 5
       tya(6) and									// tya			; 6
       (sta(7) or and_ora_eor(7)) then							// sta|and|ora|eor	; 7
     if argMatch(0, 2) then
     begin

	TemporaryBuf[0] := #9'asl @';
	TemporaryBuf[1] := #9'lda #$00';
	TemporaryBuf[2] := #9'rol @';
	TemporaryBuf[3] := '~';
	TemporaryBuf[4] := '~';
	TemporaryBuf[5] := '~';
	TemporaryBuf[6] := '~';

     end;


    if lab_a(4) and									//@			; 4

       ldy_1(0) and 									// ldy #1		; 0	SHORTINT < 0
       lda(1) and									// lda			; 1
       bmi_a(2) and									// bmi @+		; 2
       dey(3) and									// dey			; 3
//       lab_a(4) and									//@			; 4
       tya(5) and									// tya			; 5
       (sta(6) or and_ora_eor(6)) then							// sta|and|ora|eor	; 6
     begin

	TemporaryBuf[0] := TemporaryBuf[1];
	TemporaryBuf[1] := #9'asl @';
	TemporaryBuf[2] := #9'lda #$00';
	TemporaryBuf[3] := #9'rol @';
	TemporaryBuf[4] := '~';
	TemporaryBuf[5] := '~';

     end;


    if lab_a(6) and									//@			; 6

       lda(0) and (lda_stack(0) = false) and						// lda			; 0	SHORTINT > 0
       sta_stack(1) and									// sta :STACKORIGIN	; 1
       ldy_1(2) and 									// ldy #1		; 2
       lda_stack(3) and									// lda :STACKORIGIN	; 3
       bpl_a(4) and									// bpl @+		; 4
       dey(5) and									// dey			; 5
//       lab_a(6) and									//@			; 6
       tya(7) and									// tya			; 7
       (sta(8) or and_ora_eor(8)) then							// sta|and|ora|eor	; 8
     if argMatch(1, 3) then
     begin

	TemporaryBuf[2] := #9'lda #$7F';
	TemporaryBuf[3] := #9'cmp ' + GetARG(0);
	TemporaryBuf[4] := #9'lda #$00';
	TemporaryBuf[5] := #9'rol @';
	TemporaryBuf[6] := '~';
	TemporaryBuf[7] := '~';

	TemporaryBuf[0] := '~';
	TemporaryBuf[1] := '~';

     end;


    if lab_a(4) and									//@			; 4

       ldy_1(0) and 									// ldy #1		; 0	SHORTINT > 0
       lda(1) and									// lda			; 1
       bpl_a(2) and									// bpl @+		; 2
       dey(3) and									// dey			; 3
//       lab_a(4) and									//@			; 4
       tya(5) and									// tya			; 5
       (sta(6) or and_ora_eor(6)) then							// sta|and|ora|eor	; 6
     begin

	TemporaryBuf[2] := #9'lda #$7F';
	TemporaryBuf[3] := #9'cmp ' + GetARG(1);
	TemporaryBuf[4] := #9'lda #$00';
	TemporaryBuf[5] := #9'rol @';

	TemporaryBuf[0] := '~';
	TemporaryBuf[1] := '~';

     end;


    if lab_a(5) and									//@			; 5

       ldy_1(0) and 									// ldy #1		; 0	BYTE1 <> BYTE2
       lda(1) and (lda_stack(1) = false) and						// lda			; 1
       cmp(2) and (cmp_stack(2) = false) and						// cmp			; 2
       bne_a(3) and									// bne @+		; 3
       dey(4) and									// dey			; 4
//       lab_a(5) and									//@			; 5
       tya(6) and									// tya			; 6
       (sta(7) or and_ora_eor(7)) then							// sta|and|ora|eor	; 7
     begin

	TemporaryBuf[0]   := '~';

	TemporaryBuf[2] := #9'eor ' + GetARG(2);
	TemporaryBuf[3] := #9'seq';
	TemporaryBuf[4] := #9'lda #$01';
	TemporaryBuf[5] := '~';
	TemporaryBuf[6] := '~';

     end;


    if lab_a(5) and									//@			; 5

       ldy_1(0) and 									// ldy #1		; 0	BYTE1 <> BYTE2
       lda(1) and (lda_stack(1) = false) and						// lda			; 1
       cmp(2) and (cmp_stack(2) = false) and						// cmp			; 2
       bne_a(3) and									// bne @+		; 3
       dey(4) and									// dey			; 4
//       lab_a(5) and									//@			; 5
       sty(6) and									// sty			; 6
       ldy(7) then									// ldy			; 7
     begin

	TemporaryBuf[0]   := '~';

	TemporaryBuf[2] := #9'eor ' + GetARG(2);
	TemporaryBuf[3] := #9'seq';
	TemporaryBuf[4] := #9'lda #$01';
	TemporaryBuf[5] := #9'sta ' + GetARG(6);
	TemporaryBuf[6] := '~';

     end;


    if lab_a(7) and									//@			; 7

       lda(0) and									// lda			; 0	BYTE >= ?
       sta_stack(1) and									// sta :STACKORIGIN	; 1
       ldy_1(2) and 									// ldy #1		; 2
       lda(3) and									// lda			; 3
       cmp_stack(4) and									// cmp :STACKORIGIN	; 4
       bcs_a(5) and									// bcs @+		; 5
       dey(6) and									// dey			; 6
//       lab_a(7) and									//@			; 7
       tya(8) and									// tya			; 8
       (sta(9) or and_ora_eor(9)) then							// sta|and|ora|eor	; 9
     if argMatch(1, 4) then
     begin

	TemporaryBuf[4] := #9'cmp ' + GetARG(0);

	TemporaryBuf[0] := '~';
	TemporaryBuf[1] := '~';
	TemporaryBuf[2] := '~';

	TemporaryBuf[5] := #9'lda #$00';
	TemporaryBuf[6] := #9'rol @';
	TemporaryBuf[7] := '~';
	TemporaryBuf[8] := '~';

     end;


    if tya(7) and									// tya			; 7

       bcs_a(4) and									// bcs @+		; 4

       sta_stack(0) and									// sta :STACKORIGIN	; 0	BYTE >= ?
       ldy_1(1) and 									// ldy #1		; 1
       lda_stack(2) and									// lda :STACKORIGIN	; 2
       cmp(3) and									// cmp			; 3
//       bcs_a(4) and									// bcs @+		; 4
       dey(5) and									// dey			; 5
       lab_a(6) and									//@			; 6
//       tya(7) and									// tya			; 7
       (sta(8) or and_ora_eor(8)) then							// sta|and|ora|eor	; 8
     if argMatch(0, 2) then
     begin

	TemporaryBuf[0] := TemporaryBuf[3];
	TemporaryBuf[1] := #9'lda #$00';
	TemporaryBuf[2] := #9'rol @';
	TemporaryBuf[3] := '~';
	TemporaryBuf[4] := '~';
	TemporaryBuf[5] := '~';
	TemporaryBuf[6] := '~';
	TemporaryBuf[7] := '~';

     end;


    if lab_a(6) and									//@			; 6

       bcs_a(4) and									// bcs @+		; 4

       sta_stack(0) and									// sta :STACKORIGIN	; 0	BYTE >= ?
       ldy_1(1) and 									// ldy #1		; 1
       lda_stack(2) and									// lda :STACKORIGIN	; 2
       cmp(3) and									// cmp			; 3
//       bcs_a(4) and									// bcs @+		; 4
       dey(5) and									// dey			; 5
//       lab_a(6) and									//@			; 6
       sty_stack(7) and									// sty :STACKORIGIN	; 7
       ldy(8) then									// ldy			; 8
     if argMatch(0, 2) then
     begin

	TemporaryBuf[0] := '~';
	TemporaryBuf[1] := '~';
	TemporaryBuf[2] := '~';

	TemporaryBuf[4] := #9'lda #$00';
	TemporaryBuf[5] := #9'rol @';
	TemporaryBuf[6] := #9'sta ' + GetARG(7);
	TemporaryBuf[7] := '~';

     end;


    if lab_a(5) and									//@			; 5

       bcs_a(3) and									// bcs @+		; 3

       ldy_1(0) and 									// ldy #1		; 0	BYTE >= ?
       lda(1) and (lda_stack(1) = false) and						// lda			; 1
       cmp(2) and (cmp_stack(2) = false) and						// cmp			; 2
//       bcs_a(3) and									// bcs @+		; 3
       dey(4) and									// dey			; 4
//       lab_a(5) and									//@			; 5
       tya(6) then									// tya			; 6
     begin

	TemporaryBuf[0] := '~';

	TemporaryBuf[3] := #9'lda #$00';
	TemporaryBuf[4] := #9'rol @';
	TemporaryBuf[5] := '~';
	TemporaryBuf[6] := '~';

     end;


    if lab_a(4) and									//@			; 4

       bcs_a(2) and									// bcs @+		; 2

       ldy_1(0) and 									// ldy #1		; 0	BYTE >= ?
       cmp(1) and (cmp_stack(1) = false) and						// cmp			; 1
//       bcs_a(2) and									// bcs @+		; 2
       dey(3) and									// dey			; 3
//       lab_a(4) and									//@			; 4
       tya(5) then									// tya			; 5
     begin

	TemporaryBuf[0] := '~';

	TemporaryBuf[2] := #9'lda #$00';
	TemporaryBuf[3] := #9'rol @';
	TemporaryBuf[4] := '~';
	TemporaryBuf[5] := '~';

     end;


    if tya(6) and									// tya			; 6

       bcc_a(3) and									// bcc @+		; 3

       ldy_1(0) and 									// ldy #1		; 0	BYTE < ?
       lda(1) and									// lda			; 1
       cmp_im(2) and (cmp_im_0(2) = false) and						// cmp #		; 2
//       bcc_a(3) and									// bcc @+		; 3
       dey(4) and									// dey			; 4
       lab_a(5) and									//@			; 5
//       tya(6) and									// tya			; 6
       (sta(7) or and_ora_eor(7)) then							// sta|and|ora|eor	; 7
     begin

	p := GetBYTE(2) - 1;

	TemporaryBuf[0] := '~';

	TemporaryBuf[2] := #9'cmp ' + GetARG(1);

	TemporaryBuf[1] := #9'lda #' + HexByte(p);

	TemporaryBuf[3] := #9'lda #$00';
	TemporaryBuf[4] := #9'rol @';
	TemporaryBuf[5] := '~';
	TemporaryBuf[6] := '~';

     end;


    if tya(6) and									// tya			; 6

       bcc_a(3) and									// bcc @+		; 3

       ldy_1(0) and 									// ldy #1		; 0	BYTE < ?
       lda(1) and									// lda			; 1
       cmp(2) and (cmp_im(2) = false) and						// cmp			; 2
//       bcc_a(3) and									// bcc @+		; 3
       dey(4) and									// dey			; 4
       lab_a(5) and									//@			; 5
//       tya(6) and									// tya			; 6
       (sta(7) or and_ora_eor(7)) then							// sta|and|ora|eor	; 7
     begin

	TemporaryBuf[0] := #9'lda ' + GetARG(2);
	TemporaryBuf[1] := #9'sbc ' + GetARG(1);

	TemporaryBuf[2] := TemporaryBuf[1];
	TemporaryBuf[1] := TemporaryBuf[0];

	TemporaryBuf[0] := #9'clc';

	TemporaryBuf[3] := #9'lda #$00';
	TemporaryBuf[4] := #9'rol @';
	TemporaryBuf[5] := '~';
	TemporaryBuf[6] := '~';

     end;


    if tya(10) and									// tya			; 10

       bne_a(3) and									// bne @+		; 3

       ldy_1(0) and 									// ldy #1		; 0	WORD >= WORD
       (lda(1) or and_ora_eor(1)) and							// lda|and|ora|eor A+1	; 1
       cmp(2) and									// cmp B+1		; 2
//       bne_a(3) and									// bne @+		; 3
       lda(4) and									// lda A		; 4
       cmp(5) and									// cmp B		; 5
       lab_a(6) and									//@			; 6
       bcs_a(7) and									// bcs @+		; 7
       dey(8) and									// dey			; 8
       lab_a(9) then									//@			; 9
//       tya(10) and									// tya			; 10
     begin

	TemporaryBuf[0] := '~';

	TemporaryBuf[7] := #9'lda #$00';
	TemporaryBuf[8] := #9'rol @';
	TemporaryBuf[9] := '~';
	TemporaryBuf[10]:= '~';

     end;


    if tya(10) and									// tya			; 10

       eor_im_80(6) and									// eor #$80		; 6

       ldy_1(0) and 									// ldy #1		; 0	SMALLINT > SMALLINT
       lda(1) and									// lda A		; 1
       cmp(2) and									// cmp B		; 2
       lda(3) and									// lda A+1		; 3
       sbc(4) and									// sbc B+1		; 4
       svc(5) and									// svc			; 5
//       eor_im_80(6) and								// eor #$80		; 6
       bmi_a(7) and									// bmi @+		; 7
       dey(8) and									// dey			; 8
       lab_a(9) then									//@			; 9
//       tya(10) then									// tya			; 10
     begin

	TemporaryBuf[0] := '~';

	TemporaryBuf[7] := #9'asl @';
	TemporaryBuf[8] := #9'lda #$00';
	TemporaryBuf[9] := #9'rol @';
	TemporaryBuf[10]:= '~';

     end;


    if eor_im_80(5) and									// eor #$80		; 5

       lda(0) and									// lda A		; 0
       cmp(1) and									// cmp B		; 1
       lda(2) and									// lda A+1		; 2
       sbc(3) and									// sbc B+1		; 3
       svc(4) and									// svc			; 4
//       eor_im_80(5) and								// eor #$80		; 5
       SKIP(6) and									// SKIP			; 6
       ldy(7) then									// ldy A		; 7
     if argMatch(0, 7) then
     begin

	TemporaryBuf[0] := #9'ldy ' + GetARG(0);
	TemporaryBuf[1] := #9'cpy ' + GetARG(1);

	TemporaryBuf[7] := '~';

     end;


    if tya(8) and									// tya			; 8

       beq_a(5) and									// beq @+		; 5

       ldy_1(2) and 									// ldy #1		; 2
       lda(3) and									// lda			; 3
       cmp(4) and									// cmp			; 4
//       beq_a(5) and									// beq @+		; 5
       dey(6) and									// dey			; 6
       lab_a(7) and									//@			; 7
//       tya(8) and									// tya			; 8
       ora(9) and									// ora			; 9
       sta_stack(10) and								// sta :STACKORIGIN	; 10
       lda_stack(11) and								// lda :STACKORIGIN	; 11
       jeq_l(12) and									// jeq l_		; 12
       (SKIP(13) = false) then								//~SKIP			; 13
     if argMatch(10, 11) then
     begin

	if cmp_im_0(4) then TemporaryBuf[4] := '~';

	TemporaryBuf[7] := #9'lda ' + GetARG(9);
	TemporaryBuf[8] := #9'bne @+';
	TemporaryBuf[9] := TemporaryBuf[3];
	TemporaryBuf[10] := TemporaryBuf[4];
	TemporaryBuf[11] := #9'jne ' + GetARG(12);
	TemporaryBuf[12] := '@';

	TemporaryBuf[2] := '~';
	TemporaryBuf[3] := '~';
	TemporaryBuf[4] := '~';
	TemporaryBuf[5] := '~';
	TemporaryBuf[6] := '~';

     end;


    if tya(8) and									// tya			; 8

       beq_a(5) and									// beq @+		; 5

       ldy_1(2) and 									// ldy #1		; 2
       lda(3) and									// lda			; 3
       cmp(4) and									// cmp			; 4
//       beq_a(5) and									// beq @+		; 5
       dey(6) and									// dey			; 6
       lab_a(7) and									//@			; 7
//       tya(8) and									// tya			; 8
       and_(9) and									// and			; 9
       sta_stack(10) and								// sta :STACKORIGIN	; 10
       lda_stack(11) and								// lda :STACKORIGIN	; 11
       jeq_l(12) and									// jeq l_		; 12
       (SKIP(13) = false) then								//~SKIP			; 13
     if argMatch(10, 11) then
     begin

	TemporaryBuf[2] := '~';

	if cmp_im_0(4) then TemporaryBuf[4] := '~';

	TemporaryBuf[5] := #9'jne ' + GetARG(12);
	TemporaryBuf[6] := '~';
	TemporaryBuf[7] := '~';
	TemporaryBuf[8] := '~';
	TemporaryBuf[9] := #9'lda ' + GetARG(9);
	TemporaryBuf[10] := '~';
	TemporaryBuf[11] := '~';

     end;


    if tya(8) and									// tya			; 8

       bne_a(5) and									// bne @+		; 5

       ldy_1(2) and 									// ldy #1		; 2
       lda(3) and									// lda			; 3
       cmp(4) and									// cmp			; 4
//       bne_a(5) and									// bne @+		; 5
       dey(6) and									// dey			; 6
       lab_a(7) and									//@			; 7
//       tya(8) and									// tya			; 8
       and_(9) and									// and			; 9
       sta_stack(10) and								// sta :STACKORIGIN	; 10
       lda_stack(11) and								// lda :STACKORIGIN	; 11
       jeq_l(12) and									// jeq l_		; 12
       (SKIP(13) = false) then								//~SKIP			; 13
     if argMatch(10, 11) then
     begin

	TemporaryBuf[2] := '~';

	if cmp_im_0(4) then TemporaryBuf[4] := '~';

	TemporaryBuf[5] := TemporaryBuf[12];
	TemporaryBuf[6] := '~';
	TemporaryBuf[7] := '~';
	TemporaryBuf[8] := '~';
	TemporaryBuf[9] := #9'lda ' + GetARG(9);
	TemporaryBuf[10] := '~';
	TemporaryBuf[11] := '~';

     end;


    if tya(8) and									// tya			; 8

       beq_a(5) and									// beq @+		; 5

       ldy_1(2) and 									// ldy #1		; 2
       lda(3) and									// lda			; 3
       cmp(4) and									// cmp			; 4
//       beq_a(5) and									// beq @+		; 5
       dey(6) and									// dey			; 6
       lab_a(7) and									//@			; 7
//       tya(8) and									// tya			; 8
       and_(9) and									// and			; 9
       sta_stack(10) and								// sta :STACKORIGIN	; 10
       lda_stack(11) and								// lda :STACKORIGIN	; 11
       jne_l(12) and									// jne l_		; 12
       (SKIP(13) = false) then								//~SKIP			; 13
     if argMatch(10, 11) then
     begin

	TemporaryBuf[2] := '~';

	if cmp_im_0(4) then TemporaryBuf[4] := '~';

	TemporaryBuf[5] := #9'bne @+';
	TemporaryBuf[6] := '~';
	TemporaryBuf[7] := '~';
	TemporaryBuf[8] := '~';
	TemporaryBuf[9] := #9'lda ' + GetARG(9);
	TemporaryBuf[10] := TemporaryBuf[12];
	TemporaryBuf[11] := '@';
	TemporaryBuf[12] := '~';

     end;


    if lab_a(7) and									//@			; 7

       cmp_im_0(4) and									// cmp #$00		; 4

       ldy_1(2) and 									// ldy #1		; 2
       lda(3) and									// lda			; 3
//       cmp_im_0(4) and								// cmp #$00		; 4
       beq_a(5) and									// beq @+		; 5
       dey(6) and									// dey			; 6
//       lab_a(7) and									//@			; 7
       sty(8) and									// sty			; 8
       (sty(9) = false) and (tya(9) = false) then					//~sty|~tya		; 9
     begin

	TemporaryBuf[2] := #9'lda #$00';
	TemporaryBuf[3] := #9'cmp ' + GetARG(3);
	TemporaryBuf[4] := #9'rol @';
	TemporaryBuf[5] := #9'sta ' + GetARG(8);
	TemporaryBuf[6] := '~';
	TemporaryBuf[7] := '~';
	TemporaryBuf[8] := '~';

     end;


    if tya(8) and									// tya			; 8

       cmp_im_0(4) and									// cmp #$00		; 4

       ldy_1(2) and 									// ldy #1		; 2
       lda(3) and									// lda			; 3
//       cmp_im_0(4) and								// cmp #$00		; 4
       beq_a(5) and									// beq @+		; 5
       dey(6) and									// dey			; 6
       lab_a(7) and									//@			; 7
//       tya(8) and									// tya			; 8
       (sta(9) or and_ora_eor(9)) then							// sta|and|ora|eor	; 9
     begin

	TemporaryBuf[2] := #9'lda #$00';
	TemporaryBuf[3] := #9'cmp ' + GetARG(3);
	TemporaryBuf[4] := #9'rol @';
	TemporaryBuf[5] := '~';
	TemporaryBuf[6] := '~';
	TemporaryBuf[7] := '~';
	TemporaryBuf[8] := '~';

     end;


   if sta_stack(0) and									// sta :STACKORIGIN	; 0
      ldy_1(1) and									// ldy #1		; 1
      lda_stack(2) and									// lda :STACKORIGIN	; 2
      (cmp(3) or and_ora_eor(3)) then							// cmp|and|ora|eor	; 3
    if argMatch(0, 2) then
    begin

      TemporaryBuf[0] := '~';

      TemporaryBuf[2] := '~';

    end;


   if lda(0) and (lda_stack(0) = false) and						// lda			; 0
      sta_stack(1) and									// sta :STACKORIGIN	; 1
      lda(2) and (lda_stack(2) = false) and						// lda			; 2
      cmp_stack(3) then									// cmp :STACKORIGIN	; 3
    if argMatch(1, 3) then
    begin

      TemporaryBuf[3] := #9'cmp ' + GetARG(0);

      TemporaryBuf[0] := '~';
      TemporaryBuf[1] := '~';

    end;


   if lab_l(10) and									//l_			; 10

      inc_(0) and									// inc C		; 0
      sne(1) and									// sne			; 1
      inc_(2) and									// inc C+1		; 2
											//			; 3
      opti(4) and									//; optimize 		; 4
											//			; 5
      lda(6) and									// lda C+1		; 6
      cmp(7) and									// cmp			; 7
      SKIP(8) and									// SKIP			; 8
      jmp(9) then									// jmp			; 9
//      lab_l(10) then									//l_			; 10
    if argMatch(2, 6) then
    begin

      TemporaryBuf[1] := #9'bne ' + TemporaryBuf[10];

    end;


end;	// procedure
