#ifndef _LCDDEV_H
#define _LCDDEV_H
#include <stdio.h>
#include <stdbool.h>

#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <linux/fb.h>
#include <sys/ioctl.h>
#include <stdbool.h>
#include <stdlib.h>
#include <sys/mman.h>
#include <stdio.h>

//设计一个lcd显示屏的结构体
struct LcdDev{
    int fd; //文件描述符
    unsigned int *mptr; //映射空间首地址
    int w,h,pix;
    //函数指针
    void (*draw_line)(int x0, int y0, int x1, int y1);
    void (*draw_rect)(int x, int y, int w, int h, unsigned int color);
    void (*draw_rgb)(int x, int y, char *rgb, int rgbw, int rgbh);
};

//创建显示屏
struct LcdDev* create_lcd(const char *devname);
//销毁显示屏
bool destroy_lcd();
#endif