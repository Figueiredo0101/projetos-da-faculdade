#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_PERGUNTAS 100
#define TAM_LINHA 256

typedef struct {
    char texto[TAM_LINHA];
    char resposta; // 'V' ou 'F'
} Pergunta;

char tabuleiro[3][3];
Pergunta perguntas[MAX_PERGUNTAS];
int total_perguntas = 0;
char nomeJogadorX[50];
char nomeJogadorO[50];

void limparBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void inicializarTabuleiro() {
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            tabuleiro[i][j] = ' ';
}

void mostrarTabuleiro() {
    printf("\n");
    for (int i = 0; i < 3; i++) {
        printf(" %c | %c | %c \n", tabuleiro[i][0], tabuleiro[i][1], tabuleiro[i][2]);
        if (i < 2) printf("---|---|---\n");
    }
    printf("\n");
}

int verificarVencedor() {
    for (int i = 0; i < 3; i++) {
        if (tabuleiro[i][0] != ' ' && tabuleiro[i][0] == tabuleiro[i][1] && tabuleiro[i][1] == tabuleiro[i][2])
            return 1;
        if (tabuleiro[0][i] != ' ' && tabuleiro[0][i] == tabuleiro[1][i] && tabuleiro[1][i] == tabuleiro[2][i])
            return 1;
    }
    if (tabuleiro[0][0] != ' ' && tabuleiro[0][0] == tabuleiro[1][1] && tabuleiro[1][1] == tabuleiro[2][2])
        return 1;
    if (tabuleiro[0][2] != ' ' && tabuleiro[0][2] == tabuleiro[1][1] && tabuleiro[1][1] == tabuleiro[2][0])
        return 1;
    return 0;
}

int verificarEmpate() {
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            if (tabuleiro[i][j] == ' ')
                return 0;
    return 1;
}

void carregarPerguntas() {
    FILE *arquivo = fopen("perguntas.txt", "r");
    if (!arquivo) {
        printf("Erro ao abrir o arquivo de perguntas.\n");
        exit(1);
    }
    char linha[TAM_LINHA];
    while (fgets(linha, sizeof(linha), arquivo)) {
        if (total_perguntas >= MAX_PERGUNTAS) break;
        linha[strcspn(linha, "\n")] = '\0';
        strncpy(perguntas[total_perguntas].texto, linha, TAM_LINHA);
        if (fgets(linha, sizeof(linha), arquivo)) {
            perguntas[total_perguntas].resposta = toupper(linha[0]);
            total_perguntas++;
        }
    }
    fclose(arquivo);
}

int fazerPergunta() {
    int idx = rand() % total_perguntas;
    printf("\nPERGUNTA:\n%s\n", perguntas[idx].texto);
    char resp;
    while (1) {
        printf("Digite V (verdadeiro) ou F (falso): ");
        scanf(" %c", &resp);
        limparBuffer();
        resp = toupper(resp);
        if (resp == 'V' || resp == 'F') break;
        printf("Entrada invalida. Digite apenas V ou F.\n");
    }
    if (resp == perguntas[idx].resposta) {
        printf("Resposta correta! Voce pode jogar.\n");
        return 1;
    } else {
        printf("Resposta errada. A correta era %c. Voce perdeu a vez.\n", perguntas[idx].resposta);
        return 0;
    }
}

void jogar() {
	char jogador = 'X';
	int linha, coluna;
	inicializarTabuleiro();
	while (1) {
	    mostrarTabuleiro();
	    printf("Vez de %s (%c)\n", jogador == 'X' ? nomeJogadorX : nomeJogadorO, jogador);
	    if (fazerPergunta()) {
	        while (1) {
	            printf("Digite linha (1-3): ");
	            if (scanf("%d", &linha) != 1) {
	                printf("Valor invalido.\n");
	                limparBuffer();
	                continue;
	            }
	            printf("Digite coluna (1-3): ");
	            if (scanf("%d", &coluna) != 1) {
	                printf("Valor invalido.\n");
	                limparBuffer();
	                continue;
	            }
	            limparBuffer();
	            linha -= 1;
	            coluna -= 1;
	            if (linha >= 0 && linha < 3 && coluna >= 0 && coluna < 3 && tabuleiro[linha][coluna] == ' ') {
	                tabuleiro[linha][coluna] = jogador;
	                break;
	            } else {
	                printf("Posicao invalida ou ocupada. Tente novamente.\n");
	            }
	        }
	        if (verificarVencedor()) {
	            mostrarTabuleiro();
	            printf("Jogador %s (%c) venceu o jogo!\n", jogador == 'X' ? nomeJogadorX : nomeJogadorO, jogador);
	            break;
	        }
	        if (verificarEmpate()) {
	            mostrarTabuleiro();
	            printf("Empate!\n");
	            break;
	        }
	    }
	    jogador = (jogador == 'X') ? 'O' : 'X';
	}
}

int main() {
    srand(time(NULL));
    carregarPerguntas();
    if (total_perguntas == 0) {
        printf("Nenhuma pergunta carregada.\n");
        return 1;
    }
    char jogarNovamente;
    do {
        printf("\nNOVO JOGO!\n");
        printf("Digite o nome do jogador X: ");
        fgets(nomeJogadorX, sizeof(nomeJogadorX), stdin);
        nomeJogadorX[strcspn(nomeJogadorX, "\n")] = '\0';
        printf("Digite o nome do jogador O: ");
        fgets(nomeJogadorO, sizeof(nomeJogadorO), stdin);
        nomeJogadorO[strcspn(nomeJogadorO, "\n")] = '\0';
        jogar();
        printf("\nDeseja jogar novamente? (s/n): ");
        scanf(" %c", &jogarNovamente);
        limparBuffer();
        jogarNovamente = tolower(jogarNovamente);
    } while (jogarNovamente == 's');
    printf("Obrigado por jogar!\n");
    return 0;
}

