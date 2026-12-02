#include <stdio.h>
#include "dados.h"
#include "pessoa.h"
#include "tipo_pet.h"
#include "pet.h"
#include "files.h"
#include "comandos.h"
#include "script.h"

void main_menu(struct no_pes **l_pes, struct no_tipo **l_tipo, struct no_pet **l_pet);

void commands_menu(struct no_pes **l_pes, struct no_tipo **l_tipo, struct no_pet **l_pet){
  int m;
  printf("\n[1] - Mostrar listas\n[2] - Voltar\n");
  scanf(" %d", &m);
  switch(m){
    case 1:
      l_mostrar_pes(*l_pes);
      l_mostrar_tipo(*l_tipo);
      l_mostrar_pet(*l_pet, l_pes, l_tipo);
      main_menu(l_pes, l_tipo, l_pet);
      break;
    case 2:
      main_menu(l_pes, l_tipo, l_pet);;
      break;
    default:
      printf("Opcao invalida\n");
      printf("Salvando listas e finalizando\n");
      save_pes("bin/pessoa.bin", l_pes);
      save_tipo("bin/tipo_pet.bin", l_tipo);
      save_pet("bin/pet.bin", l_pet);
      break;
  }
}

void main_menu(struct no_pes **l_pes, struct no_tipo **l_tipo, struct no_pet **l_pet){
  int m;
  printf("\n[1] - Script\n[2] - Prompt\n[3] - Comandos estaticos\n[4] - Salvar e sair\n");
  scanf(" %d", &m);
  switch (m) {
    case 1:
      printf("Opção 1\n");
      read_script(l_pes, l_tipo, l_pet);
      main_menu(l_pes, l_tipo, l_pet);
      break;
    case 2:
      printf("Opção 2\n");
      modo_interativo(l_pes, l_tipo, l_pet);
      main_menu(l_pes, l_tipo, l_pet);
      break;
    case 3:
      printf("Opcao co\n");
      commands_menu(l_pes, l_tipo, l_pet);
      break;
    case 4:
      printf("Salvando as listas na memoria\n");
      save_pes("bin/pessoa.bin", l_pes);
      save_tipo("bin/tipo_pet.bin", l_tipo);
      save_pet("bin/pet.bin", l_pet);
      break;
    default:
      printf("Opção inválida\n");
      printf("Salvando listas e finalizando\n");
      save_pes("bin/pessoa.bin", l_pes);
      save_tipo("bin/tipo_pet.bin", l_tipo);
      save_pet("bin/pet.bin", l_pet);
      break;
  }
}

int main(void) {
    struct no_pes *lista_pessoas = NULL;
    struct no_tipo *lista_tipos = NULL;
    struct no_pet *lista_pets = NULL;

    load_pes("bin/pessoas.bin", &lista_pessoas);
    load_tipo("bin/tipos.bin", &lista_tipos);
    load_pet("bin/pets.bin", &lista_pets);

    main_menu(&lista_pessoas, &lista_tipos, &lista_pets);
    return 0;
}
