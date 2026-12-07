uses crt;

var
 i, res: byte;
 c, msk: cardinal;
 
 ok: Boolean;


procedure check(a: Boolean);
begin

 if a then c:=c or msk;
 
 inc(res);
 msk:=msk shl 1;
 
 ok:=false;

end;

{$i predicates_shortint.inc}
{$i predicates_smallint.inc}
{$i predicates_integer.inc}


begin
{
 test_shortint_bool;
 test_shortint_if;
 test_shortint_bool_0;
 test_shortint_if_0;

 writeln;
 
 test_smallint_bool;
 test_smallint_if;
 test_smallint_bool_0;
 test_smallint_if_0;

 writeln;
}
 test_integer_bool;
// test_integer_if;
// test_integer_bool_0;
// test_integer_if_0;

 repeat until keypressed;

end.