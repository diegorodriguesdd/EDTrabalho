#include <stdio.h>
#include "files.h"
#include "pessoa.h"
#include "tipo_pet.h"
#include "pet.h"

int auto_incremento(char nome_auto[]){
    FILE *f;
    f  = fopen(nome_auto, "rb+");
    if(f == NULL) {
        f  = fopen(nome_auto, "wb+");
        if(f == NULL) {
            printf("Nao foi possiel criar o arquivo!\n");
            return -1;
        }
    }

    int codigo = 1, aux;
    fseek(f, 0, SEEK_SET);
    fread(&codigo, sizeof(int), 1, f);
    aux = codigo;
    codigo++;
    fseek(f, 0, SEEK_SET);
    fwrite(&codigo, sizeof(int), 1, f);

    fclose(f);
    return aux;
}

int load_pes(char *bin, struct no_pes **l){
  FILE *f;
  f = fopen(bin, "rb+");
  if(f == NULL) return -1;

  struct pessoa p;
  fseek(f, 0, SEEK_SET);
  while(fread(&p, sizeof(struct pessoa), 1, f)){
    l_inserir_pes(l, p);
  }
  printf("Arquivo pessoa carregado com sucesso\n");

  fclose(f);
  return 1;
}

int save_pes(char *bin, struct no_pes **l){

  FILE *f;
  f = fopen(bin, "wb");
  if(f == NULL) {
    printf("Nao foi possiel criar o arquivo!\n");
    return -1;
  }

  fseek(f, 0, SEEK_SET);
  struct no_pes *aux = *l;
  while(aux){
    struct pessoa p = aux->p;
    fwrite(&p, sizeof(struct pessoa), 1, f);
    aux = aux->prox;
  }
  printf("Lista pessoa gravada na memoria\n");

  fclose(f);
  return 1;
}

int load_tipo(char *bin, struct no_tipo **l){
  FILE *f;
  f = fopen(bin, "rb+");
  if(f == NULL) return -1;

  struct tipo_pet t;;
  fseek(f, 0, SEEK_SET);
  while(fread(&t, sizeof(struct tipo_pet), 1, f)){
    l_inserir_tipo(l, t);
  }
  printf("Arquivo tipo_pet carregado com sucesso\n");

  fclose(f);
  return 1;
}

int save_tipo(char *bin, struct no_tipo **l){
  FILE *f;
  f = fopen(bin, "wb");
  if(f == NULL) {
    printf("Nao foi possiel criar o arquivo!\n");
    return -1;
  }

  fseek(f, 0, SEEK_SET);
  struct no_tipo *aux = *l;
  while(aux){
    struct tipo_pet t = aux->t;
    fwrite(&t, sizeof(struct tipo_pet), 1, f);
    aux = aux->prox;
  }
  printf("Lista tipo_pet gravada na memoria\n");

  fclose(f);
  return 1;
}

int load_pet(char *bin, struct no_pet **l){
  FILE *f;
  f = fopen(bin, "rb+");
  if(f == NULL) return -1;

  struct pet p;
  fseek(f, 0, SEEK_SET);
  while(fread(&p, sizeof(struct pet), 1, f)){
    l_inserir_pet(l, p);
  }
  printf("Arquivo pet carregado com sucesso\n");

  fclose(f);
  return 1;
}

int save_pet(char *bin, struct no_pet **l){
  FILE *f;
  f = fopen(bin, "wb");
  if(f == NULL) {
    printf("Nao foi possiel criar o arquivo!\n");
    return -1;
  }

  fseek(f, 0, SEEK_SET);
  struct no_pet *aux = *l;
  while(aux){
    struct pet p = aux->p;
    fwrite(&p, sizeof(struct pet), 1, f);
    aux = aux->prox;
  }
  printf("Lista pet gravada na memoria\n");

  fclose(f);
  return 1;
}
