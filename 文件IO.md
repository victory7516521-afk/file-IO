# 文件IO


## 概念


### 我们之前使用数据结构存储数据的时候，一旦整个应用程序结束之后，再次启动该程序，数据都会被还原清零。因为使用数据结构存储的数据是存储在虚拟内存空间中，当程序结束之后，整个虚拟内存空间都会被释放，数据就会被清零。那么，如何才能使数据“永久”保存呢，答案是使用文件存储数据。所以需要在编程中针对文件进行操作（输入input和输出ouput，简称IO）。


### 在Linux系统语境下，文件（file）一般有两个基本含义：
- 狭义：指普通的文本文件，或二进制文件。包括日常所见的源代码、word文档、压缩包、图片、视频文件等等。
- 广义：除了狭义上的文件外，几乎所有可操作的设备或接口都可视为文件。包括键盘、鼠标、硬盘、串口、触摸屏、显示器等，也包括网络通讯端口、进程间通讯管道等抽象概念。


### 在linux下，一切都是文件。
除了我们平时常见文件：1.txt/2.jpg/3.mp3..是文件之外，linux系统还会把硬件设备当作是文件，例如：LED灯、触摸屏、LCD液晶屏幕，蜂鸣器等等，这些硬件设备在linux的眼中，都是文件。
这句话是站在内核的角度说的，因为在内核中所有的设备（除了网络接口）都一律使用 Linux 独有的虚拟文件系统（VFS） 来管理。这样做的最终目的，是将各种不同的设备用“文件”这个概念加以封装和屏蔽，简化应用层编程的难度。


## 分类


### 在Linux中，文件总共被分成了7种，他们分别是：
1.普通文件(-)：存在于外部存储器中，用于存储普通数据。 1.txt  1.c  1.mp3  1.mp4
2.目录文件(d)：用于存放目录项，是文件系统管理的重要文件类型。   文件夹
3.管道文件(p)：一种用于进程间通信的特殊文件，也称为命名管道FIFO。
4.套接字文件(s)：一种用于网络间通信的特殊文件。
5.链接文件(l)：用于间接访问另外一个目标文件，相当于Windows快捷方式。 软链接  
6.字符设备文件(c)：字符设备在应用层的访问接口。  鼠标  键盘  触摸屏    ---普通硬件设备
7.块设备文件(b)：块设备在应用层的访问接口。   U盘  固态硬盘  磁盘  --存储容量的硬件设备


### gec@ubuntu:~$ ls -l
-rw-r--r-- 1 gec gec  345  Sep  12:38 a.zip
drwxr-xr-x 2 gec gec 1024  Sep  12:38 dir/
prw-r--r-- 1 gec gec    0  Sep  12:38 pipe 
srw-r--r-- 1 gec gec    0  Sep  12:38 socket
lrw-r--r-- 1 gec gec    4  Sep  12:38 link -> a.zip
crw-r--r-- 1 gec gec 1, 3  Sep  12:38 character
brw-r--r-- 1 gec gec 5, 1  Sep  12:38 block


## 体统IO与标准IO


### 概念


#### 对文件的操作，基本上就是输入输出，因此也一般称为IO接口。那么我们用户如何实现文件的读取或者写入操作呢？其实是不需要用户写自定义函数，因为在linux下，已经有现成的函数来实现。在操作系统的层面上，这一组专门针对文件的IO接口就被称为系统IO；在标准C库的层面上，这一组专门针对文件的IO接口就被称为标准IO，如下图所示：


### 区别


#### - 系统IO：是众多系统调用当中专用于文件操作的一部分接口。存在于man手册中的第二章 man 2 open
- 标准IO：是众多标准函数当中专用于文件操作的一部分接口。存在于man手册中的第三章 man 3 fopen


### 判断


#### - 系统IO
- 由操作系统直接提供的函数接口，特点是简洁，功能单一
- 没有提供缓冲区，因此对海量数据的操作效率较低
- 套接字Socket、设备文件的访问只能使用系统IO
- 标准IO
- 由标准C库提供的函数接口，特点是功能丰富
- 有提供缓冲区，因此对海量数据的操作效率高
- 编程开发中尽量选择标准IO，但许多场合只能用系统IO
总的来讲，这两组函数接口在实际编程开发中都经常会用到，都是基本开发技能。


## 系统IO/标准IO-API


### 不管用系统IO函数还是标准IO函数，操作文件的第一步，都是“打开（open/fopen）”文件，需要注意：
- 系统IO：打开文件得到的是一个整数，称为文件描述符。
- 标准IO：打开文件得到的是一个指针，称为文件指针。


### 系统IO


#### 文件描述符


##### 文件描述符是 Linux / 类 Unix 系统中，内核为进程打开的文件 / 资源分配的非负整数编号，进程靠这个数字来读写、操作资源。


##### 本质：进程与内核资源的 “门牌号码”
类型：只是一个整数（int 型）
范围：通常从 0 开始递增


##### 所有进程默认打开 3 个 FD，无需手动创建：
0：标准输入（stdin）→ 键盘 （scanf）
1：标准输出（stdout）→ 终端屏幕（printf）
2：标准错误（stderr）→ 终端屏幕


##### - 文件描述符从0开始，每打开一个文件，就产生一个新的文件描述符。
- 可以重复打开同一个文件，每次打开文件都会使内核产生系列结构体，并得到不同的文件描述符
- 由于系统在每个进程开始运行时，都默认打开了一次键盘、两次屏幕，因此0、1、2描述符分别代表标准输入、标准输出和标准出错三个文件（两个硬件）。


##### 


#### open


##### 


##### - 关键点：
- open函数有两个版本，一个有两个参数，一个有三个参数。
- 当打开一个已存在的文件时，指定两个参数即可。
- 当创建一个新文件时，需要用第三个参数指定新文件的权限，否则新文件的权限是随机值。
- 模式flags，可以使用位或的方式，来同时指定多个模式。
- 模式flags中，O_NOCTTY主要用在后台精灵进程，阻止这些精灵进程拥有控制终端。


#### close


##### 


##### - 关键点
- 当不再使用一个文件时，应当关闭该文件，防止系统资源浪费。
- 对同一文件重复执行关闭操作会失败返回，不会有其他副作用。


#### read/write


##### 


##### - 关键点：
- 参数count是读写字节数的愿望值，实际读写成功的字节数由返回值决定。
- 读取普通文件时，如果当读到了文件尾，read()会返回0。
- 读取管道文件时，如果管道中没有数据，read()默认会阻塞。


#### 文件偏移量


##### 当我们对文件进行读写操作时，系统会为我们记录操作的位置，以便于下次继续进行读写操作的时候，从适当的地方开始。
有几点需要注意：
- 每当open一个文件，系统就会维护一套包括文件操作位置在内的相关信息。
- 对同一个文件描述符进行读写操作时，使用的同一套文件信息，影响的是同一个位置参数。
- 对同一个文件的多个不同的文件描述符进行读写操作时，使用的是不同的文件信息，影响的是不同的位置参数，彼此互相之间独立，这往往会导致文件信息的错乱。


##### 


##### a.lseek函数可以将文件位置调整到任意的位置，可以是已有数据的地方，也可以是未有数据的地方，假设调整到文件末尾之后的某个地方，那么文件将会形成所谓“空洞”。
b.lseek函数只能对普通文件调整文件位置，不能对管道文件调整。
c.lseek函数的返回值是调整后的文件位置距离文件开头的偏移量，单位是字节。


##### 


##### 特性：lseek函数不仅可以用来调整当前文件偏移量，而且还可以将文件位置偏移到文件之外，形成一个空洞，这种特性其实是非常重要的，它提供了可以在不同地方同时写一个文件的可能，对于一个较大的文件我们可以在文件中定位到一个指定的地方，让多个进程同时在不同的偏移量处写入文件数据。相当于网络中的多点下载。


### 标准IO


#### fopen


##### #include <stdio.h>
FILE *fopen(const char *path, const char *mode);


##### 作用：打开或者新建一个文件
参数：
path：打开文件的路径名
mode：打开文件的权限（在man手册中可以看到mode对应的权限）
r：只读，文件定位在开头 ，该文件必须存在
r+：读写，文件定位在开头 ， 该文件必须存在
w：只写，并且会将内部内容清空，文件定位在开头，文件不存在会被创建
w+:读写，文件不存在会被创建，文件定位在开头
a：只写，文件定位在末尾，如果不存在会被创建
a+：读写权限，如果不存在会创建，写的时候文件定位是在末尾，但是读的时候从开头开始读(linux系统，如果你用的是VScode中的linux子系统编译器，那不行)


##### 返回值：
成功返回一个文件指针
失败返回NULL，错误被标记


#### fclose


##### #include <stdio.h>
int fclose(FILE *fp);


##### 作用：关闭文件指针
参数：
    stream：文件操作指针
返回值：
    成功返回0
    失败返回EOF  #define EOF -1


#### fread


##### #include <stdio.h>
size_t fread(void *ptr, size_t size, size_t nmemb, FILE *stream);


##### 作用：读取文件内容
参数：
ptr：读取的内容存放到哪里（数组首地址）
size：每一块数据的大小 （数组中元素大小）
nmemb：多少块数据（数组长度）
stream：文件指针


##### 返回值：
函数正常返回读取到的块数，以下这几种情况将会返回不等于块数的返回值：
1，文件读到末尾了，剩余的内容不够读满那么多块，那他就会返回读到多少块整块，而后面不满一块的内容，虽然已经读了，但是他不会记录在总数中，此时可以调用feof判断文件是否到达末尾
2，文件读取出错了，调用ferror判断文件是否出错


#### fwrite


#####     size_t fwrite(const void *ptr, size_t size, size_t nmemb,FILE *stream);


##### 作用：写入数据到文件中
参数：
ptr：写入的内容
size：每一块数据的大小
nmemb：多少块数据
stream：文件指针


##### 返回值：
函数正常返回写入的块数，以下这一种情况将会返回不等于块数的返回值：
文件写入出错了，调用ferror判断文件是否出错


#### feof:判断文件是否读取到末尾


##### int feof(FILE * stream); 


##### 函数作用：feof()用来侦测是否读取到了文件尾, 尾数 stream 为 fopen()所返回之文件指针.
参数：你要判断哪个文件，将这个文件的文件指针传递进来


##### 返回值：
如果已到文件尾则返回非零值,其他情况返回 0. 


#### ftell:获取文件当前位置


##### long ftell(FILE *stream);


##### 函数作用：获取文件当前的位置，也就是当前光标位置到文件开头的距离（字节数）
参数：
你要获取哪个文件的位置，将这个文件的文件指针传递进来


##### 返回值：
返回 当前光标位置到文件开头的距离


#### fseek:重新定位文件流指针


##### #include <stdio.h>
int fseek(FILE *stream, long offset, int whence);


##### 参数：
stream：文件指针
offset：需要偏移的字节数
whence：
SEEK_SET  -> 相对于开头
SEEK_CUR  -> 相对于当前位置
SEEK_END  -> 相对于文件末尾


##### 返回值：
成功：0
失败：-1


#### rwind:重置文件指针


##### 作用：rewind()用来把文件流的读写位置移至文件开头. 参数 stream 为已打开的文件指针. 此函数相当于调用 fseek(stream, 0, SEEK_SET).
头文件：#include <stdio.h>
函数原型：
void rewind(FILE *stream);   //fseek(file,  0, SEEK_SET)
参数：
stream：文件流指针
返回值：无


#### fscanf:从指定的文件stream 获取 指定格式的数据


##### #include <stdio.h>
int fscanf(FILE *stream, const char *format, ...);


##### #include<stdio.h>

int main()
{
    char name[256]={0};
    int age;
    char sex[20]={0};
    //1、打开文件
    FILE* fp = fopen("./info.txt","rb+");
    if(fp == NULL)
    {
        printf("fopen info.txt error\n");
        return -1;
    }
    //以指定的格式从文本fp中获取数据，存储到变量对应的内存空间上
    fscanf(fp,"name:%s age:%d sex:%s",name,&age,sex);
    printf("name:%s age:%d sex:%s\n",name,age,sex);
    
    fclose(fp);
    return 0;
}


#### fprintf:保存一个字符串，拼接字符串。


##### #include <stdio.h>
int sprintf(char *str, const char *format, ...);


##### 参数：
str：数据缓冲区
format：字符串格式
返回值： 
·字符串总字符个数。


##### int a = 10;
printf("a = %d\n",a);  -> 将a的值10放置到%d的位置，然后将"a = 10\n"这句话输出到标准输出上。
int a = 10;
char buf[30] = {0};
sprintf(buf,"a = %d\n",a); -> 将a的值10放置到%d的位置，然后将"a = 10\n"这句话保存到缓冲区buf中-> buf必须足够大去存放a = 10\n这个字符串。


##### #include<stdio.h>

int main()
{
    char *name = "何永成";
    int age = 18;
    char *sex = "男";
    char *city = "广东湛江";
    
    char buf[1024]={0};
    //将上面三个数据 拼接在一起，保存到数组中
    sprintf(buf,"我的名字是:%s 来自:%s 今年芳龄:%d 性别:%s",name,city,age,sex);
    
    printf("%s\n",buf);
    
    return 0;
}

输出是：我的名字：小明来自：广州今年芳龄：18


#### getchar：从标准输入缓冲区中获取一个字符。


##### #include <stdio.h>
int getchar(void);


##### 参数：getchar()会返回读取到的字符, 若返回 EOF 则表示有错误发生.
返回值：
成功： 获取到的字符
失败： EOF


##### #include <stdio.h>
int main(int argc,char *argv[])
{
    int a;
    char b;
    scanf("%d",&a);  -> 65 + 回车  -> 65就会放置到a变量中
    //把缓冲区的数据清空掉。
    //getchar(); //把\n吃掉
    //while(getchar()!='\n');
    
    scanf("%c",&b);  -> 回车就会放置到b变量。
    
    printf("a = %d\n",a);
    printf("a = %c\n",a);
    printf("b = %d\n",b);
    printf("b = %c\n",b);
    
    return 0;
}


#### getc：从文件指针中获取一个字符  


##### #include <stdio.h>
int getc(FILE *stream);


##### 参数：
stream：需要获取字符的文件的文件指针。
返回值：
成功：获取到的字符
失败：EOF


##### #include<stdio.h>

int main()
{
    //从键盘上获取一个字符
    int ch = getc(stdin);//等价于 getchar()    
    printf("%c\n",ch);
    
    return 0;
}


##### 这个函数不会阻塞，可用于lvgl里面获取键盘信息


#### fgetc: 从文件指针中获取一个字符  -> man 3 fgetc


##### int fgetc(FILE *stream);等价于 getc()


##### #include<stdio.h>

int main()
{

    FILE *fp = fopen("./info.txt","rb");
    if(fp == NULL)
{
        printf("fopen error\n");
        return -1;
    }
    
    int ch = fgetc(fp);
    printf("%c\n",ch);
    
    
    fclose(fp);
    
    return 0;
}


#### putchar()： man 3 putchar  -> 将一个字符输出到标准输出设备上（屏幕）


##### int putchar(int c);


##### 参数：
c: 需要输出的字符
返回值：
成功：输出的字符
失败：EOF


#### puts：将一个字符串输出到屏幕，自带换行符


##### int puts(const char *s); -> 只能是标准输出


##### 参数：
s    需要处理的字符串
返回值：
成功： 非负整数   字符个数+\n
失败： EOF


##### #include<stdio.h>

int main()
{
    //输出一个字符串到屏幕终端上
    puts("hello world");
    

    return 0;
}


#### fputs：将一个字符串输出到文件。


##### int fputs(const char *s, FILE *stream);  -> 既可以是标准输出，也可以是一个文件


##### 参数：
s： 需要处理的字符串
stream：文件指针
返回值：
成功： 非负整数  1
失败： EOF


##### #include<stdio.h>

int main()
{
    //输出一个字符串到屏幕终端上
    //fputs("hello world",stdout);
     
    
    FILE *fp = fopen("./1.txt","wb");
    if(fp == NULL)
    {
        printf("fopen error\n");
        return -1;
    }
    //输出一个字符串到指定的文件中
    fputs("hello world\n",fp);
    
    fclose(fp);
    
    return 0;
}


#### fgets:从文件指针中获取一个字符串。  -> man 3 fgets


##### char *fgets(char *s, int size, FILE *stream);


##### 参数：
s: 数据缓冲区
size: 获取的大小
stream: 文件指针
返回值：
成功： 返回s的值。
失败： NULL


##### int main(int argc,char *argv[])
{
    char buf[100] = {0};
    fgets(buf,100,stdin); //此时也会获取换行符\n
    printf("buf:%s",buf);
    return 0;
}


## 目录检索


### 目录也是一种文件，因此操作流程与普通文件类似，有诸如打开、关闭、定位等概念，但目录是一种特殊的文件，目录存储的数据的最小单位并不是字符，而是目录项。这使得目录跟普通文件又有区别。


### 在Linux文件系统的经典结构中，目录不同于文件夹，目录的本质是索引，文件夹的本质是容器。在Linux中，目录有几个要点：
- 整个分区被分成两部分，一部分称为i节点域，另一部分称为数据域
- i节点域记录的是整个分区的基本信息，包括分区可用空间和已用空间的管理信息
- 数据域存储文件实际内容数据
- 每一个文件（包括目录本身）拥有一个唯一的标识，称为i节点号，分区使用i节点号管理并索引所有的文件，注意i节点号是分区内部的信息，就像美国的公民ID是美国内部管理信息一样，在中国是无效的，i节点号不能跨分区，这也是为什么使用命令 ln 创建文件别名不能跨分区的原因。
- 目录所存储的数据单元是目录项，目录项指的是结构体struct dirent{}，其内部保存的是文件的名称、i节点号等基本信息，不包含文件具体内容。
- 任何一个目录至少包含两个目录项：.和..
- .代表当前目录，..代表上一级目录
- 如果本目录就是根目录，那么..也代表本级目录


### 


### mkdir：创建空目录


#### 


### rmdir：删除目录


#### 


#### int main(void)
{
    // 在家目录下创建一个空目录
    mkdir("/home/gec/a", 0755);

    // 将空目录删除（以下两条语句等价）
    rmdir("/home/gec/a");
    remove("/home/gec/a");
}


### opendir：打开目录
readdir：读取目录项
closedir：关闭目录


#### 


#### 关键点：
1.与文件指针类似，目录指针并不指向目录中的数据，它仅仅是代表了目录，可以作为后续操作的所谓句柄。
2.打开目录并不是进入目录，实际上进入目录的函数是：chdir()。
3.读取目录获得的不是一个个的字节，而是一个个“目录项”，如下所示：


#### // 目录项结构体
struct dirent {
               ino_t          d_ino;       /* Inode number 文件名所对应的索引号*/
               off_t          d_off;       /* Not an offset; see below */
               unsigned short d_reclen;    /* Length of this record */
               unsigned char  d_type;      /* 文件的类型 */
               char           d_name[256]; /* 文件名 */
};


#### 判断文件类型使用以下枚举
/* File types for `d_type'.  */
enum
{
    DT_UNKNOWN = 0,
# define DT_UNKNOWN     DT_UNKNOWN
    DT_FIFO = 1,
# define DT_FIFO        DT_FIFO
    DT_CHR = 2,
# define DT_CHR         DT_CHR
    DT_DIR = 4,
# define DT_DIR         DT_DIR
    DT_BLK = 6,
# define DT_BLK         DT_BLK
    DT_REG = 8,
# define DT_REG         DT_REG
    DT_LNK = 10,
# define DT_LNK         DT_LNK
    DT_SOCK = 12,
# define DT_SOCK        DT_SOCK
    DT_WHT = 14
# define DT_WHT         DT_WHT
  };


#### int main() {
    //1、打开目录文件
    DIR *dir = opendir("./aa");
    if(dir == NULL) {
        perror("opendir");
        return -1;
    }
    //2、读取目录中的目录项
    while(1)
    {
        struct dirent *info = readdir(dir);
        if(info == NULL) {
            break;
        }
        if(info->d_type == DT_REG)//判断是一个普通文件
        {
            printf("i-node:%lu 文件类型:%hhu 文件名:%s\n",info->d_ino,info->d_type,info->d_name);    
        }
    }

    //3、关闭目录文件
    closedir(dir);
}


## 文件属性


### 在应用开发中，经常要获取文件的属性，例如：文件的类型、大小、权限、设备号、最近修改时间等等，比如网络传输文件时，一般都需要先传递文件的属性，等准备妥善了再开始传输文件的真实内容。因此，熟悉文件属性的细节，并熟练获取这些信息的方式至关重要。


### 获取文件属性的函数接口（stat，fstat，lstat）


#### 


#### - 注意：
1.以上三个函数的功能一样，区别如下：
- stat针对文件名获取其信息。
- fstat针对文件描述符获取其信息。
- lstat可以获取软连接文件本身的属性。
2.这几个函数获取了文件的属性之后，会将这些信息存入一个称为stat的结构体中（与函数同名），该结构体的细节如下：


#### struct stat
{
     dev_t     st_dev;    // 本文件所在的设备的设备号，适用于非设备文件
     ino_t     st_ino;    // i节点号，相当于身份证号码
     mode_t    st_mode;   // 文件类型 + 文件权限
     nlink_t   st_nlink;  // 文件的硬链接总数
     uid_t     st_uid;    // 文件所有者ID
     gid_t     st_gid;    // 文件所在组ID
     dev_t     st_rdev;   // 本文件的设备号，适用于特殊设备文件   
     off_t     st_size;   // 文件大小
     blksize_t st_blksize;   
     blkcnt_t  st_blocks;   
 
     // 文件时间戳
     struct timespec st_atim;  // 最近访问时间，比如打开看一下文件的时间
     struct timespec st_mtim;  // 最近修改时间，比如打开并改一下的时间
     struct timespec st_ctim;  // 最近状态改变时间，比如修改了文件的权限的时间
 };
 
// 其中，时间戳结构体的细节是：
struct timespec
{
     long    tv_sec;   /* 秒 */
     long    tv_nsec;  /* 纳秒 */
};


### 文件大小


#### struct stat st;
stat("./data.txt",&st);

printf("文件大小:%d\n",st.st_size);


## 时间操作


### time作用：取得目前的时间，也就是从公元 1970 年 1 月 1 日的 UTC 时间从 0 时 0 分 0 秒算起到现在所经过的秒数。



#### #include <time.h>
time_t time(time_t *tloc);


#### 作用：取得目前的时间，也就是从公元 1970 年 1 月 1 日的 UTC 时间从 0 时 0 分 0 秒算起到现在所经过的秒数。
参数：
tloc :  如果 tloc 并非空指针的话, 此函数也会将返回值存到 t 指针所指的内存.
返回值：
成功则返回秒数
失败则返回((time_t)-1)值, 错误原因存于 errno 中.


#### #include<stdio.h>
#include <time.h>

int main()
{
    time_t tloc;
    
    time_t ret = time(&tloc);
    
    printf("ret:%ld tloc:%ld\n",ret,tloc);
    //ret:1644845242 tloc:1644845242

    return 0;
}


### ctime：作用：将时间和日期以字符串格式表示，一般配合time()函数使用


#### #include <time.h>
char *ctime(const time_t *timep);
char *ctime_r(const time_t *timep, char *buf);


#### 参数：
timep：传递time()函数的返回值
buf:   将转换后的格式存储到这里
返回值：
返回一字符串表示目前当地的时间日期.


#### #include<stdio.h>
#include <time.h>

int main()
{
    char timebuf[1024]={0};

    time_t ret = time(NULL);
    //char *curTime = ctime(&ret);
    char *curTime = ctime_r(&ret,timebuf);
    
    printf("curTime:%s \n",curTime);//curTime:Tue May 11 05:34:47 2021
    printf("timebuf:%s \n",timebuf);//timebuf:Tue May 11 05:34:47 2021

    return 0;
}
获取当地时间


### localtime：作用：取得当地目前时间和日期， 此函数返回的时间日期已经转换成当地时区.


#### struct tm *localtime(const time_t *timep);
struct tm *localtime_r(const time_t *timep, struct tm *result);


#### 参数：
timep：time()函数的返回值
result：存储转换之后的结果
返回值：
返回目前的时间，存储在结构tm中


#### #include<stdio.h>
#include <time.h>

int main()
{
    time_t tloc;
    
    time_t ret = time(&tloc);
    struct tm *curDateTime = localtime(&ret);
    
    printf("date:%d:%d:%d\n",(1900+curDateTime->tm_year),
                 (1+curDateTime->tm_mon),
                 curDateTime->tm_mday);
    
    printf("time:%d:%d:%d\n",curDateTime->tm_hour,
                 curDateTime->tm_min,
                 curDateTime->tm_sec);
    
    return 0;
}

