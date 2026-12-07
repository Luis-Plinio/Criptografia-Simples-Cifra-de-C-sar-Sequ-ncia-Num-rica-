# Criptografia em Duas Camadas (Cifra de César + Sequência Numérica)

**Disciplina:** Algoritmo e Pensamento Computacional
**Professor:** Francisco de Assis Cavallaro
**Repositório GitHub:** [\[LINK DO REPOSITÓRIO\]](https://github.com/Luis-Plinio/Criptografia-Simples-Cifra-de-C-sar-Sequ-ncia-Num-rica-)

## Integrantes

- Luis Plinio Cornelio Mota (RGM: 47174081)

## Como compilar e usar

```bash
gcc criptografia.c -o criptografia
./criptografia
```

O programa pede, nesta ordem:

1. **Palavra**: de 1 a 15 letras, sem acentos ou caracteres especiais. Maiúsculas são convertidas automaticamente para minúsculas.
2. **SHIFT**: número inteiro (aceita valores negativos).
3. **Sequência**, por menu: `1` Fibonacci, `2` PA (início 2, razão 3), `3` PG (início 2, razão 2), `4` Primos.

Ao final, o programa pergunta se você quer comparar o resultado com as outras sequências.

## Arquivos gerados

- `resultado_criptografia.txt`: resultado no formato do enunciado
  `Palavra codificada: fqvdjqb | SHIFT: 3 | Tipo: 1 | Letras: 7`
  (o campo `Tipo` é o número da opção escolhida no menu).
- `log_execucao.txt`: log de execução com data e hora (início, entradas validadas, resultado gravado, erros e comparações). A palavra original **não** é registrada no log.

## Lógica das duas camadas

Para cada letra da posição `i`:

- **Camada 1 (Cifra de César):** desloca a letra pelo `SHIFT` fixo.
- **Camada 2 (sequência):** desloca a letra também por `sequencia[i]`.
- **Deslocamento total:** `SHIFT + sequencia[i]`.
- **Letra cifrada:** `(posição + deslocamento) mod 26`, com módulo sempre positivo, o que trata SHIFT negativo corretamente.

### Exemplo de execução

Entrada: palavra `coracao`, SHIFT `3`, Fibonacci (`1, 1, 2, 3, 5, 8, 13`).

| Letra | Posição | Deslocamento (3 + seq) | Resultado |
|-------|---------|------------------------|-----------|
| c | 2 | 4 | g |
| o | 14 | 4 | s |
| r | 17 | 5 | w |
| a | 0 | 6 | g |
| c | 2 | 8 | k |
| a | 0 | 11 | l |
| o | 14 | 16 | e |

Saída: `gswgkle`, arquivo: `Palavra codificada: gswgkle | SHIFT: 3 | Tipo: 1 | Letras: 7`.

> **Observação:** o enunciado mostra `fqvdjqb` como saída esperada para este exemplo, mas esse resultado não bate com a própria fórmula do enunciado (deslocamento = SHIFT + sequência[i]); por exemplo, `c` + 3 + 1 = `g`, não `f`. Seguimos a fórmula, que é o que define o algoritmo.

## Estrutura do código

| Função | Papel |
|---|---|
| `ler_palavra` | lê, valida (tamanho, vazio, só letras) e normaliza para minúsculas |
| `ler_inteiro` | lê inteiros com tratamento de erro |
| `escolher_sequencia` | menu de sequências com validação |
| `gerar_sequencia` | gera Fibonacci, PA, PG ou primos |
| `criptografar` | aplica as duas camadas |
| `gravar_resultado` | grava `resultado_criptografia.txt` |
| `registrar_log` | grava `log_execucao.txt` |
| `comparar_sequencias` | análise comparativa das sequências |

## Análise e comparação das sequências (Analisar / Avaliar)

Como o alfabeto tem só 26 letras, o que importa é o deslocamento **módulo 26**. Deslocamentos dos 15 primeiros termos (só a sequência, sem o SHIFT):

| Sequência | Valores mod 26 | Distintos |
|---|---|---|
| Fibonacci | 1, 1, 2, 3, 5, 8, 13, 21, 8, 3, 11, 14, 25, 13, 12 | 11 |
| PA (2, razão 3) | 2, 5, 8, 11, 14, 17, 20, 23, 0, 3, 6, 9, 12, 15, 18 | 15 |
| PG (2, razão 2) | 2, 4, 8, 16, 6, 12, 24, 22, 18, 10, 20, 14, 2, 4, 8 | 12 |
| Primos | 2, 3, 5, 7, 11, 13, 17, 19, 23, 3, 5, 11, 15, 17, 21 | 11 |

- **PA:** é a que usa mais deslocamentos diferentes (15 de 15), mas tem padrão linear: a cada letra o deslocamento sobe 3. Quem descobre dois deslocamentos consecutivos descobre todos.
- **PG:** `2^n mod 26` entra em ciclo de período 12, então a partir da 13ª letra os deslocamentos se repetem (previsível).
- **Fibonacci:** a sequência mod 26 tem período 84, então não cicla em palavras de 15 letras, mas repete valores (1, 3, 8, 13). Basta conhecer a regra para reconstruir tudo.
- **Primos:** sem fórmula fechada, o que dificulta deduzir a regra só olhando o texto cifrado; na prática repete valores (3, 5, 11, 17) ao passar de 26.

**Avaliação:** por variedade de deslocamentos a PA é a melhor; por falta de padrão simples, primos e Fibonacci são mais difíceis de deduzir sem conhecer a regra; a PG é a mais fraca por ciclar. Ainda assim, **nenhuma é criptografia segura** na prática: o espaço de chaves é minúsculo (SHIFT + escolha de 1 entre 4 sequências), as regras são públicas (princípio de Kerckhoffs) e a palavra tem no máximo 15 letras, então um ataque de força bruta testa tudo em milissegundos. O projeto serve para fins didáticos.

O programa inclui a função de comparação (resposta `s` ao final) que mostra a mesma palavra cifrada pelas quatro sequências e quantos deslocamentos distintos cada uma usou.

## Melhorias feitas após a correção

- Maiúsculas agora são normalizadas para minúsculas em vez de rejeitadas.
- SHIFT negativo tratado com módulo positivo.
- Palavras de exatamente 15 letras eram rejeitadas por erro no tamanho do buffer; corrigido.
- Código dividido em funções.
- Criado log de execução separado (`log_execucao.txt`).
- Adicionada análise comparativa das sequências e este README.
