#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "pessoa.h"

int l_inserir_pes(struct no_pes **l, struct pessoa p){
  struct no_pes *novo = malloc(sizeof(struct no_pes));
  if(!novo) {
    printf("Nao foi possivel alocar memoria\n");
    return 0;
  }

  novo->p = p;
  novo->prox = NULL;

  struct no_pes *aux = *l;
  while(aux && aux->prox){
    aux = aux->prox;
  }

  if(!aux) *l = novo;
  else aux->prox = novo;
  novo->ant = aux;

  return 1;
}

struct no_pes *l_buscar_codigo_pes(struct no_pes **l, int codigo){
  struct no_pes *aux = *l;
  while(aux && aux->p.codigo != codigo){
    aux = aux->prox;
  }
  return aux;
}

struct no_pes *l_buscar_nome_pes(struct no_pes **l, char nome[]){
  struct no_pes *aux = *l;
  while(aux && strcmp(aux->p.nome, nome) != 0){
    aux = aux->prox;
  }
  return aux;
}

struct no_pes *l_buscar_fone_pes(struct no_pes **l, char fone[]){
  struct no_pes *aux = *l;
  while(aux && strcmp(aux->p.fone, fone) != 0){
    aux = aux->prox;
  }
  return aux;
}

struct no_pes *l_buscar_endereco_pes(struct no_pes **l, char endereco[]){
  struct no_pes *aux = *l;
  while(aux && strcmp(aux->p.endereco, endereco) != 0){
    aux = aux->prox;
  }
  return aux;
}

struct no_pes *l_buscar_data_nascimento_pes(struct no_pes **l, char data_nascimento[]){
  struct no_pes *aux = *l;
  while(aux && strcmp(aux->p.data_nascimento, data_nascimento) != 0){
    aux = aux->prox;
  }
  return aux;
}

struct no_pes *l_buscar_pes(struct no_pes **l, char campo[], char value[], int id){
  if(strcmp(campo, "nome") == 0) return l_buscar_nome_pes(l, value);
  if(strcmp(campo, "fone") == 0) return l_buscar_fone_pes(l, value);
  if(strcmp(campo, "endereco") == 0) return l_buscar_endereco_pes(l, value);
  if(strcmp(campo, "data_nascimento") == 0) return l_buscar_data_nascimento_pes(l, value);
  if(strcmp(campo, "codigo") == 0 && id != 0) return l_buscar_codigo_pes(l, id);
  return NULL;
}

int l_remover_pes(struct no_pes **l, struct no_pes *where){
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

int l_alterar_pes(struct no_pes *where, char nome[], char fone[], char endereco[], char data_nascimento[]){
    struct no_pes *aux = where;
    if (!aux) {
        printf("Elemento não está na lista!\n");
        return 0;
    }

    if(nome != NULL){
      snprintf(aux->p.nome, sizeof aux->p.nome, "%s", nome);
    }
    if(fone != NULL){
      snprintf(aux->p.fone, sizeof aux->p.fone, "%s", fone);
    }
    if(endereco != NULL){
      snprintf(aux->p.endereco, sizeof aux->p.endereco, "%s", endereco);
    }
    if(data_nascimento != NULL){
      snprintf(aux->p.data_nascimento, sizeof aux->p.data_nascimento, "%s", data_nascimento);
    }
    return 1;
}

void mostrar_pes(struct pessoa p){
  printf("{\n  codigo: %d,\n  nome : %s,\n  fone: %s,\n", p.codigo, p.nome, p.fone);
  printf("  data_nascimento: %s,\n  endereco: %s\n}\n", p.data_nascimento, p.endereco);
}

void l_mostrar_pes(struct no_pes *aux){
  printf("[ ");
  while(aux){
    mostrar_pes(aux->p);
    aux = aux->prox;
  }
  printf("]\n\n");
}

