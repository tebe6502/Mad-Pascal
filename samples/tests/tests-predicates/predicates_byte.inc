
procedure test_byte_bool;

type
 TElem = byte;

const
value = 10;

var
	i0: byte;

	tb: array [0..31] of byte;
	bf: array [0..300] of byte;

function pp: byte;
begin

 Result := value;

end;


begin

write('BYTE BOOLEAN');

i:=3;
tb[3]:=value;
bf[3]:=value;

i0:=value;

c:=0;
res:=0;

msk:=1;

ok := i0 >= High(byte); check(ok);
ok := i0 > High(byte); check(ok);
ok := i0 <= High(byte); check(ok);
ok := i0 < High(byte); check(ok);

ok := TElem(i0+1) >= Low(byte); check(ok);
ok := TElem(i0+1) > Low(byte); check(ok);
ok := TElem(i0+1) <= Low(byte); check(ok);
ok := TElem(i0+1) < Low(byte); check(ok);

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


procedure test_byte_if;

type
 TElem = byte;

const
value = 10;

var
	i0: byte;

	tb: array [0..31] of byte;
	bf: array [0..300] of byte;

function pp: byte;
begin

 Result := value;

end;


begin

write('BYTE IF');

i:=3;
tb[3]:=value;
bf[3]:=value;

i0:=value;

c:=0;
res:=0;

msk:=1;

if i0 >= High(byte) then ok:=true; check(ok);
if i0 > High(byte) then ok:=true; check(ok);
if i0 <= High(byte) then ok:=true; check(ok);
if i0 < High(byte) then ok:=true; check(ok);

if TElem(i0+1) >= Low(byte) then ok:=true; check(ok);
if TElem(i0+1) > Low(byte) then ok:=true; check(ok);
if TElem(i0+1) <= Low(byte) then ok:=true; check(ok);
if TElem(i0+1) < Low(byte) then ok:=true; check(ok);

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


procedure test_byte_bool_0;

type
 TElem = byte;

const
value = 0;

var
	i0: byte;

	tb: array [0..31] of byte;
	bf: array [0..300] of byte;

function pp: byte;
begin

 Result := value;

end;


begin

write('BYTE BOOLEAN #0');

i:=3;
tb[3]:=value;
bf[3]:=value;

i0:=value;

c:=0;
res:=0;

msk:=1;

ok := i0 >= High(byte); check(ok);
ok := i0 > High(byte); check(ok);
ok := i0 <= High(byte); check(ok);
ok := i0 < High(byte); check(ok);

ok := TElem(i0+1) >= Low(byte); check(ok);
ok := TElem(i0+1) > Low(byte); check(ok);
ok := TElem(i0+1) <= Low(byte); check(ok);
ok := TElem(i0+1) < Low(byte); check(ok);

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


procedure test_byte_if_0;

type
 TElem = byte;

const
value = 0;

var
	i0: byte;

	tb: array [0..31] of byte;
	bf: array [0..300] of byte;

function pp: byte;
begin

 Result := value;

end;


begin

write('BYTE IF #0');

i:=3;
tb[3]:=value;
bf[3]:=value;

i0:=value;

c:=0;
res:=0;

msk:=1;

if i0 >= High(byte) then ok:=true; check(ok);
if i0 > High(byte) then ok:=true; check(ok);
if i0 <= High(byte) then ok:=true; check(ok);
if i0 < High(byte) then ok:=true; check(ok);

if TElem(i0+1) >= Low(byte) then ok:=true; check(ok);
if TElem(i0+1) > Low(byte) then ok:=true; check(ok);
if TElem(i0+1) <= Low(byte) then ok:=true; check(ok);
if TElem(i0+1) < Low(byte) then ok:=true; check(ok);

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

