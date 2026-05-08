#include <add.h>
#include <stdio.h>
int main(void)
{
    printf("动态库测试:%d\n", add(1,2));
    return 0;
}

/*
    使用动态库
    gcc main.c -o main -I./  -L./ -ladd -Wl,-rpath=libadd.so库所在的路径（绝对路径）
    该目录下的编译是
    gcc main.c -o main -I./  -L./ -ladd -Wl,-rpath=./

*/