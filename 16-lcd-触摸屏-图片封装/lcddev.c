#include "lcddev.h"
#include <string.h>
static struct LcdDev *lcd = NULL;


//绘制直线
void draw_line(int x0, int y0, int x1, int y1)
{

}


//在lcd上绘制矩形
void  draw_rect(int x, int y, int w, int h, unsigned int color)
{
    //在x=200，y=300位置显示100x100矩形框
    unsigned int *p=lcd->mptr+y*lcd->w+x;
    for(int i=0; i<h; i++)
    {
        for(int j=0; j<w; j++)
        {
            p[j] =color;
        }
        //p移动到下一行
        p+=lcd->w;
    }
}

//在lcd上绘制圆形
void draw_circle(int x, int y, int w, int h)
{

}

//在lcd上绘制RGB数据-图片
void draw_rgb(int x, int y, char *rgb, int rgbw, int rgbh)
{
    
    //把lcd指针移动到绘制开始位置
    unsigned int *p=lcd->mptr+y*lcd->w+x;
    //计算要绘制的宽和高
    int dw = (x+rgbw > lcd->w)?(lcd->w-x) : rgbw;
    int dh = (y+rgbh > lcd->h)?(lcd->h-y) : rgbh;

   // printf("%d:%d\n", dw, dh);
    if (p == NULL || rgb == NULL) return;
    for(int i=0; i<dh; i++)
    {
        for(int j=0; j<dw; j++)
        {   
            // ========= 原代码（错误） =========
            // memcpy(p + j, rgb + j * 3, 3);
            // ========= 改为下面两行 =========
            unsigned int color = (rgb[j*3] << 16) | (rgb[j*3+1] << 8) | rgb[j*3+2];
            p[j] = color;   // 若需要不透明alpha，可改为 color | 0xFF000000
        }
        //屏幕和rgb数据都移动到下一行
        p += lcd->w;
        rgb += rgbw*3;
    }
   // printf("ceshi");

}


//创建显示屏
struct LcdDev *create_lcd(const char *devname)
{
    if(lcd == NULL){
        lcd = malloc(sizeof(struct LcdDev));
        //1.打开文件/dev/fb0
        lcd->fd = open(devname, O_RDWR);
        if(lcd->fd < 0)
        {
            perror("open error");
            free(lcd);
            return NULL;
        }

        //获取属性
        //定义存储属性的变量
        struct fb_var_screeninfo  vinfo;
        if(ioctl(lcd->fd, FBIOGET_VSCREENINFO, &vinfo) != 0)
        {
            perror("获取LCD设备可变属性信息失败");
            free(lcd);
            return NULL;
        }
        lcd->w = vinfo.xres;
        lcd->h = vinfo.yres;
        lcd->pix = vinfo.bits_per_pixel/8;

        //映射
        lcd->mptr = mmap(NULL, lcd->w*lcd->h*lcd->pix, PROT_READ|PROT_WRITE, MAP_SHARED,lcd->fd, 0);
        if(lcd->mptr == MAP_FAILED)
        {
            perror("mmap");
        }


        //初始化函数
        lcd->draw_line = draw_line;
        lcd->draw_rect = draw_rect;
        lcd->draw_rgb = draw_rgb;
    }
    return lcd;
}

//销毁显示屏
bool destroy_lcd()
{
    if(lcd != NULL)
    {
        munmap(lcd->mptr, lcd->w*lcd->h*lcd->pix);
        close(lcd->fd);
        free(lcd);
    }
}

