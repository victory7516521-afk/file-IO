// #include <stdio.h>
// #include <string.h>
// int main(void)
// {
//     FILE *file = fopen("./test.txt", "r");
//     FILE *file1 = fopen("./test1.txt", "w");
    
//     char buff[16]={0};
//     fread(buff,1,16,file);
//     rewind(file);
//     fwrite(buff,1,strlen(buff),file1);
//     fclose(file);
//     fclose(file1);


// }




#include <stdio.h>

int main(int argc, char *argv[])
{
    if(argc<3)
    {
        printf("use: filecp  srcfile  destfile");
        return 0;
    }

    //打开源文件
    FILE*  srcfile = fopen(argv[1], "r");
    if(srcfile == NULL)
    {
        perror("open src error");
        return -1;
    }

    //打开目标文件
    FILE  *destfile = fopen(argv[2], "w");
    if(destfile == NULL)
    {
        perror("open dest error");
        return -1;
    }

    //计算源文件大小
    int ret = fseek(srcfile, 0, SEEK_END); //把文件指针移动到末尾
    int filesize = ftell(srcfile); //获取偏移量
    rewind(srcfile);//把文件指针移动文件头

    char buf[1024*10];//缓冲区
    if(filesize < 1024*10)
    {
        //一次性读取
        size_t size = fread(buf, 1, 1024*10, srcfile);
        if(size <= 0)
        {
            perror("fread src error");
            return -1;
        }
        //一次性写入
        size_t num = fwrite(buf, 1, size, destfile);
        if(num  != size)
        {
            perror("fwrite dest error");
            return -1;
        }
    }else
    {
        while(1)
        {
            //一次性读取
            size_t size = fread(buf, 1, 1024*10, srcfile);
            if(size < 0)
            {
                perror("fread src error");
                break;
            }
            if(size == 0)
            {
                printf("拷贝完成\n");
                break;
            }
            //一次性写入
            size_t num = fwrite(buf, 1, size, destfile);
            if(num  != size)
            {
                perror("fwrite dest error");
                break;
            }
        }
    }
    fclose(srcfile);
    fclose(destfile);
    return 0;

}