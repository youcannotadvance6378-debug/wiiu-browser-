cmake_minimum_required(VERSION 3.16)
project(navegador_prototipo C)
set(CMAKE_C_STANDARD 11)

find_package(SDL2 REQUIRED)
add_executable(navegador_prototipo main.c)

if(TARGET SDL2::SDL2-static)
  target_link_libraries(navegador_prototipo SDL2::SDL2-static)
else()
  target_link_libraries(navegador_prototipo SDL2::SDL2)
endif()

if(COMMAND wut_create_rpx)
  wut_create_rpx(navegador_prototipo)
  wut_create_wuhb(navegador_prototipo
    NAME "Navegador Wii U (prototipo)"
    SHORTNAME "Prototipo"
    AUTHOR "Proyecto wiiu-browser")
endif()
