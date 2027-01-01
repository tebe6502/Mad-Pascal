
// -----------------------------------------------------------------------------
// ===				      CMP.
// -----------------------------------------------------------------------------

procedure opt_TEMP_CMP_0;
var p: integer;
begin


   if lab_a(14) and										//@			; 14

      cmp_im_0(4) and										// cmp #$00		; 4

      ldy_1(2) and										// ldy #1		; 2
      lda(3) and										// lda			; 3
//      cmp_im_0(4) and										// cmp #$00		; 4
      beq_a(5) and										// beq @+		; 5
      dey(6) and										// dey			; 6
      lab_a(7) and										//@			; 7
      sty_stack(8) and										// sty :STACKORIGIN	; 8
      ldy_1(9) and										// ldy #1		; 9
      lda(10) and										// lda			; 10
      cmp_im_0(11) and										// cmp #$00		; 11
      beq_a(12) and										// beq @+		; 12
      dey(13) and										// dey			; 13
//      lab_a(14) and										//@			; 14
      tya(15) and										// tya			; 15
      and_stack(16) then									// and :STACKORIGIN	; 16
    if argMatch(8, 16) then
     begin
      TemporaryBuf[16] := '~';

      TemporaryBuf[11] := #9'ora ' + GetARG(3);

      TemporaryBuf[2] := '~';
      TemporaryBuf[3] := '~';
      TemporaryBuf[4] := '~';
      TemporaryBuf[5] := '~';
      TemporaryBuf[6] := '~';
      TemporaryBuf[7] := '~';
      TemporaryBuf[8] := '~';
     end;


   if (cmp_im_0(2) or lda(2)) and (IFTMP(2) = false) and					// lda|cmp #$00		; 2	~lda IFTMP_
      jne_l(3) and										// jne l_		; 3
      (lab_l(4) = false) and (lab_a(4) = false) then						//~l_xxxx|@		; 4
    begin

      for p:=4 to High(TemporaryBuf) do
       if lda(p) then begin

        if lda_im_0(p) then TemporaryBuf[p] := '~';

	Break;

       end else
        if pos1('#asm:', p) or

	   lab_l(p) or
           jsr(p) or
	   tya(p) or
	   _IF(p) or
           LOCAL(p) or
	   TILDE(p) or
           pos1_lab(#9'@', p) then Break;

    end;


   if lab_a(3) and										//@			; 3

      cmp_im_0(0) and										// cmp #$00		; 0	cmp #$00 -> SEC -> !!BCC!!
      bcc_a(1) and										// bcc @+		; 1
      jne(2) then										// jne			; 2
//      lab_a(3) then										//@			; 3
    begin
      TemporaryBuf[0] := '~';
      TemporaryBuf[1] := '~';
    end;


   if lab_a(6) and										//@			; 6

      cmp_im_0(3) and										// cmp #$00		; 3

      sta_stack(0) and										// sta :STACKORIGIN	; 0
      ldy_1(1) and										// ldy #1		; 1
      lda_stack(2) and										// lda :STACKORIGIN	; 2
//      cmp_im_0(3) and										// cmp #$00		; 3
      (beq_a(4) or bne_a(4)) and								// beq|bne		; 4
      dey(5) and										// dey			; 5
//      lab_a(6) and										//@			; 6
      (tya(7) or sty(7)) then									// tya|sty		; 7
     if argMatch(0, 2) then
      begin
	TemporaryBuf[0] := '~';

	TemporaryBuf[2] := '~';
      end;


   if lab_a(5) and										//@			; 5

      cmp_im_0(2) and										// cmp #$00		; 2

      ldy_1(0) and										// ldy #1		; 0
      lda(1) and (lda_stack(1) = false) and							// lda 			; 1
//      cmp_im_0(2) and										// cmp #$00		; 2
      (beq_a(3) or bne_a(3)) and								// beq|bne		; 3
      dey(4) and										// dey			; 4
//      lab_a(5) and										//@			; 5
      (tya(6) or sty(6)) then									// tya|sty		; 6
     begin
       TemporaryBuf[2] := '~';
     end;


   if lab_a(5) and										//@			; 5

      cmp_im_0(2) and										// cmp #$00		; 2

      ldy_1(0) and										// ldy #1		; 0
      and_ora_eor(1) and									// and|ora|eor		; 1
//      cmp_im_0(2) and										// cmp #$00		; 2
      (beq_a(3) or bne_a(3)) and								// beq|bne		; 3
      dey(4) and										// dey			; 4
//      lab_a(5) and										//@			; 5
      (tya(6) or sty(6)) then									// tya|sty		; 6
     begin
       TemporaryBuf[2] := '~';
     end;


   if lab_a(11) and										//@			; 11

      cmp_im_0(4) and										// cmp #$00		; 4

      ldy_1(2) and										// ldy #1		; 2
      lda(3) and										// lda 			; 3
//      cmp_im_0(4) and										// cmp #$00		; 4
      bne_a(5) and										// bne			; 5
      lda(6) and										// lda 			; 6
      cmp_im_0(7) and										// cmp #$00		; 7
      lab_a(8) and										//@			; 8
      (beq_a(9) or bne_a(9)) and								// beq|bne		; 9
      dey(10) and										// dey			; 10
//      lab_a(11) and										//@			; 11
      (tya(12) or sty(12)) then									// tya|sty		; 12
     begin
	TemporaryBuf[4] := #9'ora ' + GetARG(6);
	TemporaryBuf[5] := '~';
	TemporaryBuf[6] := '~';
	TemporaryBuf[7] := '~';
	TemporaryBuf[8] := '~';
     end;


   if lab_a(7) and										//@			; 7

      cmp_im_0(4) and										// cmp #$00		; 4

      (lda(2) or sta(2)) and									// lda|sta		; 2
      sta(3) and										// sta			; 3
//      cmp_im_0(4) and										// cmp #$00		; 4
      (beq_a(5) or bne_a(5)) and								// beq|bne		; 5
      jmp_l(6) then										// jmp l_		; 6
//      lab_a(7) then										//@			; 7
    begin
     TemporaryBuf[4] := '~';
    end;


   if lab_a(16) and										//@			; 16

      cmp_im_0(6) and										// cmp #$00		; 6

      lda(2) and										// lda W		; 2
      cmp_im_0(3) and										// cmp #$00		; 3
      bne_a(4) and										// bne @+		; 4
      lda(5) and										// lda W		; 5
//      cmp_im_0(6) and										// cmp #$00		; 6
      bne_a(7) and										// bne @+		; 7
      lda(8) and										// lda W		; 8
      cmp_im_0(9) and										// cmp #$00		; 9
      bne_a(10) and										// bne @+		; 10
      lda(11) and										// lda W		; 11
      cmp_im_0(12) and										// cmp #$00		; 12
      lab_a(13) and										//@			; 13
      (beq_a(14) or bne_a(14)) and								// beq @+|bne @+	; 14
      dey(15) and										// dey			; 15
//      lab_a(16) and										//@			; 16
      (tya(17) or sty(17)) then									// tya|sty		; 17
    begin
     TemporaryBuf[3] := '~';

     TemporaryBuf[6] := '~';

     TemporaryBuf[9] := '~';

     TemporaryBuf[12] := '~';
    end;


    if lab_a(9) and										//@			; 9

       cmp_im_0(2) and										// cmp #$00		; 2

       ldy_1(0) and										// ldy #1		; 0
       lda(1) and										// lda W+1		; 1
//       cmp_im_0(2) and									// cmp #$00		; 2
       bne_a(3) and										// bne @+		; 3
       lda(4) and										// lda W		; 4
       cmp(5) and										// cmp			; 5
       lab_a(6) and										//@			; 6
       bcs_a(7) and										// bcs @+		; 7
       dey(8) and										// dey			; 8
//       lab_a(9) and										//@			; 9
       (tya(10) or sty(10)) then								// tya|sty		; 10
      begin
       TemporaryBuf[2] := '~';

       TemporaryBuf[6] := '~';
      end;


// -----------------------------------------------------------------------------


   if lab_a(16) and										//@			; 16

      cmp_im_0(3) and										// cmp #$00		; 3

      lda_bp2_y(2) and										// lda (:bp2),y		; 2
//      cmp_im_0(3) and										// cmp #$00		; 3
      bne_a(4) and										// bne @+		; 4
      dey(5) and										// dey			; 5
      lda_bp2_y(6) and										// lda (:bp2),y		; 6
      cmp(7) and										// cmp			; 7
      bne_a(8) and										// bne @+		; 8
      dey(9) and										// dey			; 9
      lda_bp2_y(10) and										// lda (:bp2),y		; 10
      cmp(11) and										// cmp			; 11
      bne_a(12) and										// bne @+		; 12
      dey(13) and										// dey			; 13
      lda_bp2_y(14) and										// lda (:bp2),y		; 14
      cmp(15) and										// cmp			; 15
//      lab_a(16) and										//@			; 16
      (jeq(17) or jne(17)) and									// jeq|jne		; 17
      (SKIP(18) = false) then									//~SKIP			; 18
    begin
     TemporaryBuf[3] := '~';

     if cmp_im_0(7) then TemporaryBuf[7] := '~';
     if cmp_im_0(11) then TemporaryBuf[11] := '~';
     if cmp_im_0(15) then TemporaryBuf[15] := '~';

     if jeq(17) then begin
      TemporaryBuf[16] := TemporaryBuf[17];
      TemporaryBuf[17] := '@';
     end;

    end;


   if lab_a(12) and										//@			; 12

      cmp_im_0(3) and										// cmp #$00		; 3

      lda_bp2_y(2) and										// lda (:bp2),y		; 2
//      cmp_im_0(3) and										// cmp #$00		; 3
      bne_a(4) and										// bne @+		; 4
      dey(5) and										// dey			; 5
      lda_bp2_y(6) and										// lda (:bp2),y		; 6
      cmp(7) and										// cmp			; 7
      bne_a(8) and										// bne @+		; 8
      dey(9) and										// dey			; 9
      lda_bp2_y(10) and										// lda (:bp2),y		; 10
      cmp(11) and										// cmp			; 11
//      lab_a(12) and										//@			; 12
      eq_ne(13) and										// jeq|jne|beq|bne	; 13
      (SKIP(14) = false) then									//~SKIP			; 14
    begin
     TemporaryBuf[3] := '~';
    end;


   if lab_a(8) and										//@			; 8

      cmp_im_0(3) and										// cmp #$00		; 3

      lda_bp2_y(2) and										// lda (:bp2),y		; 2
//      cmp_im_0(3) and										// cmp #$00		; 3
      bne_a(4) and										// bne @+		; 4
      dey(5) and										// dey			; 5
      lda_bp2_y(6) and										// lda (:bp2),y		; 6
      cmp(7) and										// cmp			; 7
//      lab_a(8) and										//@			; 8
      eq_ne(9) and										// jeq|jne|beq|bne	; 9
      (SKIP(10) = false) then									//~SKIP			; 10
    begin
     TemporaryBuf[3] := '~';
    end;


   if lab_a(4) and										//@			; 4

      lda_bp2_y(2) and										// lda (:bp2),y		; 2
      cmp_im_0(3) and										// cmp #$00		; 3
//      lab_a(4) and										//@			; 4
      eq_ne(5) and										// jeq|jne|beq|bne	; 5
      (SKIP(6) = false) then									//~SKIP			; 6
    begin
     TemporaryBuf[3] := '~';
    end;


// -----------------------------------------------------------------------------


   if lab_a(12) and										//@			; 12

      cmp_im_0(4) and										// cmp #$00		; 4

      lda(2) and										// lda W		; 2
      and_ora_eor(3) and									// and|ora}eor		; 3
//      cmp_im_0(4) and										// cmp #$00		; 4
      bne_a(5) and										// bne @+		; 5
      lda(6) and										// lda W		; 6
      and_ora_eor(7) and									// and|ora|eor		; 7
      cmp(8) and										// cmp 			; 8
      bne_a(9) and										// bne @+		; 9
      lda(10) and										// lda W		; 10
      cmp(11) and										// cmp 			; 11
//      lab_a(12) and										//@			; 12
      eq_ne(13) and										// jeq|jne|beq|bne	; 13
      (SKIP(14) = false) then									//~SKIP			; 14
    begin
     TemporaryBuf[4] := '~';
    end;


   if lab_a(8) and										//@			; 8

      cmp_im_0(4) and										// cmp #$00		; 4

      lda(2) and										// lda W		; 2
      and_ora_eor(3) and									// and|ora|eor		; 3
      cmp_im_0(4) and										// cmp #$00		; 4
      bne_a(5) and										// bne @+		; 5
      lda(6) and										// lda W		; 6
      cmp(7) and										// cmp 			; 7
//      lab_a(8) and										//@			; 8
      eq_ne(9) and										// jeq|jne|beq|bne	; 9
      (SKIP(10) = false) then									//~SKIP			; 10
    begin
     TemporaryBuf[4] := '~';
    end;


// -----------------------------------------------------------------------------


   if lab_a(13) and										//@			; 13

      cmp_im_0(4) and										// cmp #$00		; 4

      (lda(2) or sta(2)) and									// lda|sta		; 2
      and_ora_eor(3) and									// and|ora}eor		; 3
//      cmp_im_0(4) and										// cmp #$00		; 4
      bne_a(5) and										// bne @+		; 5
      lda(6) and										// lda			; 6
      and_ora_eor(7) and									// and|ora|eor		; 7
      cmp(8) and										// cmp 			; 8
      bne_a(9) and										// bne @+		; 9
      lda(10) and										// lda			; 10
      and_ora_eor(11) and									// and|ora|eor		; 11
      cmp(12) and										// cmp 			; 12
//      lab_a(13) and										//@			; 13
      eq_ne(14) and										// jeq|jne|beq|bne	; 14
      (SKIP(15) = false) then									//~SKIP			; 15
    begin
     TemporaryBuf[4] := '~';
    end;


   if lab_a(9) and										//@			; 9

      cmp_im_0(4) and										// cmp #$00		; 4

      (lda(2) or sta(2)) and									// lda|sta		; 2
      and_ora_eor(3) and									// and|ora|eor		; 3
//      cmp_im_0(4) and										// cmp #$00		; 4
      bne_a(5) and										// bne @+		; 5
      lda(6) and										// lda			; 6
      and_ora_eor(7) and									// and|ora|eor		; 7
      cmp(8) and										// cmp 			; 8
//      lab_a(9) and										//@			; 9
      eq_ne(10) and										// jeq|jne|beq|bne	; 10
      (SKIP(11) = false) then									//~SKIP			; 11
    begin
     TemporaryBuf[4] := '~';
    end;


   if lab_a(5) and										//@			; 5

      cmp_im_0(4) and										// cmp #$00		; 4

      (lda(2) or sta(2)) and									// lda|sta		; 2
      and_ora_eor(3) and									// and|ora|eor		; 3
//      cmp_im_0(4) and										// cmp 			; 4
//      lab_a(5) and										//@			; 5
      eq_ne(6) and										// jeq|jne|beq|bne	; 6
      (SKIP(7) = false) then									//~SKIP			; 7
    begin
     TemporaryBuf[4] := '~';
    end;


// -----------------------------------------------------------------------------


   if lab_a(13) and										//@			; 13

      cmp_im_0(3) and										// cmp #$00		; 3

      (lda(2) or sta(2) or and_ora_eor(2)) and							// lda|sta|and|ora|eor	; 2
//      cmp_im_0(3) and										// cmp #$00		; 3
      bne_a(4) and										// bne @+		; 4
      lda(5) and										// lda			; 5
      cmp(6) and										// cmp 			; 6
      bne_a(7) and										// bne @+		; 7
      lda(8) and										// lda			; 8
      cmp(9) and										// cmp 			; 9
      bne_a(10) and										// bne @+		; 10
      lda(11) and										// lda			; 11
      cmp(12) and										// cmp 			; 12
//      lab_a(13) and										//@			; 13
      (jeq(14) or jne(14)) and									// jeq|jne		; 14
      (SKIP(15) = false) then									//~SKIP			; 15
    begin
     TemporaryBuf[3] := '~';

     if cmp_im_0(6) then TemporaryBuf[6] := '~';
     if cmp_im_0(9) then TemporaryBuf[9] := '~';
     if cmp_im_0(12) then TemporaryBuf[12] := '~';

     if jeq(14) then begin
      TemporaryBuf[13] := TemporaryBuf[14];
      TemporaryBuf[14] := '@';
     end;

    end;


   if lab_a(10) and										//@			; 10

      cmp_im_0(3) and										// cmp #$00		; 3

      (lda(2) or sta(2) or and_ora_eor(2)) and							// lda|sta|and|ora|eor	; 2
//      cmp_im_0(3) and										// cmp #$00		; 3
      bne_a(4) and										// bne @+		; 4
      lda(5) and										// lda			; 5
      cmp(6) and										// cmp 			; 6
      bne_a(7) and										// bne @+		; 7
      lda(8) and										// lda			; 8
      cmp(9) and										// cmp 			; 9
//      lab_a(10) and										//@			; 10
      eq_ne(11) and										// jeq|jne|beq|bne	; 11
      (SKIP(12) = false) then									//~SKIP			; 12
    begin
     TemporaryBuf[3] := '~';
    end;


   if lab_a(7) and										//@			; 7

      cmp_im_0(3) and										// cmp #$00		; 3

      (lda(2) or sta(2) or and_ora_eor(2)) and							// lda|sta|and|ora|eor	; 2
//      cmp_im_0(3) and										// cmp #$00		; 3
      bne_a(4) and										// bne @+		; 4
      lda(5) and										// lda			; 5
      cmp(6) and										// cmp 			; 6
//      lab_a(7) and										//@			; 7
      eq_ne(8) and										// jeq|jne|beq|bne	; 8
      (SKIP(9) = false) then									//~SKIP			; 9
    begin
     TemporaryBuf[3] := '~';
    end;


   if lab_a(4) and										//@			; 4

      (lda(2) or sta(2) or and_ora_eor(2)) and							// lda|sta|and|ora|eor	; 2
      cmp_im_0(3) and										// cmp #$00		; 3
//      lab_a(4) and										//@			; 4
      eq_ne(5) and										// jeq|jne|beq|bne	; 5
      (SKIP(6) = false) then									//~SKIP			; 6
    begin
     TemporaryBuf[3] := '~';
    end;


end;	// procedure
