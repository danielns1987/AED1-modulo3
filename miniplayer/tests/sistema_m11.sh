#!/bin/sh
# Teste de sistema M11: duas execucoes do binario + arquivo invalido.
# Uso: sh sistema_m11.sh ./miniplayer
# Cria e remove arquivos temporarios em um diretorio proprio.
BIN="${1:-./miniplayer}"
BIN="$(cd "$(dirname "$BIN")" && pwd)/$(basename "$BIN")"
T="$(mktemp -d)"
trap 'rm -rf "$T"' EXIT
cd "$T" || exit 1
falhas=0

ok()   { echo "[OK]   $1"; }
erro() { echo "[FALHA] $1"; falhas=$((falhas + 1)); }

# Execucao 1: cadastra A,B,C, roda o cenario obrigatorio e salva.
printf '1\n1\nA\nArtA\n60\n1\n2\nB\nArtB\n125\n1\n3\nC\nArtC\n200\n4\n1\n6\n2\n6\n3\n8\n9\n7\n10\n9\n8\n10\n7\n11\n\n0\n' \
  | "$BIN" > exec1.out 2>&1
[ $? -eq 0 ] && ok "execucao 1 terminou com codigo 0" || erro "execucao 1 codigo != 0"
grep -q "Nao ha musica para avancar" exec1.out && ok "avancar falha apos proximo (avanco invalidado)" || erro "avancar deveria falhar"
grep -q "Proxima: (nenhuma)" exec1.out && ok "fila vazia ao final" || erro "fila deveria estar vazia"
printf '1;A;ArtA;60\n2;B;ArtB;125\n3;C;ArtC;200\n' > esperado.txt
cmp -s biblioteca.txt esperado.txt && ok "arquivo M10 com campos e ordem corretos" || erro "conteudo de biblioteca.txt diferente do esperado"

# Execucao 2 (processo novo): carrega, confere lista e sessao vazia.
printf '12\n\n2\n5\n7\n0\n' | "$BIN" > exec2.out 2>&1
[ $? -eq 0 ] && ok "execucao 2 terminou com codigo 0" || erro "execucao 2 codigo != 0"
grep -q "3 musica(s)" exec2.out && ok "3 musicas recuperadas" || erro "recuperacao falhou"
grep -q "Atual: (nenhuma)" exec2.out && ok "player novo, sem musica atual" || erro "player deveria iniciar vazio"
grep -q "Proxima: (nenhuma)" exec2.out && ok "fila nao persistida" || erro "fila deveria iniciar vazia"

# Arquivo invalido: sessao em memoria deve permanecer intacta.
printf '1;Bom;Art;10\nlinha ruim\n' > ruim.txt
printf '1\n9\nX\nY\n30\n4\n1\n12\nruim.txt\n2\n5\n0\n' | "$BIN" > exec3.out 2>&1
[ $? -eq 0 ] && ok "execucao 3 terminou com codigo 0" || erro "execucao 3 codigo != 0"
grep -q "Sessao preservada" exec3.out && ok "carga invalida recusada" || erro "carga invalida deveria ser recusada"
grep -q "id=9 | X | Y" exec3.out && ok "musica e atual preservados apos falha" || erro "sessao foi alterada pela carga invalida"

# EOF sem a opcao 0: encerra sem travar.
printf '1\n5\n' | "$BIN" > /dev/null 2>&1
[ $? -eq 0 ] && ok "EOF encerra com limpeza" || erro "EOF encerrou com erro"

echo "falhas: $falhas"
[ "$falhas" -eq 0 ]
