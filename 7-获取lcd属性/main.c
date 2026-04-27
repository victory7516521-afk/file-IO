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

    //显示：
    printf("res: %d,%d\n", vinfo.xres, vinfo.yres);//xres长  yres高
    printf("virtual_res: %d,%d\n", vinfo.xres_virtual, vinfo.yres_virtual);
    printf("pix:%d\n", vinfo.bits_per_pixel/8);

    close(fd);
    return 0;
}