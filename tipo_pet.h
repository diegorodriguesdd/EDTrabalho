#ifndef TIPO_PET_H
#define TIPO_PET_H

#include "dados.h"

int l_inserir_tipo(struct no_tipo **l, struct tipo_pet t);
struct no_tipo *l_buscar_codigo_tipo(struct no_tipo **l, int codigo);
struct no_tipo *l_buscar_descricao_tipo(struct no_tipo **l, char descricao[]);
struct no_tipo *l_buscar_tipo(
    struct no_tipo **l,
    char campo[],
    char value[],
    int id);
int l_remover_tipo(struct no_tipo **l, struct no_tipo *where);
int l_alterar_tipo(
    struct no_tipo *where,
    char descricao[]);
void mostrar_tipo(struct tipo_pet t);
void l_mostrar_tipo(struct no_tipo *aux);

#endif
