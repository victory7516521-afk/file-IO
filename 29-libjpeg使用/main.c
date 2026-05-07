#include <stdio.h>
#include "lcddev.h"
#include <jpeglib.h>
#include <string.h>
int main(void)
{
    //创建显示屏
    struct LcdDev*lcd =  create_lcd("/dev/fb0");
    //解码jpeg图片
    //1.定义解码结构体
    struct jpeg_decompress_struct cinfo;
    //2.打开jpeg图片文件
    FILE *infile = fopen("./my.jpg","rb");
    if(infile == NULL)
    {
        perror("fopen jpeg");
        return -1;
    }


    //3.初始化解码对象 2，使用缺省的出错处理来初始化解码结构体
    struct jpeg_error_mgr jerr;
    cinfo.err = jpeg_std_error(&jerr);
    jpeg_create_decompress(&cinfo);

    //4.绑定要解码的文件
    jpeg_stdio_src(&cinfo, infile);

    //5.读图片信息
    jpeg_read_header(&cinfo, TRUE);

    //6.开始解码
    jpeg_start_decompress(&cinfo);

    //7.分配存储一行像素的空间（解码后的数据存储）
    int row = cinfo.output_width * cinfo.output_components;
    unsigned char *buffer = malloc(row);

    //申请存储整张图片的像素空间
    char *rgb = malloc(row*cinfo.output_height);
    //8.循环解码（一行一行解码）
    while(cinfo.output_scanline<cinfo.output_height)
    {
        jpeg_read_scanlines(&cinfo, &buffer, 1);
        //把解码一行数据就追加到rgb后面
        memcpy(rgb+cinfo.output_scanline*row, buffer, row);  //BGR
    }
    //释放一行空间
    free(buffer);

    int picw = cinfo.output_width;
    int pich = cinfo.output_height;

    //9.解码结束
    jpeg_finish_decompress(&cinfo);

    //10.释放解码对象
    jpeg_destroy_decompress(&cinfo);

    //11.关闭文件
    fclose(infile);

    //使用解码后的数据
    {
        lcd->draw_rgb(0,0,rgb, picw, pich);
    }

    //释放像素空间
    free(rgb);

    //销毁显示屏
    destroy_lcd();
}