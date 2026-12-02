#ifndef ARVORE_H
#define ARVORE_H

struct no_arv {
    void *dado;
    struct no_arv *esq;
    struct no_arv *dir;
};

typedef int (*cmp_arv)(const void *a, const void *b, int col);
typedef void (*mostrar_arv)(const void *dado);

int arv_inserir(struct no_arv **raiz, void *dado, cmp_arv cmp, int col, int desc);
void arv_em_ordem(struct no_arv *raiz, mostrar_arv mostrar);
void arv_liberar(struct no_arv *raiz);

#endif
