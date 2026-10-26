cmake_minimum_required(VERSION 3.29)
project(BDPT)

set(CMAKE_CXX_STANDARD 20)
add_executable(BDPT main.cpp
        Ray.cpp
        Ray.h
        Scene.cpp
        Scene.h
        Triangle.h
        Material.h
        Light.h
        Camera.h
        HitRecord.h
        Sphere.h)


find_package(glm CONFIG REQUIRED)
target_link_libraries(BDPT PRIVATE glm::glm)

find_path(STB_INCLUDE_DIRS "stb_image_write.h")
target_include_directories(BDPT PRIVATE ${STB_INCLUDE_DIRS})


find_package(OpenMP REQUIRED)
target_link_libraries(BDPT PRIVATE OpenMP::OpenMP_CXX)
target_link_options(BDPT PRIVATE -fopenmp)
target_link_libraries(BDPT PRIVATE gomp)


