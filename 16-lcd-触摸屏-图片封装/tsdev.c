
#include "tsdev.h"
#include  <stdlib.h>
#include  <unistd.h>
#include <string.h>

//设计触摸屏结构体
struct TsDev{
    int fd;//触摸屏文件描述符 800*480，1024*600
    struct Point p;
    int status;  //1-按下,0--释放
};

//定义触摸屏对象
static struct TsDev *ts = NULL;

int getstatus(){
    return ts->status;
}


//触摸屏--创建
void create_ts(const char *devname){
    if(ts == NULL)
    {
        ts=malloc(sizeof(struct TsDev));
        memset(ts, 0, sizeof(struct TsDev));//把内存清零

        ts->fd = open(devname, O_RDONLY);
        if(ts->fd < 0)
        {
            perror("create open error");
            free(ts);
            ts=NULL;
        }
    }
}

//触摸屏--销毁
bool destroy_ts(){
    if(ts != NULL)
    {
        close(ts->fd);
        free(ts);
        ts = NULL;
    }
}

//触摸屏--获取坐标
struct Point* getxy(){
    if(ts==NULL) {
        printf("please ts init\n");
        return NULL;
    }
    struct input_event ievent;
    while(1)
    {
        read(ts->fd, &ievent, sizeof(ievent));
        if(ievent.type == EV_ABS)
        {
            //触摸屏坐标值
            if(ievent.code == ABS_X)
            {
                //这时候的就时x轴事件
                //printf("X:%d\n", ievent.value);
                ts->p.x=ievent.value;
            }
            //触摸屏坐标值
            if(ievent.code == ABS_Y)
            {
                //这时候的就时y轴事件
               // printf("Y:%d\n", ievent.value);
               ts->p.y=ievent.value;
            }
        }

        //按下
        if(ievent.type == 1 && ievent.code == 330 && ievent.value==1)
        {
            ts->status = 1;
        }
        //释放
        if(ievent.type == 1 && ievent.code == 330 && ievent.value==0)
        {
            ts->status = 0;
            break;
        }
    }

    return &ts->p;
}

