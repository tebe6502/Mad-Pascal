
procedure test_INTEGER_bool;

type
 TElem = INTEGER;

const
value = 10;

var
	i0: INTEGER;

	tb: array [0..31] of INTEGER;
	bf: array [0..300] of INTEGER;

function pp: INTEGER;
begin

 Result := value;

end;


begin

write('INTEGER BOOLEAN');

i:=3;
tb[3]:=value;
bf[3]:=value;

i0:=value;

c:=0;
res:=0;

msk:=1;

ok := i0 >= High(INTEGER); check(ok);
ok := i0 > High(INTEGER); check(ok);
ok := i0 <= High(INTEGER); check(ok);
ok := i0 < High(INTEGER); check(ok);

ok := TElem(i0+1) >= Low(INTEGER); check(ok);
ok := TElem(i0+1) > Low(INTEGER); check(ok);
ok := TElem(i0+1) <= Low(INTEGER); check(ok);
ok := TElem(i0+1) < Low(INTEGER); check(ok);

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


procedure test_INTEGER_if;

type
 TElem = INTEGER;

const
value = 10;

var
	i0: INTEGER;

	tb: array [0..31] of INTEGER;
	bf: array [0..300] of INTEGER;

function pp: INTEGER;
begin

 Result := value;

end;


begin

write('INTEGER IF');

i:=3;
tb[3]:=value;
bf[3]:=value;

i0:=value;

c:=0;
res:=0;

msk:=1;

if i0 >= High(INTEGER) then ok:=true; check(ok);
if i0 > High(INTEGER) then ok:=true; check(ok);
if i0 <= High(INTEGER) then ok:=true; check(ok);
if i0 < High(INTEGER) then ok:=true; check(ok);

if TElem(i0+1) >= Low(INTEGER) then ok:=true; check(ok);
if TElem(i0+1) > Low(INTEGER) then ok:=true; check(ok);
if TElem(i0+1) <= Low(INTEGER) then ok:=true; check(ok);
if TElem(i0+1) < Low(INTEGER) then ok:=true; check(ok);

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


procedure test_INTEGER_bool_0;

type
 TElem = INTEGER;

const
value = 0;

var
	i0: INTEGER;

	tb: array [0..31] of INTEGER;
	bf: array [0..300] of INTEGER;

function pp: INTEGER;
begin

 Result := value;

end;


begin

write('INTEGER BOOLEAN #0');

i:=3;
tb[3]:=value;
bf[3]:=value;

i0:=value;

c:=0;
res:=0;

msk:=1;

ok := i0 >= High(INTEGER); check(ok);
ok := i0 > High(INTEGER); check(ok);
ok := i0 <= High(INTEGER); check(ok);
ok := i0 < High(INTEGER); check(ok);

ok := TElem(i0+1) >= Low(INTEGER); check(ok);
ok := TElem(i0+1) > Low(INTEGER); check(ok);
ok := TElem(i0+1) <= Low(INTEGER); check(ok);
ok := TElem(i0+1) < Low(INTEGER); check(ok);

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


procedure test_INTEGER_if_0;

type
 TElem = INTEGER;

const
value = 0;

var
	i0: INTEGER;

	tb: array [0..31] of INTEGER;
	bf: array [0..300] of INTEGER;

function pp: INTEGER;
begin

 Result := value;

end;


begin

write('INTEGER IF #0');

i:=3;
tb[3]:=value;
bf[3]:=value;

i0:=value;

c:=0;
res:=0;

msk:=1;

if i0 >= High(INTEGER) then ok:=true; check(ok);
if i0 > High(INTEGER) then ok:=true; check(ok);
if i0 <= High(INTEGER) then ok:=true; check(ok);
if i0 < High(INTEGER) then ok:=true; check(ok);

if TElem(i0+1) >= Low(INTEGER) then ok:=true; check(ok);
if TElem(i0+1) > Low(INTEGER) then ok:=true; check(ok);
if TElem(i0+1) <= Low(INTEGER) then ok:=true; check(ok);
if TElem(i0+1) < Low(INTEGER) then ok:=true; check(ok);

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

