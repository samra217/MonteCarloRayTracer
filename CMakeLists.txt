cmake_minimum_required(VERSION 3.29)
project(untitled)

set(CMAKE_CXX_STANDARD 20)
add_executable(untitled main.cpp
        Ray.cpp
        Ray.h
        Scene.cpp
        Scene.h
        Triangle.h
        Material.h
        Light.h
        Camera.h
        HitRecord.h)


find_package(glm CONFIG REQUIRED)
target_link_libraries(untitled PRIVATE glm::glm)

find_path(STB_INCLUDE_DIRS "stb_image_write.h")
target_include_directories(untitled PRIVATE ${STB_INCLUDE_DIRS})



