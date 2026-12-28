#include <stdio.h>
#include <stdlib.h>

#define N 4
#define OUT "../Results/Lab_5/"
enum policy { FCFS, SJF, RR };
static const char *names[] = {"FCFS", "SJF", "RR"};
typedef struct { int arrival, burst; } Process;
static Process p[N];
static FILE *results, *timeline, *summary;

static FILE *open_file(const char *path, const char *mode)
{
    FILE *f = fopen(path, mode);
    if (!f) { perror(path); exit(EXIT_FAILURE); }
    return f;
}

static void load(void)
{
    FILE *f = open_file("processes.csv", "r");
    char line[256];
    int seen[N] = {0};
    if (!fgets(line, sizeof line, f)) goto invalid;
    while (fgets(line, sizeof line, f)) {
        int id, a, b;
        char priority[32];
        if (line[0] == '\n' || line[0] == '\r') continue;
        if (sscanf(line, "P%2d,%*[^,],%6d,%6d,%31[^,\r\n]",
                   &id, &a, &b, priority) != 4 ||
            id < 1 || id > N || seen[id-1] || a < 0 || b <= 0)
            goto invalid;
        seen[id-1] = 1;
        p[id-1] = (Process){a,b};
    }
    for (int i=0; i<N; i++) if (!seen[i]) goto invalid;
    fclose(f);
    return;
invalid:
    fprintf(stderr, "Check processes.csv: expected P1-P4, arrival >= 0, burst > 0.\n");
    exit(EXIT_FAILURE);
}

static double simulate(enum policy policy)
{
    int left[N], first[N], finish[N], queue[N], added[N] = {0};
    int now=0, count=0, done=0;
    for (int i=0; i<N; i++) {
        left[i]=p[i].burst;
        first[i]=-1;
    }
    int expired=-1;
    while (done<N) {
        // Admit arrivals in time order, breaking ties by process number.
        for (;;) {
            int next=-1;
            for (int i=0; i<N; i++)
                if (!added[i] && p[i].arrival<=now &&
                    (next<0 || p[i].arrival<p[next].arrival)) next=i;
            if (next<0) break;
            queue[count++]=next;
            added[next]=1;
        }
        // Requeue only after admitting arrivals at the slice boundary.
        if (expired>=0) { queue[count++]=expired; expired=-1; }
        if (!count) {
            int next=1000000;
            for (int i=0; i<N; i++)
                if (!added[i] && p[i].arrival<next) next=p[i].arrival;
            fprintf(timeline,"%s,Idle,%d,%d\n",names[policy],now,next);
            now=next;
            continue;
        }
        int pos=0;
        if (policy==SJF)
            for (int j=1; j<count; j++)
                if (left[queue[j]]<left[queue[pos]]) pos=j;
        int i=queue[pos];
        for (int j=pos; j<count-1; j++) queue[j]=queue[j+1];
        count--;
        if (first[i]<0) first[i]=now;
        int slice=(policy==RR && left[i]>2) ? 2 : left[i];
        fprintf(timeline,"%s,P%d,%d,%d\n",names[policy],i+1,now,now+slice);
        now+=slice;
        left[i]-=slice;
        if (!left[i]) {
            finish[i]=now;
            done++;
        } else {
            expired=i;
        }
    }
    double tat=0, wt=0, rt=0;
    printf("\n%s%s (ms)\nPID   AT   BT   CT  TAT   WT   RT\n",
           names[policy],policy==RR ? " (q = 2 ms)" : "");
    for (int i=0; i<N; i++) {
        int a=p[i].arrival, b=p[i].burst, c=finish[i];
        int t=c-a, w=t-b, r=first[i]-a;
        printf("P%d %5d%5d%5d%5d%5d%5d\n",i+1,a,b,c,t,w,r);
        fprintf(results,"%s,P%d,%d,%d,%d,%d,%d,%d\n",names[policy],i+1,a,b,c,t,w,r);
        tat+=t; wt+=w; rt+=r;
    }
    printf("Mean TAT %.2f | WT %.2f | RT %.2f\n",tat/N,wt/N,rt/N);
    fprintf(summary,"%s,%.2f,%.2f,%.2f\n",names[policy],tat/N,wt/N,rt/N);
    return wt/N;
}

int main(void)
{
    load();
    results=open_file(OUT "scheduling_results.csv","w");
    timeline=open_file(OUT "gantt_data.csv","w");
    summary=open_file(OUT "scheduling_summary.csv","w");
    fprintf(results,"Policy,Process,AT,BT,CT,TAT,WT,RT\n");
    fprintf(timeline,"Policy,Process,Start,End\n");
    fprintf(summary,"Policy,Mean_TAT,Mean_WT,Mean_RT\n");
    double fcfs=simulate(FCFS);
    double sjf=simulate(SJF);
    simulate(RR);
    if (fcfs>0) printf("\nSJF mean waiting time reduction vs FCFS: %.2f%%\n",
                       100*(fcfs-sjf)/fcfs);
    if (fclose(results) || fclose(timeline) || fclose(summary)) return 1;
    return 0;
}
