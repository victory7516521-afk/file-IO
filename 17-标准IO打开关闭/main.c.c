#include <stdio.h>

int main(void)
{
    //1.打开文件
    FILE *file = fopen("./test.txt", "a+");
    if(file == NULL)
    {
        perror("fopen");
        return -1;
    }
    //写数据
    char buffer[]="hello world";
    size_t ret = fwrite(buffer, 1, 11,file);

    //这时候文件指针已经移动到文件末尾， 要把指针移动到文件头才可以读到数据
    //ret = fseek(file, 0, SEEK_SET); 
    rewind(file); //把文件指针恢复到文件头

    //读取数据
    char readbuffer[16]={0};
    size_t n = fread(readbuffer, 1, 16, file);
    printf("%s\n", readbuffer);


    //2.关闭文件
    fclose(file);
}