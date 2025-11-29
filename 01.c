#include <stdio.h>
#include <string.h>

/*
  Programa: Cadastro de Territórios
  Objetivo: Demonstrar o uso de struct para agrupar dados relacionados.
  Cria uma struct Territorio com nome, cor do exército e quantidade de tropas.
  Permite cadastrar 5 territórios e exibir os dados cadastrados.
*/

/* Definição da struct Territorio:
   - nome: vetor de char com capacidade para 29 caracteres + terminador '\0'
   - cor:  vetor de char com capacidade para 9 caracteres + terminador '\0'
   - tropas: número inteiro representando quantidade de tropas no território
*/
typedef struct {
    char nome[30];
    char cor[10];
    int tropas;
} Territorio;

int main(void) {
    const int QUANTIDADE_TERRITORIOS = 5;
    Territorio territorios[5];   /* vetor para armazenar 5 Territorio */

    printf("=== Cadastro de Territórios ===\n\n");

    /* Laço de entrada: preenche os 5 territórios */
    for (int i = 0; i < QUANTIDADE_TERRITORIOS; i++) {
        printf("Cadastro do território %d de %d\n", i + 1, QUANTIDADE_TERRITORIOS);

        /* Leitura do nome:
           - usamos scanf com scanset para permitir espaços no nome até 29 caracteres.
           - o espaço antes do % evita ler um newline residual.
        */
        printf("Digite o NOME do território (pode conter espaços, até 29 caracteres): ");
        if (scanf(" %29[^\n]", territorios[i].nome) != 1) {
            /* Em caso de falha na leitura, definir string vazia */
            strncpy(territorios[i].nome, "NOME_INVALIDO", sizeof(territorios[i].nome));
            territorios[i].nome[sizeof(territorios[i].nome)-1] = '\0';
        }

        /* Leitura da cor do exército:
           - cor normalmente é uma palavra curta; usamos %9s para evitar overflow.
        */
        printf("Digite a COR do exército (uma palavra, até 9 caracteres): ");
        if (scanf(" %9s", territorios[i].cor) != 1) {
            strncpy(territorios[i].cor, "COR_INVALIDA", sizeof(territorios[i].cor));
            territorios[i].cor[sizeof(territorios[i].cor)-1] = '\0';
        }

        /* Leitura do número de tropas:
           - usamos scanf("%d", ...) para ler um inteiro.
           - checamos retorno para detectar leitura inválida.
        */
        printf("Digite a QUANTIDADE DE TROPAS (número inteiro): ");
        if (scanf(" %d", &territorios[i].tropas) != 1) {
            /* Se a leitura falhar, definimos 0 tropas e limpamos o buffer de entrada */
            territorios[i].tropas = 0;
            int c;
            while ((c = getchar()) != '\n' && c != EOF) { } /* descarta restos inválidos */
            printf("Entrada inválida para tropas. Valor definido como 0.\n");
        }

        printf("\n"); /* linha em branco para separar cadastros */
    }

    /* Exibição dos dados: percorre o vetor e mostra cada Territorio */
    printf("=== Dados dos Territórios Cadastrados ===\n\n");
    for (int i = 0; i < QUANTIDADE_TERRITORIOS; i++) {
        printf("Território %d:\n", i + 1);
        printf("  Nome : %s\n", territorios[i].nome);
        printf("  Cor  : %s\n", territorios[i].cor);
        printf("  Tropas: %d\n", territorios[i].tropas);
        printf("------------------------------------\n");
    }

    return 0;
}
