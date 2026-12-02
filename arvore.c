#include <stdio.h>
#include <stdlib.h>
#include "arvore.h"

int arv_inserir(struct no_arv **raiz, void *dado, cmp_arv cmp, int col, int desc){
  struct no_arv *novo = malloc(sizeof(struct no_arv));
  if(!novo){
    printf("Nao foi possivel alocar memoria\n");
    return 0;
  }
  novo->dado = dado;
  novo->esq = NULL;
  novo->dir = NULL;

  struct no_arv **p = raiz;
  while(*p){
    int c = cmp((*p)->dado, dado, col);
    if(desc) c = -c;
    p = (c > 0) ? &(*p)->esq : &(*p)->dir;
  }
  *p = novo;
  return 1;
}

void arv_em_ordem(struct no_arv *raiz, mostrar_arv mostrar){
  if(raiz == NULL) return;
  arv_em_ordem(raiz->esq, mostrar);
  mostrar(raiz->dado);
  arv_em_ordem(raiz->dir, mostrar);
}

void arv_liberar(struct no_arv *raiz){
  if(raiz == NULL) return;
  arv_liberar(raiz->esq);
  arv_liberar(raiz->dir);
  free(raiz);
}
