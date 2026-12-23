unit Optimize;

// TODO JAC! Use "array of const" for debugger output, incl. callback function for formatting TListing etc.
// See https://forum.lazarus.freepascal.org/index.php?topic=61986.0
{$I Defines.inc}

interface

uses CompilerTypes, FileIO, OptimizeTemporary, Targets;

  // ----------------------------------------------------------------------------

procedure Initialize(const aTarget: TTarget; const anOptimizeTemporary: IOptimizeTemporary; const anOptFile: ITextFile);

procedure StartOptimization(SourceLocation: TSourceLocation);

// Re/Set temporary variables for register optimizations.
procedure ResetOpty;
procedure SetOptyY(const Value: TString);
function GetOptyBP2(): TString;
procedure SetOptyBP2(const Value: TString);

procedure ASM65Internal(const a: String; const comment: String; const optimizeCode: Boolean; const CodeSize: Integer; const IsInterrupt: Boolean);

function IsASM65BufferEmpty: Boolean;

procedure Finalize;

// ----------------------------------------------------------------------------

implementation

uses SysUtils, Assembler, Console, Debugger, OptimizerTypes, StringUtilities, Utilities;

var
  Target: TTarget;
  OptimizeTemporary: IOptimizeTemporary;
  OptFile: ITextFile;

var
  OptimizerStepList: TOptimizerStepList;

var
  OptimizeBuf: TStringArray;

  Optimize: record
    SourceFile: TSourceFile;
    line, oldLine: Integer;
    end;

  optyFOR0, optyFOR1, optyFOR2, optyFOR3: TString;

  optyA, optyY, optyBP2: TString;  // Initialized in ResetOpty

  ShrShlCnt: Integer; // Counter, used only for label generation in Optimize

  {$I 'OptimizeDebug.inc'}

// Reset temporary variables for FOR optimizations.
procedure ResetForTmp;
begin
   optyFOR0 := '';
   optyFOR1 := '';
   optyFOR2 := '';
   optyFOR3 := '';
end;

// ----------------------------------------------------------------------------

procedure SetOptyA(const value: TString);
begin
  optyA := value;
  DebugCall( 'SetOptyA', value);
end;

procedure SetOptyY(const value: TString);
begin
  optyY := value;
  DebugCall( 'SetOptyY', value);
end;

function GetOptyBP2(): TString;
begin
  Result := optyBP2;
end;

procedure SetOptyBP2(const Value: TString);
begin
  optyBP2 := Value;
  DebugCall('SetOptyBP2', Value);
end;

procedure ResetOpty;
begin
  DebugCall('ResetOpty');

  SetOptyA('');
  SetOptyY('');
  SetOptyBP2('');

end;

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------

procedure Initialize(const aTarget: TTarget; const anOptimizeTemporary: IOptimizeTemporary; const anOptFile: ITextFile);
begin
  Target := aTarget;
  OptimizeTemporary := anOptimizeTemporary;
  OptFile := anOptFile;
  OptimizerStepList := TOptimizerStepList.Create;

  SetLength(OptimizeBuf, 1);

  ResetForTmp;
  ResetOpty;

  ShrShlCnt := 0;
end;

procedure StartOptimization(SourceLocation: TSourceLocation);
begin

  optimize.SourceFile := SourceLocation.SourceFile;
  optimize.line := SourceLocation.Line;

end;

function GetSourceFileName: String;
begin
  Result := optimize.SourceFile.Name;
end;

function GetSourceFileLine: Integer;
begin
  Result:=optimize.line;
end;

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------


procedure WriteOut(const a: String);
begin

  // Debugger.debugger.WriteOut(a);

  if (pos(#9'jsr ', a) = 1) or (pos('#asm:', a) = 1) then ResetOpty;

  OptimizeTemporary.WriteOut(a);

end;  //WriteOut


// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------

procedure Finalize;
begin

  FreeAndNil(OptimizerStepList);
  OptimizeTemporary.Finalize;
  OptimizeTemporary := nil;

end;


// ----------------------------------------------------------------------------
// Hash value of a string.
// ----------------------------------------------------------------------------

function ElfHash(const Value: String): Cardinal;
var
  p: Pchar;
  x: Cardinal;
begin

  Result := 0;
  p := PChar(Value);

  while p^ <> #0 do
  begin
    Result := (Result shl 4) + Ord(p^);
    x := Result and $F0000000;
    Result := Result xor (x shr 24) xor x;

    Inc(p);
  end;

end;


procedure OptimizeASM(const CodeSize: Integer; const IsInterrupt: Boolean);
(* -------------------------------------------------------------------------- *)
(* Peephole optimization                                                      *)
(* The optimization was successful if X=0 at the output.                      *)
(* -------------------------------------------------------------------------- *)
type
  TListing_tmp = array [0..63] of String;
  TString0_3_Array = array [0..3] of String;
  TStack = array [0..15] of TString0_3_Array;
var
  inxUse, found: Boolean;
  i, l, k, m, x: Integer;

  elf: Cardinal;

  listing: TListing;
  listing_tmp: TListing_tmp;

  s: TStack;

  a, t, arg0: String;

  // -----------------------------------------------------------------------------

  function ListingToString(const listing: TListing): String;
  var i: TListingIndex;
  begin
    Result:='';
    for i := 0 to l - 1 do Result := Result + listing[i] + '/';
  end;

  function GetBYTE(const i: TListingIndex): Integer;
  begin
    Result := Byte(GetVAL(copy(listing[i], 6, 4)));
  end;

  function GetWORD(const i, j: TListingIndex): Integer;
  begin
    Result := Byte(GetVAL(copy(listing[i], 6, 4))) +
              Byte(GetVAL(copy(listing[j], 6, 4))) shl 8;
  end;

  function GetTRIPLE(const i, j, k: TListingIndex): Integer;
  begin
    Result := Byte(GetVAL(copy(listing[i], 6, 4))) +
              Byte(GetVAL(copy(listing[j], 6, 4))) shl 8 +
	      Byte(GetVAL(copy(listing[k], 6, 4))) shl 16;
  end;

  function GetDWORD(const i, j, k, l: TListingIndex): Int64;
  begin
    Result := Byte(GetVAL(copy(listing[i], 6, 4))) +
              Byte(GetVAL(copy(listing[j], 6, 4))) shl 8 +
	      Byte(GetVAL(copy(listing[k], 6, 4))) shl 16 +
	      Byte(GetVAL(copy(listing[l], 6, 4))) shl 24;
  end;


  {$i include/cmd_listing.inc}


  // !!! kolejny rozkaz po UNUSED_A na pozycji 'i+1' musi koniecznie byc conajmniej 'LDA ' !!!

  function UNUSED_A(const i: TListingIndex): Boolean;
  begin
    Result := lda_im(i) or lda_stack(i) or sta_stack(i) or sty_stack(i) or
      {!!! (pos(#9'lda :eax', listing[i]) = 1) or (pos(#9'sta :eax', listing[i]) = 1) or}
      rol_stack(i) or ror_stack(i) or adc_sbc(i);
  end;


  function onBreak(const i: TListingIndex): Boolean;
  begin
    Result := lab_a(i) or jsr(i) or eif(i);
    // !!! eif !!! koniecznie
  end;


  function argMatch(const i, j: TListingIndex): Boolean;
  begin
    Result := copy(listing[i], 6, 256) = copy(listing[j], 6, 256);
  end;


  procedure WriteInstruction(const i: TListingIndex);
  begin

    if isInterrupt and (bp(i) or stack(i)) then
    begin
      //       WritelnMsg;

      TextColor(LIGHTRED);

      WriteLn(GetSourceFileName + ' (' + IntToStr(GetSourceFileLine) +
        ') Error: Illegal instruction in INTERRUPT block ''' + copy(listing[i], 2, 256) + '''');

      NormVideo;

      // RaiseHaltException(EHaltException.COMPILING_ABORTED);
    end;

    WriteOut(listing[i]);

  end;  //WriteInstruction


  function SKIP(const i: TListingIndex): Boolean;
  begin

    if (i < 0) or (listing[i] = '') then
      Result := False
    else
      Result := jeq(i) or jne(i) or jpl(i) or jmi(i) or jcc(i) or jcs(i) or
	        beq(i) or bne(i) or bpl(i) or bmi(i) or bcc(i) or bcs(i) or
		seq(i) or sne(i) or spl(i) or smi(i) or scc(i) or scs(i);
  end;


  procedure rm_ldy_1(const i: TListingIndex);
  var p: TListingIndex;
  begin
     for p := i-1 downto 0 do
      if ldy_1(p) then begin listing[p] := ''; Break end;
  end;


  function LabelIsUsed(const i: TListingIndex): Boolean;                  // issue #91 fixed

(*

 +#$00Label
 -#$00Label

 *#$02Label
 *#$03Label
 *#$04Label
 *#$08Label
 *#$0ALabel
 *#$10Label

 *+$0ALabel|Label
 *+$10Label|Label

 *+$01Label|Label
 *-$01Label|Label

*)

    procedure LabelTest(const mne: String);
    begin

      case optyY[1] of

        '+', '-':
	Result := (listing[i] = mne + copy(optyY, 6, 256));

        '*':
	if optyY[2] in ['+', '-'] then
	  Result := (listing[i] = mne + copy(optyY,6,pos('|', optyY) - 6)) or
	            (listing[i] = mne + copy(optyY,pos('|', optyY) + 1,256))
        else
          Result := (listing[i] = mne + copy(optyY, 6, 256));

        else
          Result := (listing[i] = mne + optyY);
      end;

    end;

  begin

    Result := False;

    if optyY <> '' then
      if sta_a(i) then LabelTest(#9'sta ')
      else
        if inc_(i) then LabelTest(#9'inc ')
        else
          if dec_(i) then LabelTest(#9'dec ');

  end;  //LabelIsUsed


  function IFDEF_MUL8(const i: TListingIndex): Boolean;
  begin
    Result :=
      //(listing[i+4] = #9'eif') and
      (listing[i+3] = #9'@imulCL') and
      //(listing[i+2] = #9'els') and
      //(listing[i + 1] = #9'@fmulu_8') and
      (listing[i] = #9'.ifdef @fmulinit');
  end;

  function IFDEF_MUL16(const i: TListingIndex): Boolean;
  begin
    Result :=
      //(listing[i+4] = #9'eif') and
      (listing[i+3] = #9'@imulCX') and
      //(listing[i+2] = #9'els') and
      //(listing[i + 1] = #9'@fmulu_16') and
      (listing[i] = #9'.ifdef @fmulinit');
  end;


  function LDA_STA_BP(const i: TListingIndex): Boolean;
  begin
    Result := (lda_bp_y(i) and sta_a(i + 1)) or (lda_a(i) and sta_bp_y(i + 1));
  end;


  // -----------------------------------------------------------------------------


  procedure MUL8(const i: TListingIndex);
  begin
	listing[i]   := #9'.ifdef @fmulinit';
	listing[i+1] := #9'@fmulu_8';
	listing[i+2] := #9'els';
	listing[i+3] := #9'@imulCL';
	listing[i+4] := #9'eif';
  end;

  procedure MUL16(const i: TListingIndex);
  begin
	listing[i]   := #9'.ifdef @fmulinit';
	listing[i+1] := #9'@fmulu_16';
	listing[i+2] := #9'els';
	listing[i+3] := #9'@imulCX';
	listing[i+4] := #9'eif';
  end;


  // -----------------------------------------------------------------------------


  procedure LDA_STA_ADR_0(const i: TListingIndex; q: Integer; op: Char);

    procedure update(const i: TListingIndex);
    begin
      SetLength(listing[i], length(listing[i])-2);

      if q <> 0 then begin

       if listing[i].EndsWith('+1') then begin
        SetLength(listing[i], length(listing[i])-2);
        listing[i] := listing[i] + op + Hex(q, 2) + '+1';
       end else
        listing[i] := listing[i] + op + Hex(q, 2);

      end;

    end;

  begin

    if lda_adr_y(i + 6) then update(i+6);
    if sta_adr_y(i + 7) then update(i+7);

    if (lda_adr(i + 8) = False) and (sta_adr(i + 9) = False) then exit;

    if lda_adr_y(i + 8) then update(i+8);
    if sta_adr_y(i + 9) then update(i+9);

    if (lda_adr(i + 10) = False) and (sta_adr(i + 11) = False) then exit;

    if lda_adr_y(i + 10) then update(i+10);
    if sta_adr_y(i + 11) then update(i+11);

    if (lda_adr(i + 12) = False) and (sta_adr(i + 13) = False) then exit;

    if lda_adr_y(i + 12) then update(i+12);
    if sta_adr_y(i + 13) then update(i+13);

  end;  //LDA_STA_ADR_0


  procedure LDA_STA_ADR(const i: TListingIndex; q: Integer; op: Char); overload;

   procedure update(const i: TListingIndex);
   begin
      SetLength(listing[i], length(listing[i])-2);
      listing[i] := listing[i] + op + Hex(q, 2) + ',y';
   end;

  begin

    if q = 0 then exit;

    if lda_adr_y(i + 6) then update(i+6);
    if sta_adr_y(i + 7) then update(i+7);

    if (lda_adr(i + 8) = False) and (sta_adr(i + 9) = False) then exit;

    if lda_adr_y(i + 8) then update(i+8);
    if sta_adr_y(i + 9) then update(i+9);

    if (lda_adr(i + 10) = False) and (sta_adr(i + 11) = False) then exit;

    if lda_adr_y(i + 10) then update(i+10);
    if sta_adr_y(i + 11) then update(i+11);

    if (lda_adr(i + 12) = False) and (sta_adr(i + 13) = False) then exit;

    if lda_adr_y(i + 12) then update(i+12);
    if sta_adr_y(i + 13) then update(i+13);

  end;  //LDA_STA_ADR


  function LDA_STA_ADR(const i: TListingIndex): Boolean; overload;
  begin

    Result := lda_adr_y(i) or sta_adr_y(i+1);

  end;


  // -----------------------------------------------------------------------------


  procedure Expand(const i, e: TListingIndex);
  var
    k: TListingIndex;
  begin

    for k := l - 1 downto i do
    begin

      listing[k + e] := listing[k];

    end;

    Inc(l, e);

  end;

  // -----------------------------------------------------------------------------

  procedure Rebuild(const context: String);
  var
    k, i: TListingIndex;
   begin

    k := 0;

    for i := 0 to l - 1 do
      if (listing[i] <> '') and (listing[i][1] <> ';') then
      begin

        listing[k] := listing[i];

        if k > 0 then
        begin

          if dex(k) and                              // inx               ; k-1
             inx(k - 1) then                         // dex               ; k
          begin
            listing[k - 1] := '';
            listing[k] := '';
            Dec(k);
            continue;
          end;


          if inx(k) and                              // dex               ; k-1
             dex(k - 1) then                         // inx               ; k
          begin
            listing[k - 1] := '';
            listing[k] := '';
            Dec(k);
            continue;
          end;


          if lda_stack(k) and                        // sta :STACKORIGIN  ; k-1
             sta_stack(k - 1) and                    // lda :STACKORIGIN  ; k
             sta_a(i + 1) then                       // sta               ; i+1
            if argMatch(k, k - 1) then
            begin
              listing[k - 1] := '';
              listing[k] := '';
              Dec(k);
              continue;
            end;


          if sta_stack(k) and                        // lda :STACKORIGIN  ; k-1
             lda_stack(k - 1) and                    // sta :STACKORIGIN  ; k
             lda_a(i + 1) then                       // lda               ; i+1
            if argMatch(k, k - 1) then
            begin
              listing[k - 1] := '';
              listing[k] := '';
              Dec(k);
              continue;
            end;


          if sta_stack(k) and                        // lda #             ; k-1
             lda_im(k - 1) and                       // sta :STACKORIGIN  ; k
             lda_val(i + 1) and                      // lda               ; i+1    ~:STACKORIGIN
             sta_stack(i + 2) then                   // sta :STACKORIGIN  ; i+2
            if listing[k] = listing[i + 2] then
            begin
              listing[k - 1] := '';
              listing[k] := '';
              Dec(k);
              continue;
            end;


          if lda_a(k) and                            // lda               ; k-1
             lda_a(k - 1) and                        // lda               ; k
             sta_a(i + 1) then                       // sta               ; i+1
          begin
            listing[k - 1] := listing[k];
            listing[k] := '';
            continue;
          end;


          if iny(k) and                             // lda                ; k-1
             lda_a(k - 1) and                       // iny                ; k
             lda_a(i + 1) then                      // lda                ; i+1
          begin
            listing[k - 1] := #9'iny';
            listing[k] := '';
            continue;
          end;


          if sta_im_0(k) and                        // sta :STACKORIGIN   ; k-1
             sta_stack(k - 1) then                  // sta #$00           ; k
          begin
            listing[k] := '';
            continue;
          end;


          if sta_im_0(k) and                        // lda|rol @|asl @    ; k-1
             (lda_a(k - 1) or                       // sta #$00           ; k
	      rol_a(k - 1) or asl_a(k - 1)) then
          begin


            if lda_a(i + 1) then                 /// lda       ; i+1
            begin
              listing[k - 1] := '';
              listing[k] := '';
              Dec(k);
              continue;
            end;


            if (ldy(i + 1) or                    /// ldy       ; i+1
	        mwy(i + 1) or                    /// mwy
		iny(i + 1)) and                  /// iny
               lda_a(i + 2) then                 /// lda       ; i+2
            begin
              listing[k - 1] := '';
              listing[k] := '';
              Dec(k);
              continue;
            end;


            if sta_im_0(i + 1) and               /// sta #$00  ; i+1
               sta_im_0(i + 2) and               /// sta #$00  ; i+2
               sta_im_0(i + 3) and               /// sta #$00  ; i+3
               lda_a(i + 4) then                 /// lda       ; i+4
            begin
              listing[k - 1] := '';
              listing[k] := '';

              listing[i + 1] := '';
              listing[i + 2] := '';
              listing[i + 3] := '';
              Dec(k);
              continue;
            end;


            if sta_im_0(i + 1) and               /// sta #$00  ; i+1
               sta_im_0(i + 2) and               /// sta #$00  ; i+2
               lda_a(i + 3) then                 /// lda       ; i+3
            begin
              listing[k - 1] := '';
              listing[k] := '';

              listing[i + 1] := '';
              listing[i + 2] := '';
              Dec(k);
              continue;
            end;


            if sta_im_0(i + 1) and               /// sta #$00  ; i+1
               lda_a(i + 2) then                 /// lda       ; i+2
            begin
              listing[k - 1] := '';
              listing[k] := '';

              listing[i + 1] := '';
              Dec(k);
              continue;
            end;


          end;

        end;  // if k > 0

        Inc(k);
      end;

    listing[k    ] := '';
    listing[k + 1] := '';
    listing[k + 2] := '';
    listing[k + 3] := '';

    // newListing := ListingToString(listing);
    // DebugCall(Format('Rebuild(%s)', [context]), Format('Changing l from %d to %d: oldListing=%s / newListing=%s', [l, k, oldListing, newListing]));
    l := k;

   end;  //Rebuild

  // -----------------------------------------------------------------------------

  function GetString(const a: String): String; overload;
  var
    i: Integer;
  begin

    Result := '';
    i := 6;

    if a <> '' then
      while (i <= length(a)) and not (a[i] in [' ', #9]) do
      begin
        Result := Result + a[i];
        Inc(i);
      end;

  end;


  function GetString(const j: TListingIndex): String; overload;
  var
    i: Integer;
    a: String;
  begin

    Result := '';
    i := 6;

    a := listing[j];

    if a <> '' then
      while (i <= length(a)) and not (a[i] in [' ', #9]) do
      begin
        Result := Result + a[i];
        Inc(i);
      end;

  end;


  function GetStringLast(const j: TListingIndex): String; overload;
  var
    i: Integer;
    a: String;
  begin

    Result := '';

    a := listing[j];

    if a <> '' then
    begin
      i := length(a);

      while not (a[i] in [' ', #9]) and (i > 0) do Dec(i);

      Result := copy(a, i + 1, 256);
    end;

  end;  //GetStringLast

// -----------------------------------------------------------------------------

  function GetARG(const n: Byte; const x: Shortint; const reset: Boolean = True): String; overload;
  var
    i: Integer;
    a: String;
  begin

    Result := '';

    if x < 0 then exit;

    a := s[x][n];

    if (a = '') then
    begin

      Result := IntToStr(Shortint(x + 8));

      case n of
        0: Result := ':STACKORIGIN+' + Result;
        1: Result := ':STACKORIGIN+STACKWIDTH+' + Result;
        2: Result := ':STACKORIGIN+STACKWIDTH*2+' + Result;
        3: Result := ':STACKORIGIN+STACKWIDTH*3+' + Result;
      end;

    end
    else
    begin

      i := 6;

      while a[i] in [' ', #9] do Inc(i);

      while (i <= length(a)) and not (a[i] in [' ', #9]) do
      begin
        Result := Result + a[i];
        Inc(i);
      end;

      if reset then s[x][n] := '';

    end;

  end;	//GetARG

// -----------------------------------------------------------------------------

  function GetARG(const i: TListingIndex): String; overload;
  begin

    Result := copy(listing[i], 6, 256)

  end;

// -----------------------------------------------------------------------------

  function GetCMD(const i: TListingIndex): String;
  begin

    Result := copy(listing[i], 1, 5)

  end;

// -----------------------------------------------------------------------------

  function RemoveUnusedSTACK: Boolean;
  const
    last_i = 7;
  const
    last_i_plus_one = last_i + 1;
  const
    min_j = 0;
  const
    last_j = 3;
  type
    TArray0_3Boolean = array[min_j..last_j] of Boolean;
  var
    i, j: Integer;
    cnt_l,                                          // load stack pointer
    cnt_s: array [0..last_i_plus_one] of TArray0_3Boolean;  // store stack pointer


    procedure Clear;
    var
      i, j: Byte;
    begin

      for i := 0 to 15 do
      begin
        s[i][0] := '';
        s[i][1] := '';
        s[i][2] := '';
        s[i][3] := '';
      end;

      for i := Low(cnt_l) to High(cnt_l) do
      begin
        for j := min_j to last_j do
        begin
          cnt_l[i][j] := False;
          cnt_s[i][j] := False;
        end;
      end;

    end;


    function unrelated(const i: TListingIndex): Boolean;  // unrelated stack references
    var
      j, k: Byte;
    begin

      Result := False;

      for j := 0 to 7 do
        for k := 0 to 3 do
       if pos(GetARG(k, j, False), listing[i]) > 0 then exit( (cnt_s[j, k] and (cnt_l[j, k] = False)) or		// sa zapisy, brak odczytow
	                                                      ((cnt_s[j, k] = false) and cnt_l[j, k]) );		// brak zapisow, sa odczyty


    // wyjatek dla :STACKORIGIN+16 (cnt_s[8,k] ; cnt_l[8,k]) ktory mapuje :EAX

      for k := 0 to 3 do
       if pos(GetARG(k, 8, False), listing[i]) > 0 then 								// sa zapisy, brak odczytu
         exit( (cnt_s[8, 0] or cnt_s[8 ,1] or cnt_s[8, 2] or cnt_s[8, 3] = True ) and (cnt_l[8, 0] or cnt_l[8, 1] or cnt_l[8, 2] or cnt_l[8, 3] = False) );

{
;----  4x zapis :EAX, 1x odczyt :EAX

  lda SCORE
  sta :eax
  lda SCORE+1
  sta :eax+1
  lda SCORE+2
  sta :eax+2
  lda SCORE+3
  sta :eax+3
  lda #$0A
  sta :ecx
  lda #$00
  sta :ecx+1
  jsr idivjsr idivEAX_CX
  ldy :STACKORIGIN+9
  lda :eax
  sta adr.TB,y


;----   zapis i odczyt :EAX+1 (byte * 256)

  lda A
  sta :eax+1
  lda #$00
  sta A
  lda :eax+1
  sta A+1
}
    end;

  begin

    Result := False;

    // szukamy pojedynczych odwolan do :STACKORIGIN+N

    Rebuild('RemoveUnusedSTACK');

    Clear;

    // !!!!!!!!!!!!!!!!!!!!
    // czytamy listing szukajac zapisow :STACKORIGIN (STA, STY), kazde inne odwolanie do :STACKORIGIN traktujemy jako odczyt
    // jesli mamy tylko zapisy bez odczytow to kasujemy takie odwolanie
    // !!!!!!!!!!!!!!!!!!!!

    for i := 0 to l - 1 do 	       // zliczamy odwolania do :STACKORIGIN+N
     if stack(i) then

       if sta_stack(i) or sty_stack(i) then
       begin

        for j := 0 to 7+1 do
         if pos(GetARG(0, j, false), listing[i]) > 0 then begin cnt_s[j, 0] := True; Break end else
          if pos(GetARG(1, j, false), listing[i]) > 0 then begin cnt_s[j, 1] := True; Break end else
           if pos(GetARG(2, j, false), listing[i]) > 0 then begin cnt_s[j, 2] := True; Break end else
            if pos(GetARG(3, j, false), listing[i]) > 0 then begin cnt_s[j, 3] := True; Break end;

       end
       else
       begin

        for j := 0 to 7+1 do
         if pos(GetARG(0, j, false), listing[i]) > 0 then begin cnt_l[j, 0] := True; Break end else
          if pos(GetARG(1, j, false), listing[i]) > 0 then begin cnt_l[j, 1] := True; Break end else
           if pos(GetARG(2, j, false), listing[i]) > 0 then begin cnt_l[j, 2] := True; Break end else
            if pos(GetARG(3, j, false), listing[i]) > 0 then begin cnt_l[j, 3] := True; Break end;

       end;


    for i := 0 to l - 1 do
      if stack(i) then
        if unrelated(i) then
        begin
          a := listing[i];    // zamieniamy na potencjalne 'illegal instruction'
          k := pos(' :STACK', a);
          Delete(a, k, 256);
          insert(' #$00', a, k);

          listing[i] := a;

          Result := True;
        end;

  end;	//RemoveUnusedSTACK

// -----------------------------------------------------------------------------

  {$i OptimizeASM.inc}

// -----------------------------------------------------------------------------

  function PeepholeOptimization_STACK: Boolean;
  var
    i: TListingIndex;
    tmp: String;
  begin

    Result := True;

    tmp := '';

    for i := 0 to l - 1 do
    begin

      if jsr(i) or cmp(i) or SKIP(i) then Break;

      if mwy_bp2(i) then
        if tmp = listing[i] then
          listing[i] := ''
        else
          tmp := listing[i];

    end;


    Rebuild('PeepholeOptimization_STACK');

    for i := 0 to l - 1 do
    begin


{
if (pos('addAX_CX', listing[i]) > 0) then begin

      for p:=0 to l-1 do writeln(listing[p]);
      writeln('-------');

end;
}


      if opt_CMP_LT_GTEQ(i) = False then exit(ExitTrick('opt_CMP_LT_GTEQ', i, {$include %file%} ,{$include %line%} ,{$include %currentroutine%}));
      if opt_CMP_LTEQ(i) = False then exit(ExitTrick('opt_CMP_LTEQ', i, {$include %file%} ,{$include %line%} ,{$include %currentroutine%}));
      if opt_CMP_GT(i) = False then exit(ExitTrick('opt_CMP_GT', i, {$include %file%} ,{$include %line%} ,{$include %currentroutine%}));
      if opt_CMP_NE_EQ(i) = False then exit(ExitTrick('opt_CMP_NE_EQ', i, {$include %file%} ,{$include %line%} ,{$include %currentroutine%}));
      if opt_CMP(i) = False then exit(ExitTrick('opt_CMP', i, {$include %file%} ,{$include %line%} ,{$include %currentroutine%}));
      if opt_CMP_BRANCH(i) = False then exit(ExitTrick('opt_CMP_BRANCH', i, {$include %file%} ,{$include %line%} ,{$include %currentroutine%}));

      if opt_STACK(i) = False then exit(ExitTrick('opt_STACK', i, {$include %file%} ,{$include %line%} ,{$include %currentroutine%}));
      if opt_STACK_INX(i) = False then exit(ExitTrick('opt_STACK_INX', i, {$include %file%} ,{$include %line%} ,{$include %currentroutine%}));
      if opt_STACK_ADD(i) = False then exit(ExitTrick('opt_STACK_ADD', i, {$include %file%} ,{$include %line%} ,{$include %currentroutine%}));
      if opt_STACK_CMP(i) = False then exit(ExitTrick('opt_STACK_CMP', i, {$include %file%} ,{$include %line%} ,{$include %currentroutine%}));
      if opt_STACK_ADR(i) = False then exit(ExitTrick('opt_STACK_ADR', i, {$include %file%} ,{$include %line%} ,{$include %currentroutine%}));
      if opt_STACK_AL_CL(i) = False then exit(ExitTrick('opt_STACK_AL_CL', i, {$include %file%} ,{$include %line%} ,{$include %currentroutine%}));
      if opt_STACK_AX_CX(i) = False then exit(ExitTrick('opt_STACK_AX_CX', i, {$include %file%} ,{$include %line%} ,{$include %currentroutine%}));
      if opt_STACK_EAX_ECX(i) = False then exit(ExitTrick('opt_STACK_EAX_ECX', i, {$include %file%} ,{$include %line%} ,{$include %currentroutine%}));
      if opt_STACK_PRINT(i) = False then exit(ExitTrick('opt_STACK_PRINT', i, {$include %file%} ,{$include %line%} ,{$include %currentroutine%}));

    end;

  end;  //PeepholeOptimization_STACK


  function OptimizeEAX: Boolean;
  var
    i: TListingIndex;
    tmp: String;
  begin

    Result := False;

    for i := 0 to l - 1 do

      if {(pos(' :eax', listing[i]) = 5)} EAX(i) and (_if(i+1) = false) then
      begin
        Result := True;

        tmp := GetARG(i);

        if tmp = ':eax' then listing[i] := GetCMD(i) + ':STACKORIGIN+16' else
         if tmp = ':eax+1' then listing[i] := GetCMD(i) + ':STACKORIGIN+STACKWIDTH+16' else
          if tmp = ':eax+2' then listing[i] := GetCMD(i) + ':STACKORIGIN+STACKWIDTH*2+16' else
           if tmp = ':eax+3' then listing[i] := GetCMD(i) + ':STACKORIGIN+STACKWIDTH*3+16';

      end;

  end;  //OptimizeEAX


  procedure OptimizeEAX_OFF;
  var
    i: TListingIndex;
    tmp: String;
  begin

    for i := 0 to l - 1 do

      if pos(' :STACKORIGIN+', listing[i]) = 5 then
      begin
        tmp := GetARG(i);

        if tmp = ':STACKORIGIN+16' then listing[i] := GetCMD(i) + ':eax' else
         if tmp = ':STACKORIGIN+STACKWIDTH+16' then listing[i] := GetCMD(i) + ':eax+1' else
          if tmp = ':STACKORIGIN+STACKWIDTH*2+16' then listing[i] := GetCMD(i) + ':eax+2' else
           if tmp = ':STACKORIGIN+STACKWIDTH*3+16' then listing[i] := GetCMD(i) + ':eax+3';
      end;

  end;  //OptimizeEAX_OFF


  procedure OptimizeAssignment;


    function PeepholeOptimization_END: Boolean;
    var
        i: TListingIndex;
    begin

      Result := True;

      Rebuild('PeepholeOptimization_END');

      for i := 0 to l - 1 do
      begin

        if opt_END_STA(i) = False then exit(ExitTrick('opt_END_STA', i, {$include %file%} ,{$include %line%} ,{$include %currentroutine%}));

      end;

    end;  //PeepholeOptimization_END

// -----------------------------------------------------------------------------

    function PeepholeOptimization_STA: Boolean;
    var
      i: TListingIndex;
    begin

      Result := True;

      Rebuild('PeepholeOptimization_STA');

      for i := 0 to l - 1 do
      begin


{
if (pos('lda adr.ROW1+$20,y', listing[i]) > 0) then begin

      for p:=0 to l-1 do writeln(listing[p]);
      writeln('-------');

end;
}


        if opt_STA_ADD(i) = False then exit(ExitTrick('opt_STA_ADD', i, {$include %file%} ,{$include %line%} ,{$include %currentroutine%}));
        if opt_STA_LDY(i) = False then exit(ExitTrick( 'opt_STA_LDY', i, {$include %file%} ,{$include %line%} ,{$include %currentroutine%}));
        if opt_STA_BP(i) = False then exit(ExitTrick( 'opt_STA_BP', i, {$include %file%} ,{$include %line%} ,{$include %currentroutine%}));
        if opt_STA_LSR(i) = False then exit(ExitTrick( 'opt_STA_LSR', i, {$include %file%} ,{$include %line%} ,{$include %currentroutine%}));
        if opt_STA_IMUL(i) = False then exit(ExitTrick( 'opt_STA_IMUL', i, {$include %file%} ,{$include %line%} ,{$include %currentroutine%}));
        if opt_STA_IMUL_CX(i) = False then exit(ExitTrick( 'opt_STA_IMUL_CX', i, {$include %file%} ,{$include %line%} ,{$include %currentroutine%}));
        if opt_STA_ZTMP(i) = False then exit(ExitTrick('opt_STA_ZTMP', i, {$include %file%} ,{$include %line%} ,{$include %currentroutine%}));

      end;

    end;  //PeepholeOptimization_STA

// -----------------------------------------------------------------------------

    function PeepholeOptimization: Boolean;
    var
      i: TListingIndex;
    begin

      Result := True;

      Rebuild('PeepholeOptimization');
      // DebugCall('OptimizeASM:PeepholeOptimization', ListingToString(listing));

      for i := 0 to l - 1 do
      begin


{
if (pos('add K', listing[i]) > 0) then begin

      for p:=0 to l-1 do writeln(listing[p]);
      writeln('-------');

end;
}


        if opt_FORTMP(i) = False then exit(ExitTrick('opt_FORTMP', i, {$include %file%} ,{$include %line%} ,{$include %currentroutine%}));

        if opt_STA_0(i) = False then exit(ExitTrick('opt_STA_0', i, {$include %file%} ,{$include %line%} ,{$include %currentroutine%}));

        if opt_LDA(i) = False then exit(ExitTrick('opt_LDA', i, {$include %file%} ,{$include %line%} ,{$include %currentroutine%}));
        if opt_TAY(i) = False then exit(ExitTrick('opt_TAY', i, {$include %file%} ,{$include %line%} ,{$include %currentroutine%}));
        if opt_LDY(i) = False then exit(ExitTrick('opt_LDY', i, {$include %file%} ,{$include %line%} ,{$include %currentroutine%}));
        if opt_BP(i) = False then exit(ExitTrick('opt_BP', i, {$include %file%} ,{$include %line%} ,{$include %currentroutine%}));
        if opt_AND(i) = False then exit(ExitTrick('opt_AND', i, {$include %file%} ,{$include %line%} ,{$include %currentroutine%}));
        if opt_ORA(i) = False then exit(ExitTrick('opt_ORA', i, {$include %file%} ,{$include %line%} ,{$include %currentroutine%}));
        if opt_EOR(i) = False then exit(ExitTrick('opt_EOR', i, {$include %file%} ,{$include %line%} ,{$include %currentroutine%}));
        if opt_NOT(i) = False then exit(ExitTrick('opt_NOT', i, {$include %file%} ,{$include %line%} ,{$include %currentroutine%}));
        if opt_ADD(i) = False then exit(ExitTrick('opt_ADD', i, {$include %file%} ,{$include %line%} ,{$include %currentroutine%}));
        if opt_SUB(i) = False then exit(ExitTrick('opt_SUB', i, {$include %file%} ,{$include %line%} ,{$include %currentroutine%}));
        if opt_LSR(i) = False then exit(ExitTrick('opt_LSR', i, {$include %file%} ,{$include %line%} ,{$include %currentroutine%}));
        if opt_ASL(i) = False then exit(ExitTrick('opt_ASL', i, {$include %file%} ,{$include %line%} ,{$include %currentroutine%}));
        if opt_SPL(i) = False then exit(ExitTrick('opt_SPL', i, {$include %file%} ,{$include %line%} ,{$include %currentroutine%}));
        if opt_ADR(i) = False then exit(ExitTrick('opt_ADR', i, {$include %file%} ,{$include %line%} ,{$include %currentroutine%}));
        if opt_BP_ADR(i) = False then exit(ExitTrick('opt_BP_ADR', i, {$include %file%} ,{$include %line%} ,{$include %currentroutine%}));
        if opt_BP2_ADR(i) = False then exit(ExitTrick('opt_BP2_ADR', i, {$include %file%} ,{$include %line%} ,{$include %currentroutine%}));
        if opt_POKE(i) = False then exit(ExitTrick('opt_POKE', i, {$include %file%} ,{$include %line%} ,{$include %currentroutine%}));

        if target.cpu <> TCPU.CPU_6502 then
        begin

          if opt_STZ(i) = False then exit(ExitTrick('opt_STZ', i, {$include %file%} ,{$include %line%} ,{$include %currentroutine%}));

        end;

      end;

    end;      // Peepholeoptimization

  begin      // OptimizeAssignment

    repeat until PeepholeOptimization;
    DebugCall('OptimizeASM:OptimizeAssignment.PeepholeOptimization', ListingToString(listing));
    while RemoveUnusedSTACK do repeat until PeepholeOptimization;

    repeat until PeepholeOptimization_STA;
    DebugCall('OptimizeASM:OptimizeAssignment.PeepholeOptimization_STA', ListingToString(listing));
    while RemoveUnusedSTACK do repeat until PeepholeOptimization;

    repeat until PeepholeOptimization_END;
    DebugCall('OptimizeASM:OptimizeAssignment.PeepholeOptimization_END', ListingToString(listing));
    while RemoveUnusedSTACK do repeat until PeepholeOptimization;

  end;


  // ----------------------------------------------------------------------------
  // ----------------------------------------------------------------------------


  function OptimizeRelation(const CodeSize: Integer): Boolean;
  var
    p, i: TListingIndex;


    function test_AND(i: TListingIndex): Boolean;
    var
      p: TListingIndex;
    begin

      Result := False;

      for p := i-1 downto 1 do
      begin

       if sty_stack(p) and (GetARG(p) = GetARG(i+2)) then Result := True;	// issue #314
       if lab_a(p) and
          tya(p+1) and
	  and_ora_eor(p+2) and
	  sta_stack(p+3) and (GetARG(p+3) = GetARG(i+2)) then Result := true;

       if and_stack(p) or local(p) or
          (sty_stack(p) and lab_a(p-1) and lda(p+1) and ora_stack(p+2)) or
          (sty_stack(p) and lab_a(p-1) and lda_stack(p+1)) or
	  (sty_stack(p) and lab_a(p-1) and ldy_1(p+1) and lda_stack(p+2) and argMatch(p, p+2)) or
          (sty_stack(p) and lab_a(p-1) and (argMatch(p, i+2) = false)) or
          (tya(p) and (lab_a(p-1) = false) and (ora_stack(p+1) = false)) then exit(ExitTrick('test_AND', i, {$include %file%} ,{$include %line%} ,{$include %currentroutine%}));

      end;

    end;


    function test_ORA(i: TListingIndex): Boolean;
    var
      p: TListingIndex;
    begin

      Result := False;

      for p := i - 1 downto 1 do
      begin

       if sty_stack(p) and (GetARG(p) = GetARG(i+2)) then Result := True;	// issue #314
       if lab_a(p) and
          tya(p+1) and
	  and_ora_eor(p+2) and
	  sta_stack(p+3) and (GetARG(p+3) = GetARG(i+2)) then Result := true;

       if ora_stack(p) or local(p) or
          (sty_stack(p) and lab_a(p-1) and lda(p+1) and ora_stack(p+2)) or
          (sty_stack(p) and lab_a(p-1) and lda_stack(p+1)) or
	  (sty_stack(p) and lab_a(p-1) and ldy_1(p+1) and lda_stack(p+2) and argMatch(p, p+2)) or
          (sty_stack(p) and lab_a(p-1) and (argMatch(p, i+2) = false)) or
          (tya(p) and (lab_a(p-1) = false) and (ora_stack(p+1) = false)) then exit(ExitTrick('test_ORA', i, {$include %file%} ,{$include %line%} ,{$include %currentroutine%}));

       end;

    end;


    {$i include/opt6502/opt_IF_AND.inc}
    {$i include/opt6502/opt_IF_OR.inc}
    {$i include/opt6502/opt_WHILE_AND.inc}
    {$i include/opt6502/opt_WHILE_OR.inc}
    {$i include/opt6502/opt_BOOLEAN_AND.inc}
    {$i include/opt6502/opt_BOOLEAN_OR.inc}


  begin

    Result := True;

    Rebuild('OptimizeRelation');

    for i := 0 to l - 1 do
    begin


{
if (pos('sta (:bp),y', listing[i]) > 0) then begin

      for p:=0 to l-1 do writeln(listing[p]);
      writeln('-------');

end;
}


      if opt_CMP_0(i) = False then exit(ExitTrick('opt_CMP_0', i, {$include %file%} ,{$include %line%} ,{$include %currentroutine%}));

      if opt_CMP_LOCAL(i) = False then exit(ExitTrick('opt_LOCAL', i, {$include %file%} ,{$include %line%} ,{$include %currentroutine%}));

      if opt_CMP_LT_GTEQ(i) = False then exit(ExitTrick('opt_LT_GTEQ', i, {$include %file%} ,{$include %line%} ,{$include %currentroutine%}));
      if opt_CMP_LTEQ(i) = False then exit(ExitTrick('opt_LTEQ', i, {$include %file%} ,{$include %line%} ,{$include %currentroutine%}));
      if opt_CMP_GT(i) = False then exit(ExitTrick('opt_GT', i, {$include %file%} ,{$include %line%} ,{$include %currentroutine%}));
      if opt_CMP_NE_EQ(i) = False then exit(ExitTrick('opt_NE_EQ', i, {$include %file%} ,{$include %line%} ,{$include %currentroutine%}));

      if opt_CMP(i) = False then exit(ExitTrick('opt_CMP', i, {$include %file%} ,{$include %line%} ,{$include %currentroutine%}));
      if opt_CMP_BP2(i) = False then exit(ExitTrick('opt_CMP_BP2', i, {$include %file%} ,{$include %line%} ,{$include %currentroutine%}));

      if opt_CMP_BRANCH(i) = False then exit(ExitTrick('opt_CMP_BRANCH', i, {$include %file%} ,{$include %line%} ,{$include %currentroutine%}));

      if opt_IF_AND(i) = False then exit(ExitTrick('opt_IF_AND', i, {$include %file%} ,{$include %line%} ,{$include %currentroutine%}));
      if opt_IF_OR(i) = False then exit(ExitTrick('opt_IF_OR', i, {$include %file%} ,{$include %line%} ,{$include %currentroutine%}));
      if opt_WHILE_AND(i) = False then exit(ExitTrick('opt_WHILE_AND', i, {$include %file%} ,{$include %line%} ,{$include %currentroutine%}));
      if opt_WHILE_OR(i) = False then exit(ExitTrick('opt_WHILE_OR', i, {$include %file%} ,{$include %line%} ,{$include %currentroutine%}));
      if opt_BOOLEAN_AND(i) = False then exit(ExitTrick('opt_BOOLEAN_AND', i, {$include %file%} ,{$include %line%} ,{$include %currentroutine%}));
      if opt_BOOLEAN_OR(i) = False then exit(ExitTrick('opt_BOOLEAN_OR', i, {$include %file%} ,{$include %line%} ,{$include %currentroutine%}));

    end;


    // remove empty '@', '@-' are not present
    p := 0;
    for i := 0 to l - 1 do
    begin
      if (length(listing[i]) = 7) and (listing[i][7] = '+') and (listing[i][6] = '@') then p:=1;

      if lab_a(i) then begin

        if p = 1 then
          p := 0
        else
	  if (sty(i + 1) = false) and (tya(i + 1) = false) then listing[i] := '';

      end;

    end;


  end;  //OptimizeRelation


  procedure index(k: Byte; x: Integer; msb: Boolean = True);
  var
    m: Byte;
  begin

    if msb then
    begin

      listing[l]     := #9'lda ' + GetARG(0, x);
      listing[l + 1] := #9'sta ' + GetARG(0, x);
      listing[l + 2] := #9'lda ' + GetARG(1, x);

      Inc(l, 3);

      for m := 0 to k - 1 do
      begin

        listing[l]     := #9'asl ' + GetARG(0, x);
        listing[l + 1] := #9'rol @';

        Inc(l, 2);
      end;

      listing[l]     := #9'sta ' + GetARG(1, x);
      listing[l + 1] := #9'lda ' + GetARG(0, x);
      listing[l + 2] := #9'sta ' + GetARG(0, x);

    end
    else
    begin

      listing[l]     := #9'lda ' + GetARG(1, x);
      listing[l + 1] := #9'sta ' + GetARG(1, x);
      listing[l + 2] := #9'lda ' + GetARG(0, x);

      Inc(l, 3);

      for m := 0 to k - 1 do
      begin

        listing[l]     := #9'asl @';
        listing[l + 1] := #9'rol ' + GetARG(1, x);

        Inc(l, 2);
      end;

      listing[l]     := #9'sta ' + GetARG(0, x);
      listing[l + 1] := #9'lda ' + GetARG(1, x);
      listing[l + 2] := #9'sta ' + GetARG(1, x);

    end;

    Inc(l, 3);

  end;  //index


  {$i include/opt6502/opt_BYTE_MUL.inc}


begin        // OptimizeASM

  // InitializeOptimizerSteps;

  l := 0;
  x := 0;

  arg0 := '';

  inxUse := False;

  listing := Default(TListing);
  listing_tmp := Default(TListing_tmp);

  s := Default(TStack);


  for i := 0 to High(OptimizeBuf) - 1 do
  begin
    a := OptimizeBuf[i];

    if DebugCallCountBreakPointHit then
    begin
         DebugCall('OptimizeASM', Format('i=%d a=''%s''', [i,a]));
    end;

    if (a <> '') and (pos(';', a) = 0) then
    begin

      t := a;

      if (a = #9'inx') then begin Inc(x); inxUse:=True; t:=''; continue end;
      if (a = #9'dex') then begin dec(x); t:=''; continue end;

      if (pos('@print', a) > 0) then begin x:=51; arg0:='@print'; resetOpty; Break end;		// zakoncz optymalizacje niepowodzeniem


      if (pos(#9'jsr ', a) > 0) or (pos('m@', a) > 0) then
      begin

      if (pos(#9'jsr ', a) > 0) then
        arg0 := copy(a, 6, 256)
      else
        arg0 := copy(a, 2, 256);


      if (length(arg0) < 4) or (length(arg0) > 20) then begin x := 51; resetOpty; Break; end;


      elf := ElfHash(arg0);

      if (elf < $00044969) or (elf > $0FEB2AA4) then begin x := 51; resetOpty; Break; end;


     if elf = $08D58F81 then begin		// @expandSHORT2SMALL1
       t:='';

       listing[l]   := #9'ldy #$00';
       listing[l+1] := #9'lda '+GetARG(0, x-1);
       listing[l+2] := #9'spl';
       listing[l+3] := #9'dey';
       listing[l+4] := #9'sty '+GetARG(1, x-1);
       listing[l+5] := #9'sta '+GetARG(0, x-1);

       Inc(l, 6);
      end else
      if elf = $078D58FC then begin		// @expandSHORT2SMALL
       t:='';

       listing[l]   := #9'ldy #$00';
       listing[l+1] := #9'lda '+GetARG(0, x);
       listing[l+2] := #9'spl';
       listing[l+3] := #9'dey';
       listing[l+4] := #9'sty '+GetARG(1, x);
       listing[l+5] := #9'sta '+GetARG(0, x);

       Inc(l, 6);
      end else
      if elf = $0A4BEA14 then begin		// @expandToCARD.SHORT
	t:='';

	if (s[x][1]='') and (s[x][2]='') and (s[x][3]='') then begin

	listing[l]   := #9'ldy #$00';
	listing[l+1] := #9'lda '+GetARG(0, x);
	listing[l+2] := #9'spl';
	listing[l+3] := #9'dey';
	listing[l+4] := #9'sta '+GetARG(0, x);
	listing[l+5] := #9'sty '+GetARG(1, x);
	listing[l+6] := #9'sty '+GetARG(2, x);
	listing[l+7] := #9'sty '+GetARG(3, x);

	Inc(l, 8);
	end;

      end else
      if elf = $05F632F4 then begin		// @expandToCARD1.SHORT
	t:='';

	if (s[x-1][1]='') and (s[x-1][2]='') and (s[x-1][3]='') then begin

	listing[l]   := #9'ldy #$00';
	listing[l+1] := #9'lda '+GetARG(0, x-1);
	listing[l+2] := #9'spl';
	listing[l+3] := #9'dey';
	listing[l+4] := #9'sta '+GetARG(0, x-1);
	listing[l+5] := #9'sty '+GetARG(1, x-1);
	listing[l+6] := #9'sty '+GetARG(2, x-1);
	listing[l+7] := #9'sty '+GetARG(3, x-1);

	Inc(l, 8);
	end;

      end else
      if elf = $0A4C0C6C then begin		// @expandToCARD.SMALL
	t:='';

	if (s[x][2]='') and (s[x][3]='') then begin

	listing[l]   := #9'lda '+GetARG(0, x);
	listing[l+1] := #9'sta '+GetARG(0, x);
	listing[l+2] := #9'ldy #$00';
	listing[l+3] := #9'lda '+GetARG(1, x);
	listing[l+4] := #9'spl';
	listing[l+5] := #9'dey';
	listing[l+6] := #9'sta '+GetARG(1, x);
	listing[l+7] := #9'sty '+GetARG(2, x);
	listing[l+8] := #9'sty '+GetARG(3, x);

	Inc(l, 9);
	end;

      end else
      if elf = $05F7F48C then begin		// @expandToCARD1.SMALL
	t:='';

	if (s[x-1][2]='') and (s[x-1][3]='') then begin

	listing[l]   := #9'lda '+GetARG(0, x-1);
	listing[l+1] := #9'sta '+GetARG(0, x-1);
	listing[l+2] := #9'ldy #$00';
	listing[l+3] := #9'lda '+GetARG(1, x-1);
	listing[l+4] := #9'spl';
	listing[l+5] := #9'dey';
	listing[l+6] := #9'sta '+GetARG(1, x-1);
	listing[l+7] := #9'sty '+GetARG(2, x-1);
	listing[l+8] := #9'sty '+GetARG(3, x-1);

	Inc(l, 9);
	end;

      end else
      if elf = $0F7B015C then begin		// @expandToREAL
	t:='';

	s[x][3] := '';					// -> :STACKORIGIN+STACKWIDTH*3

	listing[l]   := #9'lda ' + GetARG(2, x);
	listing[l+1] := #9'sta ' + GetARG(3, x);
	listing[l+2] := #9'lda ' + GetARG(1, x);
	listing[l+3] := #9'sta ' + GetARG(2, x);
	listing[l+4] := #9'lda ' + GetARG(0, x);
	listing[l+5] := #9'sta ' + GetARG(1, x);
	listing[l+6] := #9'lda #$00';

	s[x][0] := '';					// -> :STACKORIGIN
	listing[l+7] := #9'sta ' + GetARG(0, x);

	Inc(l,8);

      end else
      if elf = $07B01501 then begin		// @expandToREAL1
	t:='';

	s[x-1][3] := '';				// -> :STACKORIGIN-1+STACKWIDTH*3

	listing[l]   := #9'lda ' + GetARG(2, x-1);
	listing[l+1] := #9'sta ' + GetARG(3, x-1);
	listing[l+2] := #9'lda ' + GetARG(1, x-1);
	listing[l+3] := #9'sta ' + GetARG(2, x-1);
	listing[l+4] := #9'lda ' + GetARG(0, x-1);
	listing[l+5] := #9'sta ' + GetARG(1, x-1);
	listing[l+6] := #9'lda #$00';

	s[x-1][0] := '';				// -> :STACKORIGIN-1
	listing[l+7] := #9'sta ' + GetARG(0, x-1);

	Inc(l,8);

      end else
      if elf = $06ED7EC5 then begin		// @hiBYTE
       t:='';

       listing[l]   := #9'lda '+GetARG(0, x);
       listing[l+1] := #9':4 lsr @';
       listing[l+2] := #9'sta '+GetARG(0, x);

       Inc(l, 3);
      end else

      if elf = $06EEC424 then begin		// @hiWORD
       t:='';

       listing[l]   := #9'lda '+GetARG(1, x);
       s[x][0] := '';
       listing[l+1] := #9'sta '+GetARG(0, x);

       Inc(l, 2);
      end else
      if elf = $06ED7624 then begin		// @hiCARD
       t:='';

       s[x][0] := '';
       s[x][1] := '';

       listing[l]   := #9'lda '+GetARG(3, x);
       listing[l+1] := #9'sta '+GetARG(1, x);

       listing[l+2] := #9'lda '+GetARG(2, x);
       listing[l+3] := #9'sta '+GetARG(0, x);

       Inc(l, 4);
      end else

      if elf = $0D523E88 then begin		// @movZTMP_aBX
	t:='';

	s[x-1, 0] := '';
	s[x-1, 1] := '';
	s[x-1, 2] := '';
	s[x-1, 3] := '';

	listing[l]   := #9'lda :ztmp8';
	listing[l+1] := #9'sta ' + GetARG(0, x-1);
	listing[l+2] := #9'lda :ztmp9';
	listing[l+3] := #9'sta ' + GetARG(1, x-1);
	listing[l+4] := #9'lda :ztmp10';
	listing[l+5] := #9'sta ' + GetARG(2, x-1);
	listing[l+6] := #9'lda :ztmp11';
	listing[l+7] := #9'sta ' + GetARG(3, x-1);

	Inc(l, 8);

      end else

      If elf = $053B7FA8 then begin		// @movaBX_EAX
	t:='';

	s[x-1, 0] := '';
	s[x-1, 1] := '';
	s[x-1, 2] := '';
	s[x-1, 3] := '';

	listing[l]   := #9'lda :eax';
	listing[l+1] := #9'sta ' + GetARG(0, x-1);
	listing[l+2] := #9'lda :eax+1';
	listing[l+3] := #9'sta ' + GetARG(1, x-1);
	listing[l+4] := #9'lda :eax+2';
	listing[l+5] := #9'sta ' + GetARG(2, x-1);
	listing[l+6] := #9'lda :eax+3';
	listing[l+7] := #9'sta ' + GetARG(3, x-1);

	Inc(l, 8);

      end else

      if (elf = $0E887644) then begin		// @BYTE.MOD
	t:='';

	if (l > 3) and lda_im(l-4) then
	  k := GetBYTE(l-4)
	else
	  k:=0;

	if k in [2,4,8,16,32,64,128] then begin

	 listing[l-4] := listing[l-2];

	 dec(l, 4);

	 case k of
	    2: listing[l+1] := #9'and #$01';
	    4: listing[l+1] := #9'and #$03';
	    8: listing[l+1] := #9'and #$07';
	   16: listing[l+1] := #9'and #$0F';
	   32: listing[l+1] := #9'and #$1F';
	   64: listing[l+1] := #9'and #$3F';
	  128: listing[l+1] := #9'and #$7F';
	 end;

	 listing[l+2] := #9'jsr #$00';

	 Inc(l, 3);

	end else begin

	 listing[l] := #9'jsr @BYTE.MOD';

	 Inc(l, 1);

	end;

      end else

      if (elf = $0E886C96) then begin		// @BYTE.DIV
	t:='';

	if (l > 3) and lda_im(l-4) then
	  k := GetBYTE(l-4)
	else
	  k:=0;

	if k in [2..32] then begin

	 listing[l-4] := listing[l-2];

	 dec(l, 4);


         opt_BYTE_DIV(k);


	 listing[l]   := #9'lda ' + GetARG(0, x-1);
	 listing[l+1] := #9'sta :eax';

	 Inc(l, 2);

	end else begin

	 listing[l]   := #9'jsr @BYTE.DIV';

	 Inc(l, 1);

	end;

      end else

      if (elf = $04C07985) or (elf = $0D334D44) then begin	// imulBYTE, mulSHORTINT
	t:='';

	s[x, 1] := '';
	s[x, 2] := '';
	s[x, 3] := '';

	s[x-1, 1] := '';
	s[x-1, 2] := '';
	s[x-1, 3] := '';

	m:=l;

	listing[l]   := #9'lda '+GetARG(0, x);
	listing[l+1] := #9'sta :ecx';

	if elf = $0D334D44 then begin		// mulSHORTINT
	 listing[l+2] := #9'sta :ztmp8';
	 Inc(l);
	end;

	listing[l+2]  := #9'lda '+GetARG(0, x-1);
	listing[l+3]  := #9'sta :eax';

	if elf = $0D334D44 then begin		// mulSHORTINT
	 listing[l+4] := #9'sta :ztmp10';
	 Inc(l);
	end;

        MUL8(l+4);

	if lda_im(l) and					// #const
	   sta_ecx(l+1) and
	   lda_im(l+2) and	   				// #const
	   sta_eax(l+3) then
	begin

	  k := GetBYTE(l) * GetBYTE(l+2);

      	  listing[l]  := #9'lda #' + Hex(k and $ff, 2);
      	  listing[l+1]:= #9'sta :eax';
      	  listing[l+2]:= #9'lda #' + Hex(byte(k shr 8), 2);
      	  listing[l+3]:= #9'sta :eax+1';

	  Inc(l, 4);

	end else
	 if opt_BYTE_MUL then Inc(l, 9);


	if elf = $0D334D44 then begin		// mulSHORTINT

	 listing[l]   := #9'lda :ztmp10';
	 listing[l+1] := #9'bpl @+';
	 listing[l+2] := #9'lda :eax+1';
	 listing[l+3] := #9'sub :ztmp8';
  	 listing[l+4] := #9'sta :eax+1';

	 listing[l+5] := '@';

	 listing[l+6] := #9'lda :ztmp8';
	 listing[l+7] := #9'bpl @+';
	 listing[l+8] := #9'lda :eax+1';
	 listing[l+9] := #9'sub :ztmp10';
	 listing[l+10]:= #9'sta :eax+1';

	 listing[l+11] := '@';

	 listing[l+12] := #9'lda :eax';
	 listing[l+13] := #9'sta '+GetARG(0, x-1);
	 listing[l+14] := #9'lda :eax+1';
	 listing[l+15] := #9'sta '+GetARG(1, x-1);
	 listing[l+16] := #9'lda #$00';
	 listing[l+17] := #9'sta '+GetARG(2, x-1);
	 listing[l+18] := #9'lda #$00';
	 listing[l+19] := #9'sta '+GetARG(3, x-1);

	 Inc(l, 20);
	end;

      end else

      if (elf = $04C1C364) or (elf = $0135CDB4) then begin	// imulWORD, mulSMALLINT
	t:='';

	s[x, 2] := '';
	s[x, 3] := '';

	s[x-1, 2] := '';
	s[x-1, 3] := '';

	m:=l;

	listing[l]   := #9'lda '+GetARG(0, x);
	listing[l+1] := #9'sta :ecx';

	if elf = $0135CDB4 then begin		// mulSMALLINT
	 listing[l+2] := #9'sta :ztmp8';
	 Inc(l);
	end;

	listing[l+2]  := #9'lda '+GetARG(1, x);
	listing[l+3]  := #9'sta :ecx+1';

	if elf = $0135CDB4 then begin		// mulSMALLINT
	 listing[l+4] := #9'sta :ztmp9';
	 Inc(l);
	end;

	listing[l+4]  := #9'lda '+GetARG(0, x-1);
	listing[l+5]  := #9'sta :eax';

	if elf = $0135CDB4 then begin		// mulSMALLINT
	 listing[l+6] := #9'sta :ztmp10';
	 Inc(l);
	end;

	listing[l+6]  := #9'lda '+GetARG(1, x-1);
	listing[l+7]  := #9'sta :eax+1';

	if elf = $0135CDB4 then begin		// mulSMALLINT
	 listing[l+8] := #9'sta :ztmp11';
	 Inc(l);
	end;


        if lda_im(l) and		// lda #		; 0
	   sta_ecx(l+1) and		// sta :ecx		; 1
	   lda_im(l+2) and		// lda #		; 2
	   sta_ecx_1(l+3) and		// sta :ecx+1		; 3
	   lda_im(l+4) and		// lda #		; 4
	   sta_eax(l+5) and		// sta :eax		; 5
	   lda_im(l+6) and		// lda #		; 6
	   sta_eax_1(l+7) then		// sta :eax+1		; 7
	begin

	 k := GetWORD(l, l+2) * GetWORD(l+4, l+6);

         listing[l]   := #9'lda #' + Hex(k and $ff, 2);
	 listing[l+1] := #9'sta :eax';
         listing[l+2] := #9'lda #' + Hex(byte(k shr 8), 2);
	 listing[l+3] := #9'sta :eax+1';
         listing[l+4] := #9'lda #' + Hex(byte(k shr 16), 2);
	 listing[l+5] := #9'sta :eax+2';
         listing[l+6] := #9'lda #' + Hex(byte(k shr 24), 2);
	 listing[l+7] := #9'sta :eax+3';
         listing[l+8] := '';
         listing[l+9] := '';
         listing[l+10]:= '';
         listing[l+11]:= '';
         listing[l+12]:= '';

	end else
	 MUL16(l+8);

	Inc(l, 13);

	if elf = $0135CDB4 then begin		// mulSMALLINT

	listing[l]   := #9'lda :ztmp11';
	listing[l+1] := #9'bpl @+';
	listing[l+2] := #9'lda :eax+2';
	listing[l+3] := #9'sub :ztmp8';
  	listing[l+4] := #9'sta :eax+2';
	listing[l+5] := #9'lda :eax+3';
	listing[l+6] := #9'sbc :ztmp9';
	listing[l+7] := #9'sta :eax+3';

	listing[l+8] := '@';

	listing[l+9]  := #9'lda :ztmp9';
	listing[l+10] := #9'bpl @+';
	listing[l+11] := #9'lda :eax+2';
	listing[l+12] := #9'sub :ztmp10';
	listing[l+13] := #9'sta :eax+2';
	listing[l+14] := #9'lda :eax+3';
	listing[l+15] := #9'sbc :ztmp11';
	listing[l+16] := #9'sta :eax+3';

	listing[l+17] := '@';

	listing[l+18] := #9'lda :eax';
	listing[l+19] := #9'sta '+GetARG(0, x-1);
	listing[l+20] := #9'lda :eax+1';
	listing[l+21] := #9'sta '+GetARG(1, x-1);
	listing[l+22] := #9'lda :eax+2';
	listing[l+23] := #9'sta '+GetARG(2, x-1);
	listing[l+24] := #9'lda :eax+3';
	listing[l+25] := #9'sta '+GetARG(3, x-1);

	Inc(l, 26);
	end;


    if //lda_a(m) and {(lda_stack(m) = false) and}					// lda					; 0
       sta_ecx(m+1) and			 						// sta :ecx				; 1
       lda_im_0(m+2) and								// lda #$00				; 2
       sta_ecx_1(m+3) and 								// sta :ecx+1				; 3
       lda_a(m+4) and {(lda_stack(m+4) = false) and}					// lda 					; 4
       sta_eax(m+5) and									// sta :eax				; 5
       lda_im_0(m+6) and								// lda #$00				; 6
       sta_eax_1(m+7) and								// sta :eax+1				; 7

       IFDEF_MUL16(m+8) then								// .ifdef @fmulinit			; 8
       											// @fmulu_16				; 9
     begin
      listing[m+2] := listing[m+4];
      listing[m+3] := listing[m+5];

      MUL8(m+4);

      l := m + 9;

      opt_BYTE_MUL;
     end;


      end else

      if (elf = $04C07164) or (elf = $0E3FD7A2) then begin	// imulCARD, mulINTEGER
	t:='';

        if (target.id = TTargetID.NEO) then begin

          listing[l]    := #9'lda '+GetARG(0, x);
          listing[l+1]  := #9'sta VAR1_B0';
          listing[l+2]  := #9'lda '+GetARG(1, x);
          listing[l+3]  := #9'sta VAR1_B1';
          listing[l+4]  := #9'lda '+GetARG(2, x);
          listing[l+5]  := #9'sta VAR1_B2';
          listing[l+6]  := #9'lda '+GetARG(3, x);
          listing[l+7]  := #9'sta VAR1_B3';

          listing[l+8]  := #9'lda '+GetARG(0, x-1);
          listing[l+9]  := #9'sta VAR2_B0';
          listing[l+10] := #9'lda '+GetARG(1, x-1);
          listing[l+11] := #9'sta VAR2_B1';
          listing[l+12] := #9'lda '+GetARG(2, x-1);
          listing[l+13] := #9'sta VAR2_B2';
          listing[l+14] := #9'lda '+GetARG(3, x-1);
          listing[l+15] := #9'sta VAR2_B3';

        end else begin

          listing[l]    := #9'lda '+GetARG(0, x);
          listing[l+1]  := #9'sta :ecx';
          listing[l+2]  := #9'lda '+GetARG(1, x);
          listing[l+3]  := #9'sta :ecx+1';
          listing[l+4]  := #9'lda '+GetARG(2, x);
          listing[l+5]  := #9'sta :ecx+2';
          listing[l+6]  := #9'lda '+GetARG(3, x);
          listing[l+7]  := #9'sta :ecx+3';

          listing[l+8]  := #9'lda '+GetARG(0, x-1);
          listing[l+9]  := #9'sta :eax';
          listing[l+10] := #9'lda '+GetARG(1, x-1);
          listing[l+11] := #9'sta :eax+1';
          listing[l+12] := #9'lda '+GetARG(2, x-1);
          listing[l+13] := #9'sta :eax+2';
          listing[l+14] := #9'lda '+GetARG(3, x-1);
          listing[l+15] := #9'sta :eax+3';

        end;

	listing[l+16] := #9'jsr @imulECX';

	Inc(l, 17);

	if elf = $0E3FD7A2 then begin		// mulINTEGER
	listing[l]   := #9'lda :eax';
	listing[l+1] := #9'sta '+GetARG(0, x-1);
	listing[l+2] := #9'lda :eax+1';
	listing[l+3] := #9'sta '+GetARG(1, x-1);
	listing[l+4] := #9'lda :eax+2';
	listing[l+5] := #9'sta '+GetARG(2, x-1);
	listing[l+6] := #9'lda :eax+3';
	listing[l+7] := #9'sta '+GetARG(3, x-1);

	if sta_im_0(l+1) then begin
	 listing[l]   := '';
	 listing[l+1] := '';
	end;

	if sta_im_0(l+3) then begin
	 listing[l+2] := '';
	 listing[l+3] := '';
	end;

	if sta_im_0(l+5) then begin
	 listing[l+4] := '';
	 listing[l+5] := '';
	end;

	if sta_im_0(l+7) then begin
	 listing[l+6] := '';
	 listing[l+7] := '';
	end;

	Inc(l, 8);
	end;

      end else
      if (pos('add', arg0) > 0) or (pos('sub', arg0) > 0) then begin

      t:='';

      if (elf = $0B6624DC) then begin		// subAL_CL

       s[x][1] := '';
       s[x][2] := '';
       s[x][3] := '';

       s[x-1][1] := #9'mva #$00';
       s[x-1][2] := #9'mva #$00';
       s[x-1][3] := #9'mva #$00';

       listing[l]   := #9'lda '+GetARG(0, x-1);
       listing[l+1] := #9'sub '+GetARG(0, x);
       listing[l+2] := #9'sta '+GetARG(0, x-1);

       listing[l+3] := #9'lda '+GetARG(1, x-1);
       listing[l+4] := #9'sbc #$00';
       listing[l+5] := #9'sta '+GetARG(1, x-1);

       listing[l+6] := #9'lda '+GetARG(2, x-1);
       listing[l+7] := #9'sbc #$00';
       listing[l+8] := #9'sta '+GetARG(2, x-1);

       listing[l+9] := #9'lda '+GetARG(3, x-1);
       listing[l+10] := #9'sbc #$00';
       listing[l+11] := #9'sta '+GetARG(3, x-1);

       listing[l+3] := '';
       listing[l+4] := '';
       listing[l+5] := '';
       listing[l+6] := '';
       listing[l+7] := '';
       listing[l+8] := '';
       listing[l+9] := '';
       listing[l+10] := '';
       listing[l+11] := '';

       Inc(l, 3);
      end;

      if (elf = $0B66E428) then begin		// subAX_CX

       s[x][2] := '';
       s[x][3] := '';

       s[x-1][2] := #9'mva #$00';
       s[x-1][3] := #9'mva #$00';

       listing[l]   := #9'lda '+GetARG(0, x-1);
       listing[l+1] := #9'sub '+GetARG(0, x);
       listing[l+2] := #9'sta '+GetARG(0, x-1);

       listing[l+3] := #9'lda '+GetARG(1, x-1);
       listing[l+4] := #9'sbc '+GetARG(1, x);
       listing[l+5] := #9'sta '+GetARG(1, x-1);

       listing[l+6] := #9'lda '+GetARG(2, x-1);
       listing[l+7] := #9'sbc #$00';
       listing[l+8] := #9'sta '+GetARG(2, x-1);

       listing[l+9] := #9'lda '+GetARG(3, x-1);
       listing[l+10] := #9'sbc #$00';
       listing[l+11] := #9'sta '+GetARG(3, x-1);

       listing[l+6] := '';
       listing[l+7] := '';
       listing[l+8] := '';
       listing[l+9] := '';
       listing[l+10] := '';
       listing[l+11] := '';

       Inc(l, 6);
      end;

      if (elf = $096B92E8) then begin		// subEAX_ECX

       listing[l]   := #9'lda '+GetARG(0, x-1);
       listing[l+1] := #9'sub '+GetARG(0, x);
       listing[l+2] := #9'sta '+GetARG(0, x-1);

       listing[l+3] := #9'lda '+GetARG(1, x-1);
       listing[l+4] := #9'sbc '+GetARG(1, x);
       listing[l+5] := #9'sta '+GetARG(1, x-1);

       listing[l+6] := #9'lda '+GetARG(2, x-1);
       listing[l+7] := #9'sbc '+GetARG(2, x);
       listing[l+8] := #9'sta '+GetARG(2, x-1);

       listing[l+9]  := #9'lda '+GetARG(3, x-1);
       listing[l+10] := #9'sbc '+GetARG(3, x);
       listing[l+11] := #9'sta '+GetARG(3, x-1);

       Inc(l, 12);
      end;

      if elf = $0A86250C then begin		// addAL_CL

       if (pos(',y', s[x-1][0]) >0 ) or (pos(',y', s[x][0]) >0 ) then begin x:=30; Break end;

       s[x][1] := '';
       s[x][2] := '';
       s[x][3] := '';

       s[x-1][1] := #9'mva #$00';
       s[x-1][2] := #9'mva #$00';
       s[x-1][3] := #9'mva #$00';

       listing[l]   := #9'lda '+GetARG(0, x-1);
       listing[l+1] := #9'add '+GetARG(0, x);
       listing[l+2] := #9'sta '+GetARG(0, x-1);

       listing[l+3] := #9'lda '+GetARG(1, x-1);
       listing[l+4] := #9'adc #$00';
       listing[l+5] := #9'sta '+GetARG(1, x-1);

       listing[l+6] := #9'lda '+GetARG(2, x-1);
       listing[l+7] := #9'adc #$00';
       listing[l+8] := #9'sta '+GetARG(2, x-1);

       listing[l+9] := #9'lda '+GetARG(3, x-1);
       listing[l+10] := #9'adc #$00';
       listing[l+11] := #9'sta '+GetARG(3, x-1);

       listing[l+3] := '';
       listing[l+4] := '';
       listing[l+5] := '';
       listing[l+6] := '';
       listing[l+7] := '';
       listing[l+8] := '';
       listing[l+9] := '';
       listing[l+10] := '';
       listing[l+11] := '';

       Inc(l, 3);
      end;

      if elf = $0A86E5F8 then begin		// addAX_CX

       s[x][2] := '';
       s[x][3] := '';

       s[x-1][2] := #9'mva #$00';
       s[x-1][3] := #9'mva #$00';

       listing[l]   := #9'lda '+GetARG(0, x-1);
       listing[l+1] := #9'add '+GetARG(0, x);
       listing[l+2] := #9'sta '+GetARG(0, x-1);

       listing[l+3] := #9'lda '+GetARG(1, x-1);
       listing[l+4] := #9'adc '+GetARG(1, x);
       listing[l+5] := #9'sta '+GetARG(1, x-1);

       listing[l+6] := #9'lda '+GetARG(2, x-1);
       listing[l+7] := #9'adc #$00';
       listing[l+8] := #9'sta '+GetARG(2, x-1);

       listing[l+9] := #9'lda '+GetARG(3, x-1);
       listing[l+10] := #9'adc #$00';
       listing[l+11] := #9'sta '+GetARG(3, x-1);

       listing[l+6] := '';
       listing[l+7] := '';
       listing[l+8] := '';
       listing[l+9] := '';
       listing[l+10] := '';
       listing[l+11] := '';

       Inc(l, 6);
      end;

      if (elf = $096C4308) then begin		// addEAX_ECX

       listing[l]   := #9'lda '+GetARG(0, x-1);
       listing[l+1] := #9'add '+GetARG(0, x);
       listing[l+2] := #9'sta '+GetARG(0, x-1);

       listing[l+3] := #9'lda '+GetARG(1, x-1);
       listing[l+4] := #9'adc '+GetARG(1, x);
       listing[l+5] := #9'sta '+GetARG(1, x-1);

       listing[l+6] := #9'lda '+GetARG(2, x-1);
       listing[l+7] := #9'adc '+GetARG(2, x);
       listing[l+8] := #9'sta '+GetARG(2, x-1);

       listing[l+9] := #9'lda '+GetARG(3, x-1);
       listing[l+10]:= #9'adc '+GetARG(3, x);
       listing[l+11]:= #9'sta '+GetARG(3, x-1);

       Inc(l, 12);

      end;

    end else

      if elf = $09BBA11B then begin		// SYSTEM.PEEK

	if system_peek then begin x:=50; Break end;

      end else
      if elf = $09BBBB75 then begin		// SYSTEM.POKE

	if system_poke then begin x:=50; Break end;

      end else
      if elf = $0BA7C10B then begin		// SYSTEM.DPEEK

	if system_dpeek then begin x:=50; Break end;

      end else
      if elf = $0BA7DB65 then begin		// SYSTEM.DPOKE

	if system_dpoke then begin x:=50; Break end;

      end else
      if elf = $0F6664EC then begin		// @shrAL_CL

        if opt_SHR_BYTE then begin x:=50; Break end;

      end else
      if elf = $0F66A4EC then begin		// @shrAX_CL

	opt_SHR_WORD;

      end else
      if elf = $0692BA8C then begin		// @shrEAX_CL

	opt_SHR_CARD;

      end else
      if elf = $08FB5525 then begin		// @shlEAX_CL.BYTE

        opt_SHL_BYTE;

      end else
      if elf = $08FAAFC4 then begin		// @shlEAX_CL.WORD

	if opt_SHL_WORD then begin x:=50; Break end;

      end else
      if elf = $08FB5DC4 then begin		// @shlEAX_CL.CARD

        opt_SHL_CARD;

      end else


      if elf = $004746C5 then		// @move		accepted
      else

      if elf = $058D0867 then		// @cmpSTRING		accepted
      else
      if elf = $03CEEED7 then		// @cmpCHAR2STRING	accepted
      else
      if elf = $06FEACE2 then		// @cmpSTRING2CHAR	accepted
      else

      if elf = $044A824C then		// @FCMPL		accepted
      else

      if elf = $0044B931 then		// @FTOA		accepted
      else

      if elf = $094C6F26 then		// @SHORTINT.DIV	accepted
      else
      if elf = $09B849A6 then		// @SMALLINT.DIV	accepted
      else
      if elf = $0FEB1076 then		// @INTEGER.DIV		accepted
      else
      if elf = $094C77F4 then		// @SHORTINT.MOD	accepted
      else
      if elf = $09B85174 then		// @SMALLINT.MOD	accepted
      else
      if elf = $0FEB2AA4 then		// @INTEGER.MOD		accepted
      else

      if elf = $0E886C96 then		// @BYTE.DIV		accepted
      else
      if elf = $04676D26 then		// @WORD.DIV		accepted
      else
      if elf = $06294046 then		// @CARDINAL.DIV	accepted
      else
      if elf = $0E887644 then		// @BYTE.MOD		accepted
      else
      if elf = $046775F4 then		// @WORD.MOD		accepted
      else
      if elf = $06295A94 then		// @CARDINAL.MOD	accepted
      else

      if elf = $0E965FAC then		// @SHORTREAL_MUL	accepted
      else
      if elf = $096287FC then		// @REAL_MUL		accepted
      else
      if elf = $0E9645D6 then		// @SHORTREAL_DIV	accepted
      else
      if elf = $09627D86 then		// @REAL_DIV		accepted
      else

      if elf = $02042144 then		// @REAL_ROUND		accepted
      else
      if elf = $063448B3 then		// @SHORTREAL_TRUNC	accepted
      else
      if elf = $020C1143 then		// @REAL_TRUNC		accepted
      else
      if elf = $0627E0C3 then		// @REAL_FRAC		accepted
      else
      if elf = $096465B3 then		// @SHORTREAL_FRAC	accepted
      else

      if elf = $0044B29C then		// @FMUL		accepted
      else
      if elf = $0044A8E6 then		// @FDIV		accepted
      else
      if elf = $0044A584 then		// @FADD		accepted
      else
      if elf = $0044B892 then		// @FSUB		accepted
      else
      if elf = $00044C66 then		// @I2F			accepted
      else
      if elf = $00044969 then		// @F2I			accepted
      else
      if elf = $044AB653 then		// @FFRAC		accepted
      else
      if elf = $04B74A64 then		// @FROUND		accepted
      else

      if elf = $094C3D21 then		// @F16_F2A		accepted
      else
      if elf = $094C31C4 then		// @F16_ADD		accepted
      else
      if elf = $094C4CD2 then 		// @F16_SUB		accepted
      else
      if elf = $094C46DC then		// @F16_MUL		accepted
      else
      if elf = $094C3CA6 then		// @F16_DIV		accepted
      else
      if elf = $094C3A74 then		// @F16_INT		accepted
      else
      if elf = $0C430164 then		// @F16_ROUND		accepted
      else
      if elf = $04C3F2C3 then		// @F16_FRAC		accepted
      else
      if elf = $094C3826 then		// @F16_I2F		accepted
      else
      if elf = $0494C3E1 then		// @F16_EQ		accepted
      else
      if elf = $0494C384 then		// @F16_GT		accepted
      else
      if elf = $094C38C5 then		// @F16_GTE		accepted

      else
      begin

        if OptFile <> nil then OptFile.WriteLn(arg0);

        x := 51;
        Break;

      end;

     end;


  if t <> '' then begin


// STAGE #1

// #9'MVA :STACKORIGIN ARG'  !!! unacceptable !!!

// #9'MVA ARG :STACKORIGIN...'

// #9'MVA Q :STACK
// ^  ^^^^^^^
// 1  2345678

   if (pos(':STACKORIGIN-1', t) > 7) then begin

     arg0 := copy(t, 1, pos(' :STACK', t)-1);

     if (pos(':STACKORIGIN-1,', t) > 7)              then s[x-1][0] := arg0 else
     if (pos(':STACKORIGIN-1+STACKWIDTH,', t) > 7)   then s[x-1][1] := arg0 else
     if (pos(':STACKORIGIN-1+STACKWIDTH*2,', t) > 7) then s[x-1][2] := arg0 else
     if (pos(':STACKORIGIN-1+STACKWIDTH*3,', t) > 7) then s[x-1][3] := arg0;

     t := '';

   end else
   if (pos(':STACKORIGIN+1', t) > 7) then begin

     arg0 := copy(t, 1, pos(' :STACK', t)-1);

     if (pos(':STACKORIGIN+1,', t) > 7)              then s[x+1][0] := arg0 else
     if (pos(':STACKORIGIN+1+STACKWIDTH,', t) > 7)   then s[x+1][1] := arg0 else
     if (pos(':STACKORIGIN+1+STACKWIDTH*2,', t) > 7) then s[x+1][2] := arg0  else
     if (pos(':STACKORIGIN+1+STACKWIDTH*3,', t) > 7) then s[x+1][3] := arg0;

     t := '';

   end else
   if (pos(':STACKORIGIN', t) > 7) then begin

        arg0 := copy(t, 1, pos(' :STACK', t)-1);

        if (pos(':STACKORIGIN,', t) > 7) then begin	// kiedy odczytujemy tablice
         s[x][0] := arg0;

         if pos(',y', s[x][0]) > 0 then begin
          listing[l]   := #9'lda ' + GetARG(0, x);
          listing[l+1] := #9'sta ' + GetARG(0, x);

          inc(l, 2);
         end;
        end else

        if (pos(':STACKORIGIN+STACKWIDTH,', t) > 7) then begin
         s[x][1] := arg0;

         if pos(',y', s[x][1]) > 0 then begin
          listing[l]   := #9'lda ' + GetARG(1, x);
          listing[l+1] := #9'sta ' + GetARG(1, x);

          inc(l, 2);
         end;
        end else

        if (pos(':STACKORIGIN+STACKWIDTH*2,', t) > 7) then begin
         s[x][2] := arg0;

         if pos(',y', s[x][2]) > 0 then begin
          listing[l]   := #9'lda ' + GetARG(2, x);
          listing[l+1] := #9'sta ' + GetARG(2, x);

          inc(l, 2);
         end;
        end else

        if (pos(':STACKORIGIN+STACKWIDTH*3,', t) > 7) then begin
         s[x][3] := arg0;

         if pos(',y', s[x][3]) > 0 then begin
          listing[l]   := #9'lda ' + GetARG(3, x);
          listing[l+1] := #9'sta ' + GetARG(3, x);

          inc(l, 2);
         end;
        end;

	t := '';

   end;


// STAGE #2

// #9'MVA :STACKORIGIN ARG'  !!! unacceptable !!!

// #9'MNE :STACKORIGIN...'
// ^  ^^^^^
// 1  23456

    if (pos(':STACKORIGIN-1', t) > 0) then begin

      arg0 := copy(t, 1, 5);

      if (pos(':STACKORIGIN-1,', t) = 6)              then t := arg0 + GetARG(0, x-1) else
      if (pos(':STACKORIGIN-1+STACKWIDTH,', t) = 6)   then t := arg0 + GetARG(1, x-1) else
      if (pos(':STACKORIGIN-1+STACKWIDTH*2,', t) = 6) then t := arg0 + GetARG(2, x-1) else
      if (pos(':STACKORIGIN-1+STACKWIDTH*3,', t) = 6) then t := arg0 + GetARG(3, x-1);

    end else
    if (pos(':STACKORIGIN+1', t) > 0) then begin

      arg0 := copy(t, 1, 5);

      if (pos(':STACKORIGIN+1,', t) = 6)              then t := arg0 + GetARG(0, x+1) else
      if (pos(':STACKORIGIN+1+STACKWIDTH,', t) = 6)   then t := arg0 + GetARG(1, x+1) else
      if (pos(':STACKORIGIN+1+STACKWIDTH*2,', t) = 6) then t := arg0 + GetARG(2, x+1) else
      if (pos(':STACKORIGIN+1+STACKWIDTH*3,', t) = 6) then t := arg0 + GetARG(3, x+1);

    end else
    if (pos(':STACKORIGIN', t) > 0) then begin

      arg0 := copy(t, 1, 5);

      if (pos(':STACKORIGIN,', t) = 6)              then t := arg0 + GetARG(0, x) else
      if (pos(':STACKORIGIN+STACKWIDTH,', t) = 6)   then t := arg0 + GetARG(1, x) else
      if (pos(':STACKORIGIN+STACKWIDTH*2,', t) = 6) then t := arg0 + GetARG(2, x) else
      if (pos(':STACKORIGIN+STACKWIDTH*3,', t) = 6) then t := arg0 + GetARG(3, x);

    end;


    if t <> '' then begin

     listing[l] := t;
     inc(l);

    end;


  end; // if t <> ''

  end;

 end;


  (* -------------------------------------------------------------------------- *)

  // DebugCall('OptimizeASM.l', IntToStr(l));

  if ((x = 0) and inxUse) then
  begin   // succesful

    if GetSourceFileLine <> optimize.oldLine then
    begin
      WriteOut('');
      WriteOut('; optimize OK (' + GetSourceFileName + '), line = ' + IntToStr(GetSourceFileLine));
      WriteOut('');

      optimize.oldLine := GetSourceFileLine;
    end;


    {$IFDEF OPTIMIZECODE}

    repeat

      OptimizeAssignment;

      repeat until OptimizeRelation(CodeSize);

      OptimizeAssignment;

    until OptimizeRelation(CodeSize);


    if OptimizeEAX then
    begin
      OptimizeAssignment;

      OptimizeEAX_OFF;

      OptimizeAssignment;
    end;

    {$ENDIF}


    opt_FOR;
    opt_REG_BP2;
    opt_REG_A;
    opt_REG_Y;


    (* -------------------------------------------------------------------------- *)

    for i := 0 to l - 1 do
    begin
      if listing[i] <> '' then
      begin
           // DebugCall('OptimizeASM.WriteInstruction',Format('listing[%d/%d]=%s', [i, l-1, listing[i]]));
           WriteInstruction(i);
      end;
    end;

    (* -------------------------------------------------------------------------- *)

  end
  else
  begin

    l := High(OptimizeBuf);
    // DebugCall('OptimizeASM.l', IntToStr(l));

    if l > High(listing) then
    begin
      WriteLn('ERROR: Out of resources, LISTING');
      RaiseHaltException(EHaltException.COMPILING_ABORTED);
    end;

    for i := 0 to l - 1 do
      listing[i] := OptimizeBuf[i];


    {$IFDEF OPTIMIZECODE}

    repeat
    until PeepholeOptimization_STACK;    // optymalizacja lda :STACK...,x \ sta :STACK...,x

    {$ENDIF}


    // optyA := '';

    if optyA <> '' then
      for i := 0 to l - 1 do
        if (listing[i] = #9'inc ' + optyA) or (listing[i] = #9'dec ' + optyA) or //((optyY <> '') and (optyA = optyY)) or
          lda_a(i) or mva(i) or mwa(i) or tya(i) or jsr(i) or jmp(i) or
	  lab_a(i) or lab_l(i) or lab_b(i) or lab_c(i) or
	  _for(i) or _if(i) then
        begin
          SetOptyA('');
          Break;
        end;


    // optyY := '';

    if optyY <> '' then
      for i := 0 to l - 1 do
        if LabelIsUsed(i) or //((optyA <> '') and (optyA = optyY)) or
          ldy(i) or mvy(i) or mwy(i) or iny(i) or dey(i) or tay(i) or
	  lab_a(i) or lab_l(i) or lab_b(i) or lab_c(i) or jsr(i) or jmp(i) or
	  _for(i) or _if(i) then
        begin
          SetOptyY('');
          Break;
        end;


    // optyBP2 := '';

    if optyBP2 <> '' then
      for i := 0 to l - 1 do
      begin

        if (optyBP2 <> '') and (sta_a(i) or sty(i) or asl(i) or rol(i) or lsr(i) or ror(i) or inc_(i) or dec_(i)) then
          if (pos('? ' + GetARG(i) + ' ', optyBP2) > 0) or (pos(';' + GetARG(i) + ';', optyBP2) > 0) then
          begin
            SetOptyBP2('');
            Break;
          end;

        if sta_bp2(i) or sta_bp2_1(i) or jsr(i) or jmp(i) then
        begin
          SetOptyBP2('');
          Break;
        end;

      end;


    if GetSourceFileLine <> optimize.oldLine then
    begin
      WriteOut('');

      if x = 51 then
        WriteOut('; optimize FAIL (' + '''' + arg0 + '''' + ', ' + GetSourceFileName +'), line = ' + IntToStr(GetSourceFileLine))
      else
        WriteOut('; optimize FAIL (' + IntToStr(x) + ', ' + GetSourceFileName +'), line = ' + IntToStr(GetSourceFileLine));

      WriteOut('');

      optimize.oldLine := GetSourceFileLine;
    end;


    (* -------------------------------------------------------------------------- *)

    for i := 0 to l - 1 do
    begin
         // DebugCall('OptimizeASM.WriteInstruction',Format('listing[%d/%d]=%s', [i, l-1, listing[i]]));
         WriteInstruction(i);
    end;

    (* -------------------------------------------------------------------------- *)

  end;


  if OptFile <> nil then
  begin

    OptFile.WriteLn(StringOfChar('-', 32));
    OptFile.WriteLn('SOURCE');
    OptFile.WriteLn(StringOfChar('-', 32));

    for i := 0 to High(OptimizeBuf) - 1 do
    begin
      OptFile.WriteLn(OptimizeBuf[i]);
    end;

    OptFile.WriteLn(StringOfChar('-', 32));
    OptFile.WriteLn('OPTIMIZE ' + BoolToStr((x = 0) and inxUse) + ', x=' + IntToStr(x) + ', (' + GetSourceFileName + ') line = ', IntToStr(GetSourceFileLine));
    OptFile.WriteLn(StringOfChar('-', 32));

    for i := 0 to l - 1 do
    begin
      OptFile.WriteLn(listing[i]);
    end;

    OptFile.WriteLn('');
    OptFile.WriteLn(StringOfChar('-', 64));
    OptFile.WriteLn('');
  end;

  SetLength(OptimizeBuf, 1);

end;


// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
function IsASM65BufferEmpty: Boolean;
begin
  Result:= High(OptimizeBuf) = 0;
end;

procedure ASM65Internal(const a: String; const comment: String; const optimizeCode: Boolean; const CodeSize: Integer; const IsInterrupt: Boolean);
const TAB_WIDTH = 8;
const COMMENT_COLUMN = 7*TAB_WIDTH;
var
  len, i: Integer;
  str: String;
begin

  LogASM65(a,comment);
  if optimizeCode then
  begin
    // Add to the optimize buffer.
    i := High(OptimizeBuf);
    OptimizeBuf[i] := a;
    SetLength(OptimizeBuf, i + 2);

  end else begin

    if not IsASM65BufferEmpty
    then
      begin
        // DebugCall('OptimizeASM.Begin',OptimizeBufToString );
        OptimizeASM(CodeSize, IsInterrupt);
        // DebugCall('OptimizeASM.End',OptimizeBufToString );
      end
    else
      begin

        str := a;

        // Align comment to existing spaces and tabs
        if comment <> '' then
        begin

          len := 0;

          for i := 1 to length(a) do
            if a[i] = #9 then
              Inc(len, TAB_WIDTH - (len mod TAB_WIDTH))
            else
              if not (a[i] in [CR, LF]) then Inc(len);

          while len < COMMENT_COLUMN do
          begin
            str := str + #9;
            Inc(len, TAB_WIDTH);
          end;

          str := str + comment;

        end;

        WriteOut(str);

      end;
  end;

end;  //asm65


// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------


end.
