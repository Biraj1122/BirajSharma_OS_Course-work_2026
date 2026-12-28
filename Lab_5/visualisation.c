#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <cairo.h>

#define IN "../Results/Lab_5/"
#define OUT "../Diagrams/Lab_5/"
#define NAVY 0x142d48
#define GREY 0x47617a
static const int palette[]={0x163957,0x326caa,0x007672,0x99501f,0x687483};
static const char *labels[]={"FCFS","SJF","RR"};
static cairo_t *cr;
static cairo_surface_t *page;

static void colour(int rgb)
{
    cairo_set_source_rgb(cr,(rgb>>16)/255.,((rgb>>8)&255)/255.,(rgb&255)/255.);
}
static void box(double x,double y,double w,double h,int rgb)
{
    colour(rgb);
    cairo_rectangle(cr,x,y,w,h);
    cairo_fill(cr);
}
static void text(double x,double y,const char *s,int size,int rgb,int bold,int centre)
{
    cairo_select_font_face(cr,"DejaVu Sans",CAIRO_FONT_SLANT_NORMAL,
                            bold ? CAIRO_FONT_WEIGHT_BOLD : CAIRO_FONT_WEIGHT_NORMAL);
    cairo_set_font_size(cr,size);
    cairo_text_extents_t ext;
    cairo_text_extents(cr,s,&ext);
    colour(rgb);
    cairo_move_to(cr,centre ? x-ext.x_advance/2 : x,y);
    cairo_show_text(cr,s);
}
static void begin(const char *title,const char *subtitle)
{
    page=cairo_image_surface_create(CAIRO_FORMAT_RGB24,2400,1200);
    cr=cairo_create(page);
    cairo_scale(cr,2,2);
    box(0,0,1200,600,0xffffff);
    text(40,55,title,34,NAVY,1,0);
    text(41,91,subtitle,20,GREY,0,0);
    box(40,114,1120,2,0xd5dfe7);
}
static void save(const char *path)
{
    if (cairo_status(cr) || cairo_surface_write_to_png(page,path)) {
        fprintf(stderr,"Cannot save %s\n",path);
        exit(1);
    }
    cairo_destroy(cr);
    cairo_surface_destroy(page);
    printf("Saved %s\n",path);
}
static FILE *read_csv(const char *path)
{
    FILE *f=fopen(path,"r");
    char header[256];
    if (!f || !fgets(header,sizeof header,f)) {
        fprintf(stderr,"Check %s and run scheduling first.\n",path);
        exit(1);
    }
    return f;
}
static int policy(const char *s)
{
    for (int i=0;i<3;i++) if (!strcmp(s,labels[i])) return i;
    return -1;
}
static void gantt(void)
{
    FILE *f=read_csv(IN "gantt_data.csv");
    char name[16],id[16],s[32];
    int start,end,last[3]={0};
    long first=ftell(f);
    while (fscanf(f," %15[^,],%15[^,],%d,%d",name,id,&start,&end)==4) {
        int k=policy(name);
        if (k<0 || start!=last[k] || end<=start) exit(1);
        last[k]=end;
    }
    int total=last[0];
    if (!total || last[1]!=total || last[2]!=total || !feof(f)) exit(1);
    fseek(f,first,SEEK_SET);
    begin("CPU scheduling timeline","Elapsed time (ms)    /    Non-preemptive SJF    /    Round Robin quantum = 2 ms");
    double unit=960.0/total;
    for (int k=0;k<3;k++) {
        int y=150+125*k;
        text(40,y+40,labels[k],25,NAVY,1,0);
        text(180,y+90,"0",19,GREY,0,1);
    }
    while (fscanf(f," %15[^,],%15[^,],%d,%d",name,id,&start,&end)==4) {
        int y=150+125*policy(name);
        int i=!strcmp(id,"Idle") ? 4 : id[1]-'1';
        if (i<0 || i>4) exit(1);
        double x=180+unit*start,w=unit*(end-start);
        box(x+1,y,w-2,60,palette[i]);
        text(x+w/2,y+38,id,22,0xffffff,1,1);
        snprintf(s,sizeof s,"%d",end);
        text(x+w,y+90,s,19,GREY,0,1);
    }
    fclose(f);
    box(40,520,1120,2,0xd5dfe7);
    text(40,562,"P1   MRI processing        P2   Record retrieval        P3   Heartbeat monitoring        P4   Inventory update",20,NAVY,0,0);
    save(OUT "01_gantt_charts.png");
}
static void comparison(void)
{
    FILE *f=read_csv(IN "scheduling_summary.csv");
    double data[3][3],max=0;
    char name[16],s[32];
    for (int i=0;i<3;i++) {
        if (fscanf(f," %15[^,],%lf,%lf,%lf",name,&data[i][0],&data[i][1],&data[i][2])!=4
            || policy(name)!=i) exit(1);
        for (int j=0;j<3;j++) if (data[i][j]>max) max=data[i][j];
    }
    fclose(f);
    if (max<=0) exit(1);
    begin("Mean scheduling times","Four hospital processes    /    Times in milliseconds    /    Lower values are better");
    const char *metrics[]={"Turnaround","Waiting","Response"};
    for (int j=0;j<3;j++) {
        int y=140+j*150;
        text(40,y+67,metrics[j],24,NAVY,1,0);
        for (int i=0;i<3;i++) {
            double value=data[i][j],width=740*value/max;
            int top=y+40*i;
            text(240,top+22,labels[i],19,GREY,1,0);
            box(320,top,width,28,palette[i]);
            snprintf(s,sizeof s,"%.2f",value);
            text(334+width,top+22,s,20,NAVY,1,0);
        }
        if (j<2) box(40,y+128,1120,1,0xd5dfe7);
    }
    save(OUT "02_performance_comparison.png");
}
int main(void)
{
    gantt();
    comparison();
    return 0;
}
