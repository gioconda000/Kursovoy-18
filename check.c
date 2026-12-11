#include <stdio.h>
#include "model.h"
int main(void) {
    const double x[][5] = {{45.5,46,46.5,47,52.9},{55.6,53.6,57,55,53},{33.9,33.1,32.4,31.6,30.9}};
    const char *names[] = {"DBS","IOP","SRV"};
    for (int c=0; c<3; ++c)
        printf("%s %.2f %.2f\n", names[c], rate(x[c][3],x[c][0]),rate(x[c][4],x[c][1]));
    return 0;
}
