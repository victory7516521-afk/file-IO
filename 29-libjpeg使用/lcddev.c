#include "lcddev.h"
#include <string.h>
static struct LcdDev *lcd = NULL;


//绘制点的函数
void draw_point(int x, int y)
{
    if(x<lcd->w && y <lcd->h)
        *(lcd->mptr+y*lcd->w+x) = 0xff0000; 
}

void swap(int *dx, int *dy)
{
    int t = *dx;
    *dx = *dy;
    *dy = t;
}

//绘制直线
void draw_line(int x1, int y1, int x2, int y2)
{
    int dx = abs(x2 - x1), dy = abs(y2 - y1);
    int sx = (x2 > x1) ? 1 : -1;
    int sy = (y2 > y1) ? 1 : -1;
    int flag = 0;
    if (dx < dy) {
        flag = 1;
        swap(&dx, &dy);
        swap(&x1, &y1);
        swap(&x2, &y2);
    }
    int d = 2 * dy - dx;
    int steps = dx;
    int x = x1, y = y1;
    draw_point(x, y); // 绘制起点
    for (int i = 0; i < steps; ++i) {
        if (d >= 0) {
            y += sy;
            d += 2 * (dy - dx);
        } else {
            d += 2 * dy;
        }
        x += sx;
        if (flag) draw_point(y, x); // 若交换过，则输出时交换坐标
        else draw_point(x, y);
    }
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

    for(int i=0; i<dh; i++)
    {
        for(int j=0; j<dw; j++)
        {
            //memcpy(p+j, rgb+j*3, 3);
            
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

}
// void draw_rgb(int x, int y, char *rgb, int rgbw, int rgbh)
// {
//     // 你的代码 完全不动
//     unsigned int *p=lcd->mptr+y*lcd->w+x;
//     int dw = (x+rgbw > lcd->w)?(lcd->w-x) : rgbw;
//     int dh = (y+rgbh > lcd->h)?(lcd->h-y) : rgbh;

//     for(int i=0; i<dh; i++)
//     {
//         for(int j=0; j<dw; j++)
//         {
//             // ==========================================
//             // 只替换这一句！保留你所有逻辑，颜色立刻正常
//             unsigned char r = rgb[j*3 + 0];
//             unsigned char g = rgb[j*3 + 1];
//             unsigned char b = rgb[j*3 + 2];
//             p[j] = (r << 16) | (g << 8) | b;  // 32位LCD标准格式
//             // ==========================================
//         }
//         p += lcd->w;       // 你的逻辑 不动
//         rgb += rgbw*3;     // 你的逻辑 不动
//     }
// }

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
        //下面是虚拟机lcd尺寸
        //lcd->w = vinfo.xres_virtual;  
        //lcd->h = vinfo.yres_virtual;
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

