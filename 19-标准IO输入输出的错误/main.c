#include <stdio.h>


int main(void)
{   FILE* file=fopen("./test.txt","r");
    FILE* file1=fopen("./test1.txt","a+");
    char buffer[10]={0};
    //fread(buffer,1,10,stdin);  //stdin 标准输入

    //fwrite(buffer,1,10,stdout);//stdout 标准输出
    int a,b,c;
    //xscanf 是拿缓存区中的各种类型数据输出
    //xprintf 是拿各种类型数据输入到缓存区
    fscanf(file,"%s%d%d%d",buffer,&a,&b,&c);//把文件file里面的数据写入到各种类型中，并且文件file的光标移动到了最后
    printf("%s-%d-%d-%d\n",buffer,a,b,c);

    fprintf(file1,"%s-%d-%d-%d",buffer,a,b,c);//把各种类型数据写入到文件
    char buf[20]={0};//buf里面存的是：--world1002030
    sprintf(buf,"--%s%d%d%d\n",buffer,a,b,c);//写入到字符数组中，把buffer里面的数据存入到buf里面
    fwrite(buf,1,20,stdout);
    printf("%s",buf);//两个输出
    
    char ff[20]={0};
    sscanf(buf,"%s",ff);//把buf里面的数据输出到ff里面
    printf("%s\n",ff);

    char nuff[20]={0};
    rewind(file);//重置指针，将光标移动到文件的头部。
    fgets(nuff,20,file);//如果在file没有读到20个字符，但是遇到换行符，就直接结束，并且换行符会一起被读入到nuff中；
    printf("%s",nuff);

    fclose(file);
    fclose(file1);
}