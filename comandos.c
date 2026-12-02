#include <stdio.h>
#include <string.h>
#include "comandos.h"
#include "pessoa.h"
#include "tipo_pet.h"
#include "pet.h"
#include "files.h"
#include "arvore.h"
#include "util.h"

int insert_into_pes(
  struct no_pes **l,
  char nome[],
  char fone[],
  char endereco[],
  char data_nascimento[]){

  struct pessoa p = {0};

  if(nome == NULL){
    printf("nome é um campo obrigatorio\n");
    return -1;
  }
  if(data_nascimento == NULL){
    printf("data de nascimento e um campo obrigatorio\n");
    return -1;
  }

  snprintf(p.nome, sizeof p.nome, "%s", nome);
  snprintf(p.fone, sizeof p.fone, "%s", fone ? fone : "");
  snprintf(p.endereco, sizeof p.endereco, "%s", endereco ? endereco : "");
  snprintf(p.data_nascimento, sizeof p.data_nascimento, "%s", data_nascimento);

  p.codigo = auto_incremento("bin/pes_id.bin");
  l_inserir_pes(l, p);

  return 1;
}

int insert_into_tipo(
  struct no_tipo **l,
  char descricao[]){

  struct tipo_pet t = {0};

  if(descricao == NULL){
    printf("descricao e um campo obrigatorio\n");
    return -1;
  }
  snprintf(t.descricao, sizeof t.descricao, "%s", descricao);

  t.codigo = auto_incremento("bin/tipo_id.bin");
  l_inserir_tipo(l, t);

  return 1;
}


int insert_into_pet(
  struct no_pet **l,
  struct no_pes **l_pes,
  struct no_tipo **l_tipo,
  int codigo_pes,
  char nome[],
  int codigo_tipo_pet){

  struct pet p = {0};

  if(nome == NULL){
    printf("nome é um campo obrigatorio\n");
    return -1;
  }

  if(l_buscar_codigo_pes(l_pes, codigo_pes) != NULL){
    p.codigo_pes = codigo_pes;
  }
  else {
    printf("Pessoa informada nao existe\n");
    return -1;
  }

  if(l_buscar_codigo_tipo(l_tipo, codigo_tipo_pet) != NULL){
    p.codigo_tipo_pet = codigo_tipo_pet;
  }
  else{
    printf("Tipo de pet informado nao existe\n");
    return -1;
  }
  snprintf(p.nome, sizeof p.nome, "%s", nome);

  p.codigo = auto_incremento("bin/pet_id.bin");
  l_inserir_pet(l, p);

  return 1;
}

int select_pes(struct no_pes **l, struct no_pet **l_pet, char comando[], char campo[], char value[], int id){
  struct no_pes *aux = l_buscar_pes(l, campo, value, id);
  if(aux == NULL){
    printf("pessoa informada nao existe\n");
    return 0;
  }

  if(strcmp(comando, "select") == 0){
    mostrar_pes(aux->p);
  }
  else if(strcmp(comando, "delete") == 0){
    if(l_buscar_codigo_pes_pet(l_pet, aux->p.codigo) != NULL){
      printf("Nao e possivel remover a pessoa %s: existe pet atrelado a ela\n", aux->p.nome);
      return 0;
    }
    l_remover_pes(l, aux);
  }
  return 1;
}

int select_tipo(struct no_tipo **l, struct no_pet **l_pet, char comando[], char campo[], char value[], int id){
  struct no_tipo *aux = l_buscar_tipo(l, campo, value, id);
  if(aux == NULL){
    printf("tipo informado nao existe\n");
    return 0;
  }

  if(strcmp(comando, "select") == 0){
    mostrar_tipo(aux->t);
  }
  else if(strcmp(comando, "delete") == 0){
    if(l_buscar_codigo_tipo_pet(l_pet, aux->t.codigo) != NULL){
      printf("Nao e possivel remover o tipo %s: existe pet atrelado a ele\n", aux->t.descricao);
      return 0;
    }
    l_remover_tipo(l, aux);
  }
  return 1;
}

int select_pet(struct no_pet **l, struct no_pes **l_pes, struct no_tipo **l_tipo, char comando[], char campo[], char value[], int id){
  struct no_pet *aux = l_buscar_pet(l, campo, value, id);
  if(aux == NULL){
    printf("pet informado nao existe\n");
    return 0;
  }
  if(strcmp(comando, "select") == 0){
    mostrar_pet(aux->p, l_pes, l_tipo);
  }
  else if(strcmp(comando, "delete") == 0){
    l_remover_pet(l, aux);
  }
  return 1;
}

int update_pes(
  struct no_pes **l,
  char campo[],
  char value[],
  int id,
  char nome[],
  char fone[],
  char endereco[],
  char data_nascimento[]){

  struct no_pes *aux = l_buscar_pes(l, campo, value, id);
  if(aux == NULL){
    printf("pessoa informada nao existe\n");
    return 0;
  }
  return l_alterar_pes(aux, nome, fone, endereco, data_nascimento);
}

int update_tipo(
  struct no_tipo **l,
  char campo[],
  char value[],
  int id,
  char descricao[]){

  struct no_tipo *aux = l_buscar_tipo(l, campo, value, id);
  if(aux == NULL){
    printf("tipo informado nao existe\n");
    return 0;
  }
  return l_alterar_tipo(aux, descricao);
}

int update_pet(
  struct no_pet **l,
  struct no_pes **l_pes,
  struct no_tipo **l_tipo,
  char campo[],
  char value[],
  int id,
  char nome[],
  int codigo_pes,
  int codigo_tipo_pet){

  struct no_pet *aux = l_buscar_pet(l, campo, value, id);
  if(aux == NULL){
    printf("pet informado nao existe\n");
    return 0;
  }
  if(codigo_pes != 0 && l_buscar_codigo_pes(l_pes, codigo_pes) == NULL){
    printf("Pessoa informada nao existe\n");
    return 0;
  }
  if(codigo_tipo_pet != 0 && l_buscar_codigo_tipo(l_tipo, codigo_tipo_pet) == NULL){
    printf("Tipo de pet informado nao existe\n");
    return 0;
  }
  return l_alterar_pet(aux, codigo_pes, nome, codigo_tipo_pet);
}

static int col_pes(char campo[]){
  if(strcmp(campo, "codigo") == 0) return 0;
  if(strcmp(campo, "nome") == 0) return 1;
  if(strcmp(campo, "fone") == 0) return 2;
  if(strcmp(campo, "endereco") == 0) return 3;
  if(strcmp(campo, "data_nascimento") == 0) return 4;
  return -1;
}

static int col_tipo(char campo[]){
  if(strcmp(campo, "codigo") == 0) return 0;
  if(strcmp(campo, "descricao") == 0) return 1;
  return -1;
}

static int col_pet(char campo[]){
  if(strcmp(campo, "codigo") == 0) return 0;
  if(strcmp(campo, "codigo_pes") == 0) return 1;
  if(strcmp(campo, "nome") == 0) return 2;
  if(strcmp(campo, "codigo_tipo") == 0) return 3;
  return -1;
}

static int cmp_pes(const void *a, const void *b, int col){
  const struct pessoa *x = a;
  const struct pessoa *y = b;
  switch(col){
    case 0:  return x->codigo - y->codigo;
    case 1:  return icmp(x->nome, y->nome);
    case 2:  return icmp(x->fone, y->fone);
    case 3:  return icmp(x->endereco, y->endereco);
    default: return cmp_data(x->data_nascimento, y->data_nascimento);
  }
}

static int cmp_tipo(const void *a, const void *b, int col){
  const struct tipo_pet *x = a;
  const struct tipo_pet *y = b;
  if(col == 0) return x->codigo - y->codigo;
  return icmp(x->descricao, y->descricao);
}

static int cmp_pet(const void *a, const void *b, int col){
  const struct pet *x = a;
  const struct pet *y = b;
  switch(col){
    case 0:  return x->codigo - y->codigo;
    case 1:  return x->codigo_pes - y->codigo_pes;
    case 2:  return icmp(x->nome, y->nome);
    default: return x->codigo_tipo_pet - y->codigo_tipo_pet;
  }
}

static void show_pes(const void *d){ mostrar_pes(*(const struct pessoa *)d); }
static void show_tipo(const void *d){ mostrar_tipo(*(const struct tipo_pet *)d); }
static void show_pet(const void *d){ mostrar_pet_r(*(const struct pet *)d); }

int select_order_pes(struct no_pes **l, char campo[], int desc){
  int col = col_pes(campo);
  if(col < 0){
    printf("coluna %s invalida\n", campo);
    return 0;
  }

  struct no_arv *raiz = NULL;
  struct no_pes *aux;
  for(aux = *l; aux; aux = aux->prox){
    arv_inserir(&raiz, &aux->p, cmp_pes, col, desc);
  }
  printf("[ ");
  arv_em_ordem(raiz, show_pes);
  printf("]\n\n");
  arv_liberar(raiz);
  return 1;
}

int select_order_tipo(struct no_tipo **l, char campo[], int desc){
  int col = col_tipo(campo);
  if(col < 0){
    printf("coluna %s invalida\n", campo);
    return 0;
  }

  struct no_arv *raiz = NULL;
  struct no_tipo *aux;
  for(aux = *l; aux; aux = aux->prox){
    arv_inserir(&raiz, &aux->t, cmp_tipo, col, desc);
  }
  printf("[ ");
  arv_em_ordem(raiz, show_tipo);
  printf("]\n\n");
  arv_liberar(raiz);
  return 1;
}

int select_order_pet(struct no_pet **l, char campo[], int desc){
  int col = col_pet(campo);
  if(col < 0){
    printf("coluna %s invalida\n", campo);
    return 0;
  }

  struct no_arv *raiz = NULL;
  struct no_pet *aux;
  for(aux = *l; aux; aux = aux->prox){
    arv_inserir(&raiz, &aux->p, cmp_pet, col, desc);
  }
  printf("[ ");
  arv_em_ordem(raiz, show_pet);
  printf("]\n\n");
  arv_liberar(raiz);
  return 1;
}
