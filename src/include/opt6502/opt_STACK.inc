
function opt_STACK(i: integer): Boolean;
var p: integer;
    tmp: string;
    yes: Boolean;
begin

    Result := true;

// -----------------------------------------------------------------------------
// ===				      STACK.
// -----------------------------------------------------------------------------

  if (listing[i] = #9'pla') and									// pla					; 0
     (listing[i+1] = #9'sta portb') then begin							// sta portb				; 1

    if dex(i+10) and

       lda_stack(i+2) and						// lda :STACKORIGIN,x			; 2
       sta_val(i+3) and							// sta					; 3	~:STACKORIGIN
       lda_stack(i+4) and						// lda :STACKORIGIN+STACKWIDTH,x	; 4
       sta_val(i+5) and							// sta					; 5	~:STACKORIGIN
       lda_stack(i+6) and						// lda :STACKORIGIN+STACKWIDTH,x	; 6
       sta_val(i+7) and							// sta					; 7	~:STACKORIGIN
       lda_stack(i+8) and						// lda :STACKORIGIN+STACKWIDTH,x	; 8
       sta_val(i+9) then						// sta					; 9	~:STACKORIGIN
//       dex(i+10) then							// dex					; 10
     begin
	listing[i]   := listing[i+2];
	listing[i+1] := listing[i+3];
	listing[i+2] := listing[i+4];
	listing[i+3] := listing[i+5];
	listing[i+4] := listing[i+6];
	listing[i+5] := listing[i+7];
	listing[i+6] := listing[i+8];
	listing[i+7] := listing[i+9];
	listing[i+8] := #9'dex';
	listing[i+9] := #9'pla';
	listing[i+10] := #9'sta portb';

        exit(false);
     end;


    if dex(i+6) and

       lda_stack(i+2) and						// lda :STACKORIGIN,x			; 2
       sta_val(i+3) and							// sta					; 3	~:STACKORIGIN
       lda_stack(i+4) and						// lda :STACKORIGIN+STACKWIDTH,x	; 4
       sta_val(i+5) then						// sta					; 5	~:STACKORIGIN
//       dex(i+6) then							// dex					; 6
     begin
	listing[i]   := listing[i+2];
	listing[i+1] := listing[i+3];
	listing[i+2] := listing[i+4];
	listing[i+3] := listing[i+5];
	listing[i+4] := #9'dex';
	listing[i+5] := #9'pla';
	listing[i+6] := #9'sta portb';

        exit(false);
     end;


    if dex(i+4) and

       lda_stack(i+2) and						// lda :STACKORIGIN,x			; 2
       sta_val(i+3) then						// sta					; 3	~:STACKORIGIN
//       dex(i+4) then							// dex					; 4
     begin
	listing[i]   := listing[i+2];
	listing[i+1] := listing[i+3];
	listing[i+2] := #9'dex';
	listing[i+3] := #9'pla';
	listing[i+4] := #9'sta portb';

        exit(false);
     end;


    end;


// -----------------------------------------------------------------------------


    if inx(i) and										// inx					; 0
       lda(i+1) and (ix(i+1) = false) and							// lda					; 1
       sta_param(i+2) and									// sta @PARAM?				; 2
       dex(i+3) then										// dex					; 3
     begin
       listing[i]   := '';
       listing[i+3] := '';
       exit(false);
     end;


    if (listing[i] = #9'sta @PARAM?.@NIL') then							// sta @PARAM?.@NIL			; 0
     begin
       listing[i] := #9'sta #$00';
       exit(false);
     end;


    if (l = i + 2) and
       dex(i+1) and										// mva ..  :STACKORIGIN,x		; 0
       mva(i) and stack(i) then									// dex					; 1
     begin
       	  listing[i] := '';
       	  exit(false);
     end;


    if (l = i + 4) and
       (lda_a(i) or sta_stack(i)) and								// lda|sta :STACKORIGIN+STACKWIDTH	; 0
       lda_stack(i+1) and									// lda :STACKORIGIN			; 1
       sta_val(i+2) and										// sta					; 2	~:STACKORIGIN
       dex(i+3) then										// dex					; 3
     if (argMatch(i, i+1) = false) then
     begin
       listing[i] := '';

       exit(false);
     end;


    if (l = i + 4) and
       (and_ora_eor_val(i) or add_sub_val(i) or adc_sbc_val(i)) and				// and|ora|eor|add|adc|sub|sbc		; 0	~:STACKORIGIN
       lda_stack(i+1) and									// lda :STACKORIGIN			; 1
       sta_val(i+2) and										// sta					; 2	~:STACKORIGIN
       dex(i+3) then										// dex					; 3
     if (argMatch(i, i+1) = false) then
     begin
       listing[i] := '';

       exit(false);
     end;


    if (SKIP(i-1) = false) and
       lda_stack(i) and										// lda :STACKORIGIN+9			; 0
       sta_stack(i+1) then									// sta :STACKORIGIN+9			; 1
     if argMatch(i, i+1) then begin
       listing[i]   := '';
       listing[i+1] := '';
       exit(false);
     end;


    if lda_stack(i) and										// lda :STACKORIGIN			; 0
       sta_im_0(i+1) then									// sta #$00				; 1
     begin
       listing[i]   := '';
       listing[i+1] := '';
       exit(false);
     end;


    if (ora_im_0(i+1) or and_im_ff(i+1)) and							// ora #$00|and #$FF			; 1

      (lda_a(i) or tya(i)) and									// lda|tya				; 0
//     ora_im_0(i+1) and									// ora #$00|and #$FF			; 1
       sta_a(i+2) then										// sta					; 2
     begin
       listing[i+1] := '';
       exit(false);
     end;


    if lda_val(i) and										// lda					; 0	~:STACKORIGIN
       sta_stack(i+1) and									// sta :STACKORIGIN			; 1
       lda_val(i+2) and										// lda					; 2	~:STACKORIGIN
       sta_stack(i+3) then									// sta :STACKORIGIN			; 3
     if argMatch(i+1, i+3) then
     begin
       listing[i]   := '';
       listing[i+1] := '';

       exit(false);
     end;


    if lda_stack(i) and										// lda :STACKORIGIN			; 0
       and_ora_eor(i+1) and									// and|ora|eor				; 1
       sta_stack(i+2) and									// sta :STACKORIGIN			; 2
       (listing[i+3] = listing[i]) and								// lda :STACKORIGIN			; 3
       sta_val(i+4) then									// sta					; 4
     if argMatch(i, i+2) then
     begin
       listing[i+2] := '';
       listing[i+3] := '';
       exit(false);
     end;


    if (lab_a(i) = false) and									//~@					; 0
       sty_stack(i+1) and 									// sty :STACKORIGIN			; 1
       lda_stack(i+2) then									// lda :STACKORIGIN			; 2
     if argMatch(i+1, i+2) then
     begin
       listing[i+1] := #9'tya';
       listing[i+2] := '';

       exit(false);
     end;


    if mva(i) and										// mva I :STACKORIGIN+STACKWIDTH,x	; 0
       lda_stack_1x(i+1) then									// lda :STACKORIGIN+STACKWIDTH,x	; 1
     if stack_1x(i) then
     begin
       listing[i+1] := #9'lda ' + GetSTRING(i);
       listing[i]   := '';

       exit(false);
     end;


    if mva(i) and										// mva I :STACKORIGIN,x			; 0
       lda_stack_0x(i+1) then									// lda :STACKORIGIN,x			; 1
     if stack_0x(i) then
     begin
       listing[i+1] := #9'lda ' + GetSTRING(i);
       listing[i]   := '';

       exit(false);
     end;


    if sta_stack(i) and										// sta :STACKORIGIN,x			; 0
       lda_stack(i+1) and									// lda :STACKORIGIN,x			; 1
       sta_val(i+2) then									// sta TILE				; 2
     if argMatch(i, i+1) then
     begin
       listing[i]   := '';
       listing[i+1] := '';

       exit(false);
     end;


    if lda_a(i) and 										// lda					; 0
       sta_stack_0x(i+1) and									// sta :STACKORIGIN,x			; 1
       lda_a(i+2) and										// lda					; 2
       sta_stack_1x(i+3) and									// sta :STACKORIGIN+STACKWIDTH,x	; 3
       lda_stack_0x(i+4) and									// lda :STACKORIGIN,x			; 4
       sta_a(i+5) and										// sta					; 5
       lda_stack_1x(i+6) and									// lda :STACKORIGIN+STACKWIDTH,x	; 6
       sta_a(i+7) then										// sta					; 7
     begin
       listing[i+4] := #9'lda ' + GetARG(i);

       listing[i+6] := #9'lda ' + GetARG(i+2);

       listing[i]   := '';
       listing[i+1] := '';
       listing[i+2] := '';
       listing[i+3] := '';

       exit(false);
     end;


    if lda_val(i) and (iy(i) = false) and							// lda					; 0
       sta_stack(i+1) and									// sta :STACKORIGIN,x			; 1
       ldy_stack(i+2) then									// ldy :STACKORIGIN,x			; 2
     if argMatch(i+1, i+2) then
     begin

       if iy(i) = false then begin
        listing[i]   := #9'ldy ' + GetARG(i);
	listing[i+1] := '';
       end else
        listing[i+1] := #9'tay';

       listing[i+2] := '';

       exit(false);
     end;


    if lda_val(i) and										// lda					; 0	~:STACKORIGIN
       sta_stack_0x(i+1) and									// sta :STACKORIGIN,x			; 1
       mva_im_0(i+2) and stack_1x(i+2) and							// mva #$00 :STACKORIGIN+STACKWIDTH,x	; 2
       ldy_stack_0x(i+3) then									// ldy :STACKORIGIN,x			; 3
     begin

       if iy(i) = false then begin
        listing[i]   := #9'ldy ' + GetARG(i);
	listing[i+1] := '';
       end else
        listing[i+1] := #9'tay';

       listing[i+2] := '';
       listing[i+3] := '';

       exit(false);
     end;


    if sta_stack(i) and										// sta :STACKORIGIN,x			; 0
       ldy_stack(i+1) and									// ldy :STACKORIGIN-1,x			; 1
       lda_stack(i+2) and									// lda :STACKORIGIN,x			; 2
       (SKIP(i+3) = false) then									//~SKIP					; 3
     if argMatch(i, i+2) then
     begin
       listing[i]   := '';

       listing[i+2] := '';
       exit(false);
     end;


    if lda_a(i) and 										// lda					; 0
       sta_stack_0x(i+1) and									// sta :STACKORIGIN,x			; 1
       lda_a(i+2) and										// lda					; 2
       sta_stack_1x(i+3) and									// sta :STACKORIGIN+STACKWIDTH,x	; 3
       lda_stack_0x(i+4) and									// lda :STACKORIGIN,x			; 4
       ldy_stack_1x(i+5) then									// ldy :STACKORIGIN+STACKWIDTH,x	; 5
     begin
       listing[i+4] := #9'lda ' + GetARG(i);

       listing[i]   := '';
       listing[i+1] := '';

       exit(false);
     end;


    if //inx(i) and										// inx					; 0
       mva(i+1) and										// mva .. :STACKORIGIN,x		; 1
       ldy_stack_prev_0x(i+2) and								// ldy :STACKORIGIN-1,x			; 2
       lda_stack_0x(i+3) and									// lda :STACKORIGIN,x			; 3
       sta_val(i+4) then									// sta					; 4	~:STACKORIGIN
     if stack_0x(i+1) then
     begin
	listing[i+3] := #9'lda ' + GetString(i+1);

	listing[i+1] := '';

       exit(false);
     end;


    if //inx(i) and										// inx					; 0
       mva(i+1) and										// mva .. :STACKORIGIN,x		; 1
       mwy_bp2(i+2) and										// mwy G :bp2				; 2
       ldy_stack_prev_0x(i+3) and								// ldy :STACKORIGIN-1,x			; 3
       lda_stack_0x(i+4) and									// lda :STACKORIGIN,x			; 4
       sta_val(i+5) then									// sta 					; 5	~:STACKORIGIN
     if stack_0x(i+1) then
     begin
	listing[i+4] := #9'lda ' + GetString(i+1);

	listing[i+1] := '';

       exit(false);
     end;


    if mva(i) and										// mva .. :STACKORIGIN,x		; 0
       mva(i+1) and										// mva .. :STACKORIGIN+STACKWIDTH,x	; 1
       ldy_stack_0x(i+2) then									// ldy :STACKORIGIN,x			; 2
     if stack_0x(i) and
        stack_1x(i+1) then
     begin
       listing[i+2] := #9'ldy ' + GetSTRING(i);

       listing[i]   := '';
       listing[i+1] := '';

       exit(false);
     end;


    if //inx(i) and										// inx					; 0
       mva(i+1) and										// mva .. :STACKORIGIN			; 1
       mva_arg(i+2) and										// mva .. :STACKORIGIN+STACKWIDTH	; 2
       lda_stack_0x(i+3) and									// lda :STACKORIGIN			; 3
       ldy_stack_1x(i+4) then									// ldy :STACKORIGIN+STACKWIDTH		; 4
     if stack_0x(i+1) and
	stack_1x(i+2) then
     begin
       listing[i+3]  := #9'lda ' + GetString(i+1);
       listing[i+4]  := #9'ldy ' + GetString(i+2);

       listing[i+1] := '';
       listing[i+2] := '';

       exit(false);
     end;


    if //inx(i) and										// inx					; 0
       mva(i+1) and										// mva .. :STACKORIGIN,x		; 1
       mva(i+2) and										// mva .. :STACKORIGIN+STACKWIDTH,x	; 2
       mwy_bp2(i+3) and										// mwy G :bp2				; 3
       ldy(i+4) and										// ldy					; 4
       lda_stack_0x(i+5) and									// lda :STACKORIGIN,x			; 5
       sta_val(i+6) and										// sta					; 6	~:STACKORIGIN
       iny(i+7) and										// iny					; 7
       lda_stack_1x(i+8) and									// lda :STACKORIGIN+STACKWIDTH,x	; 8
       sta_val(i+9) then									// sta					; 9	~:STACKORIGIN
     if stack_0x(i+1) and
        stack_1x(i+2) then
     begin
	listing[i+5] := #9'lda ' + GetString(i+1);

	listing[i+8] := #9'lda ' + GetString(i+2);

	listing[i+1] := '';
	listing[i+2] := '';

       exit(false);
     end;


    if //inx(i) and										// inx					; 0
       mva(i+1) and 										// mva .. :STACKORIGIN,x		; 1
       mva(i+2) and 										// mva .. :STACKORIGIN+STACKWIDTH,x	; 2
       ldy(i+3) and 										// ldy					; 3
       lda_stack_0x(i+4) and									// lda :STACKORIGIN,x			; 4
       sta_val(i+5) and										// sta					; 5	~:STACKORIGIN
       lda_stack_1x(i+6) and									// lda :STACKORIGIN+STACKWIDTH,x	; 6
       sta_val(i+7) then									// sta					; 7	~:STACKORIGIN
     if stack_0x(i+1) and
        stack_1x(i+2) then
     begin
	listing[i+4] := #9'lda ' + GetString(i+1);

	listing[i+6] := #9'lda ' + GetString(i+2);

	listing[i+1] := '';
	listing[i+2] := '';

       exit(false);
     end;


    if mwy_bp2(i) and										// mwy G :bp2				; 0
       ldy_val(i+1) and										// ldy					; 1	~:STACKORIGIN
       lda_val(i+2) and										// lda					; 2	~:STACKORIGIN
       sta_val(i+3) and										// sta					; 3	~:STACKORIGIN
       iny(i+4) and										// iny					; 4	~:STACKORIGIN
       lda_val(i+5) and										// lda					; 5	~:STACKORIGIN
       sta_val(i+6) and										// sta					; 6	~:STACKORIGIN
       dex(i+7) then										// dex					; 7
     begin
       listing[i+7] := listing[i+6];
       listing[i+6] := listing[i+5];
       listing[i+5] := listing[i+4];
       listing[i+4] := listing[i+3];
       listing[i+3] := listing[i+2];
       listing[i+2] := listing[i+1];
       listing[i+1] := listing[i];
       listing[i]   := #9'dex';

       exit(false);
     end;


    if //inx(i) and										// inx					; 0
       mva(i+1) and										// mva .. :STACKORIGIN,x		; 1
       lda_val(i+2) and										// lda					; 2	~:STACKORIGIN
       sta_val(i+3) and										// sta					; 3	~:STACKORIGIN
       lda_stack_0x(i+4) and									// lda :STACKORIGIN,x			; 4
       sta_val(i+5) then									// sta					; 5	~:STACKORIGIN
     if stack_0x(i+1) then
     begin
	listing[i+4] := #9'lda ' + GetString(i+1);

	listing[i+1] := '';

       exit(false);
     end;


    if //inx(i) and										// inx					; 0
       mva(i+1) and 										// mva					; 1
       mva(i+2) and										// mva					; 2
       lda_stack_0x(i+3) and									// lda :STACKORIGIN,x			; 3
       sta_val(i+4) and										// sta					; 4	~:STACKORIGIN
       lda_stack_1x(i+5) and									// lda :STACKORIGIN+STACKWIDTH,x	; 5
       sta_val(i+6) then									// sta					; 6	~:STACKORIGIN
     if stack_0x(i+1) and
        stack_1x(i+2) then
     begin
	listing[i+3] := #9'lda ' + GetString(i+1);

	listing[i+5] := #9'lda ' + GetString(i+2);

	listing[i+1] := '';
	listing[i+2] := '';

       exit(false);
     end;


    if dex(i+9) and										// dex					; 9

//       inx(i) and										// inx					; 0
       mva(i+1) and 										// mva .. :STACKORIGIN			; 1
       mva(i+2) and 										// mva .. :STACKORIGIN+STACKWIDTH	; 2
       lda_a(i+3) and										// lda					; 3
       and_ora_eor_stack(i+4) and								// and|ora|eor :STACKORIGIN		; 4
       sta_a(i+5) and										// sta					; 5
       lda_a(i+6) and										// lda					; 6
       and_ora_eor_stack(i+7) and								// and|ora|eor :STACKORIGIN+STACKWIDTH	; 7
       sta_a(i+8) then										// sta					; 8
//       dex(i+9) then										// dex					; 9
     if stack_0x(i+1) and
        stack_0x(i+4) and
        stack_1x(i+2) and
        stack_1x(i+7) then
     begin
	listing[i+4] := GetCMD(i+4) + GetString(i+1);

	listing[i+7] := GetCMD(i+7) + GetString(i+2);

	listing[i+1] := '';
	listing[i+2] := '';

	exit(false);
     end;


    if dex(i+9) and										// dex					; 9

//       inx(i) and										// inx					; 0
       mva(i+1) and 										// mva .. :STACKORIGIN			; 1
       mva(i+2) and 										// mva .. :STACKORIGIN+STACKWIDTH	; 2
       lda_stack(i+3) and									// lda :STACKORIGIN			; 3
       and_ora_eor(i+4) and									// and|ora|eor 				; 4
       sta_a(i+5) and										// sta					; 5
       lda_stack(i+6) and									// lda :STACKORIGIN+STACKWIDTH		; 6
       and_ora_eor(i+7) and									// and|ora|eor				; 7
       sta_a(i+8) then										// sta					; 8
//       dex(i+9) then										// dex					; 9
     if stack_0x(i+1) and
        stack_0x(i+3) and
        stack_1x(i+2) and
        stack_1x(i+6) then
     begin
	listing[i+3] := #9'lda ' + GetString(i+1);

	listing[i+6] := #9'lda ' + GetString(i+2);

	listing[i+1] := '';
	listing[i+2] := '';

	exit(false);
     end;


    if dex(i+13) and										// dex					; 13

       inx(i) and										// inx					; 0
       mva(i+1) and 										// mva .. :STACKORIGIN			; 1
       mva(i+2) and 										// mva .. :STACKORIGIN+STACKWIDTH	; 2
       lda_val(i+3) and										// lda					; 3	~:STACKORIGIN
       (add_sub_val(i+4) or and_ora_eor_val(i+4)) and						// add|sub|and|ora|eor			; 4	~:STACKORIGIN
       sta_a(i+5) and										// sta					; 5
       lda_val(i+6) and										// lda					; 6	~:STACKORIGIN
       (adc_sbc_val(i+7) or and_ora_eor_val(i+7)) and						// adc|sbc|and|ora|eor			; 7	~:STACKORIGIN
       sta_a(i+8) and										// sta					; 8
       lda_stack(i+9) and									// lda :STACKORIGIN			; 9
       sta_a(i+10) and										// sta					; 10
       lda_stack(i+11) and									// lda :STACKORIGIN+STACKWIDTH		; 11
       sta_a(i+12) then										// sta					; 12
//       dex(i+13) then										// dex					; 13
     if stack_0x(i+1) and
        stack_0x(i+9) and
        stack_1x(i+2) and
        stack_1x(i+11) then
     begin
	listing[i+9] := #9'lda ' + GetString(i+1);

	listing[i+11] := #9'lda ' + GetString(i+2);

	listing[i+1] := '';
	listing[i+2] := '';

	exit(false);
     end;


    if //inx(i) and										// inx					; 0
       mva(i+1) and 										// mva .. :STACKORIGIN			; 1
       mva(i+2) and 										// mva .. :STACKORIGIN+STACKWIDTH	; 2
       lda_val(i+3) and										// lda					; 3	~:STACKORIGIN
       sta_a(i+4) and										// sta					; 4
       lda_val(i+5) and										// lda					; 5	~:STACKORIGIN
       sta_a(i+6) and										// sta					; 6
       lda_stack_0x(i+7) and									// lda :STACKORIGIN,x			; 7
       sta_val(i+8) and										// sta					; 8	~:STACKORIGIN
       lda_stack_1x(i+9) and									// lda :STACKORIGIN+STACKWIDTH,x	; 9
       sta_val(i+10) then									// sta					; 10	~:STACKORIGIN
     if stack_0x(i+1) and
        stack_1x(i+2) then
     begin
	listing[i+7] := #9'lda ' + GetString(i+1);

	listing[i+9] := #9'lda ' + GetString(i+2);

	listing[i+1] := '';
	listing[i+2] := '';

       exit(false);
     end;


    if //inx(i) and										// inx					; 0
       mva(i+1) and 										// mva .. :STACKORIGIN,x		; 1
       mva(i+2) and										// mva .. :STACKORIGIN+STACKWIDTH,x	; 2
       inx(i+3) and										// inx					; 3
       lda_val(i+4) and										// lda					; 4	~:STACKORIGIN
       sta_val(i+5) and										// sta					; 5	~:STACKORIGIN
       lda_val(i+6) and										// lda					; 6	~:STACKORIGIN
       sta_val(i+7) and										// sta					; 7	~:STACKORIGIN
       lda_stack_prev_0x(i+8) and								// lda :STACKORIGIN-1,x			; 8
       sta_val(i+9) and										// sta					; 9	~:STACKORIGIN
       lda_stack_prev_1x(i+10) and								// lda :STACKORIGIN-1+STACKWIDTH,x	; 10
       sta_val(i+11) then									// sta					; 11	~:STACKORIGIN
     if stack_0x(i+1) and
        stack_1x(i+2) then
     begin
	listing[i+8] := #9'lda ' + GetString(i+1);

	listing[i+10] := #9'lda ' + GetString(i+2);

	listing[i+1] := '';
	listing[i+2] := '';

       exit(false);
     end;


    if inx(i+4) and										// inx					; 4

       mva(i) and										// mva					; 0
       mva(i+1) and 										// mva					; 1
       mva(i+2) and 										// mva					; 2
       mva(i+3) and 										// mva					; 3
//       inx(i+4) and										// inx					; 4
       mva(i+5) and 										// mva					; 5
       mva(i+6) and 										// mva					; 6
       mva(i+7) and 										// mva					; 7
       mva(i+8) and 										// mva					; 8
       lda_stack_prev_0x(i+9) and								// lda :STACKORIGIN-1,x			; 9
       sta_val(i+10) and									// sta					; 10	~:STACKORIGIN
       lda_stack_prev_1x(i+11) and								// lda :STACKORIGIN-1+STACKWIDTH,x	; 11
       sta_val(i+12) and									// sta 					; 12	~:STACKORIGIN
       lda_stack_prev_2x(i+13) and								// lda :STACKORIGIN-1+STACKWIDTH*2,x	; 13
       sta_val(i+14) and									// sta					; 14	~:STACKORIGIN
       lda_stack_prev_3x(i+15) and								// lda :STACKORIGIN-1+STACKWIDTH*3,x	; 15
       sta_val(i+16) then									// sta					; 16	~:STACKORIGIN
     if stack_0x(i) and
        stack_1x(i+1) and
        stack_2x(i+2) and
        stack_3x(i+3) and
        stack_0x(i+5) and
        stack_1x(i+6) and
        stack_2x(i+7) and
        stack_3x(i+8) then
     begin
	listing[i+9] := #9'lda ' + GetString(i);

	listing[i+11] := #9'lda ' + GetString(i+1);

	listing[i+13] := #9'lda ' + GetString(i+2);

	listing[i+15] := #9'lda ' + GetString(i+3);

	listing[i]   := '';
	listing[i+1] := '';
	listing[i+2] := '';
	listing[i+3] := '';

       exit(false);
     end;


    if inx(i+4) and										// inx					; 4

       mva(i) and										// mva					; 0
       mva(i+1) and 										// mva					; 1
       mva(i+2) and 										// mva					; 2
       mva(i+3) and 										// mva					; 3
//       inx(i+4) and										// inx					; 4
       mva(i+5) and 										// mva					; 5
       mva(i+6) and 										// mva					; 6
       lda_stack_prev_0x(i+7) and								// lda :STACKORIGIN-1,x			; 7
       sta_val(i+8) and										// sta					; 8	~:STACKORIGIN
       lda_stack_prev_1x(i+9) and								// lda :STACKORIGIN-1+STACKWIDTH,x	; 9
       sta_val(i+10) and									// sta 					; 10	~:STACKORIGIN
       lda_stack_prev_2x(i+11) and								// lda :STACKORIGIN-1+STACKWIDTH*2,x	; 11
       sta_val(i+12) and									// sta					; 12	~:STACKORIGIN
       lda_stack_prev_3x(i+13) and								// lda :STACKORIGIN-1+STACKWIDTH*3,x	; 13
       sta_val(i+14) then									// sta					; 14	~:STACKORIGIN
     if stack_0x(i) and
        stack_1x(i+1) and
        stack_2x(i+2) and
        stack_3x(i+3) and
        stack_0x(i+5) and
        stack_1x(i+6) then
     begin
	listing[i+7] := #9'lda ' + GetString(i);

	listing[i+9] := #9'lda ' + GetString(i+1);

	listing[i+11] := #9'lda ' + GetString(i+2);

	listing[i+13] := #9'lda ' + GetString(i+3);

	listing[i]   := '';
	listing[i+1] := '';
	listing[i+2] := '';
	listing[i+3] := '';

       exit(false);
     end;


    if lda_val(i) and 										// lda					; 0	~:STACKORIGIN
       sta_stack(i+1) and									// sta :STACKORIGIN,x			; 1
       lda_val(i+2) and 									// lda					; 2	~:STACKORIGIN
       sta_stack(i+3) and									// sta :STACKORIGIN+STACKWIDTH,x	; 3
       lda_val(i+4) and										// lda					; 4	~:STACKORIGIN
       sta_val(i+5) and										// sta					; 5	~:STACKORIGIN
       lda_val(i+6) and										// lda					; 6	~:STACKORIGIN
       sta_val(i+7) and										// sta					; 7	~:STACKORIGIN
       lda_stack(i+8) and									// lda :STACKORIGIN,x			; 8
       sta_val(i+9)  and									// sta					; 9	~:STACKORIGIN
       lda_stack(i+10) and									// lda :STACKORIGIN+STACKWIDTH,x	; 10
       sta_val(i+11) then									// sta					; 11	~:STACKORIGIN
     if argMatch(i+1, i+8) and
        argMatch(i+3, i+10) then
     begin
	listing[i+8]  := #9'lda ' + GetARG(i);

	listing[i+10] := #9'lda ' + GetARG(i+2);

	listing[i]   := '';
	listing[i+1] := '';
	listing[i+2] := '';
	listing[i+3] := '';

       exit(false);
     end;


// -----------------------------------------------------------------------------


    if lda_val(i) and										// lda					; 0	~:STACKORIGIN
       sta_stack(i+1) and									// sta :STACKORIGIN			; 1
       lda_val(i+2) and										// lda					; 2	~:STACKORIGIN
       sta_stack(i+3) and									// sta :STACKORIGIN+STACKWIDTH		; 3
       lda_val(i+4) and										// lda					; 4	~:STACKORIGIN
       sta_stack(i+5) and									// sta :STACKORIGIN+STACKWIDTH*2	; 5
       lda_val(i+6) and										// lda					; 6	~:STACKORIGIN
       sta_stack(i+7) then 									// sta :STACKORIGIN+STACKWIDTH*3	; 7
      begin


       if lda_stack(i+8) and									// lda :STACKORIGIN,x			; 8
          sta_val(i+9) and									// sta					; 9	~:STACKORIGIN
          lda_stack(i+10) and									// lda :STACKORIGIN+STACKWIDTH,x	; 10
          sta_val(i+11) and									// sta					; 11	~:STACKORIGIN
          lda_stack(i+12) and									// lda :STACKORIGIN+STACKWIDTH*2,x	; 12
          sta_val(i+13) and									// sta					; 13	~:STACKORIGIN
          lda_stack(i+14) and									// lda :STACKORIGIN+STACKWIDTH*3,x	; 14
          sta_val(i+15) then									// sta					; 15	~:STACKORIGIN
        if argMatch(i+1, i+8) and
           argMatch(i+3, i+10) and
           argMatch(i+5, i+12) and
           argMatch(i+7, i+14) then
         begin
	   listing[i+8]  := #9'lda ' + GetARG(i);

	   listing[i+10] := #9'lda ' + GetARG(i+2);

	   listing[i+12] := #9'lda ' + GetARG(i+4);

	   listing[i+14] := #9'lda ' + GetARG(i+6);

	   listing[i]   := '';
	   listing[i+1] := '';
	   listing[i+2] := '';
	   listing[i+3] := '';
	   listing[i+4] := '';
	   listing[i+5] := '';
	   listing[i+6] := '';
	   listing[i+7] := '';

           exit(false);
         end;


       if ldy_stack(i+8) and									// ldy :STACKORIGIN-1,x			; 8
          lda_stack(i+9) and									// lda :STACKORIGIN,x			; 9
          sta_val(i+10) and									// sta					; 10	~:STACKORIGIN
          lda_stack(i+11) and									// lda :STACKORIGIN+STACKWIDTH,x	; 11
          sta_val(i+12) and									// sta					; 12	~:STACKORIGIN
          dex(i+13) then									// dex					; 13
        if argMatch(i+1, i+9) and
           argMatch(i+3, i+11) then
         begin
	   listing[i+9]  := #9'lda ' + GetARG(i);

	   listing[i+11] := #9'lda ' + GetARG(i+2);

	   listing[i]   := '';
	   listing[i+1] := '';
	   listing[i+2] := '';
	   listing[i+3] := '';
	   listing[i+4] := '';
	   listing[i+5] := '';
	   listing[i+6] := '';
	   listing[i+7] := '';

           exit(false);
         end;


       if lda_a(i+8) and									// lda					; 8
          and_ora_eor_stack(i+9) and								// and|ora|eor :STACKORIGIN		; 9
          sta_a(i+10) and									// sta					; 10
          lda_a(i+11) and									// lda					; 11
          and_ora_eor_stack(i+12) and								// and|ora|eor :STACKORIGIN+STACKWIDTH	; 12
          sta_a(i+13) and									// sta					; 13
          lda_a(i+14) and									// lda					; 14
          and_ora_eor_stack(i+15) and								// and|ora|eor :STACKORIGIN+STACKWIDTH*2; 15
          sta_a(i+16) and									// sta					; 16
          lda_a(i+17) and									// lda					; 17
          and_ora_eor_stack(i+18) and								// and|ora|eor :STACKORIGIN+STACKWIDTH*3; 18
          sta_a(i+19) then									// sta					; 19
        if argMatch(i+1, i+9) and
           argMatch(i+3, i+12) and
           argMatch(i+5, i+15) and
           argMatch(i+7, i+18) then
         begin
	   listing[i+9]  := GetCMD(i+9) + GetARG(i);

	   listing[i+12] := GetCMD(i+12) + GetARG(i+2);

   	   listing[i+15] := GetCMD(i+15) + GetARG(i+4);

	   listing[i+18] := GetCMD(i+18) + GetARG(i+6);

	   listing[i]   := '';
	   listing[i+1] := '';
	   listing[i+2] := '';
	   listing[i+3] := '';
	   listing[i+4] := '';
	   listing[i+5] := '';
	   listing[i+6] := '';
	   listing[i+7] := '';

           exit(false);
         end;

      end;


// -----------------------------------------------------------------------------


    if //inx(i) and										// inx					; 0
       mva(i+1) and 										// mva					; 1
       mva(i+2) and 										// mva					; 2
       mva(i+3) and 										// mva					; 3
       mva(i+4) and 										// mva					; 4
       stack_0x(i+1) and
       stack_1x(i+2) and
       stack_2x(i+3) and
       stack_3x(i+4) then
     begin


      if lda_stack_0x(i+5) and									// lda :STACKORIGIN,x			; 5
         sta_val(i+6) and									// sta					; 6	~:STACKORIGIN
         dex(i+7) then										// dex					; 7
      	begin
	 listing[i+2] := '';
	 listing[i+3] := '';
	 listing[i+4] := '';

	 listing[i+5] := #9'lda ' + GetString(i+1);

	 listing[i+1] := '';

       	 exit(false);
     	end;


      if lda_stack_0x(i+5) and									// lda :STACKORIGIN,x			; 5
         sta_val(i+6) and									// sta					; 6	~:STACKORIGIN
       	 lda_stack_1x(i+7) and									// lda :STACKORIGIN+STACKWIDTH,x	; 7
       	 sta_val(i+8) and									// sta					; 8	~:STACKORIGIN
       	 dex(i+9) then										// dex					; 9
     	begin
	 listing[i+3] := '';
	 listing[i+4] := '';

	 listing[i+5] := #9'lda ' + GetString(i+1);

	 listing[i+7] := #9'lda ' + GetString(i+2);

	 listing[i+1] := '';
	 listing[i+2] := '';

         exit(false);
     	end;


      if lda_stack_0x(i+5) and									// lda :STACKORIGIN,x			; 5
         sta_val(i+6) and									// sta					; 6	~:STACKORIGIN
         lda_stack_1x(i+7) and									// lda :STACKORIGIN+STACKWIDTH,x	; 7
         sta_val(i+8) and									// sta					; 8	~:STACKORIGIN
         lda_stack_2x(i+9) and									// lda :STACKORIGIN+STACKWIDTH*2,x	; 9
         sta_val(i+10) and									// sta					; 10	~:STACKORIGIN
         lda_stack_3x(i+11) and									// lda :STACKORIGIN+STACKWIDTH*3,x	; 11
         sta_val(i+12) then									// sta					; 12	~:STACKORIGIN
     	begin
	 listing[i+5] := #9'lda ' + GetString(i+1);

	 listing[i+7] := #9'lda ' + GetString(i+2);

	 listing[i+9] := #9'lda ' + GetString(i+3);

	 listing[i+11] := #9'lda ' + GetString(i+4);

	 listing[i+1] := '';
	 listing[i+2] := '';
	 listing[i+3] := '';
	 listing[i+4] := '';

	 exit(false);
     	end;


      if inx(i+5) and										// inx					; 5
         lda_stack_prev_0x(i+6) and								// lda :STACKORIGIN-1,x			; 6
	 and_ora_eor(i+7) and									// and|ora|eor				; 7
         sta_a(i+8) and {(sta_stack(i+8) = false) and}						// sta					; 8
         lda_stack_prev_1x(i+9) and								// lda :STACKORIGIN-1+STACKWIDTH,x	; 9
	 and_ora_eor(i+10) and									// and|ora|eor				; 10
         sta_a(i+11) and {(sta_stack(i+11) = false) and}					// sta					; 11
         lda_stack_prev_2x(i+12) and								// lda :STACKORIGIN-1+STACKWIDTH*2,x	; 12
	 and_ora_eor(i+13) and									// and|ora|eor				; 13
         sta_a(i+14) and {(sta_stack(i+14) = false) and}					// sta					; 14
         lda_stack_prev_3x(i+15) and								// lda :STACKORIGIN-1+STACKWIDTH*3,x	; 15
	 and_ora_eor(i+16) and									// and|ora|eor				; 16
         sta_a(i+17) {and (sta_stack(i+17) = false)} then					// sta					; 17
     	begin
	 listing[i+6] := #9'lda ' + GetString(i+1);

	 listing[i+9] := #9'lda ' + GetString(i+2);

	 listing[i+12] := #9'lda ' + GetString(i+3);

	 listing[i+15] := #9'lda ' + GetString(i+4);

	 listing[i+1] := '';
	 listing[i+2] := '';
	 listing[i+3] := '';
	 listing[i+4] := '';

       	 exit(false);
     	end;


      if lda_stack_prev_0x(i+5) and								// lda :STACKORIGIN-1			; 5
	 and_ora_eor_stack(i+6) and								// and|ora|eor :STACKORIGIN		; 6
         sta_a(i+7) and										// sta					; 7
         lda_stack_prev_1x(i+8) and								// lda :STACKORIGIN-1+STACKWIDTH	; 8
	 and_ora_eor_stack(i+9) and								// and|ora|eor :STACKORIGIN+STACKWIDTH	; 9
         sta_a(i+10) and									// sta					; 10
         lda_stack_prev_2x(i+11) and								// lda :STACKORIGIN-1+STACKWIDTH*2	; 11
	 and_ora_eor_stack(i+12) and								// and|ora|eor :STACKORIGIN+STACKWIDTH*2; 12
         sta_a(i+13) and 									// sta					; 13
         lda_stack_prev_3x(i+14) and								// lda :STACKORIGIN-1+STACKWIDTH*3	; 14
	 and_ora_eor_stack(i+15) and								// and|ora|eor :STACKORIGIN+STACKWIDTH*3; 15
         sta_a(i+16) then									// sta					; 16
       if stack_0x(i+6) and
          stack_1x(i+9) and
          stack_2x(i+12) and
          stack_3x(i+15) then
     	begin
	 listing[i+6] := GetCMD(i+6) + GetString(i+1);

	 listing[i+9] := GetCMD(i+9) + GetString(i+2);

	 listing[i+12] := GetCMD(i+12) + GetString(i+3);

	 listing[i+15] := GetCMD(i+15) + GetString(i+4);

	 listing[i+1] := '';
	 listing[i+2] := '';
	 listing[i+3] := '';
	 listing[i+4] := '';

       	 exit(false);
     	end;


      if inx(i+5) and										// inx					; 5
         lda_val(i+6) and									// lda					; 6	~:STACKORIGIN
         sta_val(i+7) and									// sta					; 7	~:STACKORIGIN
         lda_val(i+8) and									// lda					; 8	~:STACKORIGIN
         sta_val(i+9) and									// sta					; 9	~:STACKORIGIN
         lda_val(i+10) and									// lda					; 10	~:STACKORIGIN
         sta_val(i+11)  and									// sta					; 11	~:STACKORIGIN
         lda_val(i+12) and									// lda					; 12	~:STACKORIGIN
         sta_val(i+13) and									// sta					; 13	~:STACKORIGIN
         lda_stack_prev_0x(i+14) and								// lda :STACKORIGIN-1,x			; 14
         sta_val(i+15) and									// sta					; 15	~:STACKORIGIN
         lda_stack_prev_1x(i+16) and								// lda :STACKORIGIN-1+STACKWIDTH,x	; 16
         sta_val(i+17) and									// sta					; 17	~:STACKORIGIN
         lda_stack_prev_2x(i+18) and								// lda :STACKORIGIN-1+STACKWIDTH*2,x	; 18
         sta_val(i+19) and									// sta					; 19	~:STACKORIGIN
         lda_stack_prev_3x(i+20) and								// lda :STACKORIGIN-1+STACKWIDTH*3,x	; 20
         sta_val(i+21) then									// sta					; 21	~:STACKORIGIN
     	begin
	 listing[i+14] := #9'lda ' + GetString(i+1);

	 listing[i+16] := #9'lda ' + GetString(i+2);

	 listing[i+18] := #9'lda ' + GetString(i+3);

	 listing[i+20] := #9'lda ' + GetString(i+4);

	 listing[i+1] := '';
	 listing[i+2] := '';
	 listing[i+3] := '';
	 listing[i+4] := '';

       	 exit(false);
     	end;


     if mwy_bp2(i+5) and									// mwy G :bp2				; 5
        ldy(i+6) and										// ldy					; 6
        lda_stack_0x(i+7) and									// lda :STACKORIGIN,x			; 7
        sta_val(i+8) and									// sta					; 8	~:STACKORIGIN
        iny(i+9) and										// iny					; 9
        lda_stack_1x(i+10) and									// lda :STACKORIGIN+STACKWIDTH,x	; 10
        sta_val(i+11) and									// sta					; 11	~:STACKORIGIN
        iny(i+12) and										// iny					; 12
        lda_stack_2x(i+13) and									// lda :STACKORIGIN+STACKWIDTH*2,x	; 13
        sta_val(i+14) and									// sta					; 14	~:STACKORIGIN
        iny(i+15) and										// iny					; 15
        lda_stack_3x(i+16) and									// lda :STACKORIGIN+STACKWIDTH*3,x	; 16
        sta_val(i+17) then									// sta					; 17	~:STACKORIGIN
      begin
	 listing[i+7] := #9'lda ' + GetString(i+1);

	 listing[i+10] := #9'lda ' + GetString(i+2);

	 listing[i+13] := #9'lda ' + GetString(i+3);

	 listing[i+16] := #9'lda ' + GetString(i+4);

	 listing[i+1] := '';
	 listing[i+2] := '';
	 listing[i+3] := '';
	 listing[i+4] := '';

         exit(false);
      end;


      if lda_stack_0x(i+5) and									// lda :STACKORIGIN,x			; 5
         sta_val(i+6) and									// sta					; 6	~:STACKORIGIN
         lda_stack_1x(i+7) and									// lda :STACKORIGIN+STACKWIDTH,x	; 7
         sta_val(i+8) and									// sta					; 8	~:STACKORIGIN
         (lda_stack_2x(i+9) = false) then							// lda :STACKORIGIN+STACKWIDTH*2,x	; 9
     	begin
	 listing[i+5] := #9'lda ' + GetString(i+1);

	 listing[i+7] := #9'lda ' + GetString(i+2);

	 listing[i+1] := '';
	 listing[i+2] := '';
	 listing[i+3] := '';
	 listing[i+4] := '';

	 exit(false);
     	end;


      if ldy_stack_prev_0x(i+5) and								// ldy :STACKORIGIN-1,x			; 5
         lda_stack_0x(i+6) and									// lda :STACKORIGIN,x			; 6
         sta_val(i+7) and									// sta					; 7	~:STACKORIGIN
         lda_stack_1x(i+8) and									// lda :STACKORIGIN+STACKWIDTH,x	; 8
         sta_val(i+9) and									// sta					; 9	~:STACKORIGIN
         lda_stack_2x(i+10) and									// lda :STACKORIGIN+STACKWIDTH*2,x	; 10
         sta_val(i+11) and									// sta					; 11	~:STACKORIGIN
         lda_stack_3x(i+12) and									// lda :STACKORIGIN+STACKWIDTH*3,x	; 12
         sta_val(i+13) then									// sta					; 13	~:STACKORIGIN
    	begin
	 listing[i+6] := #9'lda ' + GetString(i+1);

	 listing[i+8] := #9'lda ' + GetString(i+2);

	 listing[i+10] := #9'lda ' + GetString(i+3);

	 listing[i+12] := #9'lda ' + GetString(i+4);

	 listing[i+1] := '';
	 listing[i+2] := '';
	 listing[i+3] := '';
	 listing[i+4] := '';

         exit(false);
     	end;

     end;

// -----------------------------------------------------------------------------

    if dex(i+24) and										// dex					; 24

       inx(i) and										// inx					; 0
       mva(i+1) and 										// mva					; 1
       mva(i+2) and 										// mva					; 2
       mva(i+3) and 										// mva					; 3
       mva(i+4) and 										// mva					; 4

       ldy_stack_prev_0x(i+12) and								// ldy :STACKORIGIN-1,x			; 12
       lda_stack_0x(i+13) and									// lda :STACKORIGIN,x			; 13
       sta_bp2_y(i+14) and									// sta (:bp2),y				; 14
       iny(i+15) and										// iny					; 15
       lda_stack_1x(i+16) and									// lda :STACKORIGIN+STACKWIDTH,x	; 16
       sta_bp2_y(i+17) and									// sta (:bp2),y				; 17
       iny(i+18) and										// iny					; 18
       lda_stack_2x(i+19) and									// lda :STACKORIGIN+STACKWIDTH*2,x	; 19
       sta_bp2_y(i+20) and									// sta (:bp2),y				; 20
       iny(i+21) and										// iny					; 21
       lda_stack_3x(i+22) and									// lda :STACKORIGIN+STACKWIDTH*3,x	; 22
       sta_bp2_y(i+23) then									// sta (:bp2),y				; 23
//       dex(i+24) then										// dex					; 24
     if stack_0x(i+1) and
        stack_1x(i+2) and
        stack_2x(i+3) and
        stack_3x(i+4) then
     begin


      if lda_val(i+5) and									// lda					; 5	~:STACKORIGIN
         ldy_val(i+6) and									// ldy					; 6	~:STACKORIGIN
         add_im(i+7) and									// add #				; 7
         sta_bp2(i+8) and									// sta :bp2				; 8
         scc(i+9) and										// scc					; 9
         iny(i+10) and										// iny					; 10
         sty_bp2_1(i+11) then									// sty :bp2+1				; 11
	begin

	 listing[i+12] := #9'ldy :STACKORIGIN,x';
	 listing[i+13] := #9'lda ' + GetString(i+1);

	 listing[i+16] := #9'lda ' + GetString(i+2);

	 listing[i+19] := #9'lda ' + GetString(i+3);

	 listing[i+22] := #9'lda ' + GetString(i+4);

	 listing[i]   := '';
	 listing[i+1] := '';
	 listing[i+2] := '';
	 listing[i+3] := '';
	 listing[i+4] := '';

	 listing[i+24] := '';

         exit(false);
	end;


      if mwy_bp2(i+5) and									// mwy    :bp2				; 5
         lda_stack_prev_0x(i+6) and								// lda :STACKORIGIN-1,x			; 6
         add_im(i+7) and									// add #				; 7
         sta_stack_prev_0x(i+8) and								// sta :STACKORIGIN-1,x			; 8
         lda_stack_prev_1x(i+9) and								// lda :STACKORIGIN-1+STACKWIDTH,x	; 9
         adc_im(i+10) and									// add #				; 10
         sta_stack_prev_1x(i+11) then								// sta :STACKORIGIN-1+STACKWIDTH,x	; 11
        begin
	 listing[i+6] := #9'lda :STACKORIGIN,x';

	 listing[i+8] := '';
	 listing[i+9] := '';
	 listing[i+10]:= '';
	 listing[i+11]:= '';
	 listing[i+12]:= #9'tay';

	 listing[i+13] := #9'lda ' + GetString(i+1);

	 listing[i+16] := #9'lda ' + GetString(i+2);

	 listing[i+19] := #9'lda ' + GetString(i+3);

	 listing[i+22] := #9'lda ' + GetString(i+4);

	 listing[i]   := '';
	 listing[i+1] := '';
	 listing[i+2] := '';
	 listing[i+3] := '';
	 listing[i+4] := '';

	 listing[i+24] := '';

         exit(false);
        end;


     end;


// -----------------------------------------------------------------------------


    if inx(i) and										// inx					; 0
       mva(i+1) and 										// mva .. :STACKORIGIN,x		; 1
       lda_val(i+2) and										// lda					; 2	~:STACKORIGIN
       (add_sub_stack(i+3) or and_ora_eor_stack(i+3)) and					// add|sub|and|ora|eor :STACKORIGIN,x	; 3
       sta_val(i+4) then									// sta					; 4	~:STACKORIGIN
     if stack_0x(i+1) and
        stack_0x(i+3) then
     begin
      listing[i+3] := GetCMD(i+3) + GetString(i+1);

      listing[i+1] := '';

      exit(false);
     end;


    if lda_val(i) and (lda_im(i) = false) and							// lda TB				; 0
       sta_bp2(i+1) and										// sta :bp2				; 1
       (listing[i+2] = listing[i] + '+1') and							// lda TB+1				; 2
       sta_bp2_1(i+3) and									// sta :bp2+1                  		; 3
       ldy(i+4) then										// ldy					; 4
     if pos(listing[i], listing[i+2]) > 0 then
      begin
       listing[i]   := #9'mwy ' + GetARG(i) + ' :bp2';
       listing[i+1] := '';
       listing[i+2] := '';
       listing[i+3] := '';

       exit(false);
      end;


    if dex(i+4) and										// dex                  		; 4

       inx(i) and										// inx					; 0
       mwy_bp2(i+1) and										// mwy LEVEL :bp2			; 1
       ldy_val(i+2) and										// ldy					; 2	~:STACKORIGIN
       mva_bp2_y(i+3) and stack_0x(i+3) then							// mva (:bp2),y :STACKORIGIN,x		; 3
//       dex(i+4) then										// dex                  		; 4
     begin
       listing[i]   := '';

       listing[i+3] := #9'lda (:bp2),y';
       listing[i+4] := #9'sta :STACKORIGIN+1,x';

       exit(false);
     end;


    if dex(i+4) and										// dex                  		; 4

       mwy_bp2(i) and										// mwy LEVEL :bp2			; 0
       ldy_val(i+1) and										// ldy					; 1	~:STACKORIGIN
       lda_bp2_y(i+2) and									// lda (:bp2),y				; 2
       sta_stack_next_0x(i+3) then								// sta :STACKORIGIN+1,x			; 3
//       dex(i+4) then										// dex                  		; 4
     begin
       listing[i+4] := #9'sta :STACKORIGIN+2,x';
       listing[i+3] := listing[i+2];
       listing[i+2] := listing[i+1];
       listing[i+1] := listing[i];
       listing[i]   := #9'dex';

       exit(false);
     end;


    if dex(i+12) and										// dex					; 12

       lda_stack_prev_0x(i) and									// lda :STACKORIGIN-1,x			; 0
       (and_ora_eor_val(i+1) or add_sub_val(i+1)) and						// and|ora|eor|add|sub			; 1	~:STACKORIGIN
       sta_stack_prev_0x(i+2) and								// sta :STACKORIGIN-1,x			; 2
       lda_stack_prev_1x(i+3) and								// lda :STACKORIGIN-1+STACKWIDTH,x	; 3
       (and_ora_eor_val(i+4) or adc_sbc_val(i+4)) and						// and|ora|eor|adc|sbc			; 4	~:STACKORIGIN
       sta_stack_prev_1x(i+5) and								// sta :STACKORIGIN-1+STACKWIDTH,x	; 5
       lda_stack_prev_2x(i+6) and								// lda :STACKORIGIN-1+STACKWIDTH*2,x	; 6
       (and_ora_eor_val(i+7) or adc_sbc_val(i+7)) and						// and|ora|eor|adc|sbc			; 7	~:STACKORIGIN
       sta_stack_prev_2x(i+8) and								// sta :STACKORIGIN-1+STACKWIDTH*2,x	; 8
       lda_stack_prev_3x(i+9) and								// lda :STACKORIGIN-1+STACKWIDTH*3,x	; 9
       (and_ora_eor_val(i+10) or adc_sbc_val(i+10)) and						// and|ora|eor|adc|sbc			; 10	~:STACKORIGIN
       sta_stack_prev_3x(i+11) then								// sta :STACKORIGIN-1+STACKWIDTH*3,x	; 11
//       dex(i+12) then										// dex					; 12
      begin
	listing[i+12]:= #9'sta :STACKORIGIN+STACKWIDTH*3,x';
	listing[i+11]:= listing[i+10];
	listing[i+10]:= #9'lda :STACKORIGIN+STACKWIDTH*3,x';
	listing[i+9] := #9'sta :STACKORIGIN+STACKWIDTH*2,x';
	listing[i+8] := listing[i+7];
	listing[i+7] := #9'lda :STACKORIGIN+STACKWIDTH*2,x';
	listing[i+6] := #9'sta :STACKORIGIN+STACKWIDTH,x';
	listing[i+5] := listing[i+4];
	listing[i+4] := #9'lda :STACKORIGIN+STACKWIDTH,x';
	listing[i+3] := #9'sta :STACKORIGIN,x';
	listing[i+2] := listing[i+1];
	listing[i+1] := #9'lda :STACKORIGIN,x';
	listing[i]   := #9'dex';

        exit(false);
      end;


    if dex(i+6) and										// dex					; 6

       lda_stack_prev_0x(i) and									// lda :STACKORIGIN-1,x			; 0
       (and_ora_eor_val(i+1) or add_sub_val(i+1)) and						// and|ora|eor|add|sub			; 1	~:STACKORIGIN
       sta_stack_prev_0x(i+2) and								// sta :STACKORIGIN-1,x			; 2
       lda_stack_prev_1x(i+3) and								// lda :STACKORIGIN-1+STACKWIDTH,x	; 3
       (and_ora_eor_val(i+4) or adc_sbc_val(i+4)) and						// and|ora|eor|adc|sbc			; 4	~:STACKORIGIN
       sta_stack_prev_1x(i+5) then								// sta :STACKORIGIN-1+STACKWIDTH,x	; 5
//       dex(i+6) then										// dex					; 6
      begin
	listing[i+6] := #9'sta :STACKORIGIN+STACKWIDTH,x';
	listing[i+5] := listing[i+4];
	listing[i+4] := #9'lda :STACKORIGIN+STACKWIDTH,x';
	listing[i+3] := #9'sta :STACKORIGIN,x';
	listing[i+2] := listing[i+1];
	listing[i+1] := #9'lda :STACKORIGIN,x';
	listing[i]   := #9'dex';

        exit(false);
      end;


    if dex(i+6) and										// dex					; 6

       lda_val(i) and										// lda					; 0	~:STACKORIGIN
       (and_ora_eor_val(i+1) or add_sub_val(i+1)) and						// and|ora|eor|add|sub			; 1	~:STACKORIGIN
       sta_stack_prev_0x(i+2) and								// sta :STACKORIGIN-1,x			; 2
       lda_val(i+3) and										// lda					; 3	~:STACKORIGIN
       (and_ora_eor_val(i+4) or adc_sbc_val(i+4)) and						// and|ora|eor|adc|sbc			; 4	~:STACKORIGIN
       sta_stack_prev_1x(i+5) then								// sta :STACKORIGIN-1+STACKWIDTH,x	; 5
//       dex(i+6) then										// dex					; 6
      begin
	listing[i+6] := #9'sta :STACKORIGIN+STACKWIDTH,x';
	listing[i+5] := listing[i+4];
	listing[i+4] := listing[i+3];
	listing[i+3] := #9'sta :STACKORIGIN,x';
	listing[i+2] := listing[i+1];
	listing[i+1] := listing[i];
	listing[i]   := #9'dex';

        exit(false);
      end;


    if dex(i+10) and										// dex					; 10

       lda_a(i) and										// lda					; 0
       and_ora_eor(i+1) and									// and|ora|eor				; 1
       sta_stack(i+2) and									// sta :STACKORIGIN			; 2
       lda_a(i+3) and										// lda					; 3
       and_ora_eor(i+4) and									// and|ora|eor				; 4
       sta_stack(i+5) and									// sta :STACKORIGIN+STACKWIDTH		; 5
       lda_stack(i+6) and									// lda :STACKORIGIN,x			; 6
       sta_val(i+7) and										// sta					; 7	~:STACKORIGIN
       lda_stack(i+8) and									// lda :STACKORIGIN+STACKWIDTH,x	; 8
       sta_val(i+9) then									// sta					; 9	~:STACKORIGIN
//       dex(i+10) then										// dex					; 10
    if argMatch(i+2, i+6) and
       argMatch(i+5, i+8) then
     begin
       listing[i+2] := listing[i+7];

       listing[i+5] := listing[i+9];

       listing[i+6] := '';
       listing[i+7] := '';
       listing[i+8] := '';
       listing[i+9] := '';

       exit(false);
     end;


    if dex(i+12) and										// dex					; 12

       ldy_im_0(i) and										// ldy #$00				; 0
       lda_stack(i+1) and									// lda :STACKORIGIN+STACKWIDTH		; 1
       spl(i+2) and										// spl					; 2
       dey(i+3) and										// dey					; 3
       sta_stack(i+4) and									// sta :STACKORIGIN+STACKWIDTH,x	; 4
       sty_stack(i+5) and									// sty :STACKORIGIN+STACKWIDTH*2,x	; 5
       sty_stack(i+6) and									// sty :STACKORIGIN+STACKWIDTH*3,x	; 6
       ldy(i+7) and										// ldy :STACKORIGIN-1,x			; 7
       lda_stack(i+8) and									// lda :STACKORIGIN,x			; 8
       sta_val(i+9) and										// sta					; 9	~:STACKORIGIN
       lda_stack(i+10) and									// lda :STACKORIGIN+STACKWIDTH,x	; 10
       sta_val(i+11) then									// sta					; 11	~:STACKORIGIN
//       dex(i+12) then										// dex					; 12
    if argMatch(i+1, i+4) and
       argMatch(i+1, i+10) then
     begin
       listing[i]   := '';
       listing[i+1] := '';
       listing[i+2] := '';
       listing[i+3] := '';
       listing[i+4] := '';
       listing[i+5] := '';
       listing[i+6] := '';

       exit(false);
     end;


    if dex(i+11) and										// dex					; 11

       ldy_im_0(i) and										// ldy #$00				; 0
       lda_stack(i+1) and									// lda :STACKORIGIN+STACKWIDTH		; 1
       spl(i+2) and										// spl					; 2
       dey(i+3) and										// dey					; 3
       sta_stack(i+4) and									// sta :STACKORIGIN+STACKWIDTH,x	; 4
       sty_stack(i+5) and									// sty :STACKORIGIN+STACKWIDTH*2,x	; 5
       sty_stack(i+6) and									// sty :STACKORIGIN+STACKWIDTH*3,x	; 6
       lda_stack(i+7) and									// lda :STACKORIGIN,x			; 7
       sta_val(i+8) and										// sta					; 8	~:STACKORIGIN
       lda_stack(i+9) and									// lda :STACKORIGIN+STACKORIGIN,x	; 9
       sta_val(i+10) then									// sta					; 10	~:STACKORIGIN
//       dex(i+11) then										// dex					; 11
    if argMatch(i+1, i+4) and
       argMatch(i+1, i+9) then
     begin
       listing[i]   := '';
       listing[i+1] := '';
       listing[i+2] := '';
       listing[i+3] := '';
       listing[i+4] := '';
       listing[i+5] := '';
       listing[i+6] := '';

       exit(false);
     end;


    if dex(i+3) and										// dex					; 3

       lda_stack_0x(i) and									// lda :STACKORIGIN,x			; 0
       and_ora_eor_im(i+1) and									// and|ora|eor #			; 1
       sta_stack_0x(i+2) and									// sta :STACKORIGIN,x			; 2
//       dex(i+3) and										// dex					; 3
       lda_stack_next_0x(i+4) then								// lda :STACKORIGIN+1,x			; 4
     begin
       listing[i+2] := listing[i+1];

       listing[i]   := #9'dex';
       listing[i+1] := #9'lda :STACKORIGIN+1,x';

       listing[i+3] := '';
       listing[i+4] := '';

       exit(false);
     end;


    if sta_stack_0x(i) and									// sta :STACKORIGIN,x			; 0
       lda_stack_0x(i+1) and									// lda :STACKORIGIN,x			; 1
       and_ora_eor(i+2) and									// and|ora|eor				; 2
       sta_stack_0x(i+3) then									// sta :STACKORIGIN,x			; 3
     begin
       listing[i]   := '';
       listing[i+1] := '';

       exit(false);
     end;


    if ldy(i) and										// ldy I				; 0
       mva(i+1) and										// mva ..				; 1
       inx(i+2) and										// inx					; 2
       ldy(i+3) and (listing[i] = listing[i+3]) then						// ldy I				; 3
     begin
       listing[i+3] := '';

       exit(false);
     end;


    if dex(i+14) and 										// dex					; 14

       dex(i+11) and										// dex					; 11

     //dex(i) and										// dex					; 0
       lda_a(i+1) and										// lda					; 1
       sta_stack_prev_0x(i+2) and								// sta :STACKORIGIN-1,x			; 2
       lda_a(i+3) and										// lda					; 3
       sta_stack_prev_1x(i+4) and								// sta :STACKORIGIN-1+STACKWIDTH,x	; 4
       lda_a(i+5) and										// lda					; 5
       sta_stack_prev_2x(i+6) and								// sta :STACKORIGIN-1+STACKWIDTH*2,x	; 6
       lda_a(i+7) and										// lda					; 7
       sta_stack_prev_3x(i+8) and								// sta :STACKORIGIN-1+STACKWIDTH*3,x	; 8
       lda_val(i+9) and										// lda					; 9	~:STACKORIGIN
       sta_val(i+10) and									// sta					; 10	~:STACKORIGIN
//       dex(i+11) and 										// dex					; 11
       lda_stack_0x(i+12) and									// lda :STACKORIGIN,x			; 12
       sta_val(i+13) then									// sta					; 13	~:STACKORIGIN
//       dex(i+14) then										// dex					; 14
     begin
       listing[i+12] := listing[i+1];

       listing[i+1] := '';
       listing[i+2] := '';
       listing[i+3] := '';
       listing[i+4]:= '';
       listing[i+5]:= '';
       listing[i+6]:= '';
       listing[i+7]:= '';
       listing[i+8]:= '';

       exit(false);
     end;


    if ldy(i) and										// ldy					; 0
       mva_bp2_y(i+1) and stack_0x(i+1) and							// mva (:bp2),y :STACKORIGIN,x		; 1
       iny(i+2) and 										// iny					; 2
       mva_bp2_y(i+3) and stack_1x(i+3) and							// mva (:bp2),y :STACKORIGIN+STACKWIDTH ; 3
       lda(i+4) and										// lda A				; 4
       (listing[i+5] = #9'add :STACKORIGIN,x') and						// add :STACKORIGIN,x			; 5
       sta(i+6) and										// sta 					; 6
       lda(i+7) and										// lda A+1				; 7
       (listing[i+8] = #9'adc :STACKORIGIN+STACKWIDTH,x') and					// adc :STACKORIGIN+STACKWIDTH,x	; 8
       sta(i+9) then										// sta					; 9
     begin
       listing[i+1] := '';
       listing[i+2] := '';
       listing[i+3] := listing[i+4];
       listing[i+4] := #9'add (:bp2),y';
       listing[i+5] := listing[i+6];
       listing[i+6] := #9'iny';

       listing[i+8] := #9'adc (:bp2),y';

       exit(false);
     end;


    if sta_stack_0x(i) and									// sta :STACKORIGIN,x			; 0
       asl_stack_0x(i+1) and									// asl :STACKORIGIN,x			; 1
       ldy_stack_0x(i+2) then									// ldy :STACKORIGIN,x			; 2
     begin
       listing[i]   := #9'asl @';
       listing[i+1] := #9'tay';
       listing[i+2] := '';

       exit(false);
     end;


    if rol_a(i+6) and										// rol @				; 6

       mva(i) and										// mva .. :STACKORIGIN,x		; 0
       mva(i+1) and										// mva .. :STACKORIGIN+STACKWIDTH,x	; 1
       mva(i+2) and										// mva .. :STACKORIGIN+STACKWIDTH*2,x	; 2
       mva(i+3) and										// mva .. :STACKORIGIN+STACKWIDTH*3,x	; 3
       lda_stack_1x(i+4) and									// lda :STACKORIGIN+STACKWIDTH,x	; 4
       asl_stack_0x(i+5) then									// asl :STACKORIGIN,x			; 5
//       rol_a(i+6) then									// rol @				; 6
     if stack_0x(i) and
     	stack_1x(i+1) and
     	stack_2x(i+2) and
     	stack_3x(i+3) then
     begin
       listing[i+2] := '';
       listing[i+3] := '';

       exit(false);
     end;


    if rol_a(i+3) and										// rol @				; 3

       sta_stack_1x(i) and									// sta :STACKORIGIN+STACKWIDTH,x	; 0
       lda_stack_1x(i+1) and									// lda :STACKORIGIN+STACKWIDTH,x	; 1
       asl_stack_0x(i+2) then									// asl :STACKORIGIN,x			; 2
//       rol_a(i+3) then									// rol @				; 3
     begin
       listing[i]   := '';
       listing[i+1] := '';

       exit(false);
     end;


// -----------------------------------------------------------------------------
// andAL_CL

    if mva(i) and										// mva .. :STACKORIGIN,x		; 0
       lda_stack_prev_0x(i+1) and								// lda :STACKORIGIN-1,x			; 1
       and_ora_eor_stack(i+2) and								// and|ora|eor :STACKORIGIN,x		; 2
       sta_stack_prev_0x(i+3) then								// sta :STACKORIGIN-1,x			; 3
     if stack_0x(i) and
     	stack_0x(i+2) then
     begin

       listing[i+2] := GetCMD(i+2) + GetString(i);

       listing[i] := ''	 ;

       exit(false);
     end;


    if dex(i+3) and										// dex					; 3

       lda_stack_prev_0x(i) and									// lda :STACKORIGIN-1,x			; 0
       and_ora_eor_val(i+1) and									// and|ora|eor				; 1	~:STACKORIGIN
       sta_stack_prev_0x(i+2) then								// sta :STACKORIGIN-1,x			; 2
//       dex(i+3) then										// dex					; 3
     begin
       listing[i+3] := #9'sta :STACKORIGIN,x';
       listing[i+2] := listing[i+1];
       listing[i+1] := #9'lda :STACKORIGIN,x';
       listing[i] := #9'dex';

       exit(false);
     end;


    if dex(i+3) and										// dex					; 3

       lda_stack_0x(i) and									// lda :STACKORIGIN,x			; 0
       and_ora_eor_val(i+1) and									// and|ora|eor				; 1	~:STACKORIGIN
       sta_stack_0x(i+2) then									// sta :STACKORIGIN,x			; 2
//       dex(i+3) then										// dex					; 3
     begin
       listing[i+3] := #9'sta :STACKORIGIN+1,x';
       listing[i+2] := listing[i+1];
       listing[i+1] := #9'lda :STACKORIGIN+1,x';
       listing[i]   := #9'dex';

       exit(false);
     end;


    if dex(i+3) and										// dex					; 3

       lda_val(i) and										// lda					; 0	~:STACKORIGIN
       and_ora_eor_val(i+1) and									// and|ora|eor				; 1	~:STACKORIGIN
       sta_stack_0x(i+2) then									// sta :STACKORIGIN,x			; 2
//       dex(i+3) then										// dex					; 3
     begin
       listing[i+3] := #9'sta :STACKORIGIN+1,x';
       listing[i+2] := listing[i+1];
       listing[i+1] := listing[i];
       listing[i]   := #9'dex';

       exit(false);
     end;


    if dex(i+3) and										// dex					; 3

       lda_stack_prev_0x(i) and									// lda :STACKORIGIN-1,x			; 0
       and_ora_eor_stack(i+1) and								// and|ora|eor :STACKORIGIN,x		; 1
       sta_stack_prev_0x(i+2) then								// sta :STACKORIGIN-1,x			; 2
//       dex(i+3) then										// dex					; 3
     if stack_0x(i+1) then
     begin

       listing[i+3] := #9'sta :STACKORIGIN,x';

       listing[i+2] := GetCMD(i+1) + ':STACKORIGIN+1,x';

       listing[i] := #9'dex';
       listing[i+1] := #9'lda :STACKORIGIN,x';

       exit(false);
     end;


// -----------------------------------------------------------------------------


    if dex(i+3) and										// dex					; 3

       tya(i) and										// tya					; 0
       and_ora_eor_stack(i+1) and								// and|ora|eor :STACKORIGIN-1,x		; 1
       sta_stack_prev_0x(i+2) then								// sta :STACKORIGIN-1,x			; 2
//       dex(i+3) then										// dex					; 3
     if stack_prev_0x(i+1) then
     begin

       listing[i+3] := #9'sta :STACKORIGIN,x';

       listing[i+2] := GetCMD(i+1) + ':STACKORIGIN,x';

       listing[i] := #9'dex';
       listing[i+1] := #9'tya';

       exit(false);
     end;


    if dex(i+3) and										// dex					; 3

       tya(i) and										// tya					; 0
       and_ora_eor_stack(i+1) and								// and|ora|eor :STACKORIGIN,x		; 1
       sta_stack_0x(i+2) then									// sta :STACKORIGIN,x			; 2
//       dex(i+3) then										// dex					; 3
     if stack_0x(i+1) then
     begin

       listing[i+3] := #9'sta :STACKORIGIN+1,x';

       listing[i+2] := GetCMD(i+1) + ':STACKORIGIN+1,x';

       listing[i]   := #9'dex';
       listing[i+1] := #9'tya';

       exit(false);
     end;


    if dex(i+4) and										// dex					; 4

       (inx(i) = false) and									//~inx					; 0
       ldy_val(i+1) and										// ldy					; 1	~:STACKORIGIN
       lda_val(i+2) and										// lda					; 2	~:STACKORIGIN
       sta_stack_0x(i+3) then									// sta :STACKORIGIN,x			; 3
//       dex(i+4) then										// dex					; 4
     begin
       listing[i+4] := #9'sta :STACKORIGIN+1,x';
       listing[i+3] := listing[i+2];
       listing[i+2] := listing[i+1];
       listing[i+1] := #9'dex';

       exit(false);
     end;


    if dex(i+4) and										// dex					; 4

       (inx(i) = false) and									//~inx					; 0
       ldy_val(i+1) and										// ldy					; 1	~:STACKORIGIN
       lda_val(i+2) and										// lda					; 2	~:STACKORIGIN
       sta_stack_next_0x(i+3) then								// sta :STACKORIGIN+1,x			; 3
//       dex(i+4) then										// dex					; 4
     begin
       listing[i+4] := #9'sta :STACKORIGIN+2,x';
       listing[i+3] := listing[i+2];
       listing[i+2] := listing[i+1];
       listing[i+1] := #9'dex';

       exit(false);
     end;


// -----------------------------------------------------------------------------
// shlEAX

    if mva(i) and 										// mva .. :STACKORIGIN,x		; 0
       mva(i+1) and 										// mva .. :STACKORIGIN+STACKWIDTH,x	; 1
       inx(i+2) and 										// inx					; 2
       (listing[i+3] = #9'mva #$10 :STACKORIGIN,x') and 					// mva #$10 :STACKORIGIN,x		; 3
       (listing[i+4] = #9'jsr shlEAX_CL.WORD') then 						// jsr shlEAX_CL.WORD			; 4
     if stack_0x(i) and
     	stack_1x(i+1) then
     begin

       listing[i+2] := #9'mva ' + GetString(i) + ' :STACKORIGIN+STACKWIDTH*2,x';
       listing[i+3] := #9'mva ' + GetString(i+1) + ' :STACKORIGIN+STACKWIDTH*3,x';
       listing[i+4] := #9'inx';

       listing[i]   := #9'mva #$00 :STACKORIGIN,x';
       listing[i+1] := #9'mva #$00 :STACKORIGIN+STACKWIDTH,x';

       exit(false);
     end;


// -----------------------------------------------------------------------------
// array

    if mva(i) and 										// mva .. :STACKORIGIN+STACKWIDTH	; 0
       lda_stack_0x(i+1) and									// lda :STACKORIGIN,x			; 1
       add_sub(i+2) and 									// add|sub				; 2
       sta_a(i+3) and										// sta					; 3
       lda_stack_1x(i+4) and									// lda :STACKORIGIN+STACKWIDTH		; 4
       adc_sbc(i+5) and 									// adc|sbc				; 5
       sta_a(i+6) then										// sta					; 6
     if stack_1x(i) then
     begin
       listing[i+4] := #9'lda ' + GetString(i);

       listing[i] := '';

       exit(false);
     end;


    if inx(i) and										// inx					; 0
       lda_val(i+1) and (iy(i+1) = false) and							// lda					; 1	~:STACKORIGIN
       add_sub_val(i+2) and									// add|sub				; 2	~:STACKORIGIN
       sta_stack_0x(i+3) and									// sta :STACKORIGIN			; 3
       lda_val(i+4) and (iy(i+4) = false) and							// lda					; 4	~:STACKORIGIN
       adc_sbc_val(i+5) and									// adc|sbc				; 5	~:STACKORIGIN
       sta_stack_1x(i+6) and									// sta :STACKORIGIN+STACKWIDTH		; 6
       ldy_stack_prev_0x(i+7) and								// ldy :STACKORIGIN-1,x			; 7
       lda_stack_0x(i+8) and									// lda :STACKORIGIN,x			; 8
       sta_val(i+9) and										// sta					; 9	~:STACKORIGIN
       lda_stack_1x(i+10) and									// lda :STACKORIGIN+STACKWIDTH		; 10
       sta_val(i+11) and									// sta					; 11	~:STACKORIGIN
       (lda_a(i+12) = false) then								//~lda					; 12
     begin
       listing[i+3] := listing[i+9];

       listing[i+6] := listing[i+11];

       listing[i+7] := listing[i+6];
       listing[i+6] := listing[i+5];
       listing[i+5] := listing[i+4];
       listing[i+4] := listing[i+3];
       listing[i+3] := listing[i+2];
       listing[i+2] := listing[i+1];

       if dex(i+12) then begin
        listing[i+1] := #9'ldy :STACKORIGIN,x';
	listing[i]   := '';

	listing[i+12] := '';
       end else
        listing[i+1] := #9'ldy :STACKORIGIN-1,x';

       listing[i+8]  := '';
       listing[i+9]  := '';
       listing[i+10] := '';
       listing[i+11] := '';

       exit(false);
     end;


    if sta_bp2_y(i+21) and									// sta (:bp2),y				; 21

       mva(i) and										// mva .. :STACKORIGIN,x		; 0
       mva(i+1) and										// mva .. :STACKORIGIN+STACKWIDTH,x	; 1
       mva(i+2) and										// mva .. :STACKORIGIN+STACKWIDTH*2,x	; 2
       mva(i+3) and										// mva .. :STACKORIGIN+STACKWIDTH*3,x	; 3
       lda_val(i+4) and				 						// lda					; 4	~:STACKORIGIN
       add_sub(i+5) and 									// add|sub :STACKORIGIN-1,x		; 5
       sta_bp2(i+6) and										// sta :bp2				; 6
       lda_val(i+7) and										// lda					; 7	~:STACKORIGIN
       adc_sbc(i+8) and 									// adc|sbc :STACKORIGIN-1+STACKWIDTH,x	; 8
       sta_bp2_1(i+9) and									// sta :bp2+1				; 9
       ldy_im_0(i+10) and									// ldy #$00				; 10
       lda_stack_0x(i+11) and									// lda :STACKORIGIN,x			; 11
       sta_bp2_y(i+12) and									// sta (:bp2),y				; 12
       iny(i+13) and										// iny					; 13
       lda_stack_1x(i+14) and									// lda :STACKORIGIN+STACKWIDTH		; 14
       sta_bp2_y(i+15) and									// sta (:bp2),y				; 15
       iny(i+16) and										// iny					; 16
       lda_stack_2x(i+17) and									// lda :STACKORIGIN+STACKWIDTH*2	; 17
       sta_bp2_y(i+18) and									// sta (:bp2),y				; 18
       iny(i+19) and										// iny					; 19
       lda_stack_3x(i+20) then									// lda :STACKORIGIN+STACKWIDTH*3	; 20
//       sta_bp2_y(i+21) then									// sta (:bp2),y				; 21
     if stack_prev_0x(i+5) and
        stack_prev_1x(i+8) and
        stack_0x(i) and
        stack_1x(i+1) and
        stack_2x(i+2) and
        stack_3x(i+3) then
      begin
       listing[i+11] := #9'lda ' + GetSTRING(i);

       listing[i+14] := #9'lda ' + GetSTRING(i+1);

       listing[i+17] := #9'lda ' + GetSTRING(i+2);

       listing[i+20] := #9'lda ' + GetSTRING(i+3);

       listing[i]  := '';
       listing[i+1]:= '';
       listing[i+2]:= '';
       listing[i+3]:= '';

       exit(false);
      end;


    if sta_bp2_y(i+13) and									// sta (:bp2),y				; 13

       mva(i) and										// mva .. :STACKORIGIN,x		; 0
       mva(i+1) and										// mva .. :STACKORIGIN+STACKWIDTH,x	; 1
       lda_val(i+2) and										// lda					; 2	~:STACKORIGIN
       add_sub(i+3) and 									// add|sub :STACKORIGIN-1,x		; 3
       sta_bp2(i+4) and										// sta :bp2				; 4
       lda_val(i+5) and										// lda					; 5	~:STACKORIGIN
       adc_sbc(i+6) and 									// adc|sbc :STACKORIGIN-1+STACKWIDTH,x	; 6
       sta_bp2_1(i+7) and									// sta :bp2+1				; 7
       ldy_im_0(i+8) and									// ldy #$00				; 8
       lda_stack_0x(i+9) and									// lda :STACKORIGIN,x			; 9
       sta_bp2_y(i+10) and									// sta (:bp2),y				; 10
       iny(i+11) and										// iny					; 11
       lda_stack_1x(i+12) then									// lda :STACKORIGIN+STACKWIDTH		; 12
//       sta_bp2_y(i+13) then									// sta (:bp2),y				; 13
     if stack_prev_0x(i+3) and
        stack_prev_1x(i+6) and
        stack_0x(i) and
        stack_1x(i+1) then
      begin
       listing[i+9] := #9'lda ' + GetSTRING(i);

       listing[i+12] := #9'lda ' + GetSTRING(i+1);

       listing[i]  := '';
       listing[i+1]:= '';

       exit(false);
      end;


    if dex(i+19) and										// dex					; 19

       sta_stack_2x(i+8) and									// sta :STACKORIGIN+STACKWIDTH*2,x	; 8

       lda_val(i) and (iy(i) = false) and							// lda					; 0	~:STACKORIGIN
       add_sub_val(i+1) and (iy(i+1) = false) and						// add|sub				; 1	~:STACKORIGIN
       sta_stack_0x(i+2) and									// sta :STACKORIGIN,x			; 2
       lda_val(i+3) and (iy(i+3) = false) and							// lda					; 3	~:STACKORIGIN
       adc_sbc_val(i+4) and (iy(i+4) = false) and						// adc|sbc				; 4	~:STACKORIGIN
       sta_stack_1x(i+5) and									// sta :STACKORIGIN+STACKWIDTH,x	; 5
       lda_a(i+6) and										// lda					; 6
       adc_sbc(i+7) and 									// adc|sbc				; 7
//       sta_stack_2x(i+8) and									// sta :STACKORIGIN+STACKWIDTH*2,x	; 8
       lda_a(i+9) and										// lda					; 9
       adc_sbc(i+10) and 									// adc|sbc				; 10
       sta_stack_3x(i+11) and									// sta :STACKORIGIN+STACKWIDTH*3,x	; 11
       mwy_bp2(i+12) and									// mwy .. :bp2				; 12
       ldy(i+13) and										// ldy					; 13
       lda_stack_0x(i+14) and									// lda :STACKORIGIN,x			; 14
       sta_bp2_y(i+15) and									// sta (:bp2),y				; 15
       iny(i+16) and										// iny					; 16
       lda_stack_1x(i+17) and									// lda :STACKORIGIN+STACKWIDTH,x	; 17
       sta_bp2_y(i+18) then									// sta (:bp2),y				; 18
//       dex(i+19) then										// dex					; 19
     begin
        listing_tmp[0] := listing[i+12];
        listing_tmp[1] := listing[i+13];
        listing_tmp[2] := listing[i];
        listing_tmp[3] := listing[i+1];
        listing_tmp[4] := listing[i+15];
        listing_tmp[5] := listing[i+16];
        listing_tmp[6] := listing[i+3];
        listing_tmp[7] := listing[i+4];
        listing_tmp[8] := listing[i+15];

	listing[i]   := #9'dex';

	listing[i+1] := listing_tmp[0];
	listing[i+2] := listing_tmp[1];
	listing[i+3] := listing_tmp[2];
	listing[i+4] := listing_tmp[3];
	listing[i+5] := listing_tmp[4];
	listing[i+6] := listing_tmp[5];
	listing[i+7] := listing_tmp[6];
	listing[i+8] := listing_tmp[7];
	listing[i+9] := listing_tmp[8];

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

       exit(false);
     end;


// -----------------------------------------------------------------------------


    if lda_stack_prev_3x(i+14) and								// lda :STACKORIGIN-1+STACKWIDTH*3,x	; 14

       mva(i) and										// mva .. :STACKORIGIN-1,x		; 0
       mva(i+1) and 										// mva .. :STACKORIGIN-1+STACKWIDTH,x	; 1
       mva(i+2) and										// mva .. :STACKORIGIN-1+STACKWIDTH*2,x ; 2
       mva(i+3) and 										// mva .. :STACKORIGIN-1+STACKWIDTH*3,x ; 3
       mva(i+4) and										// mva .. :STACKORIGIN,x		; 4
       mva(i+5) and 										// mva .. :STACKORIGIN+STACKWIDTH,x	; 5
       mva(i+6) and										// mva .. :STACKORIGIN+STACKWIDTH*2,x	; 6
       mva(i+7) and 										// mva .. :STACKORIGIN+STACKWIDTH*3,x	; 7
       lda_stack_prev_0x(i+8) and								// lda :STACKORIGIN-1,x			; 8
       sta(i+9) and										// sta A				; 9
       lda_stack_prev_1x(i+10) and								// lda :STACKORIGIN-1+STACKWIDTH,x	; 10
       sta(i+11) and										// sta A+1				; 11
       lda_stack_prev_2x(i+12) and								// lda :STACKORIGIN-1+STACKWIDTH*2,x	; 12
       sta(i+13) and										// sta A+2				; 13
//       lda_stack_prev_3x(i+14) and								// lda :STACKORIGIN-1+STACKWIDTH*3,x	; 14
       sta(i+15) then										// sta A+3				; 15
     if stack_prev_0x(i) and
	stack_prev_1x(i+1) and
	stack_prev_2x(i+2) and
	stack_prev_3x(i+3) and
        stack_0x(i+4) and
	stack_1x(i+5) and
	stack_2x(i+6) and
	stack_3x(i+7) then
     begin
	listing[i+8]  := #9'lda ' + GetString(i);

	listing[i+10] := #9'lda ' + GetString(i+1);

	listing[i+12] := #9'lda ' + GetString(i+2);

	listing[i+14] := #9'lda ' + GetString(i+3);

	listing[i]   := '';
	listing[i+1] := '';
	listing[i+2] := '';
	listing[i+3] := '';

       exit(false);
     end;


    if lda_stack_prev_3x(i+12) and								// lda :STACKORIGIN-1+STACKWIDTH*3,x	; 12

       mva(i) and										// mva .. :STACKORIGIN-1,x		; 0
       mva(i+1) and 										// mva .. :STACKORIGIN-1+STACKWIDTH,x	; 1
       mva(i+2) and										// mva .. :STACKORIGIN-1+STACKWIDTH*2,x ; 2
       mva(i+3) and 										// mva .. :STACKORIGIN-1+STACKWIDTH*3,x ; 3
       mva(i+4) and										// mva .. :STACKORIGIN,x		; 4
       mva(i+5) and 										// mva .. :STACKORIGIN+STACKWIDTH,x	; 5
       lda_stack_prev_0x(i+6) and								// lda :STACKORIGIN-1,x			; 6
       sta(i+7) and										// sta A				; 7
       lda_stack_prev_1x(i+8) and								// lda :STACKORIGIN-1+STACKWIDTH,x	; 8
       sta(i+9) and										// sta A+1				; 9
       lda_stack_prev_2x(i+10) and								// lda :STACKORIGIN-1+STACKWIDTH*2,x	; 10
       sta(i+11) and										// sta A+2				; 11
//       lda_stack_prev_3x(i+12) and								// lda :STACKORIGIN-1+STACKWIDTH*3,x	; 12
       sta(i+13) then										// sta A+3				; 13
     if stack_prev_0x(i) and
	stack_prev_1x(i+1) and
	stack_prev_2x(i+2) and
	stack_prev_3x(i+3) and
        stack_0x(i+4) and
	stack_1x(i+5) then
     begin
	listing[i+6]  := #9'lda ' + GetString(i);

	listing[i+8] := #9'lda ' + GetString(i+1);

	listing[i+10] := #9'lda ' + GetString(i+2);

	listing[i+12] := #9'lda ' + GetString(i+3);

	listing[i]   := '';
	listing[i+1] := '';
	listing[i+2] := '';
	listing[i+3] := '';

       exit(false);
     end;


    if lda_stack_1x(i+10) and									// lda :STACKORIGIN+STACKWIDTH,x	; 10

       lda_stack_prev_3x(i+22) and								// lda :STACKORIGIN-1+STACKWIDTH*3,x	; 22

       lda_a(i) and										// lda					; 0
       sta_stack_prev_0x(i+1) and 								// sta :STACKORIGIN-1,x			; 1
       lda_a(i+2) and										// lda					; 2
       sta_stack_prev_1x(i+3) and 								// sta :STACKORIGIN-1+STACKWIDTH,x	; 3
       lda_a(i+4) and										// lda					; 4
       sta_stack_prev_2x(i+5) and 								// sta :STACKORIGIN-1+STACKWIDTH*2,x	; 5
       lda_a(i+6) and										// lda					; 6
       sta_stack_prev_3x(i+7) and 								// sta :STACKORIGIN-1+STACKWIDTH*3,x	; 7
       lda_stack_0x(i+8) and									// lda :STACKORIGIN,x			; 8
       sta_a(i+9) and										// sta					; 9
//       lda_stack_1x(i+10) and									// lda :STACKORIGIN+STACKWIDTH,x	; 10
       sta_a(i+11) and										// sta					; 11
       lda_stack_2x(i+12) and									// lda :STACKORIGIN+STACKWIDTH*2,x	; 12
       sta_a(i+13) and										// sta					; 13
       lda_stack_3x(i+14) and									// lda :STACKORIGIN+STACKWIDTH*3,x	; 14
       sta_a(i+15) and										// sta					; 15
       lda_stack_prev_0x(i+16) and								// lda :STACKORIGIN-1,x			; 16
       sta_a(i+17) and										// sta					; 17
       lda_stack_prev_1x(i+18) and								// lda :STACKORIGIN-1+STACKWIDTH,x	; 18
       sta_a(i+19) and										// sta					; 19
       lda_stack_prev_2x(i+20) and								// lda :STACKORIGIN-1+STACKWIDTH*2,x	; 20
       sta_a(i+21) and										// sta					; 21
//       lda_stack_prev_3x(i+22) and								// lda :STACKORIGIN-1+STACKWIDTH*3,x	; 22
       sta_a(i+23) then										// sta					; 23
     begin
       listing[i+16] := #9'lda ' + GetARG(i);

       listing[i+18] := #9'lda ' + GetARG(i+2);

       listing[i+20] := #9'lda ' + GetARG(i+4);

       listing[i+22] := #9'lda ' + GetARG(i+6);

       listing[i] := '';
       listing[i+1] := '';
       listing[i+2] := '';
       listing[i+3] := '';
       listing[i+4] := '';
       listing[i+5] := '';
       listing[i+6] := '';
       listing[i+7] := '';

       exit(false);
     end;


    if lda_stack_prev_1x(i+10) and								// lda :STACKORIGIN-1+STACKWIDTH,x	; 10

       lda_a(i) and										// lda					; 0
       sta_stack_prev_0x(i+1) and 								// sta :STACKORIGIN-1,x			; 1
       lda_a(i+2) and										// lda					; 2
       sta_stack_prev_1x(i+3) and 								// sta :STACKORIGIN-1+STACKWIDTH,x	; 3
       lda_stack_0x(i+4) and									// lda :STACKORIGIN,x			; 4
       sta_a(i+5) and										// sta					; 5
       lda_stack_1x(i+6) and									// lda :STACKORIGIN+STACKWIDTH,x	; 6
       sta_a(i+7) and										// sta					; 7
       lda_stack_prev_0x(i+8) and								// lda :STACKORIGIN-1,x			; 8
       sta_a(i+9) and										// sta					; 9
//       lda_stack_prev_1x(i+10) and								// lda :STACKORIGIN-1+STACKWIDTH,x	; 10
       sta_a(i+11) then										// sta					; 11
     begin
       listing[i+8] := #9'lda ' + GetARG(i);

       listing[i+10] := #9'lda ' + GetARG(i+2);

       listing[i] := '';
       listing[i+1] := '';
       listing[i+2] := '';
       listing[i+3] := '';

       exit(false);
     end;


    if dex(i+17) and										// dex					; 17

       sta_stack_2x(i+8) and									// sta :STACKORIGIN+STACKWIDTH*2,x	; 8

       lda_val(i) and (iy(i) = false) and							// lda					; 0	~:STACKORIGIN
       add_sub_val(i+1) and (iy(i+1) = false) and						// add|sub				; 1	~:STACKORIGIN
       sta_stack_0x(i+2) and									// sta :STACKORIGIN,x			; 2
       lda_val(i+3) and (iy(i+3) = false) and							// lda					; 3	~:STACKORIGIN
       adc_sbc_val(i+4) and (iy(i+4) = false) and						// adc|sbc				; 4	~:STACKORIGIN
       sta_stack_1x(i+5) and									// sta :STACKORIGIN+STACKWIDTH,x	; 5
       lda_a(i+6) and										// lda					; 6
       adc_sbc(i+7) and 									// adc|sbc				; 7
//       sta_stack_2x(i+8) and									// sta :STACKORIGIN+STACKWIDTH*2,x	; 8
       lda_a(i+9) and										// lda					; 9
       adc_sbc(i+10) and 									// adc|sbc				; 10
       sta_stack_3x(i+11) and									// sta :STACKORIGIN+STACKWIDTH*3,x	; 11
       ldy(i+12) and										// ldy					; 12
       lda_stack_0x(i+13) and									// lda :STACKORIGIN,x			; 13
       sta_a(i+14) and										// sta					; 14
       lda_stack_1x(i+15) and									// lda :STACKORIGIN+STACKWIDTH,x	; 15
       sta_a(i+16) then										// sta					; 16
//       dex(i+17) then										// dex					; 17
     begin
        listing_tmp[0] := listing[i+12];
        listing_tmp[1] := listing[i];
        listing_tmp[2] := listing[i+1];
        listing_tmp[3] := listing[i+14];
        listing_tmp[4] := listing[i+3];
        listing_tmp[5] := listing[i+4];
        listing_tmp[6] := listing[i+16];

	listing[i]   := #9'dex';

	listing[i+1] := listing_tmp[0];
	listing[i+2] := listing_tmp[1];
	listing[i+3] := listing_tmp[2];
	listing[i+4] := listing_tmp[3];
	listing[i+5] := listing_tmp[4];
	listing[i+6] := listing_tmp[5];
	listing[i+7] := listing_tmp[6];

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

       exit(false);
     end;


    if dex(i+8) and										// dex					; 8

       lda_stack_3x(i+15) and									// lda :STACKORIGIN+STACKWIDTH*3,x	; 15

       lda_val(i) and										// lda A				; 0
       sta_stack_prev_0x(i+1) and								// sta :STACKORIGIN-1,x			; 1
       lda_a(i+2) and										// lda A+1				; 2
       sta_stack_prev_1x(i+3) and								// sta :STACKORIGIN-1+STACKWIDTH,x	; 3
       lda_a(i+4) and										// lda A+2				; 4
       sta_stack_prev_2x(i+5) and								// sta :STACKORIGIN-1+STACKWIDTH*2,x	; 5
       lda_a(i+6) and										// lda A+3				; 6
       sta_stack_prev_3x(i+7) and								// sta :STACKORIGIN-1+STACKWIDTH*3,x	; 7
//       dex(i+8) and										// dex					; 8
       lda_stack_0x(i+9) and									// lda :STACKORIGIN,x			; 9
       sta_val(i+10) and									// sta B				; 10
       lda_stack_1x(i+11) and									// lda :STACKORIGIN+STACKWIDTH,x	; 11
       sta_val(i+12) and									// sta B+1				; 12
       lda_stack_2x(i+13) and									// lda :STACKORIGIN+STACKWIDTH*2,x	; 13
       sta_val(i+14) and									// sta B+2				; 14
//       lda_stack_3x(i+15) and									// lda :STACKORIGIN+STACKWIDTH*3,x	; 15
       sta_val(i+16) then									// sta B+3				; 16
     begin
	listing[i+9]  := listing[i];

	listing[i+11] := listing[i+2];

	listing[i+13] := listing[i+4];

	listing[i+15] := listing[i+6];

	listing[i]   := '';
	listing[i+1] := '';
	listing[i+2] := '';
	listing[i+3] := '';
	listing[i+4] := '';
	listing[i+5] := '';
	listing[i+6] := '';
	listing[i+7] := '';

       exit(false);
     end;


    if dex(i+8) and										// dex					; 8

       lda_stack_3x(i+16) and									// lda :STACKORIGIN+STACKWIDTH*3,x	; 16

       lda_val(i) and										// lda A				; 0
       sta_stack_prev_0x(i+1) and								// sta :STACKORIGIN-1,x			; 1
       lda_a(i+2) and										// lda A+1				; 2
       sta_stack_prev_1x(i+3) and								// sta :STACKORIGIN-1+STACKWIDTH,x	; 3
       lda_a(i+4) and										// lda A+2				; 4
       sta_stack_prev_2x(i+5) and								// sta :STACKORIGIN-1+STACKWIDTH*2,x	; 5
       lda_a(i+6) and										// lda A+3				; 6
       sta_stack_prev_3x(i+7) and								// sta :STACKORIGIN-1+STACKWIDTH*3,x	; 7
//       dex(i+8) and										// dex					; 8
       ldy(i+9) and										// ldy					; 9
       lda_stack_0x(i+10) and									// lda :STACKORIGIN,x			; 10
       sta_val(i+11) and									// sta B				; 11
       lda_stack_1x(i+12) and									// lda :STACKORIGIN+STACKWIDTH,x	; 12
       sta_val(i+13) and									// sta B+1				; 13
       lda_stack_2x(i+14) and									// lda :STACKORIGIN+STACKWIDTH*2,x	; 14
       sta_val(i+15) and									// sta B+2				; 15
//       lda_stack_3x(i+16) and									// lda :STACKORIGIN+STACKWIDTH*3,x	; 16
       sta_val(i+17) then									// sta B+3				; 17
     begin
	listing[i+10]  := listing[i];

	listing[i+12] := listing[i+2];

	listing[i+14] := listing[i+4];

	listing[i+16] := listing[i+6];

	listing[i]   := '';
	listing[i+1] := '';
	listing[i+2] := '';
	listing[i+3] := '';
	listing[i+4] := '';
	listing[i+5] := '';
	listing[i+6] := '';
	listing[i+7] := '';

       exit(false);
     end;


    if dex(i+12) and										// dex					; 12

       lda_stack_3x(i+19) and									// lda :STACKORIGIN+STACKWIDTH*3,x	; 19

       lda_a(i) and										// lda					; 0
       and_ora_eor_val(i+1) and									// and|ora|eor				; 1	~:STACKORIGIN
       sta_stack_prev_0x(i+2) and								// sta :STACKORIGIN-1,x			; 2
       lda_a(i+3) and										// lda					; 3
       and_ora_eor_val(i+4) and									// and|ora|eor				; 4	~:STACKORIGIN
       sta_stack_prev_1x(i+5) and								// sta :STACKORIGIN-1+STACKWIDTH,x	; 5
       lda_a(i+6) and										// lda					; 6
       and_ora_eor_val(i+7) and									// and|ora|eor				; 7	~:STACKORIGIN
       sta_stack_prev_2x(i+8) and								// sta :STACKORIGIN-1+STACKWIDTH*2,x	; 8
       lda_a(i+9) and										// lda					; 9
       and_ora_eor_val(i+10) and								// and|ora|eor				; 10	~:STACKORIGIN
       sta_stack_prev_3x(i+11) and								// sta :STACKORIGIN-1+STACKWIDTH*3,x	; 11
//       dex(i+12) and										// dex					; 12
       lda_stack_0x(i+13) and									// lda :STACKORIGIN,x			; 13
       sta_val(i+14) and									// sta B				; 14
       lda_stack_1x(i+15) and									// lda :STACKORIGIN+STACKWIDTH,x	; 15
       sta_val(i+16) and									// sta B+1				; 16
       lda_stack_2x(i+17) and									// lda :STACKORIGIN+STACKWIDTH*2,x	; 17
       sta_val(i+18) and									// sta B+2				; 18
//       lda_stack_3x(i+19) and									// lda :STACKORIGIN+STACKWIDTH*3,x	; 19
       sta_val(i+20) then									// sta B+3				; 20
     begin
	listing[i+2]  := listing[i+14];

	listing[i+5] := listing[i+16];

	listing[i+8] := listing[i+18];

	listing[i+11] := listing[i+20];

	listing[i+13] := '';
	listing[i+14] := '';
	listing[i+15] := '';
	listing[i+16] := '';
	listing[i+17] := '';
	listing[i+18] := '';
	listing[i+19] := '';
	listing[i+20] := '';

       exit(false);
     end;


    if dex(i+10) and										// dex					; 10

       lda_a(i) and										// lda					; 0
       add_sub_val(i+1) and									// add|sub				; 1	~:STACKORIGIN
       sta_stack_prev_0x(i+2) and								// sta :STACKORIGIN-1,x			; 2
       lda_a(i+3) and										// lda					; 3
       adc_sbc_val(i+4) and									// adc|sbc				; 4	~:STACKORIGIN
       sta_stack_prev_1x(i+5) and								// sta :STACKORIGIN-1+STACKWIDTH,x	; 5
       lda_val(i+6) and										// lda					; 6	~:STACKORIGIN
       sta_val(i+7) and										// sta					; 7	~:STACKORIGIN
       lda_val(i+8) and										// lda					; 8	~:STACKORIGIN
       sta_val(i+9) and										// sta					; 9	~:STACKORIGIN
//       dex(i+10) and										// dex					; 10
       lda_stack_0x(i+11) and									// lda :STACKORIGIN,x			; 11
       sta_val(i+12) and									// sta B				; 12
       lda_stack_1x(i+13) and									// lda :STACKORIGIN+STACKWIDTH,x	; 13
       sta_val(i+14) then									// sta B+1				; 14
     begin
	listing[i+2] := listing[i+12];

	listing[i+5] := listing[i+14];

	listing[i+11] := '';
	listing[i+12] := '';
	listing[i+13] := '';
	listing[i+14] := '';

       exit(false);
     end;


    if ldy_stack_prev_0x(i+12) and								// ldy :STACKORIGIN-1,x			; 12

       lda_stack_2x(i+17) and									// lda :STACKORIGIN+STACKWIDTH*2,x	; 17

       lda_a(i) and										// lda					; 0
       and_ora_eor_val(i+1) and									// and|ora|eor				; 1	~:STACKORIGIN
       sta_stack_0x(i+2) and									// sta :STACKORIGIN,x			; 2
       lda_a(i+3) and										// lda					; 3
       and_ora_eor_val(i+4) and									// and|ora|eor				; 4	~:STACKORIGIN
       sta_stack_1x(i+5) and									// sta :STACKORIGIN+STACKWIDTH,x	; 5
       lda_a(i+6) and										// lda					; 6
       and_ora_eor_val(i+7) and									// and|ora|eor				; 7	~:STACKORIGIN
       sta_stack_2x(i+8) and									// sta :STACKORIGIN+STACKWIDTH*2,x	; 8
       lda_a(i+9) and										// lda					; 9
       and_ora_eor_val(i+10) and								// and|ora|eor				; 10	~:STACKORIGIN
       sta_stack_3x(i+11) and									// sta :STACKORIGIN+STACKWIDTH*3,x	; 11
//       ldy_stack_prev_0x(i+12) and								// ldy :STACKORIGIN-1,x			; 12
       lda_stack_0x(i+13) and									// lda :STACKORIGIN,x			; 13
       sta_val(i+14) and									// sta					; 14	~:STACKORIGIN
       lda_stack_1x(i+15) and									// lda :STACKORIGIN+STACKWIDTH,x	; 15
       sta_val(i+16) and									// sta					; 16	~:STACKORIGIN
//       lda_stack_2x(i+17) and									// lda :STACKORIGIN+STACKWIDTH*2,x	; 17
       sta_val(i+18) and									// sta					; 18	~:STACKORIGIN
       lda_stack_3x(i+19) and									// lda :STACKORIGIN+STACKWIDTH*3,x	; 19
       sta_val(i+20) then									// sta					; 20	~:STACKORIGIN
     begin
	listing_tmp[0] := listing[i+12];
	listing_tmp[1] := listing[i];
	listing_tmp[2] := listing[i+1];
	listing_tmp[3] := listing[i+14];
	listing_tmp[4] := listing[i+3];
	listing_tmp[5] := listing[i+4];
	listing_tmp[6] := listing[i+16];
	listing_tmp[7] := listing[i+6];
	listing_tmp[8] := listing[i+7];
	listing_tmp[9] := listing[i+18];
	listing_tmp[10]:= listing[i+9];
	listing_tmp[11]:= listing[i+10];
	listing_tmp[12]:= listing[i+20];

	listing[i]   := listing_tmp[0];
	listing[i+1] := listing_tmp[1];
	listing[i+2] := listing_tmp[2];
	listing[i+3] := listing_tmp[3];
	listing[i+4] := listing_tmp[4];
	listing[i+5] := listing_tmp[5];
	listing[i+6] := listing_tmp[6];
	listing[i+7] := listing_tmp[7];
	listing[i+8] := listing_tmp[8];
	listing[i+9] := listing_tmp[9];
	listing[i+10]:= listing_tmp[10];
	listing[i+11]:= listing_tmp[11];
	listing[i+12]:= listing_tmp[12];

	listing[i+13]:= '';
	listing[i+14]:= '';
	listing[i+15]:= '';
	listing[i+16]:= '';
	listing[i+17]:= '';
	listing[i+18]:= '';
	listing[i+19]:= '';
	listing[i+20]:= '';

        exit(false);
     end;


    if ldy_stack_prev_0x(i+12) and								// ldy :STACKORIGIN-1,x			; 12

       lda_stack_3x(i+22) and									// lda :STACKORIGIN+STACKWIDTH*3,x	; 22

       lda_stack_0x(i) and									// lda :STACKORIGIN,x			; 0
       and_ora_eor_val(i+1) and									// and|ora|eor				; 1	~:STACKORIGIN
       sta_stack_0x(i+2) and									// sta :STACKORIGIN,x			; 2
       lda_stack_1x(i+3) and									// lda :STACKORIGIN+STACKWIDTH,x	; 3
       and_ora_eor_val(i+4) and									// and|ora|eor				; 4	~:STACKORIGIN
       sta_stack_1x(i+5) and									// sta :STACKORIGIN+STACKWIDTH,x	; 5
       lda_stack_2x(i+6) and									// lda :STACKORIGIN+STACKWIDTH*2,x	; 6
       and_ora_eor_val(i+7) and									// and|ora|eor				; 7	~:STACKORIGIN
       sta_stack_2x(i+8) and									// sta :STACKORIGIN+STACKWIDTH*2,x	; 8
       lda_stack_3x(i+9) and									// lda :STACKORIGIN+STACKWIDTH*3,x	; 9
       and_ora_eor_val(i+10) and								// and|ora|eor				; 10	~:STACKORIGIN
       sta_stack_3x(i+11) and									// sta :STACKORIGIN+STACKWIDTH*3,x	; 11
//       ldy_stack_prev_0x(i+12) and								// ldy :STACKORIGIN-1,x			; 12
       lda_stack_0x(i+13) and									// lda :STACKORIGIN,x			; 13
       and_ora_eor(i+14) and									// and|ora|eor				; 14
       sta_val(i+15) and									// sta					; 15	~:STACKORIGIN
       lda_stack_1x(i+16) and									// lda :STACKORIGIN+STACKWIDTH,x	; 16
       and_ora_eor(i+17) and									// and|ora|eor				; 17
       sta_val(i+18) and									// sta					; 18	~:STACKORIGIN
       lda_stack_2x(i+19) and									// lda :STACKORIGIN+STACKWIDTH*2,x	; 19
       and_ora_eor(i+20) and									// and|ora|eor				; 20
       sta_val(i+21) and									// sta					; 21	~:STACKORIGIN
//       lda_stack_3x(i+22) and									// lda :STACKORIGIN+STACKWIDTH*3,x	; 22
       and_ora_eor(i+23) and									// and|ora|eor				; 23
       sta_val(i+24) then									// sta					; 24	~:STACKORIGIN
     begin
	listing_tmp[0] := listing[i+12];

	listing_tmp[1] := listing[i];
	listing_tmp[2] := listing[i+1];
	listing_tmp[3] := listing[i+14];
	listing_tmp[4] := listing[i+15];

	listing_tmp[5] := listing[i+3];
	listing_tmp[6] := listing[i+4];
	listing_tmp[7] := listing[i+17];
	listing_tmp[8] := listing[i+18];

	listing_tmp[9] := listing[i+6];
	listing_tmp[10]:= listing[i+7];
	listing_tmp[11]:= listing[i+20];
	listing_tmp[12]:= listing[i+21];

	listing_tmp[13]:= listing[i+9];
	listing_tmp[14]:= listing[i+10];
	listing_tmp[15]:= listing[i+23];
	listing_tmp[16]:= listing[i+24];

	listing[i]   := listing_tmp[0];
	listing[i+1] := listing_tmp[1];
	listing[i+2] := listing_tmp[2];
	listing[i+3] := listing_tmp[3];
	listing[i+4] := listing_tmp[4];
	listing[i+5] := listing_tmp[5];
	listing[i+6] := listing_tmp[6];
	listing[i+7] := listing_tmp[7];
	listing[i+8] := listing_tmp[8];
	listing[i+9] := listing_tmp[9];
	listing[i+10]:= listing_tmp[10];
	listing[i+11]:= listing_tmp[11];
	listing[i+12]:= listing_tmp[12];
	listing[i+13]:= listing_tmp[13];
	listing[i+14]:= listing_tmp[14];
	listing[i+15]:= listing_tmp[15];
	listing[i+16]:= listing_tmp[16];

	listing[i+17]:= '';
	listing[i+18]:= '';
	listing[i+19]:= '';
	listing[i+20]:= '';
	listing[i+21]:= '';
	listing[i+22]:= '';
	listing[i+23]:= '';
	listing[i+24]:= '';

        exit(false);
     end;


    if dex(i+4) and										// dex					; 4

       lda_a(i) and										// lda A				; 0
       sta_stack_prev_0x(i+1) and								// sta :STACKORIGIN-1,x			; 1
       lda_a(i+2) and										// lda A+1				; 2
       sta_stack_prev_1x(i+3) and								// sta :STACKORIGIN-1+STACKWIDTH,x	; 3
//       dex(i+4) and										// dex					; 4
       lda_stack_0x(i+5) and									// lda :STACKORIGIN,x			; 5
       sta_val(i+6) and										// sta B				; 6
       lda_stack_1x(i+7) and									// lda :STACKORIGIN+STACKWIDTH,x	; 7
       sta_val(i+8) then									// sta B+1				; 8
     begin
	listing[i+5] := listing[i];

	listing[i+7] := listing[i+2];

	listing[i]   := '';
	listing[i+1] := '';
	listing[i+2] := '';
	listing[i+3] := '';

       exit(false);
     end;


    if dex(i+12) and										// dex					; 12

       lda_val(i) and										// lda A				; 0
       sta_stack_0x(i+1) and									// sta :STACKORIGIN,x			; 1
       lda_val(i+2) and										// lda A+1				; 2
       sta_stack_1x(i+3) and									// sta :STACKORIGIN+STACKWIDTH,x	; 3
       lda_val(i+4) and										// lda A+2				; 4
       sta_stack_2x(i+5) and									// sta :STACKORIGIN+STACKWIDTH*2,x	; 5
       lda_val(i+6) and										// lda A+3				; 6
       sta_stack_3x(i+7) and									// sta :STACKORIGIN+STACKWIDTH*3,x	; 7
       lda_stack_0x(i+8) and									// lda :STACKORIGIN,x			; 8
       sta_val(i+9) and										// sta B				; 9
       lda_stack_1x(i+10) and									// lda :STACKORIGIN+STACKWIDTH,x	; 10
       sta_val(i+11) then									// sta B+1				; 11
//       dex(i+12) then										// dex					; 12
     begin
	listing[i+1] := listing[i+9];

	listing[i+3] := listing[i+11];
	listing[i+4] := '';
	listing[i+5] := '';
	listing[i+6] := '';
	listing[i+7] := '';
	listing[i+8] := '';
	listing[i+9] := '';
	listing[i+10] := '';
	listing[i+11] := '';

       exit(false);
     end;


// -----------------------------------------------------------------------------
// expand

    if inx(i) and										// inx					; 0
       mva(i+1) and										// mva .. :STACKORIGIN,x		; 1
       mva(i+2) and										// mva .. :STACKORIGIN-1+STACKWIDTH	; 2
       mva(i+3) and 										// mva .. :STACKORIGIN-1+STACKWIDTH*2	; 3
       mva(i+4) then 										// mva .. :STACKORIGIN-1+STACKWIDTH*3	; 4
     if stack_0x(i+1) and
	stack_prev_1x(i+2) and
	stack_prev_2x(i+3) and
	stack_prev_3x(i+4) then
      begin

	listing_tmp[0] := #9'mva ' + GetString(i+2) + ' :STACKORIGIN+STACKWIDTH,x';
	listing_tmp[1] := #9'mva ' + GetString(i+3) + ' :STACKORIGIN+STACKWIDTH*2,x';
	listing_tmp[2] := #9'mva ' + GetString(i+4) + ' :STACKORIGIN+STACKWIDTH*3,x';
	listing_tmp[3] := #9'inx';
	listing_tmp[4] := listing[i+1];

	listing[i]   := listing_tmp[0];
	listing[i+1] := listing_tmp[1];
	listing[i+2] := listing_tmp[2];
	listing[i+3] := listing_tmp[3];
	listing[i+4] := listing_tmp[4];

	exit(false);
      end;


    if inx(i) and										// inx					; 0
       mva(i+1) and 										// mva .. :STACKORIGIN,x		; 1
       mva(i+2) and 										// mva .. :STACKORIGIN-1+STACKWIDTH	; 2
       mva(i+3) then 										// mva .. :STACKORIGIN+STACKWIDTH	; 3
     if stack_0x(i+1) and
	stack_prev_1x(i+2) and
	stack_1x(i+3) then
      begin

	listing_tmp[0] := #9'mva ' + GetString(i+2) + ' :STACKORIGIN+STACKWIDTH,x';
	listing_tmp[1] := #9'inx';
	listing_tmp[2] := listing[i+1];
	listing_tmp[3] := listing[i+3];

	listing[i]   := listing_tmp[0];
	listing[i+1] := listing_tmp[1];
	listing[i+2] := listing_tmp[2];
	listing[i+3] := listing_tmp[3];

	exit(false);
      end;


    if mva(i) and										// mva .. :STACKORIGIN,x		; 0
       inx(i+1) and										// inx					; 1
       mva(i+2) and 										// mva .. :STACKORIGIN,x		; 2
       mva(i+3) and 										// mva .. :STACKORIGIN+STACKWIDTH	; 3
       mva(i+4) and 										// mva .. :STACKORIGIN+STACKWIDTH*2	; 4
       mva(i+5) and										// mva .. :STACKORIGIN+STACKWIDTH*3	; 5
       mva(i+6) and 										// mva .. :STACKORIGIN-1+STACKWIDTH	; 6
       mva(i+7) and 										// mva .. :STACKORIGIN-1+STACKWIDTH*2	; 7
       mva(i+8) then										// mva .. :STACKORIGIN-1+STACKWIDTH*3	; 8
     if stack_0x(i) and
	stack_0x(i+2) and
	stack_1x(i+3) and
	stack_2x(i+4) and
	stack_3x(i+5) and
	stack_prev_1x(i+6) and
	stack_prev_2x(i+7) and
	stack_prev_3x(i+8) then
      begin

	listing_tmp[0] := listing[i];
	listing_tmp[1] := #9'mva ' + GetString(i+6) + ' :STACKORIGIN+STACKWIDTH,x';
	listing_tmp[2] := #9'mva ' + GetString(i+7) + ' :STACKORIGIN+STACKWIDTH*2,x';
	listing_tmp[3] := #9'mva ' + GetString(i+8) + ' :STACKORIGIN+STACKWIDTH*3,x';
	listing_tmp[4] := #9'inx';
	listing_tmp[5] := listing[i+2];
	listing_tmp[6] := listing[i+3];
	listing_tmp[7] := listing[i+4];
	listing_tmp[8] := listing[i+5];

	listing[i]   := listing_tmp[0];
	listing[i+1] := listing_tmp[1];
	listing[i+2] := listing_tmp[2];
	listing[i+3] := listing_tmp[3];
	listing[i+4] := listing_tmp[4];
	listing[i+5] := listing_tmp[5];
	listing[i+6] := listing_tmp[6];
	listing[i+7] := listing_tmp[7];
	listing[i+8] := listing_tmp[8];

	exit(false);
      end;


    if mva(i) and 										// mva .. :STACKORIGIN,x		; 0
       mva(i+1) and 										// mva .. :STACKORIGIN+STACKWIDTH	; 1
       dex(i+2) and										// dex					; 2
       (pos(#9':+', listing[i+3]) = 1) then							// :+N mva				; 3
     if stack_0x(i) and
	stack_1x(i+1) then
      begin
	listing[i]   := '';
	listing[i+1] := '';

	exit(false);
      end;


// -----------------------------------------------------------------------------


    if tay(i+7) and										// tay					; 7

       inx(i+4) and										// inx					; 4

       lda(i) and (listing[i] = listing[i+5]) and						// lda I				; 0
       asl_a(i+1) and										// asl @				; 1
       tay(i+2) and										// tay					; 2
       mva(i+3) and										// mva xxxx :STACKORIGIN,x		; 3
//       inx(i+4) and										// inx					; 4
       lda(i+5) and										// lda I				; 5
       asl_a(i+6) then										// asl @				; 6
//       tay(i+7) then										// tay					; 7
      begin
	listing[i+5] := '';
	listing[i+6] := '';
	listing[i+7] := '';

	exit(false);
      end;


    if tay(i+8) and										// tay					; 8

       inx(i+5) and										// inx					; 5

       lda(i) and (listing[i] = listing[i+6]) and						// lda I				; 0
       asl_a(i+1) and										// asl @				; 1
       tay(i+2) and										// tay					; 2
       lda(i+3) and										// lda					; 3
       sta(i+4) and										// sta					; 4
//       inx(i+5) and										// inx					; 5
       lda(i+6) and										// lda I				; 6
       asl_a(i+7) then										// asl @				; 7
//       tay(i+8) then										// tay					; 8
      begin
	listing[i+6] := '';
	listing[i+7] := '';
	listing[i+8] := '';

	exit(false);
      end;


// -----------------------------------------------------------------------------
// ===		 	    ABSOLUTE BP. :STACK
// -----------------------------------------------------------------------------

     if (mva(i) = false) and									// inx					; 0
        mva(i+1) and										// mva N :STACKORIGIN,x			; 1
	mva(i+2) and										// mva #$00 :STACKORIGIN+STACKWIDTH,x	; 2
	((pos('+', listing[i+3]) = 1) or (pos('-', listing[i+3]) = 1)) then			//+-S					; 3
      begin
       tmp := listing[i+3];

       listing[i+3] := listing[i+2];
       listing[i+2] := listing[i+1];
       listing[i+1] := tmp;

       exit(false);
      end;


    if (pos('+', listing[i]) = 1) or (pos('-', listing[i]) = 1) then begin

     tmp:=copy(listing[i], 2, 256);

     yes:=false;

     for p:=i+1 to l-1 do
      if mwy_bp2(p) and (listing[p] = #9'mwy ' + tmp + ' :bp2') then listing[p] := '' else
       if bp2_y(p) then begin

        if mva_bp2_y(p) then
         listing[p] := GetCMD(p) + '(' + tmp + '),y' + copy(listing[p], 14, 256)
	else
         listing[p] := GetCMD(p) + '(' + tmp + '),y';

	yes:=true;
       end else
        if ((pos('+', listing[p]) = 1) or (pos('-', listing[p]) = 1)) then begin

	  if length(listing[p]) = 1 then listing[p] := '';

	  Break;

	end;

     if yes then begin
      listing[i] := '';

      exit(false);
     end;

    end;


// -----------------------------------------------------------------------------


    if mva(i) and stack(i) and									// mva .. :STACKORIGIN+STACKWIDTH*3,x	; 0
       lda_stack(i+1) and									// lda :STACKORIGIN+STACKWIDTH*3,x	; 1
       and_ora_eor(i+2) and									// and|ora|eor				; 2
       sta_stack(i+3) then									// sta :STACKORIGIN+STACKWIDTH*3,x	; 3
     if argMatch(i+1, i+3) and
	(pos(GetARG(i+1), listing[i]) > 0) then
      begin
	listing[i]   := #9'lda ' + GetString(i);
	listing[i+1] := '';

	exit(false);
      end;


     if lda_val(i) and										// lda					; 0
        sta_stack(i+1) and									// sta :STACKORIGIN-1,x			; 1
	lda_val(i+2) and									// lda					; 2
	sta_stack(i+3) and									// sta :STACKORIGIN-1+STACKWIDTH,x	; 3
        dex(i+4) and										// dex					; 4
        mva(i+5) and										// mva .. :STACKORIGIN+STACKWIDTH*2,x	; 5
	mva(i+6) then										// mva .. :STACKORIGIN+STACKWIDTH*3,x	; 6
     if stack_prev_0x(i+1) and
        stack_prev_1x(i+3) and
        stack_2x(i+5) and
        stack_3x(i+6) then
      begin
       listing[i+4] := #9'mva ' + GetARG(i+2) + ' :STACKORIGIN+STACKWIDTH,x';
       listing[i+3] := #9'mva ' + GetARG(i) + ' :STACKORIGIN,x';
       listing[i+2] := #9'dex';
       listing[i+1] := '';
       listing[i]   := '';

       exit(false);
      end;


     if mva(i+0) and										// mva .. :STACKORIGIN,x		; 0
	mva(i+1) and										// mva .. :STACKORIGIN+STACKWIDTH,x	; 1
        inx(i+2) and										// inx					; 2
        mva(i+3) and										// mva .. :STACKORIGIN,x		; 3
	mva(i+4) and										// mva .. :STACKORIGIN+STACKWIDTH,x	; 4
        mva(i+5) and										// mva .. :STACKORIGIN-1+STACKWIDTH*2,x	; 5
	mva(i+6) then										// mva .. :STACKORIGIN-1+STACKWIDTH*3,x	; 6
     if stack_0x(i) and
        stack_1x(i+1) and
        stack_0x(i+3) and
        stack_1x(i+4) and
        stack_prev_2x(i+5) and
        stack_prev_3x(i+6) then
      begin
       listing_tmp[0] := listing[i];
       listing_tmp[1] := listing[i+1];
       listing_tmp[2] := #9'mva ' + GetString(i+5) + ' :STACKORIGIN+STACKWIDTH*2,x';
       listing_tmp[3] := #9'mva ' + GetString(i+6) + ' :STACKORIGIN+STACKWIDTH*3,x';
       listing_tmp[4] := #9'inx';
       listing_tmp[5] := listing[i+3];
       listing_tmp[6] := listing[i+4];

       listing[i]   := listing_tmp[0];
       listing[i+1] := listing_tmp[1];
       listing[i+2] := listing_tmp[2];
       listing[i+3] := listing_tmp[3];
       listing[i+4] := listing_tmp[4];
       listing[i+5] := listing_tmp[5];
       listing[i+6] := listing_tmp[6];

       exit(false);
      end;


     if mva(i+0) and										// mva .. :STACKORIGIN,x		; 0
        inx(i+1) and										// inx					; 1
        mva(i+2) and										// mva .. :STACKORIGIN,x		; 2
	mva(i+3) and										// mva .. :STACKORIGIN+STACKWIDTH,x	; 3
        mva(i+4) and										// mva .. :STACKORIGIN-1+STACKWIDTH,x	; 4
        mva(i+5) and										// mva .. :STACKORIGIN-1+STACKWIDTH*2,x	; 5
	mva(i+6) then										// mva .. :STACKORIGIN-1+STACKWIDTH*3,x	; 6
     if stack_0x(i) and
        stack_0x(i+2) and
        stack_1x(i+3) and
        stack_prev_1x(i+4) and
        stack_prev_2x(i+5) and
        stack_prev_3x(i+6) then
      begin
       listing_tmp[0] := listing[i];
       listing_tmp[1] := #9'mva ' + GetString(i+4) + ' :STACKORIGIN+STACKWIDTH,x';
       listing_tmp[2] := #9'mva ' + GetString(i+5) + ' :STACKORIGIN+STACKWIDTH*2,x';
       listing_tmp[3] := #9'mva ' + GetString(i+6) + ' :STACKORIGIN+STACKWIDTH*3,x';
       listing_tmp[4] := #9'inx';
       listing_tmp[5] := listing[i+2];
       listing_tmp[6] := listing[i+3];

       listing[i]   := listing_tmp[0];
       listing[i+1] := listing_tmp[1];
       listing[i+2] := listing_tmp[2];
       listing[i+3] := listing_tmp[3];
       listing[i+4] := listing_tmp[4];
       listing[i+5] := listing_tmp[5];
       listing[i+6] := listing_tmp[6];

       exit(false);
      end;


     if lda_val(i) and										// lda					; 0
        sta_stack(i+1) and									// sta :STACKORIGIN-1,x			; 1
	lda_val(i+2) and									// lda					; 2
	sta_stack(i+3) and									// sta :STACKORIGIN-1+STACKWIDTH,x	; 3
        mva(i+4) and										// mva .. :STACKORIGIN,x		; 4
        mva(i+5) and										// mva .. :STACKORIGIN+STACKWIDTH,x	; 5
	mva(i+6) and										// mva .. :STACKORIGIN+STACKWIDTH*2,x	; 6
	mva(i+7) and										// mva .. :STACKORIGIN+STACKWIDTH*3,x	; 7
        mva(i+8) and										// mva .. :STACKORIGIN-1+STACKWIDTH*2,x ; 8
	mva(i+9) then										// mva .. :STACKORIGIN-1+STACKWIDTH*3,x ; 9
     if stack_prev_0x(i+1) and
        stack_prev_1x(i+3) and
        stack_0x(i+4) and
        stack_1x(i+5) and
        stack_2x(i+6) and
        stack_3x(i+7) and
        stack_prev_2x(i+8) and
        stack_prev_3x(i+9) then
      begin
       listing[i]   := #9'mva ' + GetARG(i) + ' :STACKORIGIN-1,x';
       listing[i+1] := #9'mva ' + GetARG(i+2) + ' :STACKORIGIN-1+STACKWIDTH,x';
       listing[i+2] := listing[i+8];
       listing[i+3] := listing[i+9];

       listing[i+8]   := '';
       listing[i+9]   := '';

       exit(false);
      end;


     if mva(i) and										// mva .. :STACKORIGIN,x		; 0
        mva(i+1) and										// mva .. :STACKORIGIN+STACKWIDTH,x	; 1
	inx(i+2) and										// inx					; 2
        mva(i+3) and										// mva .. :STACKORIGIN,x		; 3
        mva(i+4) and										// mva .. :STACKORIGIN+STACKWIDTH,x	; 4
	mva(i+5) and										// mva .. :STACKORIGIN+STACKWIDTH*2,x	; 5
	mva(i+6) and										// mva .. :STACKORIGIN+STACKWIDTH*3,x	; 6
        mva(i+7) and										// mva .. :STACKORIGIN-1+STACKWIDTH*2,x ; 7
	mva(i+8) then										// mva .. :STACKORIGIN-1+STACKWIDTH*3,x ; 8
     if stack_0x(i) and
        stack_1x(i+1) and
        stack_0x(i+3) and
        stack_1x(i+4) and
        stack_2x(i+5) and
        stack_3x(i+6) and
        stack_prev_2x(i+7) and
        stack_prev_3x(i+8) then
      begin
       listing_tmp[0] := listing[i];
       listing_tmp[1] := listing[i+1];
       listing_tmp[2] := #9'mva ' + GetString(i+7) + ' :STACKORIGIN+STACKWIDTH*2,x';
       listing_tmp[3] := #9'mva ' + GetString(i+8) + ' :STACKORIGIN+STACKWIDTH*3,x';
       listing_tmp[4] := #9'inx';
       listing_tmp[5] := listing[i+3];
       listing_tmp[6] := listing[i+4];
       listing_tmp[7] := listing[i+5];
       listing_tmp[8] := listing[i+6];

       listing[i]   := listing_tmp[0];
       listing[i+1] := listing_tmp[1];
       listing[i+2] := listing_tmp[2];
       listing[i+3] := listing_tmp[3];
       listing[i+4] := listing_tmp[4];
       listing[i+5] := listing_tmp[5];
       listing[i+6] := listing_tmp[6];
       listing[i+7] := listing_tmp[7];
       listing[i+8] := listing_tmp[8];

       exit(false);
      end;


     if lda_val(i) and										// lda					; 0
        sta_stack(i+1) and									// sta :STACKORIGIN-1,x			; 1
	lda_val(i+2) and									// lda					; 2
	sta_stack(i+3) and									// sta :STACKORIGIN-1+STACKWIDTH,x	; 3
        mva(i+4) and										// mva .. :STACKORIGIN,x		; 4
        mva(i+5) and										// mva .. :STACKORIGIN+STACKWIDTH,x	; 5
        mva(i+6) and										// mva .. :STACKORIGIN-1+STACKWIDTH*2,x ; 6
	mva(i+7) then										// mva .. :STACKORIGIN-1+STACKWIDTH*3,x ; 7
     if stack_prev_0x(i+1) and
        stack_prev_1x(i+3) and
        stack_0x(i+4) and
        stack_1x(i+5) and
        stack_prev_2x(i+6) and
        stack_prev_3x(i+7) then
      begin
       listing[i]   := #9'mva ' + GetARG(i) + ' :STACKORIGIN-1,x';
       listing[i+1] := #9'mva ' + GetARG(i+2) + ' :STACKORIGIN-1+STACKWIDTH,x';
       listing[i+2] := listing[i+6];
       listing[i+3] := listing[i+7];

       listing[i+6]   := '';
       listing[i+7]   := '';

       exit(false);
      end;


    if (listing[i+2] = #9'jsr @hiWORD') and							// jsr @hiWORD				; 2

       mva(i) and 										// mva .. :STACKORIGIN,x		; 0
       mva(i+1) then										// mva .. :STACKORIGIN+STACKWIDTH,x	; 1
//       (listing[i+2] = #9'jsr @hiWORD') then							// jsr @hiWORD				; 2
     if stack_0x(i) and
        stack_1x(i+1) then
      begin
	listing[i]   := #9'mva ' + GetSTRING(i+1) + ' :STACKORIGIN,x';

	listing[i+1] := '';
	listing[i+2] := '';

	exit(false);
      end;


     if (listing[i+8] = #9'jsr @expandToREAL') and						// jsr @expandToREAL			; 8

        sta_stack_3x(i+7) and									// sta :STACKORIGIN+STACKWIDTH*3,x	; 7

        lda_val(i) and										// lda A				; 0
        sta_stack_0x(i+1) and									// sta :STACKORIGIN,x			; 1
        lda_val(i+2) and									// lda A+1				; 2
        sta_stack_1x(i+3) and									// sta :STACKORIGIN+STACKWIDTH,x	; 3
        lda_val(i+4) and									// lda A+2				; 4
        sta_stack_2x(i+5) and									// sta :STACKORIGIN+STACKWIDTH*2,x	; 5
        lda_val(i+6) then									// lda A+3				; 6
//        sta_stack_3x(i+7) and									// sta :STACKORIGIN+STACKWIDTH*3,x	; 7
//	(listing[i+8] = #9'jsr @expandToREAL') then						// jsr @expandToREAL			; 8
      begin
       listing_tmp[0] := #9'mva ' + GetSTRING(i+4) + ' :STACKORIGIN+STACKWIDTH*3,x';
       listing_tmp[1] := #9'mva ' + GetSTRING(i+2) + ' :STACKORIGIN+STACKWIDTH*2,x';
       listing_tmp[2] := #9'mva ' + GetSTRING(i) + ' :STACKORIGIN+STACKWIDTH,x';
       listing_tmp[3] := #9'mva #$00 :STACKORIGIN,x';

       listing[i]  := listing_tmp[3];
       listing[i+1]:= listing_tmp[2];
       listing[i+2]:= listing_tmp[1];
       listing[i+3]:= listing_tmp[0];
       listing[i+4]:= '';
       listing[i+5]:= '';
       listing[i+6]:= '';
       listing[i+7]:= '';
       listing[i+8]:= '';

       exit(false);
      end;


     if (listing[i+4] = #9'jsr @expandToREAL') and						// jsr @expandToREAL			; 4

        mva(i) and										// mva .. :STACKORIGIN,x		; 0
        mva(i+1) and										// mva .. :STACKORIGIN+STACKWIDTH,x	; 1
	mva(i+2) and										// mva .. :STACKORIGIN+STACKWIDTH*2,x	; 2
	mva(i+3) then										// mva .. :STACKORIGIN+STACKWIDTH*3,x	; 3
//	(listing[i+4] = #9'jsr @expandToREAL') then						// jsr @expandToREAL			; 4
     if stack_0x(i) and
        stack_1x(i+1) and
        stack_2x(i+2) and
        stack_3x(i+3) then
      begin
       listing_tmp[0] := #9'mva ' + GetSTRING(i+2) + ' :STACKORIGIN+STACKWIDTH*3,x';
       listing_tmp[1] := #9'mva ' + GetSTRING(i+1) + ' :STACKORIGIN+STACKWIDTH*2,x';
       listing_tmp[2] := #9'mva ' + GetSTRING(i) + ' :STACKORIGIN+STACKWIDTH,x';
       listing_tmp[3] := #9'mva #$00 :STACKORIGIN,x';

       listing[i]  := listing_tmp[3];
       listing[i+1]:= listing_tmp[2];
       listing[i+2]:= listing_tmp[1];
       listing[i+3]:= listing_tmp[0];
       listing[i+4]:= '';

       exit(false);
      end;


     if (listing[i+9] = #9'jsr @expandToREAL1') and						// jsr @expandToREAL1			; 9

        mva(i) and										// mva .. :STACKORIGIN,x		; 0
        mva(i+1) and										// mva .. :STACKORIGIN+STACKWIDTH,x	; 1
	mva(i+2) and										// mva .. :STACKORIGIN+STACKWIDTH*2,x	; 2
	mva(i+3) and										// mva .. :STACKORIGIN+STACKWIDTH*3,x	; 3
	inx(i+4) and										// inx					; 4
        mva(i+5) and										// mva .. :STACKORIGIN,x		; 5
        mva(i+6) and										// mva .. :STACKORIGIN+STACKWIDTH,x	; 6
	mva(i+7) and										// mva .. :STACKORIGIN+STACKWIDTH*2,x	; 7
	mva(i+8) then										// mva .. :STACKORIGIN+STACKWIDTH*3,x	; 8
//	(listing[i+9] = #9'jsr @expandToREAL1') then						// jsr @expandToREAL1			; 9
     if stack_0x(i) and
        stack_1x(i+1) and
        stack_2x(i+2) and
        stack_3x(i+3) and
        stack_0x(i+5) and
        stack_1x(i+6) and
        stack_2x(i+7) and
        stack_3x(i+8) then
      begin
       listing_tmp[0] := #9'mva ' + GetSTRING(i+2) + ' :STACKORIGIN+STACKWIDTH*3,x';
       listing_tmp[1] := #9'mva ' + GetSTRING(i+1) + ' :STACKORIGIN+STACKWIDTH*2,x';
       listing_tmp[2] := #9'mva ' + GetSTRING(i) + ' :STACKORIGIN+STACKWIDTH,x';
       listing_tmp[3] := #9'mva #$00 :STACKORIGIN,x';

       listing[i]  := listing_tmp[3];
       listing[i+1]:= listing_tmp[2];
       listing[i+2]:= listing_tmp[1];
       listing[i+3]:= listing_tmp[0];

       listing[i+9]:= '';

       exit(false);
      end;


     if (listing[i+8] = #9'jsr @expandToREAL1') and						// jsr @expandToREAL1			; 8

        mva(i) and										// mva .. :STACKORIGIN-1,x		; 0
        mva(i+1) and										// mva .. :STACKORIGIN-1+STACKWIDTH,x	; 1
	mva(i+2) and										// mva .. :STACKORIGIN-1+STACKWIDTH*2,x	; 2
	mva(i+3) and										// mva .. :STACKORIGIN-1+STACKWIDTH*3,x	; 3
        mva(i+4) and										// mva .. :STACKORIGIN,x		; 4
        mva(i+5) and										// mva .. :STACKORIGIN+STACKWIDTH,x	; 5
	mva(i+6) and										// mva .. :STACKORIGIN+STACKWIDTH*2,x	; 6
	mva(i+7) then										// mva .. :STACKORIGIN+STACKWIDTH*3,x	; 7
//	(listing[i+8] = #9'jsr @expandToREAL1') then						// jsr @expandToREAL1			; 8
     if stack_prev_0x(i) and
        stack_prev_1x(i+1) and
        stack_prev_2x(i+2) and
        stack_prev_3x(i+3) and
        stack_0x(i+4) and
        stack_1x(i+5) and
        stack_2x(i+6) and
        stack_3x(i+7) then
      begin
       listing_tmp[0] := #9'mva ' + GetSTRING(i+2) + ' :STACKORIGIN-1+STACKWIDTH*3,x';
       listing_tmp[1] := #9'mva ' + GetSTRING(i+1) + ' :STACKORIGIN-1+STACKWIDTH*2,x';
       listing_tmp[2] := #9'mva ' + GetSTRING(i) + ' :STACKORIGIN-1+STACKWIDTH,x';
       listing_tmp[3] := #9'mva #$00 :STACKORIGIN-1,x';

       listing[i]  := listing_tmp[3];
       listing[i+1]:= listing_tmp[2];
       listing[i+2]:= listing_tmp[1];
       listing[i+3]:= listing_tmp[0];

       listing[i+8]:= '';

       exit(false);
      end;


     if (listing[i+13] = #9'jsr @expandToREAL1') and						// jsr @expandToREAL1			; 13

        sta_stack_3x(i+7) and									// sta :STACKORIGIN+STACKWIDTH*3,x	; 7

        lda_val(i) and										// lda A				; 0
        sta_stack_0x(i+1) and									// sta :STACKORIGIN,x			; 1
        lda_val(i+2) and									// lda A+1				; 2
        sta_stack_1x(i+3) and									// sta :STACKORIGIN+STACKWIDTH,x	; 3
        lda_val(i+4) and									// lda A+2				; 4
        sta_stack_2x(i+5) and									// sta :STACKORIGIN+STACKWIDTH*2,x	; 5
        lda_val(i+6) and									// lda A+3				; 6
//        sta_stack_3x(i+7) and									// sta :STACKORIGIN+STACKWIDTH*3,x	; 7
        inx(i+8) and										// inx					; 8
        mva(i+9) and										// mva .. :STACKORIGIN,x		; 9
        mva(i+10) and										// mva .. :STACKORIGIN+STACKWIDTH,x	; 10
	mva(i+11) and										// mva .. :STACKORIGIN+STACKWIDTH*2,x	; 11
	mva(i+12) then										// mva .. :STACKORIGIN+STACKWIDTH*3,x	; 12
//	(listing[i+13] = #9'jsr @expandToREAL1') then						// jsr @expandToREAL1			; 13
     if stack_0x(i+9) and
        stack_1x(i+10) and
        stack_2x(i+11) and
        stack_3x(i+12) then
      begin
       listing_tmp[0] := #9'mva ' + GetSTRING(i+4) + ' :STACKORIGIN+STACKWIDTH*3,x';
       listing_tmp[1] := #9'mva ' + GetSTRING(i+2) + ' :STACKORIGIN+STACKWIDTH*2,x';
       listing_tmp[2] := #9'mva ' + GetSTRING(i) + ' :STACKORIGIN+STACKWIDTH,x';
       listing_tmp[3] := #9'mva #$00 :STACKORIGIN,x';

       listing[i]  := listing_tmp[3];
       listing[i+1]:= listing_tmp[2];
       listing[i+2]:= listing_tmp[1];
       listing[i+3]:= listing_tmp[0];

       listing[i+4]:= '';
       listing[i+5]:= '';
       listing[i+6]:= '';
       listing[i+7]:= '';

       listing[i+13]:= '';

       exit(false);
      end;


// -----------------------------------------------------------------------------


     if (listing[i+10] = #9'jsr imulBYTE') and							// jsr imulBYTE				; 10

	dex(i+15) and										// dex					; 15

        lda_val(i+11) and									// lda					; 11
        sta_stack_prev_0x(i+12) and								// sta :STACKORIGIN-1,x			; 12
        lda_val(i+13) and									// lda					; 13
        sta_stack_prev_1x(i+14) then								// sta :STACKORIGIN-1+STACKWIDTH,x	; 14
//	dex(i+15) then										// dex					; 15
      begin
       listing[i+15] := #9'sta :STACKORIGIN+STACKWIDTH,x';
       listing[i+14] := listing[i+13];
       listing[i+13] := #9'sta :STACKORIGIN,x';
       listing[i+12] := listing[i+11];
       listing[i+11] := #9'dex';

       exit(false);
      end;


     if (listing[i+4] = #9'jsr imulBYTE') and							// jsr imulBYTE				; 4

        inx(i+2) and										// inx					; 2

        mva(i) and										// mva .. :STACKORIGIN,x		; 0
        mva(i+1) and										// mva .. :STACKORIGIN+STACKWIDTH,x	; 1
//        inx(i+2) and										// inx					; 2
	mva(i+3) then										// mva .. :STACKORIGIN,x		; 3
//	(listing[i+4] = #9'jsr imulBYTE') then							// jsr imulBYTE				; 4
     if stack_0x(i) and
        stack_1x(i+1) and
        stack_0x(i+3) then
      begin
       listing[i+1] := '';

       exit(false);
      end;


// -----------------------------------------------------------------------------


     if (listing[i+3] = #9'jsr imulBYTE') and							// jsr imulBYTE				; 3

	dex(i+4) and										// dex					; 4

        inx(i+1) and										// inx					; 1

        mva(i) and										// mva .. :STACKORIGIN,x		; 0
//        inx(i+1) and										// inx					; 1
	mva(i+2) then										// mva .. :STACKORIGIN,x		; 2
//	(listing[i+3] = #9'jsr imulBYTE') and							// jsr imulBYTE				; 3
//	dex(i+4) then										// dex					; 4
     if stack_0x(i) and
        stack_0x(i+2) then
      begin
       Expand(i+3, 4);

       listing[i]   := #9'lda ' + GetString(i);
       listing[i+1] := #9'sta :ecx';
       listing[i+2] := #9'lda ' + GetString(i+2);
       listing[i+3] := #9'sta :eax';

       MUL8(i+4);

       exit(false);
      end;


     if (listing[i+5] = #9'jsr imulWORD') and							// jsr imulWORD				; 5

	dex(i+6) and										// dex					; 6

        inx(i+2) and										// inx					; 2

        mva(i) and										// mva .. :STACKORIGIN,x		; 0
        mva(i+1) and										// mva .. :STACKORIGIN+STACKWIDTH,x	; 1
//        inx(i+2) and										// inx					; 2
	mva(i+3) and										// mva .. :STACKORIGIN,x		; 3
        mva(i+4) then										// mva .. :STACKORIGIN+STACKWIDTH,x	; 4
//	(listing[i+5] = #9'jsr imulWORD') and							// jsr imulWORD				; 5
//	dex(i+6) then										// dex					; 6
     if stack_0x(i) and
        stack_1x(i+1) and
	stack_0x(i+3) and
	stack_1x(i+4) then
      begin
       Expand(i+5, 6);

       listing_tmp[0] := #9'lda ' + GetString(i);
       listing_tmp[1] := #9'sta :ecx';
       listing_tmp[2] := #9'lda ' + GetString(i+1);
       listing_tmp[3] := #9'sta :ecx+1';
       listing_tmp[4] := #9'lda ' + GetString(i+3);
       listing_tmp[5] := #9'sta :eax';
       listing_tmp[6] := #9'lda ' + GetString(i+4);
       listing_tmp[7] := #9'sta :eax+1';

       listing[i]   := listing_tmp[0];
       listing[i+1] := listing_tmp[1];
       listing[i+2] := listing_tmp[2];
       listing[i+3] := listing_tmp[3];
       listing[i+4] := listing_tmp[4];
       listing[i+5] := listing_tmp[5];
       listing[i+6] := listing_tmp[6];
       listing[i+7] := listing_tmp[7];

       MUL16(i+8);

       exit(false);
      end;


     if (listing[i+8] = #9'jsr imulWORD') and							// jsr imulWORD				; 8

	dex(i+9) and										// dex					; 9

        lda_val(i) and										// lda					; 0
        add_sub_val(i+1) and									// add|sub				; 1
	sta_stack_prev_0x(i+2) and								// sta :STACKORIGIN-1,x			; 2
        lda_val(i+3) and									// lda					; 3
        adc_sbc_val(i+4) and									// adc|sbc				; 4
	sta_stack_prev_1x(i+5) and								// sta :STACKORIGIN-1+STACKWIDTH,x	; 5
	mva(i+6) and										// mva .. :STACKORIGIN,x		; 6
        mva(i+7) then										// mva .. :STACKORIGIN+STACKWIDTH,x	; 7
//	(listing[i+8] = #9'jsr imulWORD') and							// jsr imulWORD				; 8
//	dex(i+9) then										// dex					; 9
     if stack_0x(i+6) and
        stack_1x(i+7) then
      begin
       Expand(i+8, 6);

       listing_tmp[0] := listing[i];
       listing_tmp[1] := listing[i+1];
       listing_tmp[2] := #9'sta :ecx';
       listing_tmp[3] := listing[i+3];
       listing_tmp[4] := listing[i+4];
       listing_tmp[5] := #9'sta :ecx+1';
       listing_tmp[6] := #9'lda ' + GetString(i+6);
       listing_tmp[7] := #9'sta :eax';
       listing_tmp[8] := #9'lda ' + GetString(i+7);
       listing_tmp[9] := #9'sta :eax+1';

       listing[i]   := #9'dex';
       listing[i+1] := listing_tmp[0];
       listing[i+2] := listing_tmp[1];
       listing[i+3] := listing_tmp[2];
       listing[i+4] := listing_tmp[3];
       listing[i+5] := listing_tmp[4];
       listing[i+6] := listing_tmp[5];
       listing[i+7] := listing_tmp[6];
       listing[i+8] := listing_tmp[7];
       listing[i+9] := listing_tmp[8];
       listing[i+10]:= listing_tmp[9];

       MUL16(i+11);

       exit(false);
      end;


end;		// function
