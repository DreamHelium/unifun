cmake_minimum_required(VERSION 4.0)
project(unifun C CXX)

find_package(PkgConfig)
find_package(Gettext)
pkg_search_module(GLIB REQUIRED glib-2.0)
pkg_search_module(GTK REQUIRED libadwaita-1)

add_subdirectory(dhutil)

add_library(unifun SHARED core.c core.h
        shuffle.cpp
        shuffle.h
)
target_link_libraries(unifun PUBLIC ${GLIB_LIBRARIES} dhutil_file dhutil_string)
target_include_directories(unifun PUBLIC ${GLIB_INCLUDE_DIRS})

add_executable(unifun-gui main.c
)
target_link_libraries(unifun-gui PUBLIC unifun ${GTK_LIBRARIES})
target_include_directories(unifun-gui PUBLIC ${GTK_INCLUDE_DIRS})