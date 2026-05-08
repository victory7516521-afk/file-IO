
cmake_minimum_required(VERSION 3.10)  #指定cmake版本

project(main VERSION 1.0.0 LANGUAGES C) #指定项目名称，版本（可以省略），语言（检测语言编译支持）



set(CMAKE_C_COMPILER "arm-linux-gcc")   # 指定C编译器
set(CMAKE_CXX_COMPILER "arm-linux-g++") # 指定C++编译器


#添加头文件路径   -I./libjpeg-arm/include
include_directories(./libjpeg-arm/include) 

#添加库路径   -L./libjpeg-arm/lib
link_directories(./libjpeg-arm/lib)
#添加可执行文件
add_executable(main  main.c lcddev.c)
#链接库
target_link_libraries(main jpeg)  #-ljpeg -l会自动加上lib 