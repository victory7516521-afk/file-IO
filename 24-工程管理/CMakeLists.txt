cmake_minimum_required(VERSION 3.10)  #指定cmake版本

#project(lcdfont VERSION 1.0.0 LANGUAGES C CXX) #指定项目名称，版本（可以省略），语言（检测语言编译支持）
project(lcdfont VERSION 1.0.0 LANGUAGES C) #指定项目名称，版本（可以省略），语言（检测语言编译支持）

#添加子目录（模块）
add_subdirectory(lcd) 
add_subdirectory(font) 

#指定头文件的路径
include_directories(./lcd)
include_directories(./font)
#添加可执行文件
add_executable(lcdfont  main.c)

#连接库
target_link_libraries(lcdfont lcd font )