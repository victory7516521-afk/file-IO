#include "tsdev.h"
#include "lcddev.h"
#include <stdlib.h>
int main(void)
{
    struct LcdDev* lcd = create_lcd("/dev/fb0");

    lcd->draw_rect(0,0,800,480,0x0); //清屏
    lcd->draw_rect(100,100,100,100, 0x00ff00);


    create_ts("/dev/input/event0");
    while(1)
    {
        struct Point *p = getxy();
        if((p->x>100 && p->x < 200) && (p->y>100 && p->y<200))
        {   printf("%d-%d\n",p->x,p->y);
            lcd->draw_rect(100,100,100,100, random());
            
        }
    }

    destroy_ts();
    destroy_lcd();
}