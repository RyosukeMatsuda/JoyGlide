#include <math.h>
enum { JG_SPEED_MIN=2, JG_SPEED_MAX=92 };
typedef struct {double x,y; int mode;} Motion;
typedef struct {int dx,dy,scroll;} Output;
static Output step(Motion *m,double x,double y,int ux,int uy,int zr,double speed,double wheel){
    if(m->mode!=zr) *m=(Motion){0,0,zr};
    double right=x*uy-y*ux, up=x*ux+y*uy;
    if(zr) right=0;
    double r=hypot(right,up);
    if(r<=.17){m->x=m->y=0;return (Output){0};}
    double gain=pow((fmin(1,r)-.17)/.83,1.8)*(zr?wheel:speed)/r;
    m->x+=right*gain; m->y+=up*gain;
    int a=(int)m->x,b=(int)m->y;
    m->x-=a;m->y-=b;
    return zr?(Output){0,0,b}:(Output){a,-b,0};
}
