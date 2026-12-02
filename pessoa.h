#ifndef PESSOA_H
#define PESSOA_H

#include "dados.h"

int l_inserir_pes(struct no_pes **l, struct pessoa p);
struct no_pes *l_buscar_codigo_pes(struct no_pes **l, int codigo);
struct no_pes *l_buscar_nome_pes(struct no_pes **l, char nome[]);
struct no_pes *l_buscar_fone_pes(struct no_pes **l, char fone[]);
struct no_pes *l_buscar_endereco_pes(struct no_pes **l, char endereco[]);
struct no_pes *l_buscar_data_nascimento_pes(
    struct no_pes **l, char data_nascimento[]);
struct no_pes *l_buscar_pes(
    struct no_pes **l,
    char campo[],
    char value[],
    int id);
int l_remover_pes(struct no_pes **l, struct no_pes *where);
int l_alterar_pes(
    struct no_pes *where,
    char nome[],
    char fone[],
    char endereco[],
    char data_nascimento[]);
void mostrar_pes(struct pessoa p);
void l_mostrar_pes(struct no_pes *aux);

#endif
