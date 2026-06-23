program RecursionTest;
{ Testa chamadas de funcao recursivas, validando que o nome da
  funcao nao e sombreado pela variavel de retorno implicita
  dentro do proprio corpo (bug real encontrado e corrigido
  durante o desenvolvimento deste compilador). }
var
  n: integer;

function fat(k: integer): integer;
begin
  if k <= 1 then
    fat := 1
  else
    fat := k * fat(k - 1)
end;

begin
  if argc < 1 then
    n := 5
  else
    n := argv[0];
  writeln(fat(n))
end.
