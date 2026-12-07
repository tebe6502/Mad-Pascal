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


procedure summary;
begin

 GotoXY(24, WhereY);
 writeln(' ',c = $0FFF003C,' ', hexStr(c, 8));

end;


{$i predicates_byte.inc}
{$i predicates_word.inc}
{$i predicates_cardinal.inc}


begin

 test_byte_bool;
 test_byte_if;
 test_byte_bool_0;
 test_byte_if_0;

 writeln;

 test_word_bool;
 test_word_if;
 test_word_bool_0;
 test_word_if_0;

 writeln;

 test_cardinal_bool;
 test_cardinal_if;
 test_cardinal_bool_0;
 test_cardinal_if_0;

 repeat until keypressed;

end.