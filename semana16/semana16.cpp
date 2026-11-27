#include <stdio.h>
#include <string.h>

#define MAX 7

void showListaCidades()
{
  printf("0 - Porto Alegre\n");
  printf("1 - Sao Paulo\n");
  printf("2 - Rio de Janeiro\n");
  printf("3 - Vitoria\n");
  printf("4 - Recife\n");
  printf("5 - Salvador\n");
  printf("6 - Natal\n");
}

void showRota(int rota[], char cidades[MAX][30])
{
  printf("----- Rota -----\n");
  for (int i = 0; rota[i] != -1; i++)
  {
    printf("%s\n", cidades[rota[i]]);
  }
}

void resetarArray(int array[], int tamanho, int valor)
{
  for (int i = 0; i < tamanho; i++)
  {
    array[i] = valor;
  }
}

int solicitarCidade(char *mensagem)
{
  int entrada = 0;
  do
  {
    showListaCidades();
    printf("%s", mensagem);
    scanf("%d", &entrada);
  } while (entrada < 0 || entrada > 6);

  return entrada;
}

void dfs(int grafo[MAX][MAX], int inicio, int visitados[], int numVertices)
{
  visitados[inicio] = 1;
  printf("%d ", inicio);

  for (int i = 0; i < numVertices; i++)
  {
    if (grafo[inicio][i] == 1 && !visitados[i])
    {
      dfs(grafo, i, visitados, numVertices);
    }
  }
}

bool calcularRota(int grafo[MAX][MAX], int origem, int destino, int visitados[], int numVertices, int rota[], int indexRota)
{
  visitados[origem] = 1;
  rota[indexRota] = origem;
  rota[indexRota + 1] = -1; // Marcar fim da linha no array de rota.
  if (origem == destino)
  {
    return true;
  }

  for (int i = 0; i < numVertices; i++)
  {
    if (grafo[origem][i] == 1 && !visitados[i])
    {
      bool resultado = calcularRota(grafo, i, destino, visitados, numVertices, rota, indexRota + 1);
      if (resultado)
      {
        return true;
      }
    }
  }
  rota[indexRota] = -1; // Desmarco que o node atual faz parte da rota.
  return false;
}

int main()
{
  char cidades[MAX][30];
  strcpy(cidades[0], "Porto Alegre");
  strcpy(cidades[1], "Sao Paulo");
  strcpy(cidades[2], "Rio de Janeiro");
  strcpy(cidades[3], "Vitoria");
  strcpy(cidades[4], "Recife");
  strcpy(cidades[5], "Salvador");
  strcpy(cidades[6], "Natal");

  // Grafo só com IDA
  // int adjacencias[MAX][MAX] = {
  //     {0, 1, 1, 0, 0, 0, 0},
  //     {0, 0, 0, 0, 1, 1, 0},
  //     {0, 0, 0, 1, 0, 0, 1},
  //     {0, 0, 0, 0, 1, 0, 0},
  //     {0, 0, 0, 0, 0, 0, 1},
  //     {0, 0, 0, 0, 0, 0, 1},
  //     {0, 0, 0, 0, 0, 0, 0}};

  // Grafo com IDA e VOLTA entre cidades
  int adjacencias[MAX][MAX] = {
      {0, 1, 1, 0, 0, 0, 0},
      {1, 0, 0, 0, 1, 1, 0},
      {1, 0, 0, 1, 0, 0, 1},
      {0, 0, 1, 0, 1, 0, 0},
      {0, 1, 0, 1, 0, 0, 1},
      {0, 1, 0, 0, 0, 0, 1},
      {0, 0, 1, 0, 1, 1, 0}};
  int rota[MAX + 1];
  int visitados[MAX];

  int origem = 0;
  int destino = 0;
  char continuar = 'S';
  while (continuar == 'S' || continuar == 's')
  {
    resetarArray(rota, MAX + 1, -1);
    resetarArray(visitados, MAX, 0);
    origem = solicitarCidade("Digite o numero da cidade origem: ");
    destino = solicitarCidade("Digite o numero da cidade destino: ");

    printf("\nOrigem: %s - Destino: %s\n", cidades[origem], cidades[destino]);
    bool temRota = calcularRota(adjacencias, origem, destino, visitados, MAX, rota, 0);
    if (temRota)
    {
      printf("\nExite rota entre '%s' e '%s'!\n", cidades[origem], cidades[destino]);
      showRota(rota, cidades);
    }
    else
    {
      printf("\nNAO exite rota entre '%s' e '%s'!\n", cidades[origem], cidades[destino]);
    }

    printf("\nDeseja continuar? (s/n): ");
    while (getchar() != '\n') // Limpar buffer
      ;
    continuar = getchar();
    while (getchar() != '\n') // Limpar buffer
      ;
  }
}