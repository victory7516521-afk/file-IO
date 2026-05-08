#ifndef _ADD_H
#define _ADD_H

int add(int a, int b);

#endif


/*
    生成静态库
    gcc -c -o addo add.c
    ar -rc libadd.a add.o
    生成一个libadd.a的静态库
*/ 