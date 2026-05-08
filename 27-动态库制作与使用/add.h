#ifndef _ADD_H
#define _ADD_H

int add(int a, int b);

#endif

/*
    动态库生成
    生成.o文件
    gcc -c -o add.o add.c -fPIC
    生成.so文件
    gcc  -shared  -fPIC  -o  libadd.so   add.o  #sub.o 
    省略.o直接生成.so文件
    gcc  -shared  -fPIC  -o  libadd.so   add.c 

*/