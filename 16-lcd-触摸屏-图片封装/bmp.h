#ifndef _BMP_H
#define _BMP_H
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

struct Bmp{
    int w,h,pix;
    unsigned char *data;  //rgb
};


//创建bmp图片
struct Bmp* create_bmp(const char *file);
//销毁
bool destroy_bmp(struct Bmp* bmp);



#endif