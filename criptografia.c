/*
 * Atividade Avaliativa 01 - Algoritmo e Pensamento Computacional
 * Professor: Francisco de Assis Cavallaro
 * Projeto: Criptografia em duas camadas (Cifra de Cesar + sequencia numerica)
 *
 * Integrantes do grupo:
 *   - [NOME 1]
 *   - [NOME 2]
 *   - [NOME 3]
 *   - [NOME 4]
 * GitHub: [LINK DO REPOSITORIO]
 *
 * Camada 1: Cifra de Cesar (SHIFT fixo)
 * Camada 2: deslocamento dinamico pela sequencia numerica
 * Deslocamento total da letra i = SHIFT + sequencia[i]
 */
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_LETRAS   15
#define TAM_BUFFER   64   /* buffer maior que 15 para detectar entradas longas */
#define NUM_SEQ      4
#define ARQ_RESULTADO "resultado_criptografia.txt"
#define ARQ_LOG       "log_execucao.txt"

/* Limpa o que sobrou no buffer do teclado */
void limpar_buffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

/* Modulo 26 sempre positivo (trata SHIFT e deslocamentos negativos) */
int mod26(int valor) {
    return ((valor % 26) + 26) % 26;
}

/* Nome legivel da sequencia escolhida */
const char *nome_sequencia(int opcao) {
    switch (opcao) {
        case 1: return "Fibonacci";
        case 2: return "PA (inicio 2, razao 3)";
        case 3: return "PG (inicio 2, razao 2)";
        case 4: return "Primos";
        default: return "Desconhecida";
    }
}

/* Registra uma linha no log de execucao (com data e hora) */
void registrar_log(const char *mensagem) {
    FILE *log = fopen(ARQ_LOG, "a");
    if (log == NULL) return;
    time_t agora = time(NULL);
    char hora[32];
    strftime(hora, sizeof(hora), "%Y-%m-%d %H:%M:%S", localtime(&agora));
    fprintf(log, "[%s] %s\n", hora, mensagem);
    fclose(log);
}

/*
 * Le a palavra, valida (1 a 15 letras, so a-z/A-Z) e normaliza para minusculas.
 * Retorna o tamanho da palavra.
 */
int ler_palavra(char palavra[]) {
    char buffer[TAM_BUFFER];
    while (1) {
        printf("Digite uma palavra (ate %d letras, sem acentos/especiais): ", MAX_LETRAS);
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            printf("\n[ERRO] Entrada encerrada.\n");
            registrar_log("ERRO: entrada encerrada ao ler a palavra");
            return 0;
        }
        /* Se nao ha '\n', a linha era maior que o buffer: descarta o resto */
        size_t len = strlen(buffer);
        if (len > 0 && buffer[len - 1] == '\n') {
            buffer[--len] = '\0';
        } else {
            limpar_buffer();
        }
        if (len == 0) {
            printf("\n[ERRO] A palavra nao pode estar vazia.\n\n");
            continue;
        }
        if (len > MAX_LETRAS) {
            printf("\n[ERRO] Palavra muito longa! Maximo de %d letras.\n\n", MAX_LETRAS);
            continue;
        }
        /* Normaliza maiusculas -> minusculas e valida cada caractere */
        int valido = 1;
        for (size_t i = 0; i < len; i++) {
            char c = (char)tolower((unsigned char)buffer[i]);
            if (c < 'a' || c > 'z') {
                valido = 0;
                break;
            }
            buffer[i] = c;
        }
        if (!valido) {
            printf("\n[ERRO] Use apenas letras (a-z ou A-Z), sem espacos, numeros, acentos ou caracteres especiais.\n\n");
            continue;
        }
        strcpy(palavra, buffer);
        return (int)len;
    }
}

/* Le um numero inteiro com validacao. Retorna 1 se ok, 0 se a entrada acabou */
int ler_inteiro(const char *mensagem, int *valor) {
    while (1) {
        printf("%s", mensagem);
        if (scanf("%d", valor) == 1) {
            limpar_buffer();
            return 1;
        }
        if (feof(stdin)) return 0;
        printf("\n[ERRO] Entrada invalida! Digite apenas numeros inteiros.\n\n");
        limpar_buffer();
    }
}

/* Menu de escolha da sequencia (1 a 4). Retorna 0 se a entrada acabou */
int escolher_sequencia(void) {
    int opcao;
    while (1) {
        printf("\n--- ESCOLHA A SEQUENCIA MATEMATICA ---\n");
        for (int i = 1; i <= NUM_SEQ; i++) {
            printf("%d - %s\n", i, nome_sequencia(i));
        }
        if (!ler_inteiro("Opcao escolhida: ", &opcao)) return 0;
        if (opcao >= 1 && opcao <= NUM_SEQ) return opcao;
        printf("Opcao invalida! Insira um valor entre 1 e %d.\n", NUM_SEQ);
    }
}

/* Gera os MAX_LETRAS primeiros termos da sequencia escolhida */
void gerar_sequencia(int opcao, int seq[]) {
    switch (opcao) {
        case 1: /* Fibonacci: 1, 1, 2, 3, 5, ... */
            seq[0] = 1;
            seq[1] = 1;
            for (int i = 2; i < MAX_LETRAS; i++) seq[i] = seq[i - 1] + seq[i - 2];
            break;
        case 2: /* PA: a1 = 2, r = 3 -> an = a1 + (n-1)*r */
            for (int i = 0; i < MAX_LETRAS; i++) seq[i] = 2 + i * 3;
            break;
        case 3: /* PG: a1 = 2, q = 2 -> an = a1 * q^(n-1) */
            seq[0] = 2;
            for (int i = 1; i < MAX_LETRAS; i++) seq[i] = seq[i - 1] * 2;
            break;
        case 4: { /* Primos: gera os 15 primeiros por divisao */
            int achados = 0, n = 2;
            while (achados < MAX_LETRAS) {
                int primo = 1;
                for (int d = 2; d * d <= n; d++) {
                    if (n % d == 0) { primo = 0; break; }
                }
                if (primo) seq[achados++] = n;
                n++;
            }
            break;
        }
    }
}

/* Aplica as duas camadas: Cesar (shift) + sequencia[i] */
void criptografar(const char *entrada, char *saida, int tamanho, int shift, const int seq[]) {
    for (int i = 0; i < tamanho; i++) {
        int deslocamento = shift + seq[i];             /* camada 1 + camada 2 */
        int posicao = entrada[i] - 'a';
        saida[i] = (char)('a' + mod26(posicao + deslocamento));
    }
    saida[tamanho] = '\0';
}

/* Grava o resultado no formato pedido pelo enunciado */
int gravar_resultado(const char *cifrada, int shift, int opcao, int tamanho) {
    FILE *arq = fopen(ARQ_RESULTADO, "w");
    if (arq == NULL) return 0;
    fprintf(arq, "Palavra codificada: %s | SHIFT: %d | Tipo: %d | Letras: %d\n",
            cifrada, shift, opcao, tamanho);
    fclose(arq);
    return 1;
}

/*
 * Analise comparativa: criptografa a mesma palavra com todas as sequencias.
 * Metrica: quantidade de deslocamentos (mod 26) distintos usados na palavra.
 * Quanto mais deslocamentos distintos, menos a cifra lembra um Cesar simples.
 */
void comparar_sequencias(const char *palavra, int tamanho, int shift) {
    int seq[MAX_LETRAS];
    char cifrada[MAX_LETRAS + 1];

    printf("\n--- COMPARACAO ENTRE AS SEQUENCIAS (mesma palavra e SHIFT) ---\n");
    printf("%-26s %-17s %s\n", "Sequencia", "Cifrada", "Deslocamentos distintos");
    for (int op = 1; op <= NUM_SEQ; op++) {
        gerar_sequencia(op, seq);
        criptografar(palavra, cifrada, tamanho, shift, seq);

        int usados[26] = {0}, distintos = 0;
        for (int i = 0; i < tamanho; i++) {
            int d = mod26(shift + seq[i]);
            if (!usados[d]) { usados[d] = 1; distintos++; }
        }
        printf("%-26s %-17s %d de %d\n", nome_sequencia(op), cifrada, distintos, tamanho);
    }
    printf("\nLeitura: quanto mais deslocamentos distintos, menos a cifra lembra um Cesar simples.\n");
    printf("Mas variedade nao e seguranca: PA e linear (previsivel) e PG cicla a cada 12 termos.\n");
    printf("Detalhes da analise no README.md.\n");
    registrar_log("Comparacao entre sequencias executada");
}

int main(void) {
    char palavra[MAX_LETRAS + 1];
    char cifrada[MAX_LETRAS + 1];
    int seq[MAX_LETRAS];
    int shift, opcao, tamanho;
    char msg[200];

    registrar_log("Inicio da execucao");

    /* 1. Entradas */
    tamanho = ler_palavra(palavra);
    if (tamanho == 0) return 1;
    if (!ler_inteiro("Insira o shift desejado (numero inteiro, pode ser negativo): ", &shift)) return 1;
    opcao = escolher_sequencia();
    if (opcao == 0) return 1;

    snprintf(msg, sizeof(msg), "Entradas validadas: letras=%d, SHIFT=%d, sequencia=%s",
             tamanho, shift, nome_sequencia(opcao));
    registrar_log(msg);

    /* 2. Sequencia + criptografia em duas camadas */
    gerar_sequencia(opcao, seq);
    criptografar(palavra, cifrada, tamanho, shift, seq);

    printf("\n--- PROCESSO DE CRIPTOGRAFIA ---\n");
    printf("Palavra Criptografada: %s\n", cifrada);

    /* 3. Gravacao em arquivo + log */
    if (gravar_resultado(cifrada, shift, opcao, tamanho)) {
        printf("Resultado guardado em '%s' com sucesso!\n", ARQ_RESULTADO);
        snprintf(msg, sizeof(msg), "Palavra codificada=%s gravada em %s", cifrada, ARQ_RESULTADO);
        registrar_log(msg);
    } else {
        printf("Erro ao criar o arquivo %s!\n", ARQ_RESULTADO);
        registrar_log("ERRO: falha ao gravar o arquivo de resultado");
    }

    /* 4. Analise comparativa (opcional) */
    char resp;
    printf("\nDeseja comparar com as outras sequencias? (s/n): ");
    if (scanf(" %c", &resp) == 1 && (resp == 's' || resp == 'S')) {
        comparar_sequencias(palavra, tamanho, shift);
    }

    registrar_log("Fim da execucao");
    return 0;
}
