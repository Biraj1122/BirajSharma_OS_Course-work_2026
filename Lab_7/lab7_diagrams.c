// Lab 7. Two conceptual snapshots from the recorded robotic arm runs.
// Run from Lab_7 after creating ../Diagrams/Lab_7.
#include <cairo.h>
#include <math.h>
#include <stdio.h>

#define NAVY 0x143655
#define TEAL 0x00766d
#define RUST 0xb34023
#define GREY 0x475f74
#define WHITE 0xffffff

static cairo_t *cr;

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

static void label(double x,double y,const char *s,int size,int rgb,int bold)
{
    cairo_select_font_face(cr,"DejaVu Sans",CAIRO_FONT_SLANT_NORMAL,
                           bold ? CAIRO_FONT_WEIGHT_BOLD : CAIRO_FONT_WEIGHT_NORMAL);
    cairo_set_font_size(cr,size);
    cairo_text_extents_t e;
    cairo_text_extents(cr,s,&e);
    colour(rgb);
    cairo_move_to(cr,x-e.x_advance/2,y);
    cairo_show_text(cr,s);
}

static void arm(int x,int y,const char *name)
{
    colour(NAVY);
    cairo_arc(cr,x,y,65,0,6.28318531);
    cairo_fill(cr);
    label(x,y+8,name,24,WHITE,1);
}

static void tool(int x,int y,const char *name)
{
    box(x-96,y-42,192,84,TEAL);
    label(x,y+8,name,25,WHITE,1);
}

// Solid tool-to-arm arrows show assignments. Dashed arrows show requests.
static void arrow(int x,int y,int endx,int endy,int request)
{
    double length=hypot(endx-x,endy-y);
    double dx=(endx-x)/length,dy=(endy-y)/length;
    double bx=endx-20*dx,by=endy-20*dy;
    double dash[]={12,8};
    colour(request ? RUST : TEAL);
    cairo_set_line_width(cr,5);
    if (request) cairo_set_dash(cr,dash,2,0);
    cairo_move_to(cr,x,y);
    cairo_line_to(cr,bx,by);
    cairo_stroke(cr);
    cairo_set_dash(cr,NULL,0,0);
    cairo_move_to(cr,endx,endy);
    cairo_line_to(cr,bx-10*dy,by+10*dx);
    cairo_line_to(cr,bx+10*dy,by-10*dx);
    cairo_fill(cr);
}

static int draw(int ordered,const char *path)
{
    cairo_surface_t *page=cairo_image_surface_create(CAIRO_FORMAT_RGB24,2400,1360);
    cr=cairo_create(page);
    cairo_scale(cr,2,2);
    box(0,0,1200,680,WHITE);
    label(600,56,ordered ? "Resource ordering prevents circular wait" :
          "Opposite lock orders create a deadlock",34,NAVY,1);
    label(600,96,ordered ? "Both arms must acquire the welder before the brush." :
          "Each arm holds one tool and requests the other.",23,GREY,0);
    box(48,124,1104,2,0xd7e2eb);

    tool(280,230,"Welder");
    arm(920,230,"Arm A");
    arm(280,490,"Arm B");
    tool(920,490,"Brush");

    arrow(382,230,849,230,0);
    label(600,207,"assigned to",21,TEAL,1);
    arrow(280,419,280,278,1);
    label(188,364,"requests",21,RUST,1);

    if (ordered) {
        // Trial 1 snapshot while Arm A holds both tools.
        arrow(920,442,920,301,0);
        label(1020,375,"assigned to",21,TEAL,1);
        label(600,348,"No cycle",29,TEAL,1);
        label(600,387,"Arm B holds no tool.",21,GREY,0);
    } else {
        arrow(920,301,920,442,1);
        label(1010,375,"requests",21,RUST,1);
        arrow(818,490,351,490,0);
        label(600,469,"assigned to",21,TEAL,1);
        label(600,348,"Circular wait",29,RUST,1);
        label(600,387,"Neither arm can proceed.",21,GREY,0);
    }
    box(48,590,1104,2,0xd7e2eb);
    label(600,640,ordered ? "Arm A can release both tools. Arm B can then acquire them in the same order." :
          "The cycle cannot resolve while each arm keeps its first lock.",22,NAVY,0);
    int failed=cairo_status(cr) || cairo_surface_write_to_png(page,path);
    cairo_destroy(cr);
    cairo_surface_destroy(page);
    if (failed) { fprintf(stderr,"Could not write %s\n",path); return 1; }
    printf("Saved %s\n",path);
    return 0;
}

int main(void)
{
    return draw(0,"../Diagrams/Lab_7/01_deadlock_cycle.png") ||
           draw(1,"../Diagrams/Lab_7/02_resource_ordering.png");
}
