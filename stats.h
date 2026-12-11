#ifndef STATS_H
#define STATS_H
#include "input.h"
typedef struct { int n; double mean,m2,min,max; } Stats;
static inline Stats summarize(const double *x,int n) {
    Stats s={0,0,0,INFINITY,-INFINITY};
    for (int i=0;i<n;++i) {
        if (!isfinite(x[i])) continue;
        double delta=x[i]-s.mean;
        s.mean+=delta/++s.n;
        s.m2+=delta*(x[i]-s.mean);
        s.min=fmin(s.min,x[i]);
        s.max=fmax(s.max,x[i]);
    }
    return s;
}
static inline void print_stats(const char *label,Stats s) {
    printf("  %s: ",label);
    if (!s.n) { puts("нет данных"); return; }
    printf("n=%d среднее=%.3f min=%.3f max=%.3f размах=%.3f ",
           s.n,s.mean,s.min,s.max,s.max-s.min);
    if (s.mean!=0) printf("CV=%.2f%%\n",100*sqrt(s.m2/s.n)/fabs(s.mean));
    else puts("CV не определён");
}
static inline void statistics(const Series *s,const Result *r) {
    Stats all[COMPONENTS];
    for (int c=0;c<COMPONENTS;++c) {
        puts(names[c]);
        all[c]=summarize(s->x[c],s->n);
        print_stats("X",all[c]);
        print_stats("Q",summarize(r->q[c],s->n));
        int half=s->n/2;
        Stats a=summarize(s->x[c],half), b=summarize(s->x[c]+half,s->n-half);
        if (a.n && b.n) printf("  Изменение среднего X между половинами: %+.3f\n",b.mean-a.mean);
    }
    for (int a=0;a<COMPONENTS;++a)
        for (int b=a+1;b<COMPONENTS;++b)
            if (all[a].n && all[b].n)
                printf("Среднее X(%s) минус X(%s): %+.3f\n",names[a],names[b],all[a].mean-all[b].mean);
}
#endif
