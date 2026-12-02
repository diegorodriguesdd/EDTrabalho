#ifndef FILES_H
#define FILES_H

#include "dados.h"

int auto_incremento(char nome_auto[]);
int load_pes(char *bin, struct no_pes **l);
int save_pes(char *bin, struct no_pes **l);
int load_tipo(char *bin, struct no_tipo **l);
int save_tipo(char *bin, struct no_tipo **l);
int load_pet(char *bin, struct no_pet **l);
int save_pet(char *bin, struct no_pet **l);

#endif
