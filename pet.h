#ifndef PET_H
#define PET_H

#include "dados.h"

int l_inserir_pet(struct no_pet **l, struct pet p);
struct no_pet *l_buscar_codigo_pet(struct no_pet **l, int codigo);
struct no_pet *l_buscar_codigo_pes_pet(struct no_pet **l, int codigo_pes);
struct no_pet *l_buscar_nome_pet(struct no_pet **l, char nome[]);
struct no_pet *l_buscar_codigo_tipo_pet(
    struct no_pet **l, int codigo_tipo_pet);
struct no_pet *l_buscar_pet(
    struct no_pet **l,
    char campo[],
    char value[],
    int id);
int l_remover_pet(struct no_pet **l, struct no_pet *where);
int l_alterar_pet(
    struct no_pet *where,
    int codigo_pes,
    char nome[],
    int codigo_tipo_pet);
void mostrar_pet(struct pet p, struct no_pes **l_pes, struct no_tipo **l_tipo);
void mostrar_pet_r(struct pet p);
void l_mostrar_pet(struct no_pet *aux, struct no_pes **l_pes, struct no_tipo **l_tipo);

#endif
