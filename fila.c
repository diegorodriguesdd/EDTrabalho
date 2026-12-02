#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "fila.h"

int f_cmd_vazia(struct fila_cmd *f){
  return f->ini == NULL;
}

int f_cmd_inserir(struct fila_cmd *f, int num, const char *texto){
  struct no_cmd *novo = malloc(sizeof(struct no_cmd));
  if(!novo){
    printf("Nao foi possivel alocar memoria\n");
    return 0;
  }
  novo->c.texto = malloc(strlen(texto) + 1);
  if(!novo->c.texto){
    free(novo);
    printf("Nao foi possivel alocar memoria\n");
    return 0;
  }
  strcpy(novo->c.texto, texto);
  novo->c.num = num;
  novo->prox = NULL;

  if(f->fim) f->fim->prox = novo;
  else f->ini = novo;
  f->fim = novo;
  return 1;
}

int f_cmd_remover(struct fila_cmd *f, struct comando *saida){
  struct no_cmd *aux = f->ini;
  if(aux == NULL) return 0;

  *saida = aux->c;
  f->ini = aux->prox;
  if(f->ini == NULL) f->fim = NULL;
  free(aux);
  return 1;
}

int f_op_vazia(struct fila_op *f){
  return f->ini == NULL;
}

int f_op_inserir(struct fila_op *f, const struct operacao *op){
  struct no_op *novo = malloc(sizeof(struct no_op));
  if(!novo){
    printf("Nao foi possivel alocar memoria\n");
    return 0;
  }
  novo->op = *op;
  novo->prox = NULL;

  if(f->fim) f->fim->prox = novo;
  else f->ini = novo;
  f->fim = novo;
  return 1;
}

int f_op_remover(struct fila_op *f, struct operacao *saida){
  struct no_op *aux = f->ini;
  if(aux == NULL) return 0;

  *saida = aux->op;
  f->ini = aux->prox;
  if(f->ini == NULL) f->fim = NULL;
  free(aux);
  return 1;
}
