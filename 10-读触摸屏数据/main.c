#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <linux/input.h>


int main(void)
{   //打开
    int fd = open("/dev/input/event0",O_RDONLY);

    //读取
    struct input_event ievent;
    int x,y;
    while(1)
    {
        int size=read(fd,&ievent,sizeof(ievent));
        printf("type:%d, code:%d, value:%d\n", ievent.type, ievent.code, ievent.value);

        if(ievent.type==EV_ABS)
        {
            if(ievent.code == ABS_X)
            {
                //printf("%d ",ievent.value);
                x=ievent.value;
            }
            if(ievent.code == ABS_Y)
            {
                //printf("%d ",ievent.value);
                y=ievent.value;
            
            }
        }
        if(ievent.type ==1&&ievent.code==330&&ievent.value==1)
        {
            printf("按下\n");
        }
        if(ievent.type ==1&&ievent.code==330&&ievent.value==0)
        {
            printf("释放\n");
            printf("[%d:%d]\n",x,y);
        }

    }


    //关闭

    close(fd);

}
