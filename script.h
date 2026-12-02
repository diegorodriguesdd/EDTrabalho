#ifndef SCRIPT_H
#define SCRIPT_H

#include "dados.h"
#include <stddef.h>

int validar_comando(const char *texto, struct operacao *op, char *motivo, size_t tam);

int read_script(
    struct no_pes **l_pes,
    struct no_tipo **l_tipo,
    struct no_pet **l_pet);

int executar_comando_usuario(
    const char *texto,
    struct no_pes **l_pes,
    struct no_tipo **l_tipo,
    struct no_pet **l_pet);

void modo_interativo(
    struct no_pes **l_pes,
    struct no_tipo **l_tipo,
    struct no_pet **l_pet);

#endif
