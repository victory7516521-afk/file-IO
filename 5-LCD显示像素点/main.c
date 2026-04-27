#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>

int main(void)
{   //open
    int fd = open("/dev/fb0",O_RDWR); //打开设备文件
    if(fd<0)
    {
        perror("open error\n");
    }

    //wridero
    unsigned color = 0x00000000;
    unsigned color1=0xffffffff;
    for(int i = 0 ;i<800*480;i++)
    {
       if(i%10==0){
      
            write(fd,&color,4);
       }else
       {
        write(fd,&color1,4);
       } 
        if(i%8000==0){
            for(int j = 0;j<800;j++)
            {
                write(fd,&color,4);
            }
        }
    }
        //close
    close(fd);


}