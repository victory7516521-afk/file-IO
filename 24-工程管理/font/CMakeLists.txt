cmake_minimum_required(VERSION 3.10)  #指定cmake版本

#project(lcdfont VERSION 1.0.0 LANGUAGES C CXX) #指定项目名称，版本（可以省略），语言（检测语言编译支持）
project(lcdfont VERSION 1.0.0 LANGUAGES C) #指定项目名称，版本（可以省略），语言（检测语言编译支持）


add_library(font font.c truetype.c)

target_link_libraries(font m)