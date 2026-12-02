#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "pet.h"
#include "pessoa.h"
#include "tipo_pet.h"

int l_inserir_pet(struct no_pet **l, struct pet p){
  struct no_pet *novo = malloc(sizeof(struct no_pet));
  if(!novo) {
    printf("Nao foi possivel alocar memoria\n");
    return 0;
  }

  novo->p = p;
  novo->prox = NULL;

  struct no_pet *aux = *l;
  while(aux && aux->prox){
    aux = aux->prox;
  }

  if(!aux) *l = novo;
  else aux->prox = novo;
  novo->ant = aux;

  return 1;
}

struct no_pet *l_buscar_codigo_pet(struct no_pet **l, int codigo){
  struct no_pet *aux = *l;
  while(aux && aux->p.codigo != codigo){
    aux = aux->prox;
  }
  return aux;
}

struct no_pet *l_buscar_codigo_pes_pet(struct no_pet **l, int codigo_pes){
  struct no_pet *aux = *l;
  while(aux && aux->p.codigo_pes != codigo_pes){
    aux = aux->prox;
  }
  return aux;
}

struct no_pet *l_buscar_nome_pet(struct no_pet **l, char nome[]){
  struct no_pet *aux = *l;
  while(aux && strcmp(aux->p.nome, nome) != 0){
    aux = aux->prox;
  }
  return aux;
}

struct no_pet *l_buscar_codigo_tipo_pet(struct no_pet **l, int codigo_tipo_pet){
  struct no_pet *aux = *l;
  while(aux && aux->p.codigo_tipo_pet != codigo_tipo_pet){
    aux = aux->prox;
  }
  return aux;
}

struct no_pet *l_buscar_pet(struct no_pet **l, char campo[], char value[], int id){
  if(strcmp(campo, "codigo") == 0) return l_buscar_codigo_pet(l, id);
  if(strcmp(campo, "nome") == 0) return l_buscar_nome_pet(l, value);
  if(strcmp(campo, "codigo_pes") == 0) return l_buscar_codigo_pes_pet(l, id);
  if(strcmp(campo, "codigo_tipo") == 0) return l_buscar_codigo_tipo_pet(l, id);
  return NULL;
}

int l_remover_pet(struct no_pet **l, struct no_pet *where){
  if(*l == NULL) {
    printf("Sem valores a remover\n");
    return 0;
  }

  struct no_pet *aux = where;
  if(aux == NULL){
    printf("Valor nao encontrado\n");
    return 0;
  }

  if(aux->ant) aux->ant->prox = aux->prox;
  else *l = aux->prox;
  if(aux->prox) aux->prox->ant = aux->ant;

  free(aux);
  return 1;
}

int l_alterar_pet(struct no_pet *where, int codigo_pes, char nome[], int codigo_tipo_pet){
    struct no_pet *aux = where;
    if (!aux) {
        printf("Elemento não está na lista!\n");
        return 0;
    }
    if(nome != NULL) snprintf(aux->p.nome, sizeof aux->p.nome, "%s", nome);
    if(codigo_pes != 0) aux->p.codigo_pes = codigo_pes;
    if(codigo_tipo_pet != 0) aux->p.codigo_tipo_pet = codigo_tipo_pet;

    return 1;
}

void mostrar_pet(struct pet p, struct no_pes **l_pes, struct no_tipo **l_tipo){
  struct no_pes *aux_pes = l_buscar_codigo_pes(l_pes, p.codigo_pes);
  struct no_tipo *aux_tipo = l_buscar_codigo_tipo(l_tipo, p.codigo_tipo_pet);
  printf("{\n  codigo: %d,\n  codigo_pes : %s,\n  nome: %s,\n  codigo_tipo_pet: %s}\n", p.codigo, aux_pes->p.nome, p.nome, aux_tipo->t.descricao);
}

void mostrar_pet_r(struct pet p){
  printf("{\n  codigo: %d,\n  codigo_pes : %d,\n  nome: %s,\n  codigo_tipo: %d}\n", p.codigo, p.codigo_pes, p.nome, p.codigo_tipo_pet);
}

void l_mostrar_pet(struct no_pet *aux, struct no_pes **l_pes, struct no_tipo **l_tipo){
  printf("[ ");
  while(aux){
    mostrar_pet(aux->p, l_pes, l_tipo);
    aux = aux->prox;
  }
  printf("]\n\n");
}

