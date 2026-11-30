// arrtest.inc - wspolne cialo testu, dolaczane przez {$I arrtest.inc}
// Wymaga wczesniej: TElem, TypeName, IsSigned

type
  TArr = array[0..N - 1] of TElem;

procedure FillRandom(var A: TArr);
var
  i: byte;
begin
  for i := 0 to N - 1 do
    A[i] := TElem(Random64);
  // wartosci graniczne
  A[0] := Low(TElem);
  A[1] := High(TElem);
  A[2] := TElem(0);
  A[3] := TElem(1);
  A[4] := TElem(not TElem(0));   // -1 lub High(TElem)
end;

procedure Sort(var A: TArr; L, R: Integer);
var
  i, j: smallint;
  P, Tmp: TElem;
begin
  i := L;
  j := R;
  P := A[(L + R) div 2];
  repeat
    while A[i] < P do Inc(i);
    while A[j] > P do Dec(j);
    if i <= j then
    begin
      Tmp := A[i];
      A[i] := A[j];
      A[j] := Tmp;
      Inc(i);
      Dec(j);
    end;
  until i > j;
  if L < j then Sort(A, L, j);
  if i < R then Sort(A, i, R);
end;

function Same(const A, B: TArr): Boolean;
var
  i: byte;
begin
  for i := 0 to N - 1 do
    if A[i] <> B[i] then
      Exit(False);
  Result := True;
end;


var
  A, B, C, D: TArr;
  i: byte;
  MinV, MaxV, V, MinusOne: TElem;
  Sum1, Sum2: cardinal;
  Ok1, Ok2, Ok3: Boolean;
begin
  MinusOne := TElem(not TElem(0));   // same jedynki
  
  writeln(TypeName ,' ', SizeOf(TElem), ' ', SizeOf(TArr), ' ',IntToStr(Low(TElem)),' ', IntToStr(High(TElem)));

  FillRandom(A);
  FillRandom(B);

  // zakres i znak
  if IsSigned then
    Check((Low(TElem) < 0) and (A[4] < A[2]), TypeName, 'znak: -1 < 0')
  else
    Check((Low(TElem) = 0) and (A[4] > A[2]), TypeName, 'bez znaku: -1 > 0');

  Check(A[4] = MinusOne, TypeName, '-1 = same jedynki');

  // przepelnienie
  V := High(TElem); Inc(V);
  Check(V = Low(TElem), TypeName, 'High+1 = Low');
  V := Low(TElem); Dec(V);
  Check(V = High(TElem), TypeName, 'Low-1 = High');

  // kopiowanie i porownanie
  C := A;
  Check(Same(A, C), TypeName, 'kopiowanie tablicy');
  FillChar(C, SizeOf(C), 0);
  Ok1 := True;
  for i := 0 to N - 1 do
    Ok1 := Ok1 and (C[i] = 0);
  Check(Ok1, TypeName, 'FillChar 0');
  Move(A, C, SizeOf(A));
  Check(Same(A, C), TypeName, 'Move');

  // dodawanie i odejmowanie: (a + b) - b = a
  for i := 0 to N - 1 do C[i] := TElem(A[i] + B[i]);
  for i := 0 to N - 1 do D[i] := TElem(C[i] - B[i]);
  Check(Same(A, D), TypeName, '(a+b)-b = a');

  // negacja: a + (-a) = 0, -a = (not a) + 1
  Ok1 := True;
  Ok2 := True;
  for i := 0 to N - 1 do
  begin
    V := TElem(0 - A[i]);
    Ok1 := Ok1 and (TElem(A[i] + V) = TElem(0));   
    Ok2 := Ok2 and (V = TElem(TElem(not A[i]) + 1));
  end;
  Check(Ok1, TypeName, 'a+(-a) = 0');
  Check(Ok2, TypeName, '-a = not a + 1');

  // mnozenie: przemiennosc, a*2 = a+a, a*3 = a+a+a
  Ok1 := True;
  Ok2 := True;
  Ok3 := True;
  for i := 0 to N - 1 do
  begin
    Ok1 := Ok1 and (TElem(A[i] * B[i]) = TElem(B[i] * A[i]));
    Ok2 := Ok2 and (TElem(A[i] * 2) = TElem(A[i] + A[i]));
    Ok3 := Ok3 and (TElem(A[i] * 3) = TElem(TElem(A[i] + A[i]) + A[i]));
  end;
  Check(Ok1, TypeName, 'a*b = b*a');
  Check(Ok2, TypeName, 'a*2 = a+a');
  Check(Ok3, TypeName, 'a*3 = a+a+a');

  // dzielenie: (a div b)*b + (a mod b) = a
  Ok1 := True;
  for i := 0 to N - 1 do
  begin
    if B[i] = 0 then Continue;
    // Low(TElem) div -1 nie miesci sie w typie (moze zglosic wyjatek)
    if IsSigned and (A[i] = Low(TElem)) and (B[i] = MinusOne) then Continue;
    Ok1 := Ok1 and
      (TElem(TElem(TElem(A[i] div B[i]) * B[i]) + TElem(A[i] mod B[i])) = A[i]);
  end;
  Check(Ok1, TypeName, 'dzielenie i modulo');

  // operacje bitowe
  for i := 0 to N - 1 do C[i] := TElem(A[i] xor B[i]);
  for i := 0 to N - 1 do D[i] := TElem(C[i] xor B[i]);
  Check(Same(A, D), TypeName, 'xor dwukrotnie');

  Ok1 := True;
  Ok2 := True;
  Ok3 := True;
  for i := 0 to N - 1 do
  begin
    Ok1 := Ok1 and (TElem(not TElem(not A[i])) = A[i]);
    // De Morgan
    Ok2 := Ok2 and (TElem(not TElem(A[i] and B[i])) = TElem(TElem(not A[i]) or TElem(not B[i])));
    Ok3 := Ok3 and (TElem(A[i] shl 1) = TElem(A[i] + A[i]));    
  end;
  Check(Ok1, TypeName, 'not not a = a');
  Check(Ok2, TypeName, 'prawo De Morgana');
  Check(Ok3, TypeName, 'shl 1 = a+a');

  // sortowanie: kolejnosc + zachowana suma kontrolna
  C := A;
  Sort(C, 0, N - 1);
  Ok1 := True;
  for i := 1 to N - 1 do
    Ok1 := Ok1 and (C[i - 1] <= C[i]);
  Check(Ok1, TypeName, 'sortowanie - kolejnosc');

  Sum1 := 0;
  Sum2 := 0;
  for i := 0 to N - 1 do
  begin
    Sum1 := Sum1 + cardinal(A[i]);
    Sum2 := Sum2 + cardinal(C[i]);
  end;
  Check(Sum1 = Sum2, TypeName, 'sortowanie - suma');

  // min/max liniowo kontra posortowana tablica
  MinV := A[0];
  MaxV := A[0];
  for i := 1 to N - 1 do
  begin
    if A[i] < MinV then MinV := A[i];
    if A[i] > MaxV then MaxV := A[i];
  end;
  Check((MinV = C[0]) and (MinV = Low(TElem)), TypeName, 'minimum');
  Check((MaxV = C[N - 1]) and (MaxV = High(TElem)), TypeName, 'maksimum');
end;
