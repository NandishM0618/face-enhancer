cmake_minimum_required(VERSION 3.10)
project(face_enhancer)

set(CMAKE_CXX_STANDARD 17)

# Find OpenCV
find_package(OpenCV REQUIRED)

# Add executable
add_executable(main main.cpp)

# Link OpenCV
target_link_libraries(main ${OpenCV_LIBS})
