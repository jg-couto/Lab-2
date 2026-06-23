program Factor;
{ Fatoracao em numeros primos.
  Recebe um inteiro via linha de comando e imprime seus fatores primos.
  Exemplo: factor 84 -> 2 2 3 7 }
var
  n: integer;
  d: integer;

begin
  if argc < 1 then
    writeln('Uso: factor <numero>')
  else
  begin
    n := argv[0];
    d := 2;
    while n > 1 do
    begin
      while n mod d = 0 do
      begin
        write(d);
        write(' ');
        n := n div d
      end;
      d := d + 1
    end;
    writeln('')
  end
end.
