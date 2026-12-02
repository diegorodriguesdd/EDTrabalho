#ifndef COMANDOS_H
#define COMANDOS_H

#include "dados.h"

int insert_into_pes(
    struct no_pes **l,
    char nome[],
    char fone[],
    char endereco[],
    char data_nascimento[]);

int insert_into_tipo(
    struct no_tipo **l,
    char descricao[]);

int insert_into_pet(
    struct no_pet **l,
    struct no_pes **l_pes,
    struct no_tipo **l_tipo,
    int codigo_pes,
    char nome[],
    int codigo_tipo_pet);

int select_pes(
    struct no_pes **l,
    struct no_pet **l_pet,
    char comando[],
    char campo[],
    char value[],
    int id);
int select_tipo(
    struct no_tipo **l,
    struct no_pet **l_pet,
    char comando[],
    char campo[],
    char value[],
    int id);
int select_pet(
    struct no_pet **l,
    struct no_pes **l_pes,
    struct no_tipo **l_tipo,
    char comando[],
    char campo[],
    char value[],
    int id);

int update_pes(
    struct no_pes **l,
    char campo[],
    char value[],
    int id,
    char nome[],
    char fone[],
    char endereco[],
    char data_nascimento[]);

int update_tipo(
    struct no_tipo **l,
    char campo[],
    char value[],
    int id,
    char descricao[]);

int update_pet(
    struct no_pet **l,
    struct no_pes **l_pes,
    struct no_tipo **l_tipo,
    char campo[],
    char value[],
    int id,
    char nome[],
    int codigo_pes,
    int codigo_tipo_pet);

int select_order_pes(struct no_pes **l, char campo[], int desc);
int select_order_tipo(struct no_tipo **l, char campo[], int desc);
int select_order_pet(struct no_pet **l, char campo[], int desc);

#endif
