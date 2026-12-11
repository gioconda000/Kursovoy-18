#include "input.h"
#include "analysis.h"
#include "stats.h"
#ifdef _WIN32
#include <windows.h>
#endif
static void report(const Series *s, const Result *r, int k) {
    printf("Отсчётов %d | неизвестных кодов %d | ошибок %d | повторов %d\n",
           s->n,s->unknown,s->bad,s->duplicates);
    puts("t  код       X       Q,%   состояние");
    for (int t=0;t<s->n;++t) {
        for (int c=0;c<COMPONENTS;++c) {
            double q=r->q[c][t];
            printf("%d  %s  %7.2f ",t+1,names[c],s->x[c][t]);
            if (isfinite(q)) printf("%8.2f   %s\n",q,r->growth[c][t]?"УСТОЙЧИВЫЙ РОСТ":"НОРМА");
            else printf("       —   %s\n",t<k?"нет предыстории":"пропуск или ошибка расчёта");
        }
    }
    printf("Инцидентов: %d\n",r->count);
    for (int i=0;i<r->count;++i) {
        Incident e=r->incidents[i];
        printf("t=%d type=%d Q_DBS=%.2f%%\n",e.time,e.type,e.value);
    }
}
int main(int argc,char **argv) {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    static Series series;
    static Result result;
    char path[512]="telemetry.txt", answer[64];
    long k=3;
    if (argc>3) { puts("monitor [file [k]]"); return 1; }
    if (argc>1 && snprintf(path,sizeof path,"%s",argv[1]) >= (int)sizeof path) return 1;
    if (argc>2) k=integer(argv[2]);
    do {
        if (argc==1) {
            puts("1 — анализ   2 — файл   3 — шаг k   0 — выход");
            if (!fgets(answer,sizeof answer,stdin) || answer[0]=='0') break;
            if (answer[0]=='2') {
                puts("Путь к файлу:");
                if (!fgets(path,sizeof path,stdin)) break;
                path[strcspn(path,"\r\n")]=0;
                continue;
            }
            if (answer[0]=='3') {
                puts("Введите шаг:");
                if (!fgets(answer,sizeof answer,stdin)) break;
                answer[strcspn(answer,"\r\n")]=0;
                k=integer(answer);
                continue;
            }
            if (answer[0]!='1') continue;
        }
        if (k<1 || k>LIMIT || !load(path,&series) || !series.n) {
            puts("Проверьте шаг, путь к файлу и наличие допустимых измерений.");
            if (argc>1) return 1;
            continue;
        }
        analyze(&series,(int)k,&result);
        report(&series,&result,(int)k);
        statistics(&series,&result);
    } while (argc==1);
    return 0;
}
