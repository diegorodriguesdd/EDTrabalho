#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "tipo_pet.h"

int l_inserir_tipo(struct no_tipo **l, struct tipo_pet t){
  struct no_tipo *novo = malloc(sizeof(struct no_tipo));
  if(!novo) {
    printf("Nao foi possivel alocar memoria\n");
    return 0;
  }

  novo->t = t;
  novo->prox = NULL;

  struct no_tipo *aux = *l;
  while(aux && aux->prox){
    aux = aux->prox;
  }

  if(!aux) *l = novo;
  else aux->prox = novo;
  novo->ant = aux;

  return 1;
}

struct no_tipo *l_buscar_codigo_tipo(struct no_tipo **l, int codigo){
  struct no_tipo *aux = *l;
  while(aux && aux->t.codigo != codigo){
    aux = aux->prox;
  }
  return aux;
}

struct no_tipo *l_buscar_descricao_tipo(struct no_tipo **l, char descricao[]){
  struct no_tipo *aux = *l;
  while(aux && strcmp(aux->t.descricao, descricao) != 0){
    aux = aux->prox;
  }
  return aux;
}

struct no_tipo *l_buscar_tipo(struct no_tipo **l, char campo[], char value[], int id){
  if(strcmp(campo, "descricao") == 0) return l_buscar_descricao_tipo(l, value);
  if(strcmp(campo, "codigo") == 0) return l_buscar_codigo_tipo(l, id);
  return NULL;
}

int l_remover_tipo(struct no_tipo **l, struct no_tipo *where){
  if(*l == NULL) {
    printf("Sem valores a remover\n");
    return 0;
  }

  if(where == NULL){
    printf("Valor nao encontrado\n");
    return 0;
  }

  if(where->ant) where->ant->prox = where->prox;
  else *l = where->prox;
  if(where->prox) where->prox->ant = where->ant;

  free(where);
  return 1;
}

int l_alterar_tipo(struct no_tipo *where, char descricao[]){
    struct no_tipo *aux = where;
    if (!aux) {
        printf("Elemento não está na lista!\n");
        return 0;
    }
    if(descricao != NULL){
      snprintf(aux->t.descricao, sizeof aux->t.descricao, "%s", descricao);
    }
    return 1;
}

void mostrar_tipo(struct tipo_pet t){
  printf("{\n  codigo: %d,\n  descricao : %s,\n}\n", t.codigo, t.descricao);
}

void l_mostrar_tipo(struct no_tipo *aux){
  printf("[ ");
  while(aux){
    mostrar_tipo(aux->t);
    aux = aux->prox;
  }
  printf("]\n\n");
}
