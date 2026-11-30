program arrtest;

uses
  Crt, SysUtils;

type
 TString = string[32];

const
  N = 256;

var
  Passed: Integer = 0;
  Failed: Integer = 0;

procedure Check(Cond: Boolean; const TypeName, TestName: TString);
begin
  if Cond then
    Inc(Passed)
  else
  begin
    Inc(Failed);
    WriteLn('  BLAD: ', TypeName, ' ', TestName);
  end;
end;

// 64 losowych bitow; po obcieciu daje pelny zakres kazdego typu
function Random64: cardinal;
var
  i: byte;
begin
  Result := 0;
  for i := 1 to 4 do
    Result := (Result shl 16) or cardinal(Random(65536));
end;

procedure TestShortInt;
type
  TElem = ShortInt;
const
  TypeName = 'ShortInt';
  IsSigned = True;
{$I test_array.inc}

procedure TestByte;
type
  TElem = Byte;
const
  TypeName = 'Byte';
  IsSigned = False;
{$I test_array.inc}

procedure TestSmallInt;
type
  TElem = SmallInt;
const
  TypeName = 'SmallInt';
  IsSigned = True;
{$I test_array.inc}

procedure TestWord;
type
  TElem = Word;
const
  TypeName = 'Word';
  IsSigned = False;
{$I test_array.inc}

procedure TestLongInt;
type
  TElem = LongInt;
const
  TypeName = 'LongInt';
  IsSigned = True;
{$I test_array.inc}

procedure TestLongWord;
type
  TElem = LongWord;
const
  TypeName = 'LongWord';
  IsSigned = False;
{$I test_array.inc}


// ta sama pamiec widziana ze znakiem i bez znaku, konwersje miedzy typami
procedure TestMixed;
var
  U: array[0..255] of Byte;
  S: array[0..255] of ShortInt absolute U;
  W: array[0..255] of SmallInt;
  X: array[0..255] of Word;
  i: Byte;
  SumS, SumU: Integer;
  Ok1, Ok2, Ok3: Boolean;
begin
  WriteLn('Testy mieszane (ze znakiem / bez znaku)');
  SumS := 0;
  SumU := 0;
  Ok1 := True;
  Ok2 := True;
  Ok3 := True;
  for i := 0 to 255 do U[i] := i;
  for i := 0 to 255 do
  begin
    if i < 128 then
      Ok1 := Ok1 and (S[i] = i)
    else
      Ok1 := Ok1 and (S[i] = i - 256);
    W[i] := S[i];   // rozszerzenie ze znakiem
    X[i] := U[i];   // rozszerzenie zerami
    Ok2 := Ok2 and (Word(W[i]) shr 8 = Ord(i >= 128) * $FF);
    Ok3 := Ok3 and (X[i] shr 8 = 0);
    Inc(SumS, S[i]);
    Inc(SumU, U[i]);
  end;
  Check(Ok1, 'mieszane', 'reinterpretacja Byte -> ShortInt');
  Check(Ok2, 'mieszane', 'rozszerzenie ze znakiem');
  Check(Ok3, 'mieszane', 'rozszerzenie zerami');
  Check(SumS = -128, 'mieszane', 'suma ShortInt = -128');
  Check(SumU = 32640, 'mieszane', 'suma Byte = 32640');
end;

// przesuniecie arytmetyczne: shr w Pascalu NIE zachowuje znaku
procedure TestSar;
begin
  WriteLn('Przesuniecia arytmetyczne');
  Check(SarShortint(-128, 1) = -64, 'ShortInt', 'SarShortint');
  Check(SarSmallint(-32768, 4) = -2048, 'SmallInt', 'SarSmallint');
  Check(SarLongint(-1000, 3) = -125, 'LongInt', 'SarLongint');
end;

begin
  RandSeed := 12345;   // powtarzalne wyniki

  TestShortInt;
  TestByte;
  TestSmallInt;
  TestWord;

{
  TestLongInt;
  TestLongWord;
  TestMixed; 
  TestSar;
}
  WriteLn;
  WriteLn('Zaliczone: ', Passed, '   Bledy: ', Failed);

  repeat until keypressed;

end.