#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdarg.h>
#include "script.h"
#include "fila.h"
#include "util.h"
#include "comandos.h"
#include "pessoa.h"
#include "tipo_pet.h"
#include "pet.h"

#define ARQUIVO_SCRIPT "script.txt"
#define MAX_TOK 128
#define TAM_TOK TAM_VAL

static const char *NOME_TAB[] = {"pessoa", "tipo_pet", "pet"};

static const char *COLUNAS[3][6] = {
  {"codigo", "nome", "fone", "endereco", "data_nascimento", NULL},
  {"codigo", "descricao", NULL},
  {"codigo", "codigo_pes", "nome", "codigo_tipo", NULL}
};

struct token {
  char txt[TAM_TOK];
  int str;
};

struct cursor {
  struct token *t;
  int n;
  int i;
};

static char g_motivo[256];

static void erro(const char *fmt, ...){
  va_list ap;
  va_start(ap, fmt);
  vsnprintf(g_motivo, sizeof g_motivo, fmt, ap);
  va_end(ap);
}

static size_t normalizar_texto(unsigned char *buf, size_t lidos){
  size_t i = 0, j = 0;
  if(lidos >= 3 && buf[0] == 0xEF && buf[1] == 0xBB && buf[2] == 0xBF) i = 3;

  while(i < lidos){
    if(buf[i] == 0xE2 && i + 2 < lidos && buf[i + 1] == 0x80 &&
       (buf[i + 2] == 0x98 || buf[i + 2] == 0x99 ||
        buf[i + 2] == 0x9C || buf[i + 2] == 0x9D)){
      buf[j++] = (buf[i + 2] == 0x98 || buf[i + 2] == 0x99) ? '\'' : '"';
      i += 3;
    }
    else if(buf[i] == '\r'){
      i++;
    }
    else {
      buf[j++] = buf[i++];
    }
  }
  buf[j] = '\0';
  return j;
}

static char *ler_arquivo(const char *nome){
  FILE *f = fopen(nome, "rb");
  if(f == NULL) return NULL;

  fseek(f, 0, SEEK_END);
  long tam = ftell(f);
  fseek(f, 0, SEEK_SET);

  unsigned char *buf = malloc(tam + 1);
  if(buf == NULL){
    fclose(f);
    return NULL;
  }
  size_t lidos = fread(buf, 1, tam, f);
  fclose(f);

  normalizar_texto(buf, lidos);
  return (char *)buf;
}

static int eh_delim(char c){
  return isspace((unsigned char)c) || strchr("(),=*'\"", c) != NULL;
}

static int tokenizar(const char *s, struct token *t, int max){
  int n = 0;

  while(*s){
    if(isspace((unsigned char)*s)){
      s++;
      continue;
    }
    if(n >= max){
      erro("comando muito longo");
      return -1;
    }

    struct token *k = &t[n];
    int len = 0;
    k->str = 0;

    if(*s == '\'' || *s == '"'){
      char q = *s++;
      k->str = 1;
      for(;;){
        if(*s == '\0'){
          erro("string sem aspas de fechamento");
          return -1;
        }
        if(*s == q){
          if(s[1] == q){  /* '' dentro de string = aspa literal */
            if(len < TAM_TOK - 1) k->txt[len++] = q;
            s += 2;
            continue;
          }
          s++;
          break;
        }
        if(len < TAM_TOK - 1) k->txt[len++] = *s;
        s++;
      }
    }
    else if(strchr("(),=*", *s)){
      k->txt[len++] = *s++;
    }
    else {
      while(*s && !eh_delim(*s)){
        if(len < TAM_TOK - 1) k->txt[len++] = *s;
        s++;
      }
    }

    k->txt[len] = '\0';
    n++;
  }
  return n;
}

static int eh_simbolo(const struct token *k){
  return !k->str && k->txt[1] == '\0' && strchr("(),=*", k->txt[0]) != NULL;
}

static int fim_tokens(struct cursor *c){
  return c->i >= c->n;
}

/* consome a palavra-chave kw, se for a proxima */
static int eat_kw(struct cursor *c, const char *kw){
  if(c->i < c->n && !c->t[c->i].str && icmp(c->t[c->i].txt, kw) == 0){
    c->i++;
    return 1;
  }
  return 0;
}

static int eat_sym(struct cursor *c, char s){
  if(c->i < c->n && eh_simbolo(&c->t[c->i]) && c->t[c->i].txt[0] == s){
    c->i++;
    return 1;
  }
  return 0;
}

/* identificador / palavra sem aspas */
static struct token *eat_word(struct cursor *c){
  if(c->i < c->n && !c->t[c->i].str && !eh_simbolo(&c->t[c->i])){
    return &c->t[c->i++];
  }
  return NULL;
}

/* valor: texto entre aspas ou palavra/numero sem aspas (ex.: josé) */
static struct token *eat_valor(struct cursor *c){
  if(c->i < c->n && (c->t[c->i].str || !eh_simbolo(&c->t[c->i]))){
    return &c->t[c->i++];
  }
  return NULL;
}

static int tabela_id(const char *nome){
  int i;
  for(i = 0; i < 3; i++){
    if(icmp(nome, NOME_TAB[i]) == 0) return i;
  }
  return -1;
}

static int coluna_idx(int tab, const char *txt, char *norm){
  int i;
  size_t k;

  for(k = 0; txt[k] && k < TAM_COL - 1; k++){
    norm[k] = (char)tolower((unsigned char)txt[k]);
  }
  norm[k] = '\0';

  if(tab == TAB_PET && strcmp(norm, "codigo_cli") == 0){
    strcpy(norm, "codigo_pes");
  }
  for(i = 0; COLUNAS[tab][i] != NULL; i++){
    if(strcmp(COLUNAS[tab][i], norm) == 0) return i;
  }
  return -1;
}

/* valor da coluna no insert; NULL se ausente ou se foi informado NULL */
static char *valor_op(struct operacao *op, const char *col){
  int i;
  for(i = 0; i < op->ncol; i++){
    if(strcmp(op->col[i], col) == 0){
      return op->nulo[i] ? NULL : op->val[i];
    }
  }
  return NULL;
}

static char *valor_set(struct operacao *op, const char *col){
  int i;
  for(i = 0; i < op->ncol; i++){
    if(strcmp(op->col[i], col) == 0){
      return op->nulo[i] ? "" : op->val[i];
    }
  }
  return NULL;
}

static int parse_insert(struct cursor *c, struct operacao *o){
  struct token *tn;
  struct token *val[MAX_COLS];
  int nval = 0, tab, i, n;
  char *cod;

  o->tipo = OP_INSERT;

  if(!eat_kw(c, "into")){
    erro("esperado 'into' depois de insert");
    return 0;
  }
  tn = eat_word(c);
  if(tn == NULL){
    erro("nome da tabela esperado");
    return 0;
  }
  tab = tabela_id(tn->txt);
  if(tab < 0){
    erro("tabela '%s' nao existe", tn->txt);
    return 0;
  }
  o->tabela = tab;

  if(!eat_sym(c, '(')){
    erro("esperado '(' com a lista de colunas");
    return 0;
  }
  do {
    struct token *k = eat_word(c);
    if(k == NULL){
      erro("nome de coluna esperado");
      return 0;
    }
    if(o->ncol >= MAX_COLS){
      erro("colunas demais");
      return 0;
    }
    if(coluna_idx(tab, k->txt, o->col[o->ncol]) < 0){
      erro("coluna '%s' nao existe na tabela %s", k->txt, NOME_TAB[tab]);
      return 0;
    }
    o->ncol++;
  } while(eat_sym(c, ','));

  if(!eat_sym(c, ')') || !eat_kw(c, "values") || !eat_sym(c, '(')){
    erro("esperado ') values (' depois da lista de colunas");
    return 0;
  }
  do {
    struct token *v = eat_valor(c);
    if(v == NULL){
      erro("valor esperado");
      return 0;
    }
    if(nval >= MAX_COLS){
      erro("valores demais");
      return 0;
    }
    val[nval++] = v;
  } while(eat_sym(c, ','));

  if(!eat_sym(c, ')') || !fim_tokens(c)){
    erro("esperado ')' no fim da lista de valores");
    return 0;
  }
  if(o->ncol != nval){
    erro("%d coluna(s) para %d valor(es)", o->ncol, nval);
    return 0;
  }

  for(i = 0; i < nval; i++){
    snprintf(o->val[i], TAM_VAL, "%s", val[i]->txt);
    o->nulo[i] = (!val[i]->str && icmp(val[i]->txt, "null") == 0);
  }

  cod = valor_op(o, "codigo");
  if(cod != NULL && !eh_inteiro(cod, &n)){
    erro("codigo deve ser um numero inteiro");
    return 0;
  }

  if(tab == TAB_PET){
    char *cp = valor_op(o, "codigo_pes");
    char *nome = valor_op(o, "nome");
    char *ct = valor_op(o, "codigo_tipo");
    if(cp == NULL || nome == NULL || ct == NULL){
      erro("pet exige os campos codigo_cli, nome e codigo_tipo");
      return 0;
    }
    if(!eh_inteiro(cp, &n) || !eh_inteiro(ct, &n)){
      erro("codigo_cli e codigo_tipo devem ser numeros inteiros");
      return 0;
    }
  }
  return 1;
}

static int parse_where(struct cursor *c, struct operacao *o, int tab){
  struct token *k, *valor;

  o->tem_where = 1;
  k = eat_word(c);
  if(k == NULL){
    erro("coluna esperada depois de where");
    return 0;
  }
  if(coluna_idx(tab, k->txt, o->w_campo) < 0){
    erro("coluna '%s' nao existe na tabela %s", k->txt, NOME_TAB[tab]);
    return 0;
  }
  if(!eat_sym(c, '=')){
    erro("apenas o operador '=' e suportado no where");
    return 0;
  }
  valor = eat_valor(c);
  if(valor == NULL){
    erro("valor esperado depois de '='");
    return 0;
  }
  snprintf(o->w_valor, TAM_VAL, "%s", valor->txt);
  if(!eh_inteiro(o->w_valor, &o->w_id)) o->w_id = 0;
  return 1;
}

/* update <tabela> set col = valor [, col = valor ...] where col = valor */
static int parse_update(struct cursor *c, struct operacao *o){
  struct token *tn, *k, *v;
  char col[TAM_COL];
  int tab, i, n;

  o->tipo = OP_UPDATE;

  tn = eat_word(c);
  if(tn == NULL){
    erro("nome da tabela esperado");
    return 0;
  }
  tab = tabela_id(tn->txt);
  if(tab < 0){
    erro("tabela '%s' nao existe", tn->txt);
    return 0;
  }
  o->tabela = tab;

  if(!eat_kw(c, "set")){
    erro("esperado 'set' depois do nome da tabela");
    return 0;
  }
  do {
    k = eat_word(c);
    if(k == NULL){
      erro("nome de coluna esperado depois de set");
      return 0;
    }
    if(o->ncol >= MAX_COLS){
      erro("colunas demais");
      return 0;
    }
    if(coluna_idx(tab, k->txt, col) < 0){
      erro("coluna '%s' nao existe na tabela %s", k->txt, NOME_TAB[tab]);
      return 0;
    }
    if(strcmp(col, "codigo") == 0){
      erro("a coluna codigo nao pode ser alterada");
      return 0;
    }
    for(i = 0; i < o->ncol; i++){
      if(strcmp(o->col[i], col) == 0){
        erro("coluna '%s' repetida no set", col);
        return 0;
      }
    }
    if(!eat_sym(c, '=')){
      erro("esperado '=' depois da coluna '%s'", col);
      return 0;
    }
    v = eat_valor(c);
    if(v == NULL){
      erro("valor esperado depois de '='");
      return 0;
    }
    snprintf(o->col[o->ncol], TAM_COL, "%s", col);
    snprintf(o->val[o->ncol], TAM_VAL, "%s", v->txt);
    o->nulo[o->ncol] = (!v->str && icmp(v->txt, "null") == 0);
    o->ncol++;
  } while(eat_sym(c, ','));

  if(!eat_kw(c, "where")){
    erro("update exige uma clausula where");
    return 0;
  }
  if(!parse_where(c, o, tab)) return 0;
  if(!fim_tokens(c)){
    erro("texto inesperado no fim do comando: '%s'", c->t[c->i].txt);
    return 0;
  }

  for(i = 0; i < o->ncol; i++){
    int opcional = (tab == TAB_PES &&
        (strcmp(o->col[i], "fone") == 0 || strcmp(o->col[i], "endereco") == 0));

    if(o->nulo[i] && !opcional){
      erro("a coluna '%s' nao aceita NULL", o->col[i]);
      return 0;
    }
    if(tab == TAB_PET &&
       (strcmp(o->col[i], "codigo_pes") == 0 || strcmp(o->col[i], "codigo_tipo") == 0)){
      if(!eh_inteiro(o->val[i], &n) || n <= 0){
        erro("%s deve ser um numero inteiro positivo", o->col[i]);
        return 0;
      }
    }
  }
  return 1;
}

/* select * from t [where c = v] [order by c [asc|desc]]  /  delete from t where c = v */
static int parse_consulta(struct cursor *c, struct operacao *o, int apagar){
  struct token *tn, *k;
  char nome[TAM_COL];
  int tab;

  o->tipo = apagar ? OP_DELETE : OP_SELECT;

  if(!apagar && !eat_sym(c, '*')){
    erro("apenas 'select *' e suportado");
    return 0;
  }
  if(!eat_kw(c, "from")){
    erro("esperado 'from'");
    return 0;
  }
  tn = eat_word(c);
  if(tn == NULL){
    erro("nome da tabela esperado");
    return 0;
  }
  tab = tabela_id(tn->txt);
  if(tab < 0){
    erro("tabela '%s' nao existe", tn->txt);
    return 0;
  }
  o->tabela = tab;

  if(eat_kw(c, "where")){
    if(!parse_where(c, o, tab)) return 0;
  }
  else if(apagar){
    erro("delete exige uma clausula where");
    return 0;
  }

  if(!apagar && eat_kw(c, "order")){
    o->tem_order = 1;
    if(!eat_kw(c, "by")){
      erro("esperado 'by' depois de order");
      return 0;
    }
    k = eat_word(c);
    if(k == NULL){
      erro("coluna esperada depois de order by");
      return 0;
    }
    if(coluna_idx(tab, k->txt, nome) < 0){
      erro("coluna '%s' nao existe na tabela %s", k->txt, NOME_TAB[tab]);
      return 0;
    }
    snprintf(o->o_campo, TAM_COL, "%s", nome);
    if(eat_kw(c, "desc")) o->o_desc = 1;
    else eat_kw(c, "asc");
  }

  if(!fim_tokens(c)){
    erro("texto inesperado no fim do comando: '%s'", c->t[c->i].txt);
    return 0;
  }
  return 1;
}

int validar_comando(const char *texto, struct operacao *op, char *motivo, size_t tam){
  struct token toks[MAX_TOK];
  struct cursor c;
  struct token *k;
  struct operacao tmp;
  struct operacao *o = op ? op : &tmp;
  int n, ok = 0;

  memset(o, 0, sizeof *o);
  g_motivo[0] = '\0';

  n = tokenizar(texto, toks, MAX_TOK);
  if(n >= 0){
    c.t = toks;
    c.n = n;
    c.i = 0;

    k = eat_word(&c);
    if(k == NULL)                         erro("comando vazio ou invalido");
    else if(icmp(k->txt, "insert") == 0)  ok = parse_insert(&c, o);
    else if(icmp(k->txt, "select") == 0)  ok = parse_consulta(&c, o, 0);
    else if(icmp(k->txt, "delete") == 0)  ok = parse_consulta(&c, o, 1);
    else if(icmp(k->txt, "update") == 0)  ok = parse_update(&c, o);
    else                                  erro("comando '%s' nao reconhecido", k->txt);
  }

  if(!ok && motivo != NULL && tam > 0){
    snprintf(motivo, tam, "%s", g_motivo);
  }
  return ok;
}

static void quebrar_em_comandos(char *buf, struct fila_cmd *f, int *total){
  char *p = buf;

  while(*p){
    char *ini = p;
    char q = 0;
    int prof = 0;

    while(*p){
      if(*p == '\n'){
        q = 0;
        if(prof <= 0) break;
        p++;
      }
      else if(q){
        if(*p == q) q = 0;
        p++;
      }
      else if(*p == '\'' || *p == '"'){
        q = *p;
        p++;
      }
      else if(p[0] == '-' && p[1] == '-'){
        while(*p && *p != '\n') *p++ = ' ';
      }
      else if(*p == ';'){
        break;
      }
      else {
        if(*p == '(') prof++;
        else if(*p == ')') prof--;
        p++;
      }
    }
    if(*p){
      *p = '\0';
      p++;
    }

    while(isspace((unsigned char)*ini)) ini++;
    char *fim = ini + strlen(ini);
    while(fim > ini && isspace((unsigned char)fim[-1])) *--fim = '\0';
    if(*ini == '\0') continue;

    (*total)++;
    f_cmd_inserir(f, *total, ini);
  }
}

/* le o arquivo de script e enfileira cada comando; retorna quantos leu (ou -1) */
static int carregar_comandos(const char *arquivo, struct fila_cmd *f){
  char *buf = ler_arquivo(arquivo);
  if(buf == NULL) return -1;

  int total = 0;
  quebrar_em_comandos(buf, f, &total);
  free(buf);
  return total;
}

static void filtrar_comandos(struct fila_cmd *f){
  struct fila_cmd validos = {NULL, NULL};
  struct comando c;
  char motivo[256];

  while(f_cmd_remover(f, &c)){
    if(validar_comando(c.texto, NULL, motivo, sizeof motivo)){
      f_cmd_inserir(&validos, c.num, c.texto);
    }
    else {
      printf("[%d] descartado (%s): %s\n", c.num, motivo, c.texto);
    }
    free(c.texto);
  }
  *f = validos;
}

static void separar_comandos(
    struct fila_cmd *f,
    struct fila_op *f_pes,
    struct fila_op *f_tipo,
    struct fila_op *f_pet){

  struct comando c;
  struct operacao op;

  while(!f_cmd_vazia(f)){
    f_cmd_remover(f, &c);

    if(!validar_comando(c.texto, &op, NULL, 0)){
      free(c.texto);
      continue;
    }
    op.num = c.num;
    op.texto = c.texto;

    struct fila_op *destino =
        (op.tabela == TAB_PES) ? f_pes :
        (op.tabela == TAB_TIPO) ? f_tipo : f_pet;

    if(!f_op_inserir(destino, &op)) free(c.texto);
  }
}

/* imprime o comando em uma linha so, com os espacos colapsados */
static void imprimir_comando(int num, const char *cmd){
  int pendente = 0, inicio = 1;
  printf("\n[%d] ", num);
  for(; *cmd; cmd++){
    if(isspace((unsigned char)*cmd)){
      pendente = 1;
      continue;
    }
    if(pendente && !inicio) putchar(' ');
    pendente = 0;
    inicio = 0;
    putchar(*cmd);
  }
  printf(";\n");
}

static void executar_op_pes(struct operacao *op, struct no_pes **l, struct no_pet **l_pet){
  char *comando = (op->tipo == OP_DELETE) ? "delete" : "select";

  if(op->tipo == OP_INSERT){
    int id = 0;
    char *cod  = valor_op(op, "codigo");
    char *fone = valor_op(op, "fone");
    char *end  = valor_op(op, "endereco");
    if(cod) eh_inteiro(cod, &id);

    insert_into_pes(
        l, valor_op(op, "nome"),
        fone ? fone : NULL, end ? end : NULL,
        valor_op(op, "data_nascimento"));
  }
  else if(op->tipo == OP_UPDATE){
    /* NULL = coluna fora do set, nao altera */
    update_pes(
        l, op->w_campo, op->w_valor, op->w_id,
        valor_set(op, "nome"), valor_set(op, "fone"),
        valor_set(op, "endereco"), valor_set(op, "data_nascimento"));
  }
  else if(op->tem_where){
    select_pes(l, l_pet, comando, op->w_campo, op->w_valor, op->w_id);
  }
  else if(op->tem_order){
    select_order_pes(l, op->o_campo, op->o_desc);
  }
  else {
    l_mostrar_pes(*l);
  }
}

static void executar_op_tipo(struct operacao *op, struct no_tipo **l, struct no_pet **l_pet){
  char *comando = (op->tipo == OP_DELETE) ? "delete" : "select";

  if(op->tipo == OP_INSERT){
    int id = 0;
    char *cod = valor_op(op, "codigo");
    if(cod) eh_inteiro(cod, &id);
    insert_into_tipo(l, valor_op(op, "descricao"));
  }
  else if(op->tipo == OP_UPDATE){
    update_tipo(l, op->w_campo, op->w_valor, op->w_id, valor_set(op, "descricao"));
  }
  else if(op->tem_where){
    select_tipo(l, l_pet, comando, op->w_campo, op->w_valor, op->w_id);
  }
  else if(op->tem_order){
    select_order_tipo(l, op->o_campo, op->o_desc);
  }
  else {
    l_mostrar_tipo(*l);
  }
}

static void executar_op_pet(
    struct operacao *op,
    struct no_pet **l,
    struct no_pes **l_pes,
    struct no_tipo **l_tipo){

  char *comando = (op->tipo == OP_DELETE) ? "delete" : "select";

  if(op->tipo == OP_INSERT){
    int id = 0, cod_pes = 0, cod_tipo = 0;
    char *cod = valor_op(op, "codigo");
    if(cod) eh_inteiro(cod, &id);
    /* presenca e tipo dos campos ja foram garantidos em validar_comando */
    eh_inteiro(valor_op(op, "codigo_pes"), &cod_pes);
    eh_inteiro(valor_op(op, "codigo_tipo"), &cod_tipo);

    insert_into_pet(
        l, l_pes, l_tipo,
        cod_pes, valor_op(op, "nome"), cod_tipo);
  }
  else if(op->tipo == OP_UPDATE){
    int cod_pes = 0, cod_tipo = 0;     /* 0 = nao altera */
    char *v;
    /* os valores ja foram validados como inteiros positivos em parse_update */
    v = valor_set(op, "codigo_pes");
    if(v) eh_inteiro(v, &cod_pes);
    v = valor_set(op, "codigo_tipo");
    if(v) eh_inteiro(v, &cod_tipo);

    update_pet(
        l, l_pes, l_tipo, op->w_campo, op->w_valor, op->w_id,
        valor_set(op, "nome"), cod_pes, cod_tipo);
  }
  else if(op->tem_where){
    select_pet(l, l_pes, l_tipo, comando, op->w_campo, op->w_valor, op->w_id);
  }
  else if(op->tem_order){
    select_order_pet(l, op->o_campo, op->o_desc);
  }
  else {
    l_mostrar_pet(*l, l_pes, l_tipo);
  }
}

static void processar_fila_pes(struct fila_op *f, struct no_pes **l, struct no_pet **l_pet, int detalhado){
  struct operacao op;
  if(detalhado){
    printf("\n======== operacoes de pessoa ========\n");
    if(f_op_vazia(f)) printf("(nenhuma)\n");
  }
  while(f_op_remover(f, &op)){
    if(detalhado) imprimir_comando(op.num, op.texto);
    executar_op_pes(&op, l, l_pet);
    free(op.texto);
  }
}

static void processar_fila_tipo(struct fila_op *f, struct no_tipo **l, struct no_pet **l_pet, int detalhado){
  struct operacao op;
  if(detalhado){
    printf("\n======== operacoes de tipo de pet ========\n");
    if(f_op_vazia(f)) printf("(nenhuma)\n");
  }
  while(f_op_remover(f, &op)){
    if(detalhado) imprimir_comando(op.num, op.texto);
    executar_op_tipo(&op, l, l_pet);
    free(op.texto);
  }
}

static void processar_fila_pet(
    struct fila_op *f,
    struct no_pet **l,
    struct no_pes **l_pes,
    struct no_tipo **l_tipo,
    int detalhado){

  struct operacao op;
  if(detalhado){
    printf("\n======== operacoes de pet ========\n");
    if(f_op_vazia(f)) printf("(nenhuma)\n");
  }
  while(f_op_remover(f, &op)){
    if(detalhado) imprimir_comando(op.num, op.texto);
    executar_op_pet(&op, l, l_pes, l_tipo);
    free(op.texto);
  }
}

static void processar_comandos(
    struct fila_cmd *fila_comandos,
    struct no_pes **l_pes,
    struct no_tipo **l_tipo,
    struct no_pet **l_pet,
    int detalhado){

  struct fila_op fila_pes = {NULL, NULL};
  struct fila_op fila_tipo = {NULL, NULL};
  struct fila_op fila_pet = {NULL, NULL};

  filtrar_comandos(fila_comandos);
  separar_comandos(fila_comandos, &fila_pes, &fila_tipo, &fila_pet);

  /* tipo e pessoa vem antes de pet, pois um pet depende de ambos */
  processar_fila_tipo(&fila_tipo, l_tipo, l_pet, detalhado);
  processar_fila_pes(&fila_pes, l_pes, l_pet, detalhado);
  processar_fila_pet(&fila_pet, l_pet, l_pes, l_tipo, detalhado);
}

int read_script(
    struct no_pes **l_pes,
    struct no_tipo **l_tipo,
    struct no_pet **l_pet){

  struct fila_cmd fila_comandos = {NULL, NULL};

  int lidos = carregar_comandos(ARQUIVO_SCRIPT, &fila_comandos);
  if(lidos < 0){
    printf("Nao foi possivel abrir o arquivo %s\n", ARQUIVO_SCRIPT);
    return -1;
  }
  printf("\n%d comando(s) lido(s) de %s\n", lidos, ARQUIVO_SCRIPT);

  processar_comandos(&fila_comandos, l_pes, l_tipo, l_pet, 1);

  printf("\nScript finalizado.\n\n");
  return lidos;
}

int executar_comando_usuario(
    const char *texto,
    struct no_pes **l_pes,
    struct no_tipo **l_tipo,
    struct no_pet **l_pet){

  static int contador = 0;
  struct fila_cmd fila_comandos = {NULL, NULL};
  size_t n = strlen(texto);
  int antes = contador;

  unsigned char *buf = malloc(n + 1);
  if(buf == NULL) return -1;
  memcpy(buf, texto, n + 1);
  normalizar_texto(buf, n);

  /* o texto digitado passa pela mesma quebra/fila usada para o script */
  quebrar_em_comandos((char *)buf, &fila_comandos, &contador);
  free(buf);

  processar_comandos(&fila_comandos, l_pes, l_tipo, l_pet, 0);
  return contador - antes;
}

void modo_interativo(
    struct no_pes **l_pes,
    struct no_tipo **l_tipo,
    struct no_pet **l_pet){

  char linha[2048];

  printf("Modo interativo: digite um comando (ex.: select * from pessoa;)\n");
  printf("Digite 'sair' para encerrar e salvar.\n");

  for(;;){
    printf("\nsql> ");
    fflush(stdout);

    if(fgets(linha, sizeof linha, stdin) == NULL) break;       /* fim da entrada */

    size_t n = strlen(linha);
    if(n > 0 && linha[n - 1] != '\n' && !feof(stdin)){         /* linha maior que o buffer */
      int ch;
      while((ch = getchar()) != '\n' && ch != EOF);
      printf("  erro: comando muito longo\n");
      continue;
    }

    /* comando de saida: "sair", "exit" ou "quit", com ou sem ';' */
    char *ini = linha;
    while(isspace((unsigned char)*ini)) ini++;
    char *fim = ini + strlen(ini);
    while(fim > ini && (isspace((unsigned char)fim[-1]) || fim[-1] == ';')) fim--;
    char guarda = *fim;
    *fim = '\0';
    int sair = (icmp(ini, "sair") == 0 || icmp(ini, "exit") == 0 || icmp(ini, "quit") == 0);
    *fim = guarda;
    if(sair) break;

    executar_comando_usuario(linha, l_pes, l_tipo, l_pet);
  }
  printf("\n");
}
