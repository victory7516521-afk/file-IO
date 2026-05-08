#include <stdio.h>
#include <sys/types.h>
#include <dirent.h>
#include <string.h>
void search(const char *dname)
{
    //打开目录
    DIR* d= opendir(dname);//打开当前目录


    //读取目录项
    struct dirent* dir =NULL;
    while(1)
   {
       dir= readdir(d);
        if(dir ==NULL)
        {
            break;
        }
        printf("%s-%s\n",(dir->d_type==8)?"普通文件":"目录",dir->d_name);//类型和名字， 有文件类型枚举，8是普通文件，4是目录
        if(dir->d_type==DT_DIR && strcmp(dir->d_name,".")!=0 && strcmp(dir->d_name,"..")!=0)
        {
            char dirpath[521]={0};
            sprintf(dirpath,"%s/%s",dname,dir->d_name);//
            search(dirpath);
        }
    }
    //关闭目录
    closedir(d);
}


int main(void)
{
    search(".");
}