#include "tsdev.h"
#include <stdlib.h>
#include <string.h>

struct TsDev
{
    int fd;
    struct Point P;
};

static struct TsDev *ts =NULL;
void create_ts(const char *devname)
{
    if(ts==NULL)
    {
        ts=malloc(sizeof(struct TsDev));
        memset(ts,0,sizeof(struct TsDev));

        ts->fd = open(devname,O_RDONLY);
        if(ts->fd<0)
        {
            perror("create open error");
            free(ts);
            ts=NULL;
        }
    }else
    {
        return ;
    }
}

bool destroy_ts()
{
    if(ts!=NULL)
    {
        close(ts->fd);
        free(ts);
        ts=NULL;
    }
}

struct Point *getxy()
{
   struct input_event ievent;
   while(1)
    {
        int size=read(ts->fd,&ievent,sizeof(ievent));

        if(ievent.type==EV_ABS)
        {
            if(ievent.code == ABS_X)
            {
                //printf("%d ",ievent.value);
                ts->P.x=ievent.value;
            }
            if(ievent.code == ABS_Y)
            {
                //printf("%d ",ievent.value);
                ts->P.y=ievent.value;
            
            }
        }
        if(ievent.type ==1&&ievent.code==330&&ievent.value==1)
        {
          
        }
        if(ievent.type ==1&&ievent.code==330&&ievent.value==0)
        {
            break;
        }
        

    }
    return &ts->P;
}