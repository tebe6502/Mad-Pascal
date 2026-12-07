
procedure test_WORD_bool;

type
 TElem = WORD;

const
value = 10;

var
	i0: WORD;

	tb: array [0..31] of WORD;
	bf: array [0..300] of WORD;

function pp: WORD;
begin

 Result := value;

end;


begin

write('WORD BOOLEAN');

i:=3;
tb[3]:=value;
bf[3]:=value;

i0:=value;

c:=0;
res:=0;

msk:=1;

ok := i0 >= High(WORD); check(ok);
ok := i0 > High(WORD); check(ok);
ok := i0 <= High(WORD); check(ok);
ok := i0 < High(WORD); check(ok);

ok := TElem(i0+1) >= Low(WORD); check(ok);
ok := TElem(i0+1) > Low(WORD); check(ok);
ok := TElem(i0+1) <= Low(WORD); check(ok);
ok := TElem(i0+1) < Low(WORD); check(ok);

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


procedure test_WORD_if;

type
 TElem = WORD;

const
value = 10;

var
	i0: WORD;

	tb: array [0..31] of WORD;
	bf: array [0..300] of WORD;

function pp: WORD;
begin

 Result := value;

end;


begin

write('WORD IF');

i:=3;
tb[3]:=value;
bf[3]:=value;

i0:=value;

c:=0;
res:=0;

msk:=1;

if i0 >= High(WORD) then ok:=true; check(ok);
if i0 > High(WORD) then ok:=true; check(ok);
if i0 <= High(WORD) then ok:=true; check(ok);
if i0 < High(WORD) then ok:=true; check(ok);

if TElem(i0+1) >= Low(WORD) then ok:=true; check(ok);
if TElem(i0+1) > Low(WORD) then ok:=true; check(ok);
if TElem(i0+1) <= Low(WORD) then ok:=true; check(ok);
if TElem(i0+1) < Low(WORD) then ok:=true; check(ok);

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


procedure test_WORD_bool_0;

type
 TElem = WORD;

const
value = 0;

var
	i0: WORD;

	tb: array [0..31] of WORD;
	bf: array [0..300] of WORD;

function pp: WORD;
begin

 Result := value;

end;


begin

write('WORD BOOLEAN #0');

i:=3;
tb[3]:=value;
bf[3]:=value;

i0:=value;

c:=0;
res:=0;

msk:=1;

ok := i0 >= High(WORD); check(ok);
ok := i0 > High(WORD); check(ok);
ok := i0 <= High(WORD); check(ok);
ok := i0 < High(WORD); check(ok);

ok := TElem(i0+1) >= Low(WORD); check(ok);
ok := TElem(i0+1) > Low(WORD); check(ok);
ok := TElem(i0+1) <= Low(WORD); check(ok);
ok := TElem(i0+1) < Low(WORD); check(ok);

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


procedure test_WORD_if_0;

type
 TElem = WORD;

const
value = 0;

var
	i0: WORD;

	tb: array [0..31] of WORD;
	bf: array [0..300] of WORD;

function pp: WORD;
begin

 Result := value;

end;


begin

write('WORD IF #0');

i:=3;
tb[3]:=value;
bf[3]:=value;

i0:=value;

c:=0;
res:=0;

msk:=1;

if i0 >= High(WORD) then ok:=true; check(ok);
if i0 > High(WORD) then ok:=true; check(ok);
if i0 <= High(WORD) then ok:=true; check(ok);
if i0 < High(WORD) then ok:=true; check(ok);

if TElem(i0+1) >= Low(WORD) then ok:=true; check(ok);
if TElem(i0+1) > Low(WORD) then ok:=true; check(ok);
if TElem(i0+1) <= Low(WORD) then ok:=true; check(ok);
if TElem(i0+1) < Low(WORD) then ok:=true; check(ok);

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

