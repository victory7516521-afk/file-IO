
// #include <stdio.h>
// #include <sys/types.h>
// #include <sys/stat.h>
// #include <fcntl.h>
// #include <unistd.h>
// #include <sys/mman.h>

// int main(void)
// {
//     //打开lcd， 映射， 打开图片， 跳过图片头54， （读取一个像素（3字节）， 写入到lcd（4字节））关闭图片，关闭lcd
//     int fd = open("/dev/fb0", O_RDWR);
//     unsigned int *mptr = mmap(NULL, 800*480*4, PROT_READ|PROT_WRITE, MAP_SHARED, fd, 0);

//     int bfd = open("./map.bmp", O_RDONLY);
//     lseek(bfd, 54, SEEK_SET);

//     char pix[4]={0};
//     int i=0;
//     while(1)
//     {
//         //从图片文件中读取3字节
//         int size = read(bfd, pix, 3);
//         if(size == 0)break;
//         //把3字节数据写入lcd
//         write(fd, pix, 4);
//         // memcpy(mptr+i, pix, 4);
//         // i++;
//     }

//     munmap(mptr, 800*480*4);
//     close(bfd);
//     close(fd);
// }



#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

int main(void)
{
    // 打开LCD设备文件
    int lcd_fd = open("/dev/fb0", O_RDWR);
    if(lcd_fd < 0) {
        printf("打开LCD失败\n");
        return -1;
    }
    
    // 打开BMP图片
    int bmp_fd = open("./pack.bmp", O_RDONLY);
    if(bmp_fd < 0) {
        printf("打开图片失败\n");
        close(lcd_fd);
        return -1;
    }
    
    // 跳过BMP文件头（54字节）
    lseek(bmp_fd, 54, SEEK_SET);
    
    // 存储BGR数据（24位BMP）
    unsigned char bgr[3] = {0};
    // 存储转换后的RGB数据（32位帧缓冲）
    unsigned int rgb_buf[800];  // 一行缓冲，提高效率
    
    int pixel_count = 0;
    int x = 0, y = 0;
    
    while(y < 480) {  // 假设屏幕高度480
        // 读取一行像素（800个）
        for(x = 0; x < 800; x++) {
            // 读取3字节BGR
            int size = read(bmp_fd, bgr, 3);
            if(size != 3) break;
            
            // BGR转RGB（根据LCD格式可能需要调整）
            // 常见格式：0x00RRGGBB 或 0xRRGGBB00
            unsigned int rgb = (bgr[2] << 16) |  // R
                              (bgr[1] << 8)  |  // G
                              (bgr[0]);          // B
            
            rgb_buf[x] = rgb;
        }
        
        // 计算这一行在帧缓冲中的偏移量（每行800*4=3200字节）
        int offset = y * 800 * 4;
        
        // 写入一行数据到LCD
        lseek(lcd_fd, offset, SEEK_SET);  // 定位到当前位置
        write(lcd_fd, rgb_buf, 800 * 4);   // 写入一行
        
        y++;
        if(x != 800) break;  // 读到文件末尾
    }
    
    printf("显示完成，共写入 %d 行\n", y);
    
    close(bmp_fd);
    close(lcd_fd);
    
    return 0;
}