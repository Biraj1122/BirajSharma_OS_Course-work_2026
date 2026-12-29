// Run from Lab_8. Check the recorded FIFO rows and simulate LRU on the same pages.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <cairo.h>

#define INPUT "../Results/Lab_8/fifo_results.txt"
#define OUTPUT "../Diagrams/Lab_8/01_fifo_lru.png"
#define N 8
#define F 3
#define NAVY 0x143655
#define GREY 0x486077
#define TEAL 0x006B62
#define WHITE 0xFFFFFF

typedef struct {
    int frame[N][F], hit[N], faults;
} Trace;

static int page[N];
static cairo_t *cr;

static void fail(const char *message)
{
    fprintf(stderr,"%s\n",message);
    exit(EXIT_FAILURE);
}

static void simulate(Trace *t, int lru)
{
    int frame[F]={-1,-1,-1}, last[F]={-1,-1,-1}, next=0;
    for (int i=0; i<N; i++) {
        int slot=-1;
        for (int j=0; j<F; j++)
            if (frame[j]==page[i]) slot=j;
        t->hit[i]=(slot>=0);
        if (slot<0) {
            t->faults++;
            if (lru) {
                slot=0;
                for (int j=1; j<F; j++)
                    if (last[j]<last[slot]) slot=j;
            } else {
                slot=next;
                next=(next+1)%F;
            }
            frame[slot]=page[i];
        }
        last[slot]=i;
        for (int j=0; j<F; j++) t->frame[i][j]=frame[j];
    }
}

static void read_fifo(Trace *fifo)
{
    FILE *f=fopen(INPUT,"r");
    if (!f) { perror(INPUT); exit(1); }
    char line[256], cells[N][F][16], result[N][16], extra;
    int n=0;
    while (fgets(line,sizeof line,f)) {
        int p;
        if (sscanf(line,"%d",&p)!=1) continue;
        if (n>=N || p<0 || sscanf(line,"%d %15s %15s %15s %15s %c",
            &p,cells[n][0],cells[n][1],cells[n][2],result[n],&extra)!=5)
            fail("Unexpected FIFO row.");
        page[n++]=p;
    }
    fclose(f);
    if (n!=N) fail("Expected eight page references.");
    simulate(fifo,0);
    for (int i=0; i<N; i++) {
        for (int j=0; j<F; j++) {
            char s[16]="-";
            if (fifo->frame[i][j]>=0)
                snprintf(s,sizeof s,"%d",fifo->frame[i][j]);
            if (strcmp(s,cells[i][j])) fail("FIFO frame mismatch.");
        }
        if (strcmp(result[i],fifo->hit[i] ? "Hit" : "Fault"))
            fail("FIFO hit or fault mismatch.");
    }
    puts("All eight FIFO rows verified.");
}

static void colour(int c)
{
    cairo_set_source_rgb(cr,(c>>16)/255.,((c>>8)&255)/255.,(c&255)/255.);
}

static void box(int x,int y,int w,int h,int c)
{
    colour(c);
    cairo_rectangle(cr,x,y,w,h);
    cairo_fill(cr);
}

static void text(int x,int y,const char *s,int size,int c,int bold,int centre)
{
    cairo_select_font_face(cr,"DejaVu Sans",CAIRO_FONT_SLANT_NORMAL,
        bold ? CAIRO_FONT_WEIGHT_BOLD : CAIRO_FONT_WEIGHT_NORMAL);
    cairo_set_font_size(cr,size);
    cairo_text_extents_t e;
    cairo_text_extents(cr,s,&e);
    colour(c);
    cairo_move_to(cr,centre ? x-e.x_advance/2 : x,y);
    cairo_show_text(cr,s);
}

static void panel(int y,const char *name,const Trace *t)
{
    char s[100];
    text(40,y,name,27,NAVY,1,0);
    snprintf(s,sizeof s,"%d faults   /   %d %s   /   %.1f%% fault rate",
             t->faults,N-t->faults,N-t->faults==1 ? "hit" : "hits",100.*t->faults/N);
    text(955,y,s,21,NAVY,1,1);
    printf("%s  %s\n",name,s);
    const char *labels[]={"Page","Frame 1","Frame 2","Frame 3","Result"};
    for (int r=0; r<5; r++) {
        int top=y+18+r*46;
        text(40,top+29,labels[r],21,GREY,1,0);
        for (int i=0; i<N; i++) {
            int x=180+123*i, bg=0xF0F4F8, fg=NAVY;
            if (r==0) {
                bg=NAVY; fg=WHITE;
                snprintf(s,sizeof s,"%d",page[i]);
            } else if (r==4) {
                bg=t->hit[i] ? TEAL : 0xFAE9DE;
                fg=t->hit[i] ? WHITE : 0x863D16;
                snprintf(s,sizeof s,"%s",t->hit[i] ? "Hit" : "Fault");
            } else {
                int v=t->frame[i][r-1];
                if (v<0) strcpy(s,"-");
                else snprintf(s,sizeof s,"%d",v);
            }
            box(x,top,119,42,bg);
            text(x+59,top+29,s,22,fg,r==0 || r==4,1);
        }
    }
}

int main(void)
{
    Trace fifo={0}, lru={0};
    read_fifo(&fifo);
    simulate(&lru,1);
    cairo_surface_t *surface=cairo_image_surface_create(CAIRO_FORMAT_RGB24,2400,1520);
    cr=cairo_create(surface);
    cairo_scale(cr,2,2);
    box(0,0,1200,760,WHITE);
    text(40,51,"Page replacement with three frames",34,NAVY,1,0);
    text(40,88,"Columns follow the reference order. Each frame shows its contents after the request.",21,GREY,0,0);
    panel(145,"FIFO", &fifo);
    panel(445,"LRU", &lru);
    text(40,732,"A dash indicates an empty frame. Initial loads count as page faults.",20,GREY,0,0);
    int error=cairo_status(cr) || cairo_surface_write_to_png(surface,OUTPUT);
    cairo_destroy(cr);
    cairo_surface_destroy(surface);
    if (error) fail("Unable to save " OUTPUT);
    puts("Saved " OUTPUT);
    return 0;
}
