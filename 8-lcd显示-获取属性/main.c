#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <linux/fb.h>
#include <sys/ioctl.h>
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

    //定义一个屏幕的缓冲区
    unsigned int color[vinfo.yres][vinfo.xres];//
    for(int i=0; i<vinfo.yres; i++)
    {
        if(i<vinfo.yres/3){
            for(int j=0; j<vinfo.xres; j++)
            {
                color[i][j] = 0xff0000;   
            }
        }else if(i<2*vinfo.yres/3)
        {
            for(int j=0; j<vinfo.xres; j++)
            {
                color[i][j] = 0xff00;   
            }
        }else{
    
            for(int j=0; j<vinfo.xres; j++)
            {
                color[i][j] = 0xff;   
            }
        }
    }

    //写入
    write(fd, color, sizeof(color));
    //3.关闭
    close(fd);
    return 0;

}