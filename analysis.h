#ifndef ANALYSIS_H
#define ANALYSIS_H
#include "model.h"
typedef struct {
    double q[COMPONENTS][LIMIT];
    int growth[COMPONENTS][LIMIT];
    Incident incidents[LIMIT];
    int count;
} Result;
static inline int incident_at(const Result *r, int t) {
    return r->growth[0][t] && (r->growth[1][t] || r->growth[2][t]);
}
static inline void analyze(const Series *s, int k, Result *r) {
    r->count = 0;
    for (int c=0; c<COMPONENTS; ++c) {
        int run = 0;
        for (int t=0; t<s->n; ++t) {
            double q = t<k ? NAN : rate(s->x[c][t],s->x[c][t-k]);
            r->q[c][t] = q;
            if (!isfinite(q)) run = 0;
            else if (run && q > r->q[c][t-1]) ++run;
            else run = 1;
            r->growth[c][t] = run >= k;
        }
    }
    for (int t=0; t<s->n; ++t)
        if (incident_at(r,t)) {
            Incident entry = {t+1, 1, (float)r->q[0][t]};
            r->incidents[r->count++] = entry;
        }
}
#endif
