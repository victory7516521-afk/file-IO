#include "font.h"
#include "lcddev.h"

int main(void)
{
    struct LcdDev *lcd=create_lcd("/dev/fb0");
    //1.初始化字库 
    font *f=fontLoad("simfang.ttf");

//2.设置字体的大小 
    fontSetSize(f, 32);

//3.设置字体输出框的大小

//可以指定输出框的颜色
    bitmap *bm=createBitmapWithInit(800, 80, 3, 0xffffffff);


//4.把字体输出到输出框中
    fontPrint(f, bm, 10, 4, "北京", 0xff000000, 0);

//5.显示在lcd上
lcd->draw_rgb(0,0,bm->map,bm->width,bm->height);//相当于一张字体图片


// 关闭字体库
    fontUnload(f);

// 关闭bitmap
    destroyBitmap(bm);

}