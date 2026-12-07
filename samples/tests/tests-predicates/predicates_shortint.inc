
procedure test_shortint_bool;

type
 TElem = shortint;

const
value = 10;

var
	i0: shortint;

	tb: array [0..31] of shortint;
	bf: array [0..300] of shortint;

function pp: shortint;
begin

 Result := value;

end;


begin

write('SHORTINT BOOLEAN');

i:=3;
tb[3]:=value;
bf[3]:=value;

i0:=value;

c:=0;
res:=0;

msk:=1;

ok := i0 >= High(shortint); check(ok);
ok := i0 > High(shortint); check(ok);
ok := i0 <= High(shortint); check(ok);
ok := i0 < High(shortint); check(ok);

ok := TElem(i0+1) >= Low(shortint); check(ok);
ok := TElem(i0+1) > Low(shortint); check(ok);
ok := TElem(i0+1) <= Low(shortint); check(ok);
ok := TElem(i0+1) < Low(shortint); check(ok);

ok := pp > value; check(ok);
ok := tb[i] > value; check(ok);
ok := bf[i] > value; check(ok);
ok := i0 > value; check(ok);

ok := pp < value; check(ok);
ok := tb[i] < value; check(ok);
ok := bf[i] < value; check(ok);
ok := i0 < value; check(ok);

ok := pp >= value; check(ok);
ok := tb[i] >= value; check(ok);
ok := bf[i] >= value; check(ok);
ok := i0 >= value; check(ok);

ok := pp <= value; check(ok);
ok := tb[i] <= value; check(ok);
ok := bf[i] <= value; check(ok);
ok := i0 <= value; check(ok);

ok := pp = value; check(ok);
ok := tb[i] = value; check(ok);
ok := bf[i] = value; check(ok);
ok := i0 = value; check(ok);

ok := pp <> value; check(ok);
ok := tb[i] <> value; check(ok);
ok := bf[i] <> value; check(ok);
ok := i0 <> value; check(ok);

GotoXY(24, WhereY);
writeln(' ',c = $0FFF003C,' ', hexStr(c, 8));
end;


procedure test_shortint_if;

type
 TElem = shortint;

const
value = 10;

var
	i0: shortint;

	tb: array [0..31] of shortint;
	bf: array [0..300] of shortint;

function pp: shortint;
begin

 Result := value;

end;


begin

write('SHORTINT IF');

i:=3;
tb[3]:=value;
bf[3]:=value;

i0:=value;

c:=0;
res:=0;

msk:=1;

if i0 >= High(shortint) then ok:=true; check(ok);
if i0 > High(shortint) then ok:=true; check(ok);
if i0 <= High(shortint) then ok:=true; check(ok);
if i0 < High(shortint) then ok:=true; check(ok);

if TElem(i0+1) >= Low(shortint) then ok:=true; check(ok);
if TElem(i0+1) > Low(shortint) then ok:=true; check(ok);
if TElem(i0+1) <= Low(shortint) then ok:=true; check(ok);
if TElem(i0+1) < Low(shortint) then ok:=true; check(ok);

if pp > value then ok:=true; check(ok);
if tb[i] > value then ok:=true; check(ok);
if bf[i] > value then ok:=true; check(ok);
if i0 > value then ok:=true; check(ok);

if pp < value then ok:=true; check(ok);
if tb[i] < value then ok:=true; check(ok);
if bf[i] < value then ok:=true; check(ok);
if i0 < value then ok:=true; check(ok);

if pp >= value then ok:=true; check(ok);
if tb[i] >= value then ok:=true; check(ok);
if bf[i] >= value then ok:=true; check(ok);
if i0 >= value then ok:=true; check(ok);

if pp <= value then ok:=true; check(ok);
if tb[i] <= value then ok:=true; check(ok);
if bf[i] <= value then ok:=true; check(ok);
if i0 <= value then ok:=true; check(ok);

if pp = value then ok:=true; check(ok);
if tb[i] = value then ok:=true; check(ok);
if bf[i] = value then ok:=true; check(ok);
if i0 = value then ok:=true; check(ok);

if pp <> value then ok:=true; check(ok);
if tb[i] <> value then ok:=true; check(ok);
if bf[i] <> value then ok:=true; check(ok);
if i0 <> value then ok:=true; check(ok);

GotoXY(24, WhereY);
writeln(' ',c = $0FFF003C,' ', hexStr(c, 8));
end;


procedure test_shortint_bool_0;

type
 TElem = shortint;

const
value = 0;

var
	i0: shortint;

	tb: array [0..31] of shortint;
	bf: array [0..300] of shortint;

function pp: shortint;
begin

 Result := value;

end;


begin

write('SHORTINT BOOLEAN #0');

i:=3;
tb[3]:=value;
bf[3]:=value;

i0:=value;

c:=0;
res:=0;

msk:=1;

ok := i0 >= High(shortint); check(ok);
ok := i0 > High(shortint); check(ok);
ok := i0 <= High(shortint); check(ok);
ok := i0 < High(shortint); check(ok);

ok := TElem(i0+1) >= Low(shortint); check(ok);
ok := TElem(i0+1) > Low(shortint); check(ok);
ok := TElem(i0+1) <= Low(shortint); check(ok);
ok := TElem(i0+1) < Low(shortint); check(ok);

ok := pp > value; check(ok);
ok := tb[i] > value; check(ok);
ok := bf[i] > value; check(ok);
ok := i0 > value; check(ok);

ok := pp < value; check(ok);
ok := tb[i] < value; check(ok);
ok := bf[i] < value; check(ok);
ok := i0 < value; check(ok);

ok := pp >= value; check(ok);
ok := tb[i] >= value; check(ok);
ok := bf[i] >= value; check(ok);
ok := i0 >= value; check(ok);

ok := pp <= value; check(ok);
ok := tb[i] <= value; check(ok);
ok := bf[i] <= value; check(ok);
ok := i0 <= value; check(ok);

ok := pp = value; check(ok);
ok := tb[i] = value; check(ok);
ok := bf[i] = value; check(ok);
ok := i0 = value; check(ok);

ok := pp <> value; check(ok);
ok := tb[i] <> value; check(ok);
ok := bf[i] <> value; check(ok);
ok := i0 <> value; check(ok);

GotoXY(24, WhereY);
writeln(' ',c = $0FFF003C,' ', hexStr(c, 8));
end;


procedure test_shortint_if_0;

type
 TElem = shortint;

const
value = 0;

var
	i0: shortint;

	tb: array [0..31] of shortint;
	bf: array [0..300] of shortint;

function pp: shortint;
begin

 Result := value;

end;


begin

write('SHORTINT IF #0');

i:=3;
tb[3]:=value;
bf[3]:=value;

i0:=value;

c:=0;
res:=0;

msk:=1;

if i0 >= High(shortint) then ok:=true; check(ok);
if i0 > High(shortint) then ok:=true; check(ok);
if i0 <= High(shortint) then ok:=true; check(ok);
if i0 < High(shortint) then ok:=true; check(ok);

if TElem(i0+1) >= Low(shortint) then ok:=true; check(ok);
if TElem(i0+1) > Low(shortint) then ok:=true; check(ok);
if TElem(i0+1) <= Low(shortint) then ok:=true; check(ok);
if TElem(i0+1) < Low(shortint) then ok:=true; check(ok);

if pp > value then ok:=true; check(ok);
if tb[i] > value then ok:=true; check(ok);
if bf[i] > value then ok:=true; check(ok);
if i0 > value then ok:=true; check(ok);

if pp < value then ok:=true; check(ok);
if tb[i] < value then ok:=true; check(ok);
if bf[i] < value then ok:=true; check(ok);
if i0 < value then ok:=true; check(ok);

if pp >= value then ok:=true; check(ok);
if tb[i] >= value then ok:=true; check(ok);
if bf[i] >= value then ok:=true; check(ok);
if i0 >= value then ok:=true; check(ok);

if pp <= value then ok:=true; check(ok);
if tb[i] <= value then ok:=true; check(ok);
if bf[i] <= value then ok:=true; check(ok);
if i0 <= value then ok:=true; check(ok);

if pp = value then ok:=true; check(ok);
if tb[i] = value then ok:=true; check(ok);
if bf[i] = value then ok:=true; check(ok);
if i0 = value then ok:=true; check(ok);

if pp <> value then ok:=true; check(ok);
if tb[i] <> value then ok:=true; check(ok);
if bf[i] <> value then ok:=true; check(ok);
if i0 <> value then ok:=true; check(ok);

GotoXY(24, WhereY);
writeln(' ',c = $0FFF003C,' ', hexStr(c, 8));
end;

