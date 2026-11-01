#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct No
{
  char texto[200];
  struct No *sim;
  struct No *nao;
} No;

char *solicitarTexto(char *mensagem)
{
  char *novoTexto = (char *)malloc(sizeof(char) * 200);
  if (novoTexto == NULL)
  {
    printf("Falha ao alocar memoria!");
    exit(1);
  }
  printf("%s", mensagem);
  // Ignorar demais caracteres digitados.
  scanf("%200[^\n]", novoTexto);
  while (getchar() != '\n');
  return novoTexto;
}

char solicitarSimNao(char *mensagem)
{
  char resposta;
  do
  {
    printf("%s", mensagem);
    resposta = getchar();
    // Ignorar demais caracteres digitados.
    while (getchar() != '\n');
  } while (resposta != 'N' && resposta != 'n' && resposta != 'S' && resposta != 's');
  return toupper(resposta);
}

No *criarNo(char *texto)
{
  No *noNovo = (No *)malloc(sizeof(No));
  if (noNovo == NULL)
  {
    printf("Falha ao alocar memoria!");
    exit(1);
  }
  strcpy(noNovo->texto, texto);
  return noNovo;
}

No *carregarJogo()
{
  No *noInicio = criarNo(solicitarTexto("Digite uma pergunta:\n> "));
  char *resposta = solicitarTexto("Digite a resposta esperada:\n> ");
  char mensagem[200];
  sprintf(mensagem, "Para '%s' a resposta e SIM? (s/n)\n> ", resposta);
  if (solicitarSimNao(mensagem) == 'S')
    noInicio->sim = criarNo(resposta);
  else
    noInicio->nao = criarNo(resposta);
  return noInicio;
}

bool continuar()
{
  char resposta = solicitarSimNao("Deseja jogar novamente? (s/n)\n> ");
  return resposta == 'S';
}

void mostrarArvore(No *no, char *rotulo, int nivel)
{
  for (int i = 0; i < nivel; i++)
    printf("   ");
  if (no == NULL)
  {
    printf("%s-\n", rotulo);
    return;
  }
  printf("%s%s\n", rotulo, no->texto);
  mostrarArvore(no->sim, "SIM: ", nivel + 1);
  mostrarArvore(no->nao, "NAO: ", nivel + 1);
}

bool isResposta(No *no)
{
  return no->sim == NULL && no->nao == NULL;
}

No *iniciar(No *noAtual)
{
  if (noAtual == NULL)
  {
    printf("\nNAO CONSEGUI ADIVINHAR!\n\n");
    char *novaResposta = solicitarTexto("No que voce pensou?\n> ");
    No *novoNoResposta = criarNo(novaResposta);
    printf("\nAPRENDI UMA NOVA RESPOSTA!\n\n");
    return novoNoResposta;
  }
  if (isResposta(noAtual))
  {
    char mensagem[200];
    sprintf(mensagem, "Voce pensou em '%s'? (s/n)\n> ", noAtual->texto);
    char resposta = solicitarSimNao(mensagem);
    if (resposta == 'S')
    {
      printf("\nACERTEI!!!\n\n");
      return noAtual;
    }
    char *novaResposta = solicitarTexto("No que voce pensou?\n> ");
    No *novoNoResposta = criarNo(novaResposta);
    sprintf(mensagem, "Digite uma pergunta que diferencie\n'%s' de '%s':\n> ", novaResposta, noAtual->texto);
    char *novaPergunta = solicitarTexto(mensagem);
    No *novoNoPergunta = criarNo(novaPergunta);
    sprintf(mensagem, "Para '%s' a resposta e SIM? (s/n)\n> ", novaResposta);
    char respostaSN = solicitarSimNao(mensagem);
    if (respostaSN == 'S')
    {
      novoNoPergunta->sim = novoNoResposta;
      novoNoPergunta->nao = noAtual;
    }
    else
    {
      novoNoPergunta->sim = noAtual;
      novoNoPergunta->nao = novoNoResposta;
    }
    printf("\nAPRENDI UMA NOVA PERGUNTA E RESPOSTA!!\n\n");
    return novoNoPergunta;
  }
  else
  {
    char mensagem[200];
    sprintf(mensagem, "%s (s/n)\n> ", noAtual->texto);
    char resposta = solicitarSimNao(mensagem);
    if (resposta == 'S')
      noAtual->sim = iniciar(noAtual->sim);
    else
      noAtual->nao = iniciar(noAtual->nao);
  }
  return noAtual;
}

void destruir(No *no)
{
  if (no == NULL)
    return;
  destruir(no->sim);
  destruir(no->nao);
  free(no);
}

int main()
{
  No *noInicio = carregarJogo();
  do
  {
    printf("-----------------\nIniciando jogo...\n");
    printf("Pense em alguma coisa que vou adivinhar!\n\n");
    iniciar(noInicio);
  } while (continuar());

  mostrarArvore(noInicio, "", 0);
  destruir(noInicio);
  return 0;
}