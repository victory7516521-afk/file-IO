#include "lcddev.h"

//创建
struct LcdDev *create_lcd(const char *devname)
{
    struct LcdDev *lcd=malloc(sizeof(struct LcdDev));
    
    lcd->fd=open(devname,O_RDONLY);
    if(lcd->fd<0)
    {
        perror("open error");
        free(lcd);
        return NULL;   
     }
    struct fb_var_screeninfo  vinfo;
    if(ioctl(lcd->fd, FBIOGET_VSCREENINFO, &vinfo) != 0)
    {
        perror("获取LCD设备可变属性信息失败");
        free(lcd);
        return NULL;
    }
    lcd->w=vinfo.xres;
    lcd->h=vinfo.yres;
    lcd->pix=vinfo.bits_per_pixel/8;

    lcd->mptr=mmap(NULL,lcd->w*lcd->h*lcd->pix,PROT_READ|PROT_WRITE,MAP_SHARED,lcd->fd,0);
    if(lcd->mptr==MAP_FAILED) //MAP_FAILED = (void *) -1) 
    {
        perror("mmap error\n");
        free(lcd);
        return NULL;
    }
    return lcd;
}

//销毁
bool destroy_lcd(struct LcdDev *lcd)
{
    if(lcd!=NULL)
    {
        munmap(lcd->mptr,lcd->w*lcd->h*lcd->pix);
        close(lcd->fd);
        free(lcd);
        return true;
    }
}
//绘制矩形
void draw_square(struct LcdDev *lcd,int x, int y,int w,int h,int size)
{
    if(lcd==NULL) return ;
    lcd->w=w;
    lcd->h=h;
    unsigned int *p = lcd->mptr;
    p=p+w*h+size;//起点x
    for(int i =0 ;i<y;i++)//y是高 x是宽
    {
        for(int j = 0;j<x;j++)
        {
            p[j]=0xff000000;
        }
        p+=lcd->w;//
    }
}