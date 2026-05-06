#ifndef _TSDEV_H
#define _TSDEV_H

#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <linux/input.h>
#include <stdbool.h>
struct Point{
    int x;
    int y;
};
//触摸屏--创建
void create_ts(const char *devname);
//触摸屏--销毁
bool destroy_ts();
//触摸屏--获取坐标
struct Point* getxy();
int getstatus();

#endif