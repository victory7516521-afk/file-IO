#include "stdio.h"
#include <color.h>
#include <dlfcn.h>
int main(void)
{
    //1.打开动态库
    void *handle = dlopen("./libcolor.so", RTLD_NOW);
    if(handle == NULL)
    {
        perror("dlopen");
        return -1;
    }
    //2.获取库中的函数符号（函数入口地址）
    typedef void (*Fun)(int data);
    Fun f = dlsym(handle, "detection");


    //3.调用函数
    f(2000);


    //4.关闭
    dlclose(handle);
    //detection(1000);
}
