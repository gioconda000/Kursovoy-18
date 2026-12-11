#ifndef INPUT_H
#define INPUT_H
#include "model.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>
static const char *const names[] = {"DBS", "IOP", "SRV"};
static inline long integer(const char *token) {
    char *end;
    errno = 0;
    long v = strtol(token,&end,10);
    return errno || end==token || *end ? -1 : v;
}
static inline void record(Series *s, char fields[3][96]) {
    int c=0;
    while (c<COMPONENTS && strcmp(fields[0],names[c])) ++c;
    if (c==COMPONENTS) { ++s->unknown; return; }
    long t = integer(fields[1]);
    char *end;
    errno = 0;
    double x = strtod(fields[2],&end);
    if (t<1 || t>LIMIT || end==fields[2] || *end || errno || !isfinite(x)) {
        ++s->bad;
        return;
    }
    if (isfinite(s->x[c][t-1])) ++s->duplicates;
    s->x[c][t-1]=x;
    if (t>s->n) s->n=(int)t;
}
/* Commas separate fields; a newline can also terminate a record. */
static inline int load(const char *path, Series *s) {
    FILE *f=fopen(path,"rb");
    if (!f) return 0;
    s->n=s->unknown=s->bad=s->duplicates=0;
    for (int c=0;c<COMPONENTS;++c)
        for (int i=0;i<LIMIT;++i) s->x[c][i]=NAN;
    char fields[3][96]={{0}};
    int col=0, len=0, overflow=0, ch;
    do {
        ch=fgetc(f);
        if (ch!=EOF && ch!=',' && ch!='\n') {
            if (len<95) fields[col][len++]=(char)ch;
            else overflow=1;
            continue;
        }
        while (len && isspace((unsigned char)fields[col][len-1])) --len;
        fields[col][len]='\0';
        int first=0;
        while (isspace((unsigned char)fields[col][first])) ++first;
        memmove(fields[col],fields[col]+first,(size_t)(len-first+1));
        if (ch!=',' && !col && !fields[col][0]) continue;
        if (++col==3) {
            if (overflow) ++s->bad;
            else record(s,fields);
            col=overflow=0;
        } else if (ch!=',') {
            ++s->bad;
            col=overflow=0;
        }
        len=0;
    } while (ch!=EOF);
    int ok=!ferror(f);
    fclose(f);
    return ok;
}
#endif
