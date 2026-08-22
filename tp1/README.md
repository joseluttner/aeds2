# Trabalho Prático I — AEDS 2

Disciplina: Algoritmos e Estruturas de Dados II — PUC Minas (ICEI)

Enunciado completo em `enunciado.pdf`.

## Estrutura

Cada questão tem sua própria pasta com:
- `enunciado.md` — enunciado da questão (tipo exigido: iterativo/recursivo)
- `pubIn.txt` — exemplo de entrada
- `pubOut.txt` — saída esperada para esse exemplo

Você resolve cada questão em um único arquivo `.java` ou `.c` dentro da
pasta correspondente (regra do TP: um arquivo por questão).

## Regras principais

- Linguagem por questão: **Java** (apenas tipos primitivos + `MyIO`, `String`, `Scanner`; em `String` só `charAt(int)` e `length()`) **ou C** (apenas tipos primitivos + `stdio.h`/`stdlib.h`).
- **Um único arquivo por questão** (`.java` ou `.c`).
- Comentário obrigatório em todo método, no padrão Javadoc (mesmo em C) — método sem comentário útil perde 1 ponto.
- Métodos **recursivos**: sem laços de repetição, sem variáveis globais, sem parâmetros extras além dos do enunciado (exceto um contador), e usar a técnica dos dois métodos (um "de entrada" + um recursivo com o contador).
- Leitura de inteiro vazio/inválido → considera 0.
- Contagem de letras/vogais/consoantes ignora acentos e cedilha (só ASCII 'A'-'Z'/'a'-'z').
- Um único `return` por método, quando possível.
- Código de IA ou não autoral conta como cópia.

## Índice de questões

| # | Pasta | Questão | Tipo exigido | Status |
|---|-------|---------|--------------|--------|
| 1 | `q01_cifra_cesar` | Ciframento de César | iterativo | ☐ |
| 2 | `q02_alteracao_aleatoria` | Alteração Aleatória | iterativo | ☐ |
| 3 | `q03_is` | Is (vogais/consoantes/inteiro/real) | iterativo | ☐ |
| 4 | `q04_inversao_string` | Inversão de String | iterativo | ☐ |
| 5 | `q05_soma_digitos` | Soma de Dígitos | recursivo | ☐ |
| 6 | `q06_verificacao_anagrama` | Verificação de Anagrama | iterativo | ☐ |
| 7 | `q07_substring_sem_repeticao` | Substring Mais Longa Sem Repetição | iterativo | ☐ |
| 8 | `q08_validacao_senha` | Validação de Senha | iterativo | ☐ |
| 9 | `q09_cifra_cesar_recursivo` | Ciframento de César (recursivo) | recursivo | ☐ |
| 10 | `q10_is_recursivo` | Is (recursivo) | recursivo | ☐ |
| 11 | `q11_inversao_string_recursivo` | Inversão de String (recursivo) | recursivo | ☐ |
| 12 | `q12_soma_digitos_recursivo` | Soma de Dígitos (recursivo) | recursivo | ☐ |

> ⚠️ Nota: o enunciado pede a Q12 como "refaça Soma de Dígitos de forma recursiva", mas a Q5 já pede a mesma questão recursiva — pode ser uma repetição no enunciado do professor. Vale confirmar com ele (regra 4: exceções se negociam com o professor).
