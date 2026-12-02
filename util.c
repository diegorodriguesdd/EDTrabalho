#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include "util.h"

int icmp(const char *a, const char *b){
  while(*a && *b){
    int d = tolower((unsigned char)*a) - tolower((unsigned char)*b);
    if(d != 0) return d;
    a++;
    b++;
  }
  return tolower((unsigned char)*a) - tolower((unsigned char)*b);
}

int eh_inteiro(const char *s, int *out){
  char *fim;
  long v;
  if(*s == '\0') return 0;
  v = strtol(s, &fim, 10);
  if(*fim != '\0') return 0;
  *out = (int)v;
  return 1;
}

int cmp_data(const char *a, const char *b){
  int da, ma, ya, db, mb, yb;
  if(sscanf(a, "%d/%d/%d", &da, &ma, &ya) == 3 &&
     sscanf(b, "%d/%d/%d", &db, &mb, &yb) == 3){
    if(ya != yb) return ya - yb;
    if(ma != mb) return ma - mb;
    return da - db;
  }
  return icmp(a, b);
}
