#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <linux/fb.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <unistd.h>
int main(void)
{
    //1.打开文件/dev/fb0
    int fd = open("/dev/fb0", O_RDWR);
    if(fd < 0)
    {
        perror("open error");
        return -1;
    }

    //获取属性
    //定义存储属性的变量
    struct fb_var_screeninfo  vinfo;
    if(ioctl(fd, FBIOGET_VSCREENINFO, &vinfo) != 0)
    {
        perror("获取LCD设备可变属性信息失败");
        return -1;
    }

    int sw = vinfo.xres;
    int sh = vinfo.yres;
    int pix =vinfo.bits_per_pixel/8;

    unsigned int *mptr=mmap(NULL,sw*sh*pix,PROT_READ|PROT_WRITE,MAP_SHARED,fd,0);
    if(mptr==MAP_FAILED) //MAP_FAILED = (void *) -1) 
    {
        perror("mmap error\n");
        return -1;
    }
    //暂存
    unsigned int *p=mptr;

    //清空显示
    for(int i = 0;i<sh;i++)
    {
        for(int j = 0;j<sw;j++)
        {
            p[j]=0x0;
        }
        p+=sw;//加上一整行，移动到下一行
    }
    //形成图形(正方形，长宽各为100)
    //p=mptr+190*sw+350; //移动到图形的开始点,中心点
    while(1)
{
    p=mptr+190*sw;
    int n =1;
    while(p!=mptr+190*sw+700)
    {  
        for(int i = 0;i<100;i++)//
        {
            for(int j =0;j<100;j++)
            {
                p[j]=0xff0000;
            }
            p+=sw;
        }
        usleep(500);
        p =mptr+190*sw+(n-1);
         for(int i = 0;i<100;i++)
        {
            for(int j = 0;j<100;j++)
            {
                p[j]=0x00;
            }
            p+=sw;//移动到下一行
        }
        
        p=mptr+190*sw+n;
        n++;
    }
    p=mptr+190*sw+700;
    
    while(p!=mptr+190*sw)
    {  
        for(int i = 0;i<100;i++)//
        {
            for(int j =0;j<100;j++)
            {
                p[j]=0xff0000;
            }
            p+=sw;
        }
        usleep(500);
        p=mptr+190*sw+(n+1);
         for(int i = 0;i<100;i++)
        {
            for(int j = 0;j<100;j++)
            {
                p[j]=0x00;
            }
            p+=sw;//移动到下一行
        }
        
        p=mptr+190*sw+n;
        n--;
    }
}
    //释放映射
    munmap(mptr,sw*sh*pix);
    //关闭
    close(fd);

}