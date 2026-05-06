#include "tsdev.h"
#include <stdio.h>

int main(void)
{

    create_ts("/dev/input/event0");
    while(1)
    {
        struct Point *num = getxy();
        printf("x:%d y:%d\n",num->x,num->y);
    }
    destroy_ts();

}
