
function opt_STA_0(i: integer): Boolean;
begin

    Result := true;

// -----------------------------------------------------------------------------
// ===				      STA #$00.
// -----------------------------------------------------------------------------


    if (i = l - 1) and										// "samotna" instrukcja na koncu bloku
       (sta_stack(i) or sty_stack(i) or lda_a(i) or ldy(i) or and_ora_eor(i) or {iny(i) or}	// !!! 'iny' moze poprzedzac 'scc'
        lsr_stack(i) or asl_stack(i) or ror_stack(i) or rol_stack(i) or
        lsr_a(i) or asl_a(i) or ror_a(i) or rol_a(i) or adc_sbc(i)) then
      begin
  	listing[i] := '';

  	exit(false);
      end;


    if (i = l - 2) and
       sta_stack(i) and										// sta :STACKORIGIN		; 0
       SKIP(i+1) then										// SKIP				; 1
      begin
  	listing[i] := '';

  	exit(false);
      end;


    if (i = l - 2) and										// "samotna" instrukcja na koncu bloku
       jmp_l(i+1) and										// jmp l_
       (sta_stack(i) or sty_stack(i) or lda_a(i) or ldy(i) or and_ora_eor(i) or iny(i) or
        lsr_stack(i) or asl_stack(i) or ror_stack(i) or rol_stack(i) or
        lsr_a(i) or asl_a(i) or ror_a(i) or rol_a(i) or adc_sbc(i)) then
      begin
  	listing[i] := '';

  	exit(false);
      end;


    if (i = l - 2) and
       sta_im_0(i) and										// sta #$00			; 0
       iny(i+1) then										// iny				; 1
      begin
  	listing[i]   := '';
  	listing[i+1] := '';

  	exit(false);
      end;


    if (i = l - 2) and
       (lda_a(i) or sta_a(i)) and								// lda|sta			; 0
       iny(i+1) then										// iny				; 1
      begin
  	listing[i+1] := '';

  	exit(false);
      end;


    if (i = l - 3) and										// "samotna" instrukcja na koncu bloku
       (lda_val(i+1) or tya(i+1)) and
       sta_a(i+2) and

       (lda_a(i) or and_ora_eor(i) or
        lsr_stack(i) or asl_stack(i) or ror_stack(i) or rol_stack(i) or
        lsr_a(i) or asl_a(i) or ror_a(i) or rol_a(i)) then
      begin
  	listing[i] := '';

  	exit(false);
      end;


    if (i = l - 3) and
       sta_stack(i) and										// sta :STACKORIGIN		; 0
       (jeq(i+1) or jne(i+1)) and								// jeq|jne			; 1
       (lab_l(i+2) or lab_b(i+2)) then								//l_|b_				; 2
      begin
  	listing[i] := '';

  	exit(false);
      end;


    if (i = l - 3) and
       iny(i) and										// iny				; 0
       and_ora_eor(i+1) and (iy(i+1) = false) and						// and|ora|eor			; 1
       sta_a(i+2) and (iy(i+2) = false) then							// sta				; 2
      begin
  	listing[i] := '';

  	exit(false);
      end;


    if (i = l - 3) and
       (lda_a(i) or sta_a(i)) and								// lda|sta			; 0
       iny(i+1) and										// iny				; 1
       sta_a(i+2) and (iy(i+2) = false) then							// sta				; 2
      begin
  	listing[i+1] := '';

  	exit(false);
      end;


    if (i = l - 4) and										// "samotna" instrukcja na koncu bloku
       lda_val(i+1) and
       sta_a(i+2) and
       sta_a(i+3) and

       (lda_a(i) or and_ora_eor(i) or
        lsr_stack(i) or asl_stack(i) or ror_stack(i) or rol_stack(i) or
        lsr_a(i) or asl_a(i) or ror_a(i) or rol_a(i)) then
      begin
  	listing[i] := '';

  	exit(false);
      end;


    if (i = l - 4) and
       lda_stack(i) and										// lda :STACKORIGIN		; 0
       sta_stack(i+1) and									// sta :STACKORIGIN		; 1
       (lda_val(i+2) or tya(i+2)) and								// lda|tya			; 2
       sta_a(i+3) then										// sta				; 3
      begin
  	listing[i]   := '';
  	listing[i+1] := '';

  	exit(false);
      end;


    if (i = l - 4) and
       iny(i) and										// iny				; 0
       lda_a(i+1) and (iy(i+1) = false) and							// lda				; 1
       and_ora_eor(i+2) and (iy(i+2) = false) and						// and|ora|eor			; 2
       sta_a(i+3) and (iy(i+3) = false) then							// sta				; 3
      begin
  	listing[i]   := '';

  	exit(false);
      end;


    if (i = l - 4) and
       sta_stack(i) and										// sta :STACKORIGIN		; 0
       cmp_val(i+1) and										// cmp				; 1
       SKIP(i+2) and										// SKIP				; 2
       lab_l(i+3) then										//l_
      begin
  	listing[i] := '';

  	exit(false);
      end;


// -----------------------------------------------------------------------------


    if jsr_im_0(i+2) and									// jsr #$00			; 2

       lda_val(i) and										// lda				; 0
       and_im(i+1) and										// and #			; 1
//       jsr_im_0(i+2) and									// jsr #$00			; 2
       lda_im_0(i+3) and									// lda #$00			; 3
       sta_stack(i+4) and									// sta :STACKORIGIN		; 4
       (listing[i+5] = #9'lda @BYTE.MOD.RESULT') then						// lda @BYTE.MOD.RESULT		; 5
      begin
  	listing[i+2] := listing[i+4];
  	listing[i+3] := '';
  	listing[i+4] := listing[i];
  	listing[i+5] := listing[i+1];

  	listing[i]   := '';
  	listing[i+1] := #9'lda #$00';

  	exit(false);
      end;


    if jsr_im_0(i) and										// jsr #$00			; 0
       (listing[i+1] = #9'lda @BYTE.MOD.RESULT') then						// lda @BYTE.MOD.RESULT		; 1
      begin
  	listing[i]   := '';
  	listing[i+1] := '';

  	exit(false);
      end;


    if jsr_im_0(i) and										// jsr #$00			; 0
       (listing[i+1] = #9'ldy @BYTE.MOD.RESULT') then						// ldy @BYTE.MOD.RESULT		; 1
      begin
  	listing[i]   := #9'tay';
  	listing[i+1] := '';

  	exit(false);
      end;


// -----------------------------------------------------------------------------


    if (listing[i] = #9'sta @PARAM?.@NIL') then							// sta @PARAM?.@NIL		; 0
      begin
	listing[i] := #9'sta #$00';

	exit(false);
      end;


    if (i = 0) and sta_im_0(i) then begin							// sta #$00			; 0
       listing[i] := '';
       exit(false);
     end;


    if scc(i) and										// scc				; 0
       inc_im_0(i+1) then									// inc #$00			; 1
     begin
	listing[i]   := '';
	listing[i+1] := '';
	exit(false);
     end;


    if scs(i) and										// scs				; 0
       dec_im_0(i+1) then									// dec #$00			; 1
     begin
	listing[i]   := '';
	listing[i+1] := '';
	exit(false);
     end;


    if (i > 0) and (add_sub(i-1) = false) and (adc_sbc(i-1) = false) and			//~add|sub|adc|sbc		; -1
       sta_im_0(i) and										// sta #$00			; 0
       (asl(i+1) or lsr(i+1)) then								// asl|lsr			; 1
     begin
	listing[i] := '';

	exit(false);
     end;


// -----------------------------------------------------------------------------


    if sty_im_0(i+1) and									// sty #$00			; 1
       lab_a(i) then										//@				; 0
      begin
       listing[i+1] := '';

       exit(false);
      end;


    if sty_im_0(i+1) and									// sty #$00			; 1
       (iny(i) = false) and (dey(i) = false) and						//~iny|dey			; 0

       (lda(i+2) or sta(i+2)) then								// lda|sta			; 2
      begin
       listing[i+1] := '';

       exit(false);
      end;


    if sty_im_0(i+1) and									// sty #$00			; 1
       sty_stack(i) then									// sty :STACKORIGIN		; 0
     begin
       listing[i+1] := '';
       exit(false);
     end;


    if ldy(i+1) and										// ldy				; 1
       sty_im_0(i) then										// sty #$00			; 0
     begin
       listing[i] := '';
       exit(false);
     end;


    if sty_im_0(i+1) and									// sty #$00			; 1
       tay(i) and										// tay				; 0

       lda_adr(i+2) then									// lda adr.			; 2
     begin
       listing[i+1] := '';
       exit(false);
     end;


    if sty_im_0(i+1) and									// sty #$00			; 1
       tay(i) and										// tay				; 0

       mva(i+2) then										// mva				; 2
     begin
       listing[i+1] := #9'lda ' + GetSTRING(i+2);
       listing[i+2] := #9'sta ' + GetSTRINGLast(i+2);
       exit(false);
     end;


// -----------------------------------------------------------------------------


    if sta_im_0(i+4) and									// sta #$00			; 4

       lda_a(i) and										// lda				; 0
       bpl_a(i+1) and										// bpl @+			; 1
       lda_a(i+2) and										// lda  			; 2
       sub(i+3) and										// sub 				; 3
//       sta_im_0(i+4) and									// sta #$00			; 4
       lab_a(i+5) then										//@				; 5
     begin
        listing[i]   := '';
        listing[i+1] := '';
        listing[i+2] := '';
        listing[i+3] := '';
        listing[i+4] := '';
        listing[i+5] := '';

	exit(false);
     end;


// -----------------------------------------------------------------------------


     if sta_im_0(i+3) and									// sta #$00			; 3

        sta_stack(i) and									// sta :STACKORIGIN		; 0
	asl_stack(i+1) and									// asl :STACKORIGIN		; 1
	asl_stack(i+2) then									// asl :STACKORIGIN		; 2
//        sta_im_0(i+3) then									// sta #$00			; 3
      if argMatch(i, i+1) and
	 argMatch(i+1, i+2) then
       begin
	listing[i+2] := listing[i];
	listing[i]   := #9'asl @';
	listing[i+1] := #9'asl @';
	listing[i+3] := '';

	exit(false);
       end;


// -----------------------------------------------------------------------------


    if sta_im_0(i+2) and									// sta #$00			; 2

       lda_im_0(i) and										// lda #$00			; 0
       adc_sbc_im_0(i+1) then									// adc|sbc #$00			; 1
//       sta_im_0(i+2) then									// sta #$00			; 2
     begin
       listing[i]   := '';
       listing[i+1] := '';
       listing[i+2] := '';

       if lda_im_0(i+3) and						/// lda #$00			; 3
          adc_sbc_im_0(i+4) and						/// adc|sbc #$00		; 4
          sta_im_0(i+5) then						/// sta #$00			; 5
	begin
         listing[i+3] := '';
         listing[i+4] := '';
         listing[i+5] := '';

         if lda_im_0(i+6) and						/// lda #$00			; 6
            adc_sbc_im_0(i+7) and					/// adc|sbc #$00		; 7
            sta_im_0(i+8) then						/// sta #$00			; 8
	  begin
           listing[i+6] := '';
           listing[i+7] := '';
           listing[i+8] := '';
          end;

	end;

	exit(false);
     end;


    if sta_im_0(i+2) and									// sta #$00			; 2

       sta_stack(i) and										// sta :STACKORIGIN		; 0
       asl_stack(i+1) then									// asl :STACKORIGIN		; 1
//       sta_im_0(i+2) then									// sta #$00			; 2
      if argMatch(i, i+1) then
       begin
	listing[i+1] := listing[i];
	listing[i]   := #9'asl @';
	listing[i+2] := '';

	exit(false);
       end;


    if sta_im_0(i+2) and									// sta #$00			; 2

       (ldy(i) or iny(i)) and									// ldy|iny			; 0
       lda_bp2_y(i+1) and									// lda (:bp2),y			; 1
//       sta_im_0(i+2) and									// sta #$00			; 2
       iny(i+3) and										// iny				; 3
       lda_bp2_y(i+4) then									// lda (:bp2),y			; 4
     begin
	listing[i+1] := '';
	listing[i+2] := '';

	exit(false);
     end;


    if sta_im_0(i+2) and									// sta #$00			; 2

      (lda_a(i) or tya(i) or sty(i)) and							// lda|tya|sty			; 0
       add_sub(i+1) and										// add				; 1
//       sta_im_0(i+2) and									// sta #$00			; 2
       lda_a(i+3) and 										// lda				; 3
       adc_sbc(i+4) then									// adc				; 4
     begin
	listing[i+2] := '';

	exit(false);
     end;


    if sta_im_0(i+2) and									// sta #$00			; 2

       (lda_a(i) or tya(i)) and									// lda|tya			; 0
       adc_sbc(i+1) and										// adc|sbc			; 1
//       sta_im_0(i+2) and									// sta #$00			; 2
       (ldy(i+3) = false) and 									//~ldy				; 3
       (adc_sbc(i+4) = false) then								//~adc|sbc			; 4
     begin
	listing[i+2] := '';

	if lsr_stack(i+3) or asl_stack(i+3) then begin
	 listing[i]   := '';
	 listing[i+1] := '';
	end else
	if (i > 0) and sta_im_0(i-1) then begin
	 listing[i]   := '';
	 listing[i+1] := '';
	end;

	exit(false);
     end;


// -----------------------------------------------------------------------------


    if sta_im_0(i+1) and									// sta #$00			; 1
       lda_a(i) then										// lda				; 0
     begin
       listing[i+1] := '';
       exit(false);
     end;


    if sta_im_0(i+1) and									// sta #$00			; 1
       sta_stack(i) then									// sta :STACKORIGIN		; 0
     begin
       listing[i+1] := '';
       exit(false);
     end;


    if sta_im_0(i+1) and									// sta #$00			; 1
       add_sub(i) and										// add|sub			; 0

       (ldy(i+2) = false) and									//~ldy				; 2
       (adc_sbc(i+3) = false) then								//~adc|sbc			; 3
     begin
	listing[i+1] := '';
	exit(false);
     end;


    if sta_im_0(i+1) and									// sta #$00			; 1
       (add_sub(i) = false) and (adc_sbc(i) = false) and					//~add|sub|adc|sbc		; 0

       (lda_a(i+2) or mva(i+2) or mwa(i+2) or and_ora_eor(i+2)) then				// lda|mva|mwa|and|ora|eor	; 2
     begin
	listing[i+1] := '';

	if lda_a(i) and (iy(i) = false) then listing[i] := '';

	exit(false);
     end;


    if sta_im_0(i+1) and									// sta #$00			; 1
       (AND_ORA_EOR(i) or lda_adr(i)) then							// and|ora|eor|lda adr.		; 0
     begin
	listing[i+1] := '';

	exit(false);
     end;


    if sta_im_0(i+1) and									// sta #$00			; 1
       (lsr_a(i) or asl_a(i) or rol_a(i) or ror_a(i)) then					// lsr|asl|rol|ror @		; 0
     begin
	listing[i+1] := '';

	if lda_a(i+2) or							/// lda | ldy | mwy	; 2
	   (ldy(i+2) and lda_a(i+3)) or						///     | lda | lda	; 3
	   (mwy(i+2) and lda_a(i+3)) then listing[i] := '';

	exit(false);
     end;


    if sta_im_0(i+1) and									// sta #$00			; 1
       tya(i) and										// tya				; 0

       SKIP(i+2) then										// SKIP				; 2
     begin
	listing[i+1] := '';

	exit(false);
     end;


// -----------------------------------------------------------------------------


    if sta_im_0(i) and										// sta #$00			; 0
       sta_a(i+1) then										// sta				; 1
     begin
       listing[i] := '';
       exit(false);
     end;


    if sta_im_0(i) and										// sta #$00			; 0
       add_sub(i+1) then									// add|sub			; 1
     begin
	listing[i] := '';

	exit(false);
     end;


    if sta_im_0(i) and										// sta #$00			; 0
       lda_im_0(i+1) and									// lda #$00			; 1
       adc_sbc_im_0(i+2) then									// adc|sbc #$00			; 2
     begin
	listing[i]   := '';
	listing[i+1] := '';
	listing[i+2] := '';

	exit(false);
     end;


    if sta_im_0(i) and										// sta #$00			; 0
       lda_a(i+1) and (lda_im_0(i+1) = false) and						// lda				; 1
       adc_sbc_im_0(i+2) then									// adc|sbc #$00			; 2
     begin
	listing[i] := '';

	exit(false);
     end;


    if sta_im_0(i) and										// sta #$00			; 0
       ldy(i+1) and										// ldy				; 1
       and_ora_eor(i+2) then									// and|ora|eor			; 2
     begin
	listing[i] := '';

	exit(false);
     end;


    if (sta_im_0(i) or lda_a(i)) and								// sta #$00|lda			; 0
       ldy(i+1) and										// ldy 				; 1
       (lda_a(i+2) or mva(i+2) or mwa(i+2) or tya(i+2)) then					// lda|mva|mwa|tya		; 2
     begin
	listing[i] := '';

	if (i>0) and (lda_a(i-1) or adc_sbc(i-1)) then listing[i-1] := '';

	exit(false);
     end;


    if (sta_im_0(i) or lda_a(i)) and								// sta #$00|lda			; 0
       ldy(i+1) and										// ldy				; 1
       sty_bp_1(i+2) and									// sty :bp+1			; 2
       ldy(i+3) and										// ldy				; 3
       lda(i+4) then										// lda				; 4
     begin
	listing[i] := '';

	if (i>0) and (lda_a(i-1) or adc_sbc(i-1)) then listing[i-1] := '';

	exit(false);
     end;


    if (sta_im_0(i) or lda_a(i)) and								// sta #$00|lda			; 0
       mwy(i+1) and										// mwy				; 1
       ldy(i+2) and										// ldy				; 2
       (lda_a(i+3) or mva(i+3) or mwa(i+3)) then						// lda|mva|mwa			; 3
     begin
	listing[i] := '';

	if (i>0) and (lda_a(i-1) or adc_sbc(i-1)) then listing[i-1] := '';

	exit(false);
     end;


    if (sta_im_0(i) or lda_a(i)) and								// sta #$00|lda			; 0
       ldy(i+1) and										// ldy 				; 1
       (iny(i+2) or dey(i+2)) and								// iny|dey			; 2
       (lda_a(i+3) or mva(i+3) or mwa(i+3)) then						// lda|mva|mwa			; 3
     begin
	listing[i] := '';

	if (i>0) and (lda_a(i-1) or adc_sbc(i-1)) then listing[i-1] := '';

	exit(false);
     end;


    if sta_im_0(i) and										// sta #$00			; 0
       ldy(i+1) and										// ldy 				; 1
       LOCAL(i+2) and										// .LOCAL			; 2
       lda_a(i+3) then										// lda				; 3
     begin
	listing[i] := '';
	exit(false);
     end;


    if sta_im_0(i) and										// sta #$00			; 0
       LOCAL(i+1) and										// .LOCAL			; 1
       lda_a(i+2) then										// lda				; 2
     begin
	listing[i] := '';
	exit(false);
     end;


    if sta_im_0(i) and										// sta #$00			; 0
       cmp_im_0(i+1) and									// cmp #$00			; 1
       bne(i+2) then										// bne				; 2
     begin
	listing[i]   := '';
	listing[i+1] := '';
	listing[i+2] := '';
	exit(false);
     end;


    if sta_im_0(i) and										// sta #$00			; 0
       (beq(i+1) or bne(i+1)) and								// beq|bne			; 1
       jmp_l(i+2) then										// jmp				; 2
     begin
	listing[i]   := '';

	exit(false);
     end;


    if lda_a(i) and										// lda :STACKORIGIN+9		; 0
       sta_a(i+1) and argMatch(i, i+1) and							// sta :STACKORIGIN+9		; 1

       (SKIP(i-1) = false) then									//~SKIP				; -1
     begin
       listing[i]  := '';
       listing[i+1]:= '';
       exit(false);
     end;


end;		// function
