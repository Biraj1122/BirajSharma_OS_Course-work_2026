#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <cairo.h>

#define INPUT "../Results/Lab_6/counter_trials.csv"
#define OUTPUT "../Diagrams/Lab_6/01_mutex_comparison.png"
#define N 10
#define TARGET 2000000
#define NAVY 0x143655
#define BLUE 0x3977af
#define TEAL 0x00766d
#define GREY 0x485f74

static int value[2][N];
static cairo_t *cr;

static void load(void)
{
    FILE *f = fopen(INPUT, "r");
    if (!f) { perror(INPUT); exit(1); }
    char line[256], method[32], extra;
    int seen[2][N] = {{0}}, count = 0;
    if (!fgets(line, sizeof line, f)) goto invalid;
    line[strcspn(line, "\r\n")] = 0;
    if (strcmp(line, "Trial,Method,Expected,Actual,Difference")) goto invalid;
    while (fgets(line, sizeof line, f)) {
        int trial, expected, actual, diff;
        if (sscanf(line, "%d,%31[^,],%d,%d,%d %c", &trial, method,
                   &expected, &actual, &diff, &extra) != 5) goto invalid;
        int m = !strcmp(method,"unlocked") ? 0 : !strcmp(method,"mutex") ? 1 : -1;
        if (m < 0 || trial < 1 || trial > N || seen[m][trial-1] ||
            expected != TARGET || actual < 0 || actual > TARGET ||
            diff != expected - actual) goto invalid;
        seen[m][trial-1] = 1;
        value[m][trial-1] = actual;
        count++;
    }
    if (ferror(f) || count != 2*N) goto invalid;
    fclose(f);
    return;
invalid:
    fprintf(stderr,"Check CSV format, trial pairs, differences and range 0 to 2000000.\n");
    fclose(f);
    exit(1);
}

static void colour(int c)
{
    cairo_set_source_rgb(cr, (c>>16)/255., ((c>>8)&255)/255., (c&255)/255.);
}

static void box(double x, double y, double w, double h, int c)
{
    colour(c);
    cairo_rectangle(cr,x,y,w,h);
    cairo_fill(cr);
}

static void label(double x, double y, const char *s, int size, int c,
                  int bold, int centre)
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

int main(void)
{
    load();
    cairo_surface_t *page = cairo_image_surface_create(CAIRO_FORMAT_RGB24,2400,1360);
    cr = cairo_create(page);
    cairo_scale(cr,2,2);
    box(0,0,1200,680,0xffffff);
    label(40,54,"Shared counter with and without a mutex",34,NAVY,1,0);
    label(40,90,"Two threads  /  1,000,000 increments each  /  Target 2,000,000",20,GREY,0,0);
    label(40,143,"Final count (millions)",19,NAVY,1,0);
    box(762,127,18,18,BLUE);
    label(790,143,"Without mutex",19,NAVY,0,0);
    box(967,127,18,18,TEAL);
    label(995,143,"With mutex",19,NAVY,0,0);

    char s[128];
    for (int k=0; k<=4; k++) {
        int y=505-80*k;
        box(110,y,1050,1.5,0xd5dfe7);
        snprintf(s,sizeof s,"%.1f",k*0.5);
        label(70,y+6,s,18,GREY,0,1);
    }
    for (int i=0; i<N; i++) {
        double x=110+105*(i+0.5);
        for (int m=0; m<2; m++) {
            double h=320.0*value[m][i]/TARGET;
            box(x+(m ? 2 : -34),505-h,32,h,m ? TEAL : BLUE);
        }
        snprintf(s,sizeof s,"%d",i+1);
        label(x,534,s,19,NAVY,0,1);
    }
    label(635,565,"Trial",19,NAVY,1,1);
    box(40,588,1120,1.5,0xd5dfe7);
    for (int m=0; m<2; m++) {
        double sum=0;
        int correct=0;
        for (int i=0; i<N; i++) {
            sum+=value[m][i];
            if (value[m][i]==TARGET) correct++;
        }
        double mean=sum/N;
        const char *name=m ? "With mutex" : "Without mutex";
        snprintf(s,sizeof s,"%s   |   %d/%d correct   |   %.2f%% shortfall",
                 name,correct,N,100.0*(TARGET-mean)/TARGET);
        label(310+580*m,639,s,18,m ? TEAL : NAVY,1,1);
        printf("%s | mean %.2f | %d/%d at target | shortfall %.2f%%\n",
               name,mean,correct,N,100.0*(TARGET-mean)/TARGET);
    }
    int failed = cairo_status(cr) || cairo_surface_write_to_png(page,OUTPUT);
    cairo_destroy(cr);
    cairo_surface_destroy(page);
    if (failed) { fprintf(stderr,"Could not write " OUTPUT "\n"); return 1; }
    puts("Saved " OUTPUT);
    return 0;
}
