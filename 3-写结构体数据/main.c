#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>

struct student
{
    int age;
    int number;
};

int main(void)
{
    int fd =open("test.bin",O_RDWR|O_CREAT);

    struct student jack ={10,1001};
    struct student rose ={20,1002};
    struct student tom ={30,1234};
    ssize_t size = write(fd,&jack,sizeof(jack));
    size =write(fd,&rose,sizeof(rose));
    size =write(fd,&tom,sizeof(rose));
    int n =lseek(fd,8,SEEK_SET);
    struct student buff;
    ssize_t bu =read(fd,&buff,8);
    printf("%d-%d\n",buff.age,buff.number);
    
    close(fd);
    fd =open("test.bin",O_RDWR|O_CREAT);
    ssize_t ff =read(fd,&buff,8); //重新打开文件，光标从头开始。
    printf("%d-%d\n",buff.age,buff.number);
    // struct student str;
    // ssize_t ff =read(fd,&str,sizeof(str));
    // printf("%d-%d\n",str.age,str.number);
    
}