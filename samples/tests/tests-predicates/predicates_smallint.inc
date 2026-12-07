
procedure test_smallint_bool;

type
 TElem = smallint;

const
value = 10;

var
	i0: smallint;

	tb: array [0..31] of smallint;
	bf: array [0..300] of smallint;

function pp: smallint;
begin

 Result := value;

end;


begin

write('SMALLINT BOOLEAN');

i:=3;
tb[3]:=value;
bf[3]:=value;

i0:=value;

c:=0;
res:=0;

msk:=1;

ok := i0 >= High(smallint); check(ok);
ok := i0 > High(smallint); check(ok);
ok := i0 <= High(smallint); check(ok);
ok := i0 < High(smallint); check(ok);

ok := TElem(i0+1) >= Low(smallint); check(ok);
ok := TElem(i0+1) > Low(smallint); check(ok);
ok := TElem(i0+1) <= Low(smallint); check(ok);
ok := TElem(i0+1) < Low(smallint); check(ok);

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


procedure test_smallint_if;

type
 TElem = smallint;

const
value = 10;

var
	i0: smallint;

	tb: array [0..31] of smallint;
	bf: array [0..300] of smallint;

function pp: smallint;
begin

 Result := value;

end;


begin

write('SMALLINT IF');

i:=3;
tb[3]:=value;
bf[3]:=value;

i0:=value;

c:=0;
res:=0;

msk:=1;

if i0 >= High(smallint) then ok:=true; check(ok);
if i0 > High(smallint) then ok:=true; check(ok);
if i0 <= High(smallint) then ok:=true; check(ok);
if i0 < High(smallint) then ok:=true; check(ok);

if TElem(i0+1) >= Low(smallint) then ok:=true; check(ok);
if TElem(i0+1) > Low(smallint) then ok:=true; check(ok);
if TElem(i0+1) <= Low(smallint) then ok:=true; check(ok);
if TElem(i0+1) < Low(smallint) then ok:=true; check(ok);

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


procedure test_smallint_bool_0;

type
 TElem = smallint;

const
value = 0;

var
	i0: smallint;

	tb: array [0..31] of smallint;
	bf: array [0..300] of smallint;

function pp: smallint;
begin

 Result := value;

end;


begin

write('SMALLINT BOOLEAN #0');

i:=3;
tb[3]:=value;
bf[3]:=value;

i0:=value;

c:=0;
res:=0;

msk:=1;

ok := i0 >= High(smallint); check(ok);
ok := i0 > High(smallint); check(ok);
ok := i0 <= High(smallint); check(ok);
ok := i0 < High(smallint); check(ok);

ok := TElem(i0+1) >= Low(smallint); check(ok);
ok := TElem(i0+1) > Low(smallint); check(ok);
ok := TElem(i0+1) <= Low(smallint); check(ok);
ok := TElem(i0+1) < Low(smallint); check(ok);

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


procedure test_smallint_if_0;

type
 TElem = smallint;

const
value = 0;

var
	i0: smallint;

	tb: array [0..31] of smallint;
	bf: array [0..300] of smallint;

function pp: smallint;
begin

 Result := value;

end;


begin

write('SMALLINT IF #0');

i:=3;
tb[3]:=value;
bf[3]:=value;

i0:=value;

c:=0;
res:=0;

msk:=1;

if i0 >= High(smallint) then ok:=true; check(ok);
if i0 > High(smallint) then ok:=true; check(ok);
if i0 <= High(smallint) then ok:=true; check(ok);
if i0 < High(smallint) then ok:=true; check(ok);

if TElem(i0+1) >= Low(smallint) then ok:=true; check(ok);
if TElem(i0+1) > Low(smallint) then ok:=true; check(ok);
if TElem(i0+1) <= Low(smallint) then ok:=true; check(ok);
if TElem(i0+1) < Low(smallint) then ok:=true; check(ok);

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

