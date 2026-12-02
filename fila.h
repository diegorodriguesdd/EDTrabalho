#ifndef FILA_H
#define FILA_H

#include "dados.h"

int f_cmd_vazia(struct fila_cmd *f);
int f_cmd_inserir(struct fila_cmd *f, int num, const char *texto);
int f_cmd_remover(struct fila_cmd *f, struct comando *saida);
int f_op_vazia(struct fila_op *f);
int f_op_inserir(struct fila_op *f, const struct operacao *op);
int f_op_remover(struct fila_op *f, struct operacao *saida);

#endif
