program PiDigits;
{ Calcula os primeiros n digitos decimais de Pi usando a formula de
  Machin: PI/4 = 4*arctan(1/5) - arctan(1/239), com arctan(1/x)
  calculado por serie de Taylor em aritmetica de ponto fixo
  (escala por potencia de 10). Esta serie converge muito mais
  rapido que Leibniz simples (cada termo cai por um fator de
  1/x^2), permitindo obter muitos digitos corretos com poucos
  termos mesmo sem numeros de ponto flutuante. }
var
  n: integer;
  scale: integer;
  i: integer;
  digit: integer;
  divisor: integer;
  pi_scaled: integer;
  arctan5: integer;
  arctan239: integer;

function arctan_term(x: integer; scale: integer): integer;
var
  term: integer;
  power: integer;
  x2: integer;
  k: integer;
  denom: integer;
  sign: integer;
  total: integer;
begin
  { calcula arctan(1/x) * scale usando serie de Taylor:
    arctan(1/x) = 1/x - 1/(3x^3) + 1/(5x^5) - 1/(7x^7) + ... }
  x2 := x * x;
  power := scale div x;
  total := power;
  sign := 0 - 1;
  k := 1;
  while power > 0 do
  begin
    power := power div x2;
    denom := 2 * k + 1;
    term := power div denom;
    total := total + sign * term;
    sign := 0 - sign;
    k := k + 1
  end;
  arctan_term := total
end;

begin
  if argc < 1 then
    writeln('Uso: pidigits <n_digitos>')
  else
  begin
    n := argv[0];

    { Limite de seguranca: a linguagem usa inteiros de 64 bits (sem bignum),
      entao o numero maximo de digitos corretos e limitado pela capacidade
      do tipo integer (aproximadamente 18 digitos decimais). }
    if n > 12 then
      n := 12;

    { escala = 10^(n+4) para manter precisao extra (guard digits) }
    scale := 1;
    i := 0;
    while i < n + 4 do
    begin
      scale := scale * 10;
      i := i + 1
    end;

    arctan5 := arctan_term(5, scale);
    arctan239 := arctan_term(239, scale);

    { PI = 16*arctan(1/5) - 4*arctan(1/239) }
    pi_scaled := 16 * arctan5 - 4 * arctan239;

    write('3.');

    divisor := scale div 10;
    pi_scaled := pi_scaled mod scale;
    if pi_scaled < 0 then
      pi_scaled := pi_scaled + scale;

    i := 0;
    while i < n do
    begin
      digit := pi_scaled div divisor;
      write(digit);
      pi_scaled := pi_scaled mod divisor;
      divisor := divisor div 10;
      i := i + 1
    end;
    writeln('')
  end
end.
