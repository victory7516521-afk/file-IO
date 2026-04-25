#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>

int main(void)
{
    int fd = open("text1.txt",O_RDWR|O_CREAT);
    int ud = open("text2.txt",O_RDWR|O_CREAT,777);//打开文件，并且如果没有改文件名就创建该文件，如果有该文件，就删除该文件里面的内容
    if(fd<0||ud<0)
    {
        perror("open error\n");
        return -1;
    }
    //读
    char buff[1024]={'\0'};
    ssize_t size = read(fd,buff,1024);
    if(size<0)
    {
        perror("read error\n");
        return -1;
    }
    printf("text1:%s\n",buff);
    //写
    // scanf("%s",buff);
   // lseek(ud,0,SEEK_END);
    read(ud,buff,1024);
    size=write(ud,buff,strlen(buff));
    lseek(ud,0,SEEK_SET);
    read(ud,buff,1024);
    if(size<0)
    {
        perror("read error\n");
        return -1;
    }
    
    printf("text2:%s\n",buff);
    //关
    close(fd);
    close(ud);
}