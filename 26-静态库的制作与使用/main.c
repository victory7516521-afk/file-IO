#include <add.h>
#include <stdio.h>
int main(void)
{
    printf("静态库测试:%d\n", add(1,2));
    return 0;
}

/*
    使用静态库
    -I./ 指定头文件所在路径在(./)当前目录下
    _L./指定库所在的路径(./)当前路径
    -l后面是指定库名
    
    gcc -o main main.c -I./ -L./ -ladd

*/