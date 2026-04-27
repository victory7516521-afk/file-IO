#include <stdio.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/ioctl.h>
#include <linux/fb.h>
#include <string.h>
#include <unistd.h>
#include <math.h>

#define WIDTH   800
#define HEIGHT  480

unsigned char *fb;
int bpp;

// 画点函数
void draw_point(int x, int y, unsigned int color) {
    if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) return;
    if (bpp == 16) {
        unsigned short *p = (unsigned short *)fb;
        p[y * WIDTH + x] = color;
    } else {
        unsigned int *p = (unsigned int *)fb;
        p[y * WIDTH + x] = color;
    }
}

// 画线函数
void draw_line(int x1, int y1, int x2, int y2, unsigned int color) {
    int dx = x2 - x1, dy = y2 - y1;
    int steps = (dx > dy) ? dx : dy;
    steps = (steps < 0) ? -steps : steps;
    float fx = x1, fy = y1;
    for (int i = 0; i <= steps; i++) {
        draw_point((int)fx, (int)fy, color);
        fx += (float)dx / steps;
        fy += (float)dy / steps;
    }
}

// 多边形填充函数（扫描线算法）
void fill_polygon(int cx, int cy, float x[], float y[], int n, unsigned int color) {
    // 找到y的范围
    float min_y = y[0], max_y = y[0];
    for (int i = 1; i < n; i++) {
        if (y[i] < min_y) min_y = y[i];
        if (y[i] > max_y) max_y = y[i];
    }

    // 对每一行y进行扫描
    for (int y_scan = (int)min_y; y_scan <= (int)max_y; y_scan++) {
        float intersections[20]; // 最多20个交点
        int count = 0;

        // 检查每条边
        for (int i = 0; i < n; i++) {
            float x1 = x[i], y1 = y[i];
            float x2 = x[(i+1)%n], y2 = y[(i+1)%n];

            // 检查边是否与当前扫描线相交
            if ((y1 <= y_scan && y2 > y_scan) || (y2 <= y_scan && y1 > y_scan)) {
                // 计算交点x坐标
                float t = (float)(y_scan - y1) / (y2 - y1);
                float x_intersect = x1 + t * (x2 - x1);
                intersections[count++] = x_intersect;
            }
        }

        // 对交点进行排序
        for (int i = 0; i < count-1; i++) {
            for (int j = i+1; j < count; j++) {
                if (intersections[i] > intersections[j]) {
                    float tmp = intersections[i];
                    intersections[i] = intersections[j];
                    intersections[j] = tmp;
                }
            }
        }

        // 填充每对交点之间的区域
        for (int i = 0; i < count; i += 2) {
            if (i+1 < count) {
                for (int x_fill = (int)intersections[i]; x_fill <= (int)intersections[i+1]; x_fill++) {
                    draw_point(cx + x_fill, cy + y_scan, color);
                }
            }
        }
    }
}

// 画实心五角星
void draw_star(int cx, int cy, int size) {
    unsigned int yellow = (bpp == 16) ? 0xFFE0 : 0x00FFFF00;
    float pi = 3.1415926535;
    float R = size;       // 外半径
    float r = size * 0.382; // 内半径 (黄金比例)

    // 五角星的10个顶点坐标 (5个外顶点 + 5个内顶点)
    float x[10], y[10];
    for (int i = 0; i < 10; i++) {
        float angle = (i * 36 - 90) * pi / 180; // 从-90度开始（正上方）
        if (i % 2 == 0) {
            // 外顶点
            x[i] = R * cos(angle);
            y[i] = R * sin(angle);
        } else {
            // 内顶点
            x[i] = r * cos(angle);
            y[i] = r * sin(angle);
        }
    }

    // 填充多边形
    fill_polygon(cx, cy, x, y, 10, yellow);
}

int main()
{
    int fd = open("/dev/fb0", O_RDWR);
    if (fd < 0) {
        perror("open fb0 failed");
        return -1;
    }

    struct fb_var_screeninfo vinfo;
    ioctl(fd, FBIOGET_VSCREENINFO, &vinfo);
    bpp = vinfo.bits_per_pixel;
    int size = WIDTH * HEIGHT * (bpp / 8);
    fb = mmap(NULL, size, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);

    // 1. 全屏红色背景
    unsigned int red = (bpp == 16) ? 0xF800 : 0x00FF0000;
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            draw_point(x, y, red);
        }
    }

    // 2. 画实心五角星（标准国旗位置）
    draw_star(160, 120, 40);   // 大星
    draw_star(280, 60,  15);   // 小星1
    draw_star(340, 100, 15);   // 小星2
    draw_star(340, 160, 15);   // 小星3
    draw_star(280, 200, 15);   // 小星4

    sleep(5);   // 显示5秒自动退出
    munmap(fb, size);
    close(fd);
    return 0;
}