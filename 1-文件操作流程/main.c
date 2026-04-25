#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>
int main(void)
{
    int fd = open("text1.txt",O_RDWR|O_CREAT);
    
    if(fd<0||ud<0)
    {
        perror("open eror\n");
    }
    printf("%d\n",fd);

    //读
    char buff[1024]={'\0'};
    ssize_t size =read(fd,buff,1024);
    if(size<0)
    {
        perror("read eror\n");
    }
    printf("%s\n",buff);

    scanf("%s",buff);
    int i =strlen(buff);
    printf("%d\n",i);
    ssize_t siz =write(fd,buff,i);//设置是为了不1024全部都进去
    
    lseek(fd, 0, SEEK_SET);//读写操作的偏移从头开始

    read(fd,buff,1024);//为什么不是继续从头开始读
    printf("%s\n",buff);
    //关闭
    close(fd);

}