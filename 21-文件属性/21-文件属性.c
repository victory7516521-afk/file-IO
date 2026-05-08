#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <string.h>

int main(void)
{   //读取文件大小
    struct stat buf;
    int ret = stat("./t.txt",&buf);
    if(ret<0)
    {
        perror("stat error\n");
        return -1;
    }
    //输入文件大小和文件最新修改数据
    printf("文件大小：%ld\n",buf.st_size);
    struct timespec time={0,0};
    while(1)
    {
        ret = stat("./t.txt",&buf);
        if(ret<0)
        {
            perror("stat error\n");
            continue;
        }
        if(time.tv_sec<buf.st_mtim.tv_sec)//两端时间对比，旧时间肯定比新时间小
        {
            //把最新的修改时间保存在time里面
            memcpy(&time,&buf.st_mtim,sizeof(struct timespec));
            //读取最新文件内容
            FILE* file =fopen("./t.txt","r");
            char buffer[1000]={0};
            fread(buffer,1,1000,file);
            fclose(file);
            printf("%ld,%ld\n",time.tv_sec,time.tv_nsec);
            printf("%s\n",buffer);
            
        }
        sleep(1);
    }

}