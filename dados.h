#ifndef DADOS_H
#define DADOS_H

#define MAX_COLS 16
#define TAM_COL  64
#define TAM_VAL  256

struct pessoa {
    int codigo;
    char nome[100];
    char fone[20];
    char endereco[150];
    char data_nascimento[11];
};

struct tipo_pet {
    int codigo;
    char descricao[30];
};

struct pet {
    int codigo;
    int codigo_pes;
    char nome[30];
    int codigo_tipo_pet;
};

struct no_pes {
    struct pessoa p;
    struct no_pes *ant;
    struct no_pes *prox;
};

struct no_tipo {
    struct tipo_pet t;
    struct no_tipo *ant;
    struct no_tipo *prox;
};

struct no_pet {
    struct pet p;
    struct no_pet *ant;
    struct no_pet *prox;
};

struct comando {
    int num;
    char *texto;
};

struct no_cmd {
    struct comando c;
    struct no_cmd *prox;
};

struct fila_cmd {
    struct no_cmd *ini;
    struct no_cmd *fim;
};

enum { OP_INSERT, OP_SELECT, OP_DELETE, OP_UPDATE };
enum { TAB_PES, TAB_TIPO, TAB_PET };

struct operacao {
    int num;
    char *texto;
    int tipo;
    int tabela;

    int ncol;
    char col[MAX_COLS][TAM_COL];
    char val[MAX_COLS][TAM_VAL];
    int nulo[MAX_COLS];

    int tem_where;
    char w_campo[TAM_COL];
    char w_valor[TAM_VAL];
    int w_id;

    int tem_order;
    char o_campo[TAM_COL];
    int o_desc;
};

struct no_op {
    struct operacao op;
    struct no_op *prox;
};

struct fila_op {
    struct no_op *ini;
    struct no_op *fim;
};

#endif
