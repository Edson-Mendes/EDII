#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "arvoreSemana13.h"

char *solicitarNome(char *mensagem);
void showMenu();
int escolherOpcao();

int main(void)
{
	TArvore *raiz = NULL;
	char *nome;
	char *nomeEncontrado;
	int opcao = 1;
	while (opcao != 0)
	{
		showMenu();
		opcao = escolherOpcao();
		switch (opcao)
		{
		case 1:
			nome = solicitarNome("\nDigite o nome a ser inserido: ");
			raiz = insere_binario(raiz, nome);
			break;
		case 2:
			nome = solicitarNome("\nDigite o nome a ser removido: ");
			raiz = remove_binario(raiz, nome);
			break;
		case 3:
			nome = solicitarNome("\nDigite o nome a ser pesquisado: ");
			nomeEncontrado = buscar(raiz, nome);
			if (nomeEncontrado == NULL)
				printf("Nome %s nao encontrado!\n\n", nome);
			else
				printf("%s encontrado na arvore!\n\n", nomeEncontrado);
			break;
		case 4:
			printf("\n--- NOMES ---\n");
			Caminhamento_In_Fixado(raiz);
			printf("-------------\n");
			break;
		case 0:
			printf("\nEncerrando...\n");
			break;
		default:
			printf("\nOpcao invalida!\n\n");
		}
	}

	Destroi(raiz);
	return (0);
}

char *solicitarNome(char *mensagem)
{
	char *nome = (char *)malloc(50 * sizeof(nome));
	if (nome == NULL)
	{
		printf("Algo deu errado ao alocar memoria!\n");
		exit(1);
	}
	printf("%s", mensagem);

	if (fgets(nome, 50, stdin) == NULL)
	{
		free(nome);
		return NULL;
	}

	nome[strcspn(nome, "\n")] = '\0';
	return nome;
}

void showMenu()
{
	printf("---- ESCOLHA UMA OPCAO ----\n");
	printf("1 - Inserir novo valor\n");
	printf("2 - Remover valor\n");
	printf("3 - Pesquisar valor\n");
	printf("4 - Imprimir arvore (infixado)\n");
	printf("0 - Encerrar\n");
}

int escolherOpcao()
{
	int opcao;
	char c;
	printf("Digite a opcao: ");
	scanf("%d", &opcao);
	while ((c = getchar()) != '\n' && c != EOF)
	{
		// Modo que encontrei de limpar o ENTER ao digitar a opcao
	}
	return opcao;
}