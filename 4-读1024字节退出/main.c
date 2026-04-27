#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>


int main(void)
{
    int fd =open("test.txt",O_RDWR|O_CREAT,777);
    int buff[1024]={0};
    ssize_t size = write(fd,buff,sizeof(buff));
    lseek(fd,0,SEEK_SET);
    int bu=1;
    // int b = read(fd,&bu,4);
    // printf("%d\n",bu);
    // printf("%d\n",b);
    
    while(1)
    {
        int n = read(fd,&bu,sizeof(bu));
        printf("%d ",bu);
        if(n==0) break;
    }printf("\n");
    close(fd);
    fd =open("test.txt",O_RDWR|O_CREAT,777);
    int b[1024];
    int n = read(fd,&b,sizeof(b));
    for(int i = 0;i<1024;i++)
    {
        printf("%d ",b[i]);
    }
    return 0;
}