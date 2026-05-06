#include "tsdev.h"
#include "lcddev.h"
#include <stdlib.h>
#include "bmp.h"
int main(void)
{
    struct LcdDev* lcd = create_lcd("/dev/fb0");
    if(lcd == NULL)
    {
        printf("create error");
        return -1;
    }

   // struct Bmp* bmp = create_bmp("./pack.bmp");
    struct Bmp* bmp = create_bmp("./pack.bmp");
    lcd->draw_rgb(0,0, bmp->data, bmp->w, bmp->h);
    // if(bmp==NULL) printf("ceshi");
    //printf("%d,%d,%d\n", bmp->w, bmp->h, bmp->pix);
    //lcd->draw_rgb(0,0, bmp->data, bmp->w, bmp->h);
    //lcd->draw_rgb(0,0, bmp_1->data, bmp_1->w, bmp_1->h);

    //lcd->draw_rect(100,100,100,100, 0xff0000);
    char* finename[]={"./1.bmp","./2.bmp","./3.bmp","./4.bmp"};
    create_ts("/dev/input/event0");
    int i =-1;
    while(1)
    {   
        struct Point *p = getxy();
        if(p->x<40&&p->y<40) break;
        if(p->x<400)
        {   
            if(i>0) i--;
            else i=3;
        }else
        {
            if(i<3) i++;
            else i=0;
        }
        bmp = create_bmp(finename[i]);
        lcd->draw_rgb(0,0, bmp->data, bmp->w, bmp->h);
    }
    destroy_bmp(bmp);
    destroy_ts();
    destroy_lcd();
}