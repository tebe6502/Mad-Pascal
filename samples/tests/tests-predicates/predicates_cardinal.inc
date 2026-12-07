
procedure test_CARDINAL_bool;

type
 TElem = CARDINAL;

const
value = 10;

var
	i0: CARDINAL;

	tb: array [0..31] of CARDINAL;
	bf: array [0..300] of CARDINAL;

function pp: CARDINAL;
begin

 Result := value;

end;


begin

write('CARDINAL BOOLEAN');

i:=3;
tb[3]:=value;
bf[3]:=value;

i0:=value;

c:=0;
res:=0;

msk:=1;

ok := i0 >= High(CARDINAL); check(ok);
ok := i0 > High(CARDINAL); check(ok);
ok := i0 <= High(CARDINAL); check(ok);
ok := i0 < High(CARDINAL); check(ok);

ok := TElem(i0+1) >= Low(CARDINAL); check(ok);
ok := TElem(i0+1) > Low(CARDINAL); check(ok);
ok := TElem(i0+1) <= Low(CARDINAL); check(ok);
ok := TElem(i0+1) < Low(CARDINAL); check(ok);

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

summary;
end;


procedure test_CARDINAL_if;

type
 TElem = CARDINAL;

const
value = 10;

var
	i0: CARDINAL;

	tb: array [0..31] of CARDINAL;
	bf: array [0..300] of CARDINAL;

function pp: CARDINAL;
begin

 Result := value;

end;


begin

write('CARDINAL IF');

i:=3;
tb[3]:=value;
bf[3]:=value;

i0:=value;

c:=0;
res:=0;

msk:=1;

if i0 >= High(CARDINAL) then ok:=true; check(ok);
if i0 > High(CARDINAL) then ok:=true; check(ok);
if i0 <= High(CARDINAL) then ok:=true; check(ok);
if i0 < High(CARDINAL) then ok:=true; check(ok);

if TElem(i0+1) >= Low(CARDINAL) then ok:=true; check(ok);
if TElem(i0+1) > Low(CARDINAL) then ok:=true; check(ok);
if TElem(i0+1) <= Low(CARDINAL) then ok:=true; check(ok);
if TElem(i0+1) < Low(CARDINAL) then ok:=true; check(ok);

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

summary;
end;


procedure test_CARDINAL_bool_0;

type
 TElem = CARDINAL;

const
value = 0;

var
	i0: CARDINAL;

	tb: array [0..31] of CARDINAL;
	bf: array [0..300] of CARDINAL;

function pp: CARDINAL;
begin

 Result := value;

end;


begin

write('CARDINAL BOOLEAN #0');

i:=3;
tb[3]:=value;
bf[3]:=value;

i0:=value;

c:=0;
res:=0;

msk:=1;

ok := i0 >= High(CARDINAL); check(ok);
ok := i0 > High(CARDINAL); check(ok);
ok := i0 <= High(CARDINAL); check(ok);
ok := i0 < High(CARDINAL); check(ok);

ok := TElem(i0+1) >= Low(CARDINAL); check(ok);
ok := TElem(i0+1) > Low(CARDINAL); check(ok);
ok := TElem(i0+1) <= Low(CARDINAL); check(ok);
ok := TElem(i0+1) < Low(CARDINAL); check(ok);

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

summary;
end;


procedure test_CARDINAL_if_0;

type
 TElem = CARDINAL;

const
value = 0;

var
	i0: CARDINAL;

	tb: array [0..31] of CARDINAL;
	bf: array [0..300] of CARDINAL;

function pp: CARDINAL;
begin

 Result := value;

end;


begin

write('CARDINAL IF #0');

i:=3;
tb[3]:=value;
bf[3]:=value;

i0:=value;

c:=0;
res:=0;

msk:=1;

if i0 >= High(CARDINAL) then ok:=true; check(ok);
if i0 > High(CARDINAL) then ok:=true; check(ok);
if i0 <= High(CARDINAL) then ok:=true; check(ok);
if i0 < High(CARDINAL) then ok:=true; check(ok);

if TElem(i0+1) >= Low(CARDINAL) then ok:=true; check(ok);
if TElem(i0+1) > Low(CARDINAL) then ok:=true; check(ok);
if TElem(i0+1) <= Low(CARDINAL) then ok:=true; check(ok);
if TElem(i0+1) < Low(CARDINAL) then ok:=true; check(ok);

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

summary;
end;

