#include "lcddev.h"
#include <stdio.h>

int main(void)
{
    struct LcdDev *lcd=create_lcd("/dev/fb0");
    draw_square(lcd,100,100,300,300,300);
    destroy_lcd(lcd);
}