
// -----------------------------------------------------------------------------
// ===		     		      TEMP.
// -----------------------------------------------------------------------------

procedure opt_TEMP;
var p: integer;
    tmp: string;
begin


   if lda(10) and (iy(10) = false) and							// lda			; 10	!!! LDY before LDA
      ldy(11) and									// ldy			; 11
      sta(12) then									// sta			; 12
    begin
	tmp := TemporaryBuf[10];

	TemporaryBuf[10] := TemporaryBuf[11];
	TemporaryBuf[11] := tmp;
    end;


   if lda(10) and									// lda			; 10
      cmp(11) and									// cmp			; 11
      jcc_l(12) and									// jcc			; 12	branch if C=0
      lda(13) and									// lda			; 13	C=1
      sub(14) then									// sub			; 14
    begin
	TemporaryBuf[14] := #9'sbc ' + GetARG(14);
    end;


   if jcc_l(10) and									// jcc			; 10	branch if C=0
      											//			; 11
      opti(12) and									//; optimize 		; 12
      											//			; 13	C=1
      sub(14) then									// sub			; 14
    begin
	TemporaryBuf[14] := #9'sbc ' + GetARG(14);
    end;


   if jcc_l(10) and									// jcc			; 10	branch if C=0
      											//			; 11
      opti(12) and									//; optimize 		; 12
      											//			; 13	C=1
      lda(14) and									// lda			; 14
      sub(15) then									// sub			; 15
    begin
	TemporaryBuf[15] := #9'sbc ' + GetARG(15);
    end;


   if jcc_l(10) and									// jcc			; 10	branch if C=0
      											//			; 11
      opti(12) and									//; optimize 		; 12
      											//			; 13	C=1
      ldy(14) and									// ldy			; 14
      lda(15) and									// lda			; 15
      sub(16) then									// sub			; 16
    begin
	TemporaryBuf[16] := #9'sbc ' + GetARG(16);
    end;


   if jcs_l(10) and									// jcs			; 10	branch if C=1
      											//			; 11
      opti(12) and									//; optimize 		; 12
      											//			; 13	C=0
      add(14) then									// add			; 14
    begin
	TemporaryBuf[14] := #9'adc ' + GetARG(14);
    end;


   if jcs_l(10) and									// jcs			; 10	branch if C=1
      											//			; 11
      opti(12) and									//; optimize 		; 12
      											//			; 13	C=0
      lda(14) and									// lda			; 14
      add(15) then									// add			; 15
    begin
	TemporaryBuf[15] := #9'adc ' + GetARG(15);
    end;


   if jcs_l(10) and									// jcs			; 10	branch if C=1
     											//			; 11
      opti(12) and									//; optimize 		; 12
      											//			; 13	C=0
      ldy(14) and									// ldy			; 14
      lda(15) and									// lda			; 15
      add(16) then									// add			; 16
    begin
	TemporaryBuf[16] := #9'adc ' + GetARG(16);
    end;


   if jcs_l(10) and									// jcs			; 10	branch if C=1     											//			; 13	C=0
      ldy(11) and									// ldy			; 11	C=0
      lda(12) and									// lda			; 12
      add(13) then									// add			; 13
    begin
	TemporaryBuf[13] := #9'adc ' + GetARG(13);
    end;


   if jcs_l(10) and									// jcs			; 10	branch if C=1     											//			; 13	C=0
      (lda(11) or ldy(11)) and								// lda			; 11	C=0
      add(12) then									// add			; 12
    begin
	TemporaryBuf[12] := #9'adc ' + GetARG(12);
    end;


   if scc(10) and									// scc			; 10	branch if C=0
      inc_(11) and									// inc			; 11
      											//			; 12
      opti(13) and									//; optimize 		; 13
     											//			; 14	C=0
      add(15) then									// add			; 15
    begin
	TemporaryBuf[10] := #9'bcc @+';

	TemporaryBuf[12] := #9'clc';
	TemporaryBuf[13] := '@';
	TemporaryBuf[14] := '~';
	TemporaryBuf[15] := #9'adc ' + GetARG(15);
    end;


   if scs(10) and									// scs			; 10	branch if C=1
      dec_(11) and									// dec			; 11
      											//			; 12
      opti(13)and									//; optimize 		; 13
      											//			; 14	C=1
      sub(15) then									// sub			; 15
    begin
	TemporaryBuf[10] := #9'bcs @+';

	TemporaryBuf[12] := #9'sec';
	TemporaryBuf[13] := '@';
	TemporaryBuf[14] := '~';
	TemporaryBuf[15] := #9'sbc ' + GetARG(15);
    end;


// -----------------------------------------------------------------------------


   if lda(0) and									// lda			; 0
      sta(1) and									// sta I+1		; 1
      											//			; 2
      opti(3) and									//; optimize 		; 3
     											//			; 4
      inc_(5) and									// inc I		; 5
      sne(6) and									// sne			; 6
      inc_(7) then									// inc I+1		; 7
    if argMatch(1, 7) then
    begin
    	TemporaryBuf[0] := #9'ldy ' + GetARG(0);

	TemporaryBuf[7] := #9'sty ' + GetARG(7);

	TemporaryBuf[1] := TemporaryBuf[2];
	TemporaryBuf[2] := TemporaryBuf[3];
	TemporaryBuf[3] := TemporaryBuf[4];
	TemporaryBuf[4] := TemporaryBuf[5];
	TemporaryBuf[5] := TemporaryBuf[6];
	TemporaryBuf[6] := #9'iny';
    end;


   if ldy(0) and									// ldy I		; 0
      lda(1) and									// lda			; 1
      add_sub(2) and									// add|sub		; 2
      sta_bp_1(3) and									// sta :bp+1		; 3
      lda(4) and									// lda			; 4
      sta_bp_y(5) and									// sta (:bp),y		; 5
      											//			; 6
      opti(7) and									//; optimize 		; 7
      											//			; 8
      lda(9) then									// lda I		; 9
    if argMatch(0, 9) then
    begin
	TemporaryBuf[9] := #9'tya';
    end;


   if ldy(0) and									// ldy I		; 0
      sta(1) and									// sta			; 1
      											//			; 2
      opti(3) and									//; optimize 		; 3
      											//			; 4
      lda(5) then									// lda I		; 5
    if argMatch(0, 5) then
    begin
	TemporaryBuf[5] := #9'tya';
    end;


   if ldy(0) and									// ldy I		; 0
      lda(1) and									// lda			; 1
      sta(2) and									// sta			; 2
     											//			; 3
      opti(4) and									//; optimize 		; 4
     											//			; 5
      lda(6) then									// lda I		; 6
    if argMatch(0, 6) then
    begin
	TemporaryBuf[6] := #9'tya';
    end;


   if sta_stack(0) and									// sta :STACKORIGIN		; 0
      tya(1) and									// tya				; 1
      adc_im_0(2) and									// adc #$00			; 2
      sta_stack(3) and									// sta :STACKORIGIN+STACKWIDTH	; 3
      lda_stack(4) and									// lda :STACKORIGIN		; 4
      cmp(5) and									// cmp				; 5
      lda_stack(6) and									// lda :STACKORIGIN+STACKWIDTH	; 6
      sbc(7) then									// sbc				; 7
    if argMatch(0, 4) and
       argMatch(3, 6) then
    begin
	TemporaryBuf[0] := '~';
	TemporaryBuf[1] := #9'scc';
	TemporaryBuf[2] := #9'iny';
	TemporaryBuf[3] := '~';
	TemporaryBuf[4] := '~';

	TemporaryBuf[6] := #9'tya';
    end;


   if adc_im_0(10) and									// adc #$00		; 10

      //lda(0) and									// lda A		; 0
      add(1) and									// add			; 1
      sta(2) and									// sta A		; 2
      lda(3) and (iy(3) = false) and							// lda A+1		; 3
      adc(4) and									// adc |#$00		; 4
      sta(5) and									// sta A+1		; 5
      lda(6) and									// lda A+2		; 6
      adc_im_0(7) and									// adc #$00		; 7
      sta(8) and									// sta A+2		; 8
      lda(9) and									// lda A+3		; 9
//      adc_im_0(10) and								// adc #$00		; 10
      sta(11) then									// sta A+3		; 11
    if //argMatch(0, 2) and
       argMatch(3, 5) and
       argMatch(6, 8) and
       argMatch(9, 11) then
    begin

     if adc_im_0(4) then begin
       TemporaryBuf[3] := #9'bcc @+';
       TemporaryBuf[4] := #9'inc ' + GetARG(5);
       TemporaryBuf[5] := #9'bne @+';
       TemporaryBuf[6] := #9'inc ' + GetARG(8);
       TemporaryBuf[7] := #9'bne @+';
       TemporaryBuf[8] := #9'inc ' + GetARG(11);
       TemporaryBuf[9] := '@';
       TemporaryBuf[10]:= '~';
       TemporaryBuf[11]:= '~';
     end else begin
       TemporaryBuf[6] := #9'bcc @+';
       TemporaryBuf[7] := #9'inc ' + GetARG(8);
       TemporaryBuf[8] := #9'bne @+';
       TemporaryBuf[9] := #9'inc ' + GetARG(11);
       TemporaryBuf[10]:= '@';
       TemporaryBuf[11]:= '~';
     end;

    end;


   if sbc_im_0(10) and									// sbc #$00		; 10

      //lda(0) and									// lda A		; 0
      sub(1) and									// sub			; 1
      sta(2) and									// sta A		; 2
      lda(3) and (iy(3) = false) and							// lda A+1		; 3
      sbc_im_0(4) and									// sbc #$00		; 4
      sta(5) and									// sta A+1		; 5
      lda(6) and									// lda A+2		; 6
      sbc_im_0(7) and									// sbc #$00		; 7
      sta(8) and									// sta A+2		; 8
      lda(9) and									// lda A+3		; 9
//      sbc_im_0(10) and								// sbc #$00		; 10
      sta(11) then									// sta A+3		; 11
    if //argMatch(0, 2) and
       argMatch(3, 5) and
       argMatch(6, 8) and
       argMatch(9, 11) then
    begin
     TemporaryBuf[10]:= '@'#9'dec ' + GetARG(3);

     TemporaryBuf[4] := TemporaryBuf[3];
     TemporaryBuf[5] := #9'bne @+';

     TemporaryBuf[3] := #9'bcs @+1';

     TemporaryBuf[7] := #9'sne';
     TemporaryBuf[8] := #9'dec ' + GetARG(9);
     TemporaryBuf[9] := #9'dec ' + GetARG(6);

     TemporaryBuf[11]:= '@';
    end;


   if adc_im_0(3) and									// adc #$00			; 3

      add(0) and									// add				; 0
      sta(1) and									// sta :STACKORIGIN		; 1
      lda(2) and (iy(2) = false) and							// lda :STACKORIGIN+STACKWIDTH	; 2
//      adc_im_0(3) and									// adc #$00			; 3
      sta(4) and									// sta :STACKORIGIN+STACKWIDTH	; 4
      asl_stack(5) and									// asl :STACKORIGIN		; 5
      rol_stack(6) and									// rol :STACKORIGIN+STACKWIDTH	; 6
      lda_stack(7) then									// lda :STACKORIGIN		; 7
    if argMatch(2, 4) and
       argMatch(1, 5) and
       argMatch(5, 7) then
    begin
     TemporaryBuf[1] := '~';
     TemporaryBuf[2] := #9'scc';
     TemporaryBuf[3] := #9'inc ' + GetARG(4);
     TemporaryBuf[4] := '~';
     TemporaryBuf[5] := #9'asl @';

     TemporaryBuf[7] := '~';
    end;


   if adc_im_0(3) and									// adc #$00		; 3

      add(0) and									// add			; 0
      sta(1) and									// sta			; 1
      lda(2) and (iy(2) = false) and							// lda A+2		; 2
//      adc_im_0(3) and									// adc #$00		; 3
      sta(4) and									// sta A+2		; 4
											//			; 5
      (adc(6) = false) then								//~adc			; 6
    if argMatch(2, 4) then
    begin
     TemporaryBuf[2] := #9'scc';
     TemporaryBuf[3] := #9'inc ' + GetARG(4);
     TemporaryBuf[4] := '~';
    end;


   if sbc_im_0(3) and									// sbc #$00		; 3

      sub(0) and									// sub			; 0
      sta(1) and									// sta			; 1
      lda(2) and (iy(2) = false	) and							// lda A+2		; 2
//      sbc_im_0(3) and									// sbc #$00		; 3
      sta(4) and									// sta A+2		; 4
											//			; 5
      (sbc(6) = false) then								//~sbc			; 6
    if argMatch(2, 4) then
    begin
     TemporaryBuf[2] := #9'scs';
     TemporaryBuf[3] := #9'dec ' + GetARG(4);
     TemporaryBuf[4] := '~';
    end;


   if ldy(0) and									// ldy I		; 0
      lda(1) and									// lda			; 1
      sta(2) and									// sta			; 2
      lda(3) then									// lda I		; 3
    if argMatch(0, 3) then
    begin
	TemporaryBuf[3] := #9'tya';
    end;


    if lda_im_0(0) and									// lda #$00		; 0
       sta_stack(1) and									// sta :STACKORIGIN	; 1
       iny(2) and									// iny			; 2
       lda_stack(3) and									// lda :STACKORIGIN	; 3
       ora(4) and									// ora			; 4
       sta(5) then									// sta			; 5
     if argMatch(1, 3) then
     begin
	TemporaryBuf[4] := #9'lda ' + GetARG(4) ;

	TemporaryBuf[0] := '~';
	TemporaryBuf[1] := '~';

	TemporaryBuf[3] := '~';
     end;


   if lsr(0) and									// lsr I		; 0
      											//			; 1
      opti(2) and									//; optimize 		; 2
      											//			; 3
      lda(4) and									// lda I		; 4
      (jne(5) or jeq(5)) then								// jne|jeq		; 5
    if argMatch(0, 4) then
    begin
	TemporaryBuf[4] := '~';
    end;


   if sta(0) and									// sta I		; 0
      scc(1) and									// scc			; 1
      inc_(2) and									// inc I+1		; 2
     											//			; 3
      opti(4) and									//; optimize 		; 4
      											//			; 5
      lda(6) and									// lda			; 6
      add(7) then									// add I		; 7
    if argMatch(0, 7) then
    begin
     TemporaryBuf[6] := #9'add ' + GetARG(6);
     TemporaryBuf[7] := '~';
    end;


   if ldy(0) and									// ldy I		; 0
      sta(1) and									// sta			; 1
      inc_(2) and									// inc I		; 2
     											//			; 3
      opti(4) and									//; optimize 		; 4
      											//			; 5
      lda(6) and									// lda I		; 6
      cmp(7) and									// cmp			; 7
      SKIP(8) then									// jne|jeq|... l_	; 8
    if argMatch(0, 2) and
       argMatch(2, 6) then
    begin
     TemporaryBuf[2] := #9'iny';

     TemporaryBuf[6] := #9'sty ' + GetARG(6);
     TemporaryBuf[7] := #9'cpy ' + GetARG(7);

     if (SKIP(9) = false) and (pos(' l_', TemporaryBuf[8]) > 0) then begin

      tmp := GetARG(8);
      p := 9;
      while (TemporaryBuf[p] <> tmp) and (p < High(TemporaryBuf)) do inc(p);

      if (TemporaryBuf[p] = tmp) and
         mva(p-1) and											// mva ... I
         (TemporaryBuf[p-1] = #9'mva ' + GetString(p-1) + ' ' + GetARG(6)) and	//l_
         EMPTY(p+1) then
  	begin
	 TemporaryBuf[p+1] := TemporaryBuf[6];
	 TemporaryBuf[6] := '~';

	 TemporaryBuf[p-1] := #9'ldy ' + GetString(p-1);
	end;

     end;

    end;


    if (TemporaryBuf[0] = #9'and #$01') and						// and #$01		; 0
       jeq(1) and									// jeq			; 1
       ldy(2) and									// ldy			; 2
       lda(3) and									// lda			; 3
       (TemporaryBuf[4] = #9'add #$01') then						// add #$01		; 4
      begin
	TemporaryBuf[3] := #9'add ' + GetARG(3);
	TemporaryBuf[4] := '~';
      end;


    if inc_(0) and									// inc W		; 0
       sne(1) and									// sne			; 1
       inc_(2) and									// inc W+1		; 2
       (jmp_l(3) or jne(3)) and								// jmp|jne		; 3
       lab_l(4) then									//l_			; 4
       //(TemporaryBuf[5] = '; --- WhileDoEpilog') then					//; --- WhileDoEpilog	; 5
     if (pos(TemporaryBuf[0], TemporaryBuf[2]) > 0) then
      begin
	TemporaryBuf[1] := #9'jne ' + GetARG(3);
      end;


    if ldy(0) and 									// ldy #$00		; 0
       lda(1) and									// lda #$00		; 1
       sta(2) then									// sta			; 2
     if argMatch(0, 1) then
      begin
	TemporaryBuf[1] := #9'tya'
      end;


    if iny(2) and									// iny			; 2
       lda_im_0(3) and									// lda #$00		; 3
       asl_stack(4) then								// asl :STACKORIGIN	; 4
     begin
       TemporaryBuf[2] := '~';

       if iny(1) then begin
        TemporaryBuf[1] := '~';

        if iny(0) then TemporaryBuf[0] := '~';

       end;

     end;


    if sta_stack(0) and 								// sta :STACKORIGIN	; 0
       (iny(1) or dey(1)) and								// iny|dey		; 1
       lda_stack(2) and									// lda :STACKORIGIN	; 2
       (SKIP(3) = false) then
     if argMatch(0, 2) then
      begin
	TemporaryBuf[0] := '~';
	TemporaryBuf[2] := '~';
      end;


    if tay(0) and									// tay			; 0
       iny(1) and									// iny			; 1
       iny(2) then									// iny			; 2
     begin

       if iny(3) then begin						/// iny			; 3
	TemporaryBuf[0] := #9'add #$03';

        TemporaryBuf[3] := '~';
       end else
	TemporaryBuf[0] := #9'add #$02';

       TemporaryBuf[1] := #9'tay';
       TemporaryBuf[2] := '~';
     end;


    if bcc_7(0) and									// bcc *+7		; 0
       beq_5(1) and									// beq *+5		; 1
       jmp_l(2) then									// jmp l_		; 2
      begin
       TemporaryBuf[0] := #9'scc';
       TemporaryBuf[1] := #9'jne ' + GetARG(2);
       TemporaryBuf[2] := '~';
      end;


    if lda(0) and									// lda X		; 0
       cmp(1) and									// cmp Y		; 1
       bcc_7(2) and									// bcc *+7		; 2
       beq_5(3) and									// beq *+5		; 3
       jmp_l(4) then									// jmp l_		; 4
      begin
       TemporaryBuf[2] := #9'lda ' + GetARG(1);
       TemporaryBuf[3] := #9'cmp ' + GetARG(0);
       TemporaryBuf[4] := #9'jcc ' + GetARG(4);

       TemporaryBuf[0] := '~';
       TemporaryBuf[1] := '~';
      end;


    if lda(0) and									// lda X		; 0
       sub(1) and									// sub Y		; 1
       svc(2) and									// svc			; 2
       eor_im_80(3) and									// eor #$80		; 3
       bmi_7(4) and									// bmi *+7		; 4
       beq_5(5) and									// beq *+5		; 5
       jmp_l(6) then									// jmp l_		; 6
      begin
       TemporaryBuf[2] := #9'lda ' + GetARG(1);
       TemporaryBuf[3] := #9'sub ' + GetARG(0);
       TemporaryBuf[4] := #9'svc';
       TemporaryBuf[5] := #9'eor #$80';
       TemporaryBuf[6] := #9'jmi ' + GetARG(6);

       TemporaryBuf[0] := '~';
       TemporaryBuf[1] := '~';
      end;


   if (SKIP(0) = false) and								// beq *+5		; 1
      beq_5(1) and									// jmp l_xxxx		; 2
      jmp_l(2) then
    begin
     TemporaryBuf[1] := #9'jne ' + GetARG(2);
     TemporaryBuf[2] := '~';
    end;


   if (SKIP(0) = false) and								// bmi *+5		; 1
      bmi_5(1) and									// jmp l_xxxx		; 2
      jmp_l(2) then
    begin
     TemporaryBuf[1] := #9'jpl ' + GetARG(2);
     TemporaryBuf[2] := '~';
    end;


   if seq(0) and									// seq			; 0
      jmp_l(1) then									// jmp l_		; 1
    begin
     TemporaryBuf[0]   := #9'jne ' + GetARG(1);
     TemporaryBuf[1] := '~';
    end;


    if ENDL(0) and									// .ENDL		; 0
       bmi_7(1) and									// bmi *+7		; 1
       beq_5(2) and									// beq *+5		; 2
       jmp_l(3) then									// jmp l_		; 3
      begin
       TemporaryBuf[1] := #9'smi';
       TemporaryBuf[2] := #9'jne ' + GetARG(3);
       TemporaryBuf[3] := '~';
      end;


   if lab_l(0) and									//l_			; 0
      lda(1) and									// lda			; 1
      cmp(2) and									// cmp			; 2
      beq_a(3) and									// beq @+		; 3
      jmp_l(4) and 									// jmp l_xxxx		; 4
      lab_a(5) then									//@			; 5
    begin
     TemporaryBuf[3] := #9'jne ' + GetARG(4);
     TemporaryBuf[4] := '~';
     TemporaryBuf[5] := '~';
    end;


   if lab_l(0) and									//l_			; 0
      lda(1) and									// lda			; 1
      cmp(2) and									// cmp			; 2
      jne(3) and									// jne			; 3
      lab_a(4) then									//@			; 4
    begin
     TemporaryBuf[4] := '~';
    end;


   if lab_l(0) and									//l_			; 0
      cmp(1) and									// cmp			; 1
      beq_a(2) and									// beq @+		; 2
      jmp_l(3) and 									// jmp l_xxxx		; 3
      lab_a(4) then									//@			; 4
    begin
     TemporaryBuf[2] := #9'jne ' + GetARG(3);
     TemporaryBuf[3] := '~';
     TemporaryBuf[4] := '~';
    end;


   if lab_l(0) and									//l_			; 0
      cmp(1) and									// cmp			; 1
      jne(2) and									// jne			; 2
      lab_a(3) then									//@			; 3
    begin
     TemporaryBuf[3] := '~';
    end;


   if (SKIP(0) = false) and								//~SKIP			; 0
      beq_a(1) and									// beq @+		; 1
      jmp_l(2) and									// jmp l_xxxx		; 2
      lab_a(3) then									//@			; 3
    begin
     TemporaryBuf[1] := #9'jne ' + GetARG(2);
     TemporaryBuf[2] := '~';
    end;


   if lab_l(0) and									//l_			; 0
      lda(1) and									// adc			; 1
      clc(2) and									// clc			; 2
      adc(3) and									// adc			; 3
      adc(4) and									// adc			; 4
      bcs_a(5) and									// bcs @+		; 5
      jmp_l(6) and 									// jmp l_xxxx		; 6
      lab_a(7) then									//@			; 7
    begin
     TemporaryBuf[5] := #9'jcc ' + GetARG(6);
     TemporaryBuf[6] := '~';
     TemporaryBuf[7] := '~';
    end;


   if lab_l(0) and									//l_			; 0
      clc(1) and									// clc			; 1
      adc(2) and									// adc			; 2
      adc(3) and									// adc			; 3
      bcs_a(4) and									// bcs @+		; 4
      jmp_l(5) and 									// jmp l_xxxx		; 5
      lab_a(6) then									//@			; 6
    begin
     TemporaryBuf[4] := #9'jcc ' + GetARG(5);
     TemporaryBuf[5] := '~';
     TemporaryBuf[6] := '~';
    end;


   if (SKIP(0) = false) and								//~SKIP			; 0
      bcs_a(1) and									// bcs @+		; 1
      jmp_l(2) and									// jmp l_xxxx		; 2
      lab_a(3) then									//@			; 3
    begin
     TemporaryBuf[1] := #9'jcc ' + GetARG(2);
     TemporaryBuf[2] := '~';
    end;


   if (SKIP(0) = false) and								//~SKIP			; 0
      bcc_a(1) and									// bcc @+		; 1
      jmp_l(2) and									// jmp l_xxxx		; 2
      lab_a(3) then									//@			; 3
    begin
     TemporaryBuf[1] := #9'jcs ' + GetARG(2);
     TemporaryBuf[2] := '~';
    end;


   if ldy(0) and									// ldy Y		; 0
      lda(1) and									// lda			; 1
      SKIP(2) and									// SKIP			; 2
      lda(3) then									// lda			; 3
    if argMatch(0, 3) then
    begin
     TemporaryBuf[3] := #9'tya';
    end;


   if (lda(0) or sta(0)) and								// lda|sta		; 0
      SKIP(1) and									// SKIP			; 1
      lda(2) then									// lda			; 2
    if argMatch(0, 2) then
    begin
     TemporaryBuf[2] := '~';
    end;


   if lda(0) and									// lda N		; 0
      cmp(1) and									// cmp			; 1
      SKIP(2) and									// SKIP			; 2
      											//			; 3
      opti(4) and									//; optimize 		; 4
      											//			; 5
      ldy(6) and									// ldy			; 6
      lda(7) and									// lda			; 7
      (add(8) or adc(8)) then								// adc|add N		; 8
    if argMatch(0, 8) and
       (argMatch(0, 7) = false) then
    begin

     if adc(8) then
      TemporaryBuf[8] := #9'adc ' + GetARG(7)
     else
      TemporaryBuf[8] := #9'add ' + GetARG(7);

     TemporaryBuf[7] := TemporaryBuf[6];
     TemporaryBuf[6] := '~';
    end;


   if ldy(0) and									// ldy N		; 0
      (add_sub(1) or adc_sbc(1)) and							// add|sub|adc|sbc	; 1
      sta(2) and									// sta			; 2
      lda(3) and									// lda			; 3
      SKIP(4) and									// SKIP			; 4
      											//			; 5
      opti(6) and									//; optimize 		; 6
      											//			; 7
      lda(8) and									// lda			; 8
      sta(9) and									// sta			; 9
      lda(10) then									// lda N		; 10
    if argMatch(0, 10) then
    begin
     TemporaryBuf[10] := #9'tya';
    end;


   if ldy(0) and									// ldy N		; 0
      (add_sub(1) or adc_sbc(1)) and							// add|sub|adc|sbc	; 1
      sta(2) and									// sta			; 2
      lda(3) and									// lda			; 3
      sta(4) and									// sta			; 4
      											//			; 5
      opti(6) and									//; optimize 		; 6
      											//			; 7
      lda(8) then									// lda			; 8
    if argMatch(0, 8) then
    begin
     TemporaryBuf[8] := #9'tya';
    end;


   if lda(0) and									// lda N		; 0
      SKIP(1) and									// SKIP			; 1
      											//			; 2
      opti(3) and									//; optimize 		; 3
      											//			; 4
      lda_im_0(5) and									// lda #$00		; 5
      sub(6) and									// sub N		; 6
      sta(7) then									// sta N		; 7
//      lab_l(8) then									//l_00DB		; 8
    if argMatch(0, 6) and
       argMatch(0, 7) and
       (GetARG(1) = TemporaryBuf[8]) then
    begin
     TemporaryBuf[5] := #9'eor #$FF';
     TemporaryBuf[6] := #9'add #$01';

     if cmpBuf(12, 0) then TemporaryBuf[12] := '~';
    end;


   if lda(0) and cmpBuf(0, 5) and							// lda N		; 0
      SKIP(1) and									// SKIP			; 1
      											//			; 2
      opti(3) then									//; optimize 		; 3
      											//			; 4
//      lda(5) then									// lda N		; 5
    begin
     TemporaryBuf[5] := '~';
    end;


   if sty(0) and									// sty N		; 0
      											//			; 1
      opti(2) and									//; optimize 		; 2
      											//			; 3
      lda(4) and									// lda 			; 4
      sta(5) then									// sta N		; 5
    if argMatch(0, 5) then
    begin
     TemporaryBuf[0] := '~';
    end;


   if lda(0) and									// lda N		; 0
      sta(1) and									// sta			; 1
      											//			; 2
      opti(3) and									//; optimize 		; 3
      											//			; 4
      ldy(5) then									// ldy N		; 5
    if argMatch(0, 5) then
    begin
     TemporaryBuf[5] := #9'tay';
    end;


   if lda_im(0) and cmpBuf(0, 7) and							// lda #XX		; 0
      sta(1) and									// sta			; 1
      lda_im(2) and cmpBuf(2, 9) and							// lda #YY 		; 2
      sta(3) and									// sta			; 3
      											//			; 4
      opti(5) and									//; optimize		; 5
      											//			; 6
//      lda_im(7) and									// lda #XX		; 7
      sta(8) and									// sta			; 8
//      lda_im(9) and									// lda #YY 		; 9
      sta(10) and									// sta			; 10
      EMPTY(11) then									//			; 11
    begin
     TemporaryBuf[2] := TemporaryBuf[8];

     TemporaryBuf[4] := TemporaryBuf[3];
     TemporaryBuf[3] := TemporaryBuf[9];

     TemporaryBuf[5] := TemporaryBuf[10];
     TemporaryBuf[6] := '~';
     TemporaryBuf[7] := '~';
     TemporaryBuf[8] := '~';
     TemporaryBuf[9] := '~';
     TemporaryBuf[10]:= '~';
    end;


   if lda_im(0) and (cmpBuf(0, 7) = false) and						// lda #AA		; 0
      sta(1) and									// sta			; 1
      lda_im(2) and cmpBuf(2, 9) and							// lda #YY 		; 2
      sta(3) and									// sta			; 3
      											//			; 4
      opti(5) and									//; optimize		; 5
      											//			; 6
      lda_im(7) and (cmpBuf(7, 2) = false) and						// lda #BB		; 7
      sta(8) and									// sta			; 8
//      lda_im(9) and									// lda #YY 		; 9
      sta(10) and									// sta			; 10
      EMPTY(11) then									//			; 11
    begin
     TemporaryBuf[4] := TemporaryBuf[5];
     TemporaryBuf[5] := TemporaryBuf[6];
     TemporaryBuf[6] := TemporaryBuf[7];
     TemporaryBuf[7] := TemporaryBuf[8];
     TemporaryBuf[8] := TemporaryBuf[9];
     TemporaryBuf[9] := TemporaryBuf[10];

     TemporaryBuf[10]:= TemporaryBuf[3];

     TemporaryBuf[2] := '~';
     TemporaryBuf[3] := '~';
    end;


   if mva_im(0) and									// mva #$xx		; 0
      mva_im(1) and									// mva #$xx		; 1
      mva_im(2) then									// mva #$xx		; 2
    if (copy(TemporaryBuf[0], 6, 4) = copy(TemporaryBuf[1], 6, 4)) and
       (copy(TemporaryBuf[1], 6, 4) = copy(TemporaryBuf[2], 6, 4)) then
     begin

      if mva_im(3) then begin								// mva #$yy		; 3

       if (copy(TemporaryBuf[1], 6, 4) = copy(TemporaryBuf[3], 6, 4)) then
         TemporaryBuf[3] := #9'sta' + copy(TemporaryBuf[3], 10, 256);

      end;

      TemporaryBuf[1] := #9'sta' + copy(TemporaryBuf[1], 10, 256);
      TemporaryBuf[2] := #9'sta' + copy(TemporaryBuf[2], 10, 256);

     end;


   if mva_im(0) and									// mva #$xx		; 0
      mva_im(1) then									// mva #$xx		; 1
    if (copy(TemporaryBuf[0], 6, 4) = copy(TemporaryBuf[1], 6, 4)) then
     begin

      if mva_im(2) then begin								// mva #$yy		; 2

       if (copy(TemporaryBuf[1], 6, 4) = copy(TemporaryBuf[2], 6, 4)) then
         TemporaryBuf[2] := #9'sta' + copy(TemporaryBuf[2], 10, 256);

      end;

      TemporaryBuf[1] := #9'sta' + copy(TemporaryBuf[1], 10, 256);

     end;


   if mva(0) and									// mva RNDNUMBER N	; 0
      mva(1) and									// mva RNDNUMBER N+1	; 1
      											//			; 2
      opti(3) and									//; optimize 		; 3
      											//			; 4
      lda(5) then									// lda N		; 5
    if pos(copy(TemporaryBuf[5], 5, 256), TemporaryBuf[0]) > 6 then
    begin

     tmp := TemporaryBuf[0];
     p := length(tmp);

     while tmp[p] <> ' ' do dec(p);

     tmp := copy(tmp, p+1, 256);

     if GetARG(5) = tmp then begin
      TemporaryBuf[5] := '~';

      tmp := TemporaryBuf[0];
      TemporaryBuf[0] := TemporaryBuf[1];
      TemporaryBuf[1] := tmp;
     end;

    end;


   if mva(0) and									// mva RNDNUMBER N	; 0
      											//			; 1
      opti(2) and									//; optimize 		; 2
      											//			; 3
      lda(4) then									// lda N		; 4
    if pos(copy(TemporaryBuf[4], 5, 256), TemporaryBuf[0]) > 6 then
    begin

     tmp := TemporaryBuf[0];
     p := length(tmp);

     while tmp[p] <> ' ' do dec(p);

     tmp := copy(tmp, p+1, 256);

     if GetARG(4) = tmp then TemporaryBuf[4] := '~'
    end;


   if tya(0) and									// tya			; 0
      (TemporaryBuf[1] = #9'adc #$00') and						// adc #$00		; 1
      sta(2) and									// sta			; 2
      (sta_stack(2) = false) then
    begin
     TemporaryBuf[0] := #9'scc';
     TemporaryBuf[1] := #9'iny';
     TemporaryBuf[2] := #9'sty ' + GetARG(2);
    end;


   if sta(0) and									// sta PRIME		; 0
      scc(1) and									// scc			; 1
      inc_(2) and									// inc PRIME+1		; 2
      											//			; 3
      opti(4) and									//; optimize 		; 4
      											//			; 5
      lda(6) and									// lda PRIME		; 6
      (SKIP(7) = false) then								//~SKIP			; 7
    if argMatch(0, 6) then
    begin
     TemporaryBuf[6] := '~';
    end;


   if sta(0) and									// sta PRIME		; 0
      											//			; 1
      opti(2) and									//; optimize 		; 2
     											//			; 3
      lda(4) then									// lda PRIME		; 4
    if argMatch(0, 4) then
    begin
     TemporaryBuf[4] := TemporaryBuf[0];

     TemporaryBuf[0] := '~';
    end;


   if sta(0) and									// sta PRIME		; 0
      lda(1) then									// lda PRIME		; 1
    if argMatch(0, 1) then
    begin
     TemporaryBuf[1] := TemporaryBuf[0];

     TemporaryBuf[0] := '~';
    end;


   if sta_stack(0) and									// sta :STACKORIGIN	; 0
      TILDE(1) and									//~			; 1
      lda_stack(2) then									// lda :STACKORIGIN	; 2
    if argMatch(0, 2) then
    begin
     TemporaryBuf[0] := '~';

     TemporaryBuf[2] := '~';
    end;


   if sta(0) and (sta_stack(0) = false) and						// sta PRIME		; 0
      dex(1) and									// dex			; 1
      											//			; 2
      opti(3) and									//; optimize 		; 3
      											//			; 4
      lda(5) and									// lda PRIME		; 5
      (SKIP(6) = false) then								//~SKIP			; 6
    if argMatch(0, 5) then
    begin
     TemporaryBuf[5] := '~';
    end;


   if sta(0) and									// sta K		; 0
      											//			; 1
      opti(2) and									//; optimize 		; 2
      											//			; 3
      ldy(4) then									// ldy K		; 4
    if argMatch(0, 4) then
    begin

     if sty(5) then begin
      TemporaryBuf[4] := '~';
      TemporaryBuf[5] := #9'sta ' + GetARG(5);
     end else
      TemporaryBuf[4] := #9'tay';

    end;


   if inc_(0) and									// inc I		; 0
      											//			; 1
      opti(2) and									//; optimize 		; 2
      											//			; 3
      lda(4) and									// lda I		; 4
      (jeq(5) or jne(5)) then								// jeq|jne		; 5
    if argMatch(0, 4) then
    begin
     TemporaryBuf[4] := '~';
    end;


   if dec_(0) and									// dec I		; 0
      											//			; 1
      opti(2) and									//; optimize 		; 2
      											//			; 3
      lda(4) and									// lda I		; 4
      jne(5) then									// jne			; 5
    if argMatch(0, 4) then
    begin
     TemporaryBuf[4] := '~';
    end;


   if lda(0) and									// lda I		; 0
      bne_a(1) and									// bne @+		; 1
      dec_(2) and									// dec I+1		; 2
      lab_a(3) and									//@			; 3
      dec_(4) and									// dec I		; 4
      											//			; 5
      opti(6) and									//; optimize 		; 6
      											//			; 7
      ldy(8) then									// ldy I		; 8
    if argMatch(0, 4) and
       argMatch(4, 8) then
    begin
     TemporaryBuf[0] := #9'ldy ' + GetARG(0);

     TemporaryBuf[4] := #9'dey';

     TemporaryBuf[8] := #9'sty ' + GetARG(8);
    end;


   if lda(0) and cmpBuf(0, 11) and							// lda A		; 0
      add(1) and cmpBuf(1, 12) and							// add B		; 1
      tay(2) and									// tay	 		; 2
      lda(3) and cmpBuf(3, 14) and							// lda A+1		; 3
      adc(4) and cmpBuf(4, 15) and							// adc B+1		; 4
      sta_bp_1(5) and									// sta :bp+1		; 5
      lda(6) and (iy(6) = false) and							// lda			; 6
      sta_bp_y(7) and									// sta (:bp),y		; 7
      											//			; 8
      opti(9) and									//; optimize 		; 9
      											//			; 10
//      lda(11) and									// lda A		; 11
//      add(12) and									// add B		; 12
      sta_bp2(13) and									// sta :bp2 		; 13
//      lda(14) and									// lda A+1		; 14
//      adc(15) and									// adc B+1		; 15
      sta_bp2_1(16) then								// sta :bp2+1		; 16
    begin
      TemporaryBuf[2] := #9'sta :bp2';

      TemporaryBuf[5] := #9'sta :bp2+1';

      TemporaryBuf[7] := #9'sta (:bp2),y';

      TemporaryBuf[11]:= TemporaryBuf[10];
      TemporaryBuf[10]:= TemporaryBuf[9];
      TemporaryBuf[9] := TemporaryBuf[8];
      TemporaryBuf[8] := TemporaryBuf[7];
      TemporaryBuf[7] := TemporaryBuf[6];

      TemporaryBuf[6] := #9'ldy #$00';

      TemporaryBuf[12] := '~';
      TemporaryBuf[13] := '~';
      TemporaryBuf[14] := '~';
      TemporaryBuf[15] := '~';
      TemporaryBuf[16] := '~';
    end;


   if lda(0) and cmpBuf(0, 11) and							// lda A		; 0
      add(1) and cmpBuf(1, 12) and							// add B		; 1
      tay(2) and									// tay	 		; 2
      lda(3) and cmpBuf(3, 14) and							// lda A+1		; 3
      adc(4) and cmpBuf(4, 15) and							// adc B+1		; 4
      sta_bp_1(5) and									// sta :bp+1		; 5
      lda_bp_y(6) and									// lda (:bp),y		; 6
      sta(7) and (iy(7) = false) and							// sta			; 7
      											//			; 8
      opti(9) and									//; optimize 		; 9
      											//			; 10
//      lda(11) and									// lda A		; 11
//      add(12) and									// add B		; 12
      sta_bp2(13) and									// sta :bp2 		; 13
//      lda(14) and									// lda A+1		; 14
//      adc(15) and									// adc B+1		; 15
      sta_bp2_1(16) then								// sta :bp2+1		; 16
    begin
      TemporaryBuf[2] := #9'sta :bp2';

      TemporaryBuf[5] := #9'sta :bp2+1';

      TemporaryBuf[6] := #9'lda (:bp2),y';

      TemporaryBuf[11]:= TemporaryBuf[10];
      TemporaryBuf[10]:= TemporaryBuf[9];
      TemporaryBuf[9] := TemporaryBuf[8];
      TemporaryBuf[8] := TemporaryBuf[7];
      TemporaryBuf[7] := TemporaryBuf[6];

      TemporaryBuf[6] := #9'ldy #$00';

      TemporaryBuf[12] := '~';
      TemporaryBuf[13] := '~';
      TemporaryBuf[14] := '~';
      TemporaryBuf[15] := '~';
      TemporaryBuf[16] := '~';
    end;


   if sta(0) and									// sta W		; 0
      lda(1) and									// lda			; 1
      sta(2) and									// sta W+1		; 2
      											//			; 3
      opti(4) and									//; optimize 		; 4
      											//			; 5
      mwy(6) and (pos(' :bp2', TemporaryBuf[6]) > 0) then				// mwy W :bp2		; 6
    if (pos(TemporaryBuf[0], TemporaryBuf[2]) > 0) and
       (#9'mwy ' + GetARG(0) + ' :bp2' = TemporaryBuf[6]) then
    begin
     TemporaryBuf[6] := '~';
     TemporaryBuf[5] := TemporaryBuf[4];
     TemporaryBuf[4] := TemporaryBuf[3];
     TemporaryBuf[3] := TemporaryBuf[2];
     TemporaryBuf[2] := TemporaryBuf[1];

     TemporaryBuf[1] := #9'sta :bp2';

     TemporaryBuf[4] := #9'sta :bp2+1';
    end;


   if (TemporaryBuf[0] = #9'@imulCL') and						// @imulCL		; 0
      eif(1) and									// eif			; 1
      lda_eax(2) and									// lda :eax		; 2
      sta(3) and									// sta Y		; 3
      lda_eax_1(4) and									// lda :eax+1		; 4
      sta(5) and									// sta Y+1		; 5
      											//			; 6
      opti(7) then									//; optimize 		; 7
      											//			; 8
    begin
     TemporaryBuf[4] := TemporaryBuf[2];

     TemporaryBuf[2] := TemporaryBuf[5];

     TemporaryBuf[5] := TemporaryBuf[3];
     TemporaryBuf[3] := '~';

     if lda(9) and									// lda			; 9
        add(10) and									// add Y		; 10
	argMatch(5, 10) then
      begin
       TemporaryBuf[10] := '~';
       TemporaryBuf[9]  := #9'add ' + GetARG(9);
      end;

    end;


   if lab_l(0) and									//l_00FB		; 0
      											//			; 1
      opti(2) and									//; optimize 		; 2
      											//			; 3
      lda(4) and cmpBuf(4, 12) and							// lda K+1		; 4
      SKIP(5) and									// SKIP			; 5
      											//			; 6
      opti(7) and									//; optimize 		; 7
      											// 			; 8
      lda(9) and									// lda K		; 9
      add_sub(10) and									// add|sub		; 10
      sta(11) then									// sta			; 11
//      lda(12) then									// lda K+1		; 12
    begin
	TemporaryBuf[4] := #9'ldy ' + GetARG(4);

	TemporaryBuf[12] := #9'tya';
    end;


   if lda(0) and									// lda K+1		; 0
      SKIP(1) and									// SKIP			; 1
      											//			; 2
      opti(3) and									//; optimize 		; 3
      											// 			; 4
      lda(5) and									// lda 			; 5
      ldy(6) then									// ldy K+1		; 6
    if argMatch(0, 6) then
      begin
	TemporaryBuf[0] := TemporaryBuf[6];

	TemporaryBuf[6] := '~';
      end;


   if (lda(0) = false) and								// rol @		; 0
      sta(1) and									// sta I+1		; 1
      											//			; 2
      opti(3) and									//; optimize 		; 3
      											// 			; 4
      lda(5) and									// lda I 		; 5
      sta(6) and									// sta			; 6
      lda(7) and									// lda I+1 		; 7
      sta(8) and									// sta			; 8
      lda(9) then									// lda			; 9
    if argMatch(1, 7) and
       (argMatch(1, 5) = false) and
       (argMatch(1, 6) = false) then
      begin
	TemporaryBuf[7] := TemporaryBuf[6];
	TemporaryBuf[6] := TemporaryBuf[5];
	TemporaryBuf[5] := TemporaryBuf[8];

	TemporaryBuf[8] := '~';
      end;


    if lda(0) and									// lda N+1		; 0
       sta_stack(1) and									// sta :STACKORIGIN+9	; 1
       lda(2) and									// lda N		; 2
       asl_a(3) and									// asl @		; 3
       rol_stack(4) and									// rol :STACKORIGIN+9	; 4
       sta(5) and									// sta K		; 5
       lda_stack(6) and									// lda :STACKORIGIN+9	; 6
       sta(7) and (iy(7) = false) and							// sta K+1		; 7
       (TemporaryBuf[9] <> '; --- WhileProlog') then
     if argMatch(1, 4) and
	argMatch(4, 6) and
	(pos(TemporaryBuf[5], TemporaryBuf[7]) > 0) then
       begin
	TemporaryBuf[1] := TemporaryBuf[7];

	TemporaryBuf[4] := #9'rol ' + GetARG(7);

	TemporaryBuf[6] := '~';
	TemporaryBuf[7] := '~';
       end;


    if lda(0) and cmpBuf(0, 4) and							// lda A		; 0
       sta_ecx(1) and									// sta :ecx		; 1
       lda(2) and cmpBuf(2, 6) and							// lda A+1		; 2
       sta_ecx_1(3) and									// sta :ecx+1		; 3
//       lda(4) and									// lda A		; 4
       sta_eax(5) and									// sta :eax		; 5
//       lda(6) and									// lda A+1		; 6
       sta_eax_1(7) then								// sta :eax+1		; 7
      begin
   	TemporaryBuf[6] := #9'sta :ecx+1';
	TemporaryBuf[5] := TemporaryBuf[2];
	TemporaryBuf[4] := #9'sta :eax';
	TemporaryBuf[3] := #9'sta :ecx';
	TemporaryBuf[2] := TemporaryBuf[0];
	TemporaryBuf[1] := '~';
	TemporaryBuf[0] := '~';
      end;


    if lda_eax(0) and									// lda :eax		; 0
       sta(1) and									// sta A		; 1
       lda_eax_1(2) and									// lda :eax+1		; 2
       sta(3) and									// sta A+1		; 3
       lda_eax_2(4) and									// lda :eax+2		; 4
       sta(5) and									// sta A+2		; 5
       lda_eax_3(6) and									// lda :eax+3		; 6
       sta(7) and									// sta A+3		; 7
       											//			; 8
       opti(9) and									//; optimize 		; 9
       											//			; 10
       lda(11) and									// lda			; 11
       add_sub(12) and									// add|sub A		; 12
       sta(13) and									// sta			; 13
       lda(14) and									// lda			; 14
       adc_sbc(15) and									// adc|sbc A+1		; 15
       sta(16) and									// sta			; 16
       lda(17) and									// lda			; 17
       adc_sbc(18) and									// adc|sbc A+2		; 18
       sta(19) and									// sta			; 19
       lda(20) and									// lda			; 20
       adc_sbc(21) and									// adc|sbc A+3		; 21
       sta(22) then									// sta			; 22
      if argMatch(1, 12) and
         argMatch(3, 15) and
         argMatch(5, 18) and
         argMatch(7, 21) then
      begin

        if add(12) then begin
	  TemporaryBuf[12] := #9'add :eax';
	  TemporaryBuf[15] := #9'adc :eax+1';
	  TemporaryBuf[18] := #9'adc :eax+2';
	  TemporaryBuf[21] := #9'adc :eax+3';
	end else begin
	  TemporaryBuf[12] := #9'sub :eax';
	  TemporaryBuf[15] := #9'sbc :eax+1';
	  TemporaryBuf[18] := #9'sbc :eax+2';
	  TemporaryBuf[21] := #9'sbc :eax+3';
	end;

      end;


    if lda(0) and									// lda			; 0
       sta(1) and									// sta A		; 1
       lda(2) and									// lda			; 2
       sta(3) and									// sta A+1		; 3
       lda(4) and									// lda			; 4
       sta(5) and									// sta A+2		; 5
       lda(6) and									// lda			; 6
       sta(7) and									// sta A+3		; 7
       											//			; 8
       opti(9) and									//; optimize 		; 9
       											//			; 10
       lda(11) and									// lda A		; 11
       sta(12) and									// sta			; 12
       lda(13) and									// lda A+1		; 13
       sta(14) and									// sta			; 14
       lda(15) and									// lda A+2		; 15
       sta(16) and									// sta			; 16
       lda(17) and									// lda A+3		; 17
       sta(18) then									// sta			; 18
      if argMatch(1, 11) and
         argMatch(3, 13) and
         argMatch(5, 15) and
         argMatch(7, 17) then
      begin
        tmp := TemporaryBuf[9];

	TemporaryBuf[10]:= TemporaryBuf[7];
	TemporaryBuf[9] := TemporaryBuf[6];
	TemporaryBuf[8] := TemporaryBuf[16];
	TemporaryBuf[7] := TemporaryBuf[5];
	TemporaryBuf[6] := TemporaryBuf[4];

	TemporaryBuf[5] := TemporaryBuf[14];
	TemporaryBuf[4] := TemporaryBuf[3];
	TemporaryBuf[3] := TemporaryBuf[2];

	TemporaryBuf[2] := TemporaryBuf[12];

	TemporaryBuf[11] := TemporaryBuf[18];

	TemporaryBuf[12] := '';
	TemporaryBuf[13] := tmp;
	TemporaryBuf[14] := '';

	TemporaryBuf[15] := '~';
	TemporaryBuf[16] := '~';
	TemporaryBuf[17] := '~';
	TemporaryBuf[18] := '~';
      end;


    if lda(0) and									// lda			; 0
       sta(1) and									// sta A		; 1
       lda(2) and									// lda			; 2
       sta(3) and									// sta A+1		; 3
       lda(4) and									// lda			; 4
       sta(5) and									// sta A+2		; 5
       lda(6) and									// lda			; 6
       sta(7) and									// sta A+3		; 7
       											//			; 8
       opti(9) and									//; optimize 		; 9
       											//			; 10
       lda(11) and									// lda A		; 11
       sta(12) and									// sta			; 12
       sta(13) and									// sta			; 13
       lda(14) and									// lda A+1		; 14
       sta(15) and									// sta			; 15
       sta(16) and									// sta			; 16
       lda(17) and									// lda A+2		; 17
       sta(18) and									// sta			; 18
       sta(19) and									// sta			; 19
       lda(20) and									// lda A+3		; 20
       sta(21) and									// sta			; 21
       sta(22) then									// sta			; 22
      if argMatch(1, 11) and
         argMatch(3, 14) and
         argMatch(5, 17) and
         argMatch(7, 20) then
      begin
        tmp := TemporaryBuf[9];

	TemporaryBuf[9] := TemporaryBuf[10];
	TemporaryBuf[10] := TemporaryBuf[11];
	TemporaryBuf[11] := TemporaryBuf[12];
	TemporaryBuf[12] := TemporaryBuf[13];
	TemporaryBuf[13] := TemporaryBuf[14];
	TemporaryBuf[14] := TemporaryBuf[15];
	TemporaryBuf[15] := TemporaryBuf[16];
	TemporaryBuf[16] := TemporaryBuf[17];
	TemporaryBuf[17] := TemporaryBuf[18];
	TemporaryBuf[18] := TemporaryBuf[19];
	TemporaryBuf[19] := TemporaryBuf[6];
	TemporaryBuf[20] := TemporaryBuf[7];
	TemporaryBuf[6] := '~';
	TemporaryBuf[7] := '~';

	TemporaryBuf[8] := TemporaryBuf[9];
	TemporaryBuf[9] := TemporaryBuf[10];
	TemporaryBuf[10] := TemporaryBuf[11];
	TemporaryBuf[11] := TemporaryBuf[12];
	TemporaryBuf[12] := TemporaryBuf[13];
	TemporaryBuf[13] := TemporaryBuf[14];
	TemporaryBuf[14] := TemporaryBuf[15];
	TemporaryBuf[15] := TemporaryBuf[4];
	TemporaryBuf[16] := TemporaryBuf[5];
	TemporaryBuf[4] := '~';
	TemporaryBuf[5] := '~';

	TemporaryBuf[7] := TemporaryBuf[8];
	TemporaryBuf[8] := TemporaryBuf[9];
	TemporaryBuf[9] := TemporaryBuf[10];
	TemporaryBuf[10] := TemporaryBuf[11];
	TemporaryBuf[11] := TemporaryBuf[2];
	TemporaryBuf[12] := TemporaryBuf[3];
	TemporaryBuf[2] := '';
	TemporaryBuf[3] := '~';

	TemporaryBuf[6] := TemporaryBuf[7];
	TemporaryBuf[7] := TemporaryBuf[0];
	TemporaryBuf[8] := TemporaryBuf[1];

	TemporaryBuf[0] := '';
	TemporaryBuf[1] := tmp;
      end;


    if sta(0) and									// sta A		; 0
       lda(1) and									// lda			; 1
       (adc_sbc(2) or and_ora_eor(2)) and						// adc|sbc		; 2
       sta(3) and									// sta A+1		; 3
       lda(4) and									// lda			; 4
       (adc_sbc(5) or and_ora_eor(5)) and						// adc|sbc		; 5
       sta(6) and									// sta A+2		; 6
       lda(7) and									// lda			; 7
       (adc_sbc(8) or and_ora_eor(8)) and						// adc|sbc		; 8
       sta(9) and									// sta A+3		; 9
       											//			; 10
       opti(11) and									//; optimize 		; 11
       											//			; 12
       lda(13) and									// lda A		; 13
       sta(14) and									// sta			; 14
       lda(15) and									// lda A+1		; 15
       sta(16) and									// sta			; 16
       lda(17) and									// lda A+2		; 17
       sta(18) and									// sta			; 18
       lda(19) and									// lda A+3		; 19
       sta(20) then									// sta			; 20
      if argMatch(0, 13) and
         argMatch(3, 15) and
         argMatch(6, 17) and
         argMatch(9, 19) then
      begin
	TemporaryBuf[13] := TemporaryBuf[12];
	TemporaryBuf[12] := TemporaryBuf[11];
	TemporaryBuf[11] := TemporaryBuf[10];
	TemporaryBuf[10] := TemporaryBuf[9];
	TemporaryBuf[9]  := TemporaryBuf[8];
	TemporaryBuf[8]  := TemporaryBuf[7];
	TemporaryBuf[7]  := TemporaryBuf[6];
	TemporaryBuf[6]  := TemporaryBuf[5];
	TemporaryBuf[5]  := TemporaryBuf[4];
	TemporaryBuf[4]  := TemporaryBuf[3];
	TemporaryBuf[3]  := TemporaryBuf[2];
	TemporaryBuf[2]  := TemporaryBuf[1];
	TemporaryBuf[1]  := TemporaryBuf[14];


	TemporaryBuf[15] := TemporaryBuf[14];
	TemporaryBuf[14] := TemporaryBuf[13];
	TemporaryBuf[13] := TemporaryBuf[12];
	TemporaryBuf[12] := TemporaryBuf[11];
	TemporaryBuf[11] := TemporaryBuf[10];
	TemporaryBuf[10] := TemporaryBuf[9];
	TemporaryBuf[9]  := TemporaryBuf[8];
	TemporaryBuf[8]  := TemporaryBuf[7];
	TemporaryBuf[7]  := TemporaryBuf[6];
	TemporaryBuf[6]  := TemporaryBuf[5];
	TemporaryBuf[5]  := TemporaryBuf[16];

	TemporaryBuf[17] := TemporaryBuf[16];
	TemporaryBuf[16] := TemporaryBuf[15];
	TemporaryBuf[15] := TemporaryBuf[14];
	TemporaryBuf[14] := TemporaryBuf[13];
	TemporaryBuf[13] := TemporaryBuf[12];
	TemporaryBuf[12] := TemporaryBuf[11];
	TemporaryBuf[11] := TemporaryBuf[10];
	TemporaryBuf[10] := TemporaryBuf[9];
	TemporaryBuf[9]  := TemporaryBuf[18];

	TemporaryBuf[19] := TemporaryBuf[18];
	TemporaryBuf[18] := TemporaryBuf[17];
	TemporaryBuf[17] := TemporaryBuf[16];
	TemporaryBuf[16] := TemporaryBuf[15];
	TemporaryBuf[15] := TemporaryBuf[14];
	TemporaryBuf[14] := TemporaryBuf[13];
	TemporaryBuf[13] := TemporaryBuf[20];

	TemporaryBuf[17] := '~';
	TemporaryBuf[18] := '~';
	TemporaryBuf[19] := '~';
	TemporaryBuf[20] := '~';

      end;


    if lda(0) and									// lda			; 0
       sta(1) and									// sta A		; 1
       lda(2) and									// lda			; 2
       sta(3) and									// sta A+1		; 3
       											//			; 4
       opti(5) and									//; optimize 		; 5
      											//			; 6
       lda(7) and									// lda A		; 7
       sta(8) and									// sta			; 8
       lda(9) and									// lda A+1		; 9
       sta(10) then									// sta			; 10
      if argMatch(1, 7) and
         argMatch(3, 9) then
      begin
        tmp := TemporaryBuf[5];

	TemporaryBuf[4]:= TemporaryBuf[3];
	TemporaryBuf[3] := TemporaryBuf[2];
	TemporaryBuf[2] := TemporaryBuf[8];

	TemporaryBuf[5] := TemporaryBuf[10];

	TemporaryBuf[6] := '';
	TemporaryBuf[7] := tmp;
	TemporaryBuf[8] := '';

	TemporaryBuf[9] := '~';
	TemporaryBuf[10]:= '~';

      end;


    if lda(0) and									// lda			; 0
       sta(1) and									// sta A		; 1
       lda(2) and									// lda			; 2
       sta(3) and									// sta A+1		; 3
      											//			; 4
       opti(5) and									//; optimize 		; 5
       											//			; 6
       lda(7) and									// lda			; 7
       add(8) then									// add A		; 8
      if argMatch(1, 8) then
      begin
        tmp := TemporaryBuf[5];

	TemporaryBuf[8] := #9'add ' + GetARG(7);

	TemporaryBuf[7] := TemporaryBuf[1];
	TemporaryBuf[6] := TemporaryBuf[0];
	TemporaryBuf[5] := TemporaryBuf[3];
	TemporaryBuf[4] := TemporaryBuf[2];

	TemporaryBuf[1] := '';
	TemporaryBuf[2] := tmp;
	TemporaryBuf[3] := '';

	TemporaryBuf[0] := '~';
      end;


    if ldy(0) and									// ldy A		; 0
       and_ora_eor(1) and								// add|sub|and|ora|eor	; 1
       sta(2) and									// sta			; 2
      											//			; 3
       opti(4) and									//; optimize 		; 4
       											//			; 5
       lda(6) then									// lda A		; 6
      if argMatch(0, 6) and
         (argMatch(2, 6) = false) then
      begin

	TemporaryBuf[6] := #9'tya';

      end;


    if lda(0) and									// lda X		; 0
       sta(1) and									// sta A		; 1
       lda(2) and									// lda X+1		; 2
       sta(3) and									// sta A+1		; 3
      											//			; 4
       opti(5) and									//; optimize 		; 5
       											//			; 6
       lda(7) and									// lda X		; 7
       (add_sub(8) or and_ora_eor(8)) and						// add|sub|and|ora|eor	; 8
       sta(9) and									// sta			; 9
       lda(10) and									// lda X+1		; 10
       (adc_sbc(11) or and_ora_eor(11)) then						// adc|sbc|and|ora|eor	; 11
      if argMatch(0, 7) and
	 argMatch(2, 10) and
         (argMatch(1, 8) = false) and
         (argMatch(3, 11) = false) then
      begin

        tmp := TemporaryBuf[3];

	TemporaryBuf[2] := '~';
	TemporaryBuf[3] := TemporaryBuf[4];
	TemporaryBuf[4] := TemporaryBuf[5];
	TemporaryBuf[5] := TemporaryBuf[6];
	TemporaryBuf[6] := TemporaryBuf[7];
	TemporaryBuf[7] := TemporaryBuf[8];
	TemporaryBuf[8] := TemporaryBuf[9];
	TemporaryBuf[9] := TemporaryBuf[10];
	TemporaryBuf[10]:= tmp;

        tmp := TemporaryBuf[1];

	TemporaryBuf[0] := '~';
	TemporaryBuf[1] := TemporaryBuf[2];
	TemporaryBuf[2] := TemporaryBuf[3];
	TemporaryBuf[3] := TemporaryBuf[4];
	TemporaryBuf[4] := TemporaryBuf[5];
	TemporaryBuf[5] := TemporaryBuf[6];
	TemporaryBuf[6] := tmp;

      end;


    if lda(0) and									// lda X+1		; 0
       sta(1) and									// sta A		; 1
      											//			; 2
       opti(3) and									//; optimize 		; 3
       											//			; 4
       lda(5) and									// lda X		; 5
       (add_sub(6) or and_ora_eor(6)) and						// add|sub|and|ora|eor	; 6
       sta(7) and									// sta			; 7
       lda(8) and									// lda X+1		; 8
       (adc_sbc(9) or and_ora_eor(9)) then						// adc|sbc|and|ora|eor	; 9
      if argMatch(0, 8) and
         (argMatch(1, 5) = false) and
         (argMatch(1, 6) = false) then
      begin
        tmp := TemporaryBuf[1];

	TemporaryBuf[0] := '~';
	TemporaryBuf[1] := TemporaryBuf[2];
	TemporaryBuf[2] := TemporaryBuf[3];
	TemporaryBuf[3] := TemporaryBuf[4];
	TemporaryBuf[4] := TemporaryBuf[5];
	TemporaryBuf[5] := TemporaryBuf[6];
	TemporaryBuf[6] := TemporaryBuf[7];
	TemporaryBuf[7] := TemporaryBuf[8];
	TemporaryBuf[8] := tmp;
      end;


// -----------------------------------------------------------------------------


    if sta_stack(0) and									// sta :STACKORIGIN	; 0
       ldy_im_0(1) and									// ldy #$00		; 1
       lda_stack(2) and									// lda :STACKORIGIN	; 2
       spl(3) and									// spl			; 3
       dey(4) and									// dey			; 4
       sty_stack(5) and									// sty :STACKORIGIN+	; 5
       add_sub(6) and									// add|sub		; 6
       sta(7) and									// sta			; 7
       lda_stack(8) then								// lda :STACKORIGIN+	; 8
      if argMatch(0, 2) and
         argMatch(5,8) then
      begin
	TemporaryBuf[0] := '~';

	TemporaryBuf[2] := #9'cmp #$00';

	TemporaryBuf[5] := '~';

	TemporaryBuf[8] := #9'tya';
      end;


    if sta_stack(0) and									// sta :STACKORIGIN	; 0
       ldy_im_0(1) and									// ldy #$00		; 1
       lda_stack(2) and									// lda :STACKORIGIN	; 2
       spl(3) and									// spl			; 3
       dey(4) and									// dey			; 4
       (sta(5) or add_sub(5)) then							// sta|add|sub		; 5
      if argMatch(0, 2) then
      begin
	TemporaryBuf[0] := '~';

	TemporaryBuf[2] := #9'cmp #$00';
      end;


end;	// procedure
