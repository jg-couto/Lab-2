program HelloTest;
var
  x, y: integer;
var
  flag: boolean;

function soma(a: integer; b: integer): integer;
begin
  soma := a + b
end;

begin
  x := 10;
  y := 5;
  flag := x > y;
  writeln('Mini-Pascal Compiler - teste basico');
  write('x + y = ');
  writeln(soma(x, y));
  if flag then
    writeln('x e maior que y')
  else
    writeln('x nao e maior que y');
  write('Contagem: ');
  for x := 1 to 5 do
    write(x);
  writeln('')
end.
