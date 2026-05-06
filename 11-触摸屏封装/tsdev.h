#ifndef TSDEV_H_
#define TSDEV_H_

#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <linux/input.h>
#include <stdbool.h>
struct Point 
{
    int x;
    int y;
};


void create_ts(const char *devname);

bool destroy_ts();

struct Point *getxy();


#endif