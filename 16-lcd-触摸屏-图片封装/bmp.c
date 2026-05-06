#include "bmp.h"
#include <string.h>

//创建bmp图片
struct Bmp* create_bmp(const char *file)
{
     //1.打开图片
    int fd = open(file, O_RDONLY);
    if(fd < 0)
    {
        perror("error\n");
        return NULL;
    }

    //2.读取图片头
    char buffer[54]; 
    int ret = read(fd, buffer, 54);
    if(ret < 0)
    {   
        perror("read error\n");
        return NULL;
    }

    //申请空间
    struct Bmp  *bmp  =malloc(sizeof(struct Bmp));
    if(bmp==NULL)
    {
        perror("bmp error\n");
        close(fd);
        return NULL;
    }
    bmp->w = *((int*)(buffer+18));
    bmp->h =  *((int*)(buffer+22));
    bmp->pix = *((short*)(buffer+28)) / 8;

    //申请存储像素的空间
    bmp->data = malloc(bmp->w*bmp->h*bmp->pix);
    if(bmp->data == NULL)
        {
            perror("malloc bmp data failed");
            free(bmp);
            close(fd);
            return NULL;
        }

    int pading = 0;
    //读取像素数据
    if(bmp->w * bmp->pix % 4 != 0)
    {
        pading = 4 - (bmp->w * bmp->pix % 4);
    }

    //定义一行数据的缓冲区
    //char  linebuffer[bmp->w*bmp->pix+pading];

    int line_size = bmp->w * bmp->pix + pading;
    char *linebuffer = malloc(line_size);

    //从文件中一行一行读取像素
    for(int i=0; i<bmp->h; i++)
    {
        read(fd, linebuffer, bmp->w*bmp->pix+pading);
          if(ret < 0) break;

        // 从最后一行开始拷贝 → 修复图像颠倒 & 越界
        int y = bmp->h - 1 - i;
        memcpy(bmp->data + y * bmp->w * bmp->pix,
               linebuffer,
               bmp->w * bmp->pix);


       // memcpy(bmp->data+i*bmp->w*bmp->pix, linebuffer, bmp->w*bmp->pix);
    }
    free(linebuffer);
    close(fd);
    return bmp;

}
//销毁
bool destroy_bmp(struct Bmp* bmp)
{
    if(bmp != NULL)
    {
        free(bmp->data);
        free(bmp);
    }
    return true;
}