#ifndef MODEL_H
#define MODEL_H
#include <math.h>
#define COMPONENTS 3
#define LIMIT 2048
typedef struct { int time; int type; float value; } Incident;
typedef struct { double x[COMPONENTS][LIMIT]; int n, unknown, bad, duplicates; } Series;
static inline double rate(double current, double base) {
    if (!isfinite(current) || !isfinite(base) || base == 0) return NAN;
    double q = (current - base) / base * 100;
    return isfinite(q) ? q : NAN;
}
#endif
