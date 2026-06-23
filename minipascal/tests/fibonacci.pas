program Fibonacci;
{ Calcula o n-esimo numero da sequencia de Fibonacci.
  Recebe n via linha de comando.
  Convencao: fib(0) = 0, fib(1) = 1, fib(2) = 1, fib(3) = 2, ... }
var
  n: integer;
  a: integer;
  b: integer;
  i: integer;
  tmp: integer;

begin
  if argc < 1 then
    writeln('Uso: fibonacci <n>')
  else
  begin
    n := argv[0];
    a := 0;
    b := 1;

    if n = 0 then
      writeln(a)
    else
    begin
      i := 1;
      while i < n do
      begin
        tmp := a + b;
        a := b;
        b := tmp;
        i := i + 1
      end;
      writeln(b)
    end
  end
end.
