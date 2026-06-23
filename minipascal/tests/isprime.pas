program IsPrime;
{ Verificacao de numero primo.
  Recebe um inteiro via linha de comando e imprime true ou false. }
var
  n: integer;
  i: integer;
  is_p: boolean;

begin
  if argc < 1 then
    writeln('Uso: isprime <numero>')
  else
  begin
    n := argv[0];
    is_p := true;

    if n < 2 then
      is_p := false
    else
    begin
      i := 2;
      while (i * i <= n) and is_p do
      begin
        if n mod i = 0 then
          is_p := false;
        i := i + 1
      end
    end;

    if is_p then
      writeln('true')
    else
      writeln('false')
  end
end.
