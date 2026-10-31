typedef struct Nodo
{
  struct Nodo *esq;
  char *info;
  struct Nodo *dir;
} TNodo;

typedef TNodo TArvore;

int compararIgnoreCase(char *string1, char *string2)
{
}

TArvore *Cria(TArvore *esq, char *info, TArvore *dir)
{
  TArvore *noArvore;

  noArvore = (TArvore *)malloc(sizeof(TArvore));
  if (noArvore == NULL)
  {
    printf("ERRO FATAL: Falta de Memoria\n");
    getchar();
    exit(0);
  }
  else
  {
    noArvore->info = info;
    noArvore->esq = esq;
    noArvore->dir = dir;
  }
  return noArvore;
}

int Vazia(TArvore *noArvore)
{
  if (noArvore == NULL)
    return (1);
  else
    return (0);
}

void Caminhamento_Pre_Ordem(TArvore *noArvore)
{
  if (!Vazia(noArvore))
  {
    printf("%s\n", noArvore->info);
    Caminhamento_Pre_Ordem(noArvore->esq);
    Caminhamento_Pre_Ordem(noArvore->dir);
  }
}

// Alterei para imprimir o valor de um noArvore abaixo do outro.
void Caminhamento_In_Fixado(TArvore *noArvore)
{
  if (!Vazia(noArvore))
  {
    Caminhamento_In_Fixado(noArvore->esq);
    printf("    %s\n", noArvore->info);
    Caminhamento_In_Fixado(noArvore->dir);
  }
}

void Caminhamento_Pos_Fixado(TArvore *noArvore)
{
  if (!Vazia(noArvore))
  {
    Caminhamento_Pos_Fixado(noArvore->esq);
    Caminhamento_Pos_Fixado(noArvore->dir);
    printf("%s\n", noArvore->info);
  }
}

TArvore *Destroi(TArvore *noArvore)
{
  if (!Vazia(noArvore))
  {
    Destroi(noArvore->esq);
    Destroi(noArvore->dir);
    free(noArvore);
  }
  return (NULL);
}

TArvore *insere_binario(TArvore *noArvore, char *info)
{
  if (noArvore == NULL)
  {
    noArvore = Cria(NULL, info, NULL);
  }
  else
  {
    const int resultadoComparacao = strcasecmp(info, noArvore->info);
    if (resultadoComparacao < 0)
    {
      noArvore->esq = insere_binario(noArvore->esq, info);
    }
    else if (resultadoComparacao > 0)
    {
      noArvore->dir = insere_binario(noArvore->dir, info);
    }
  }
  return noArvore;
}

TArvore *remove_binario(TArvore *noArvore, char *info)
{
  if (noArvore == NULL)
    return NULL;
  const int resultadoComparacao = strcasecmp(info, noArvore->info);
  if (resultadoComparacao < 0)
  {
    noArvore->esq = remove_binario(noArvore->esq, info);
  }
  else if (resultadoComparacao > 0)
  {
    noArvore->dir = remove_binario(noArvore->dir, info);
  }
  else
  {
    // Encontrou o no a remover
    if (noArvore->esq == NULL && noArvore->dir == NULL)
    {
      free(noArvore);
      return NULL;
    }
    else if (noArvore->esq == NULL)
    {
      TArvore *temp = noArvore->dir;
      free(noArvore);
      return temp;
    }
    else if (noArvore->dir == NULL)
    {
      TArvore *temp = noArvore->esq;
      free(noArvore);
      return temp;
    }
    else
    {
      // Dois filhos: encontrar o menor da subarvore direita
      TArvore *temp = noArvore->dir;
      while (temp->esq != NULL)
        temp = temp->esq;
      noArvore->info = temp->info;
      noArvore->dir = remove_binario(noArvore->dir, temp->info);
    }
  }
  return noArvore;
}

// Funcao para buscar um nome na arvore
// retorna NULL caso nao encontre
char *buscar(TArvore *noArvore, char *nomeBuscado)
{
  if (noArvore == NULL)
    return NULL;
  const int resultadoComparacao = strcasecmp(nomeBuscado, noArvore->info);
  if (resultadoComparacao == 0)
    return noArvore->info;
  if (resultadoComparacao > 0)
    return buscar(noArvore->dir, nomeBuscado);

  return buscar(noArvore->esq, nomeBuscado);
}