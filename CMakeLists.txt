cmake_minimum_required(VERSION 3.29)
project(MCRT)

set(CMAKE_CXX_STANDARD 20)
add_executable(MCRT main.cpp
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
target_link_libraries(MCRT PRIVATE glm::glm)

find_path(STB_INCLUDE_DIRS "stb_image_write.h")
target_include_directories(MCRT PRIVATE ${STB_INCLUDE_DIRS})



if(APPLE AND NOT DEFINED OpenMP_ROOT)
    set(OpenMP_ROOT "/opt/homebrew/opt/libomp")
endif()

find_package(OpenMP REQUIRED COMPONENTS CXX)
target_link_libraries(MCRT PRIVATE OpenMP::OpenMP_CXX)


