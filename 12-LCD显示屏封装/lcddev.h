#ifndef TSDEV_H_
#define TSDEV_H_

#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <linux/fb.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdbool.h>
struct LcdDev
{
    int fd;
    unsigned int *mptr;
    int w,h,pix;

};
//创建
struct LcdDev *create_lcd(const char *devname);

//销毁
bool destroy_lcd(struct LcdDev *lcd);
//绘制矩形
void draw_square(struct LcdDev *lcd,int x, int y,int w,int h,int size);



#endif