# Questão 2 — Alteração Aleatória

**Tipo exigido:** iterativo

Crie um método **iterativo** que recebe uma string, sorteia duas letras
minúsculas aleatórias (código ASCII entre 'a' e 'z'), substitui todas as
ocorrências da primeira letra na string pela segunda e retorna a string com
as alterações efetuadas.

Na saída padrão, para cada linha de entrada, execute o método e mostre a
string retornada como uma linha de saída.

A seed usada na correção automática é **4**:
```java
Random gerador = new Random();
gerador.setSeed(4);
System.out.println((char) ('a' + (Math.abs(gerador.nextInt()) % 26)));
```

> Nota: em C, `srand(4)`/`rand()` não geram os mesmos números que o `Random`
> do Java com a mesma seed — os algoritmos são diferentes. Se for fazer essa
> questão em C, vale confirmar com o professor como isso será corrigido.
