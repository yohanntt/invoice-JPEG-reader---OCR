cmake_minimum_required(VERSION 3.29.3)
project(imgToText)

find_package(OpenCV REQUIRED)

# Manually specify Tesseract and Leptonica include directories and libraries
include_directories(/opt/homebrew/Cellar/tesseract/5.3.4_1/include)
include_directories(/opt/homebrew/Cellar/leptonica/1.84.1/include)

# Add directories where the linker should look for libraries
link_directories(/opt/homebrew/Cellar/tesseract/5.3.4_1/lib)
link_directories(/opt/homebrew/Cellar/leptonica/1.84.1/lib)

add_executable(imgToText main.cpp)

# Link the libraries
target_link_libraries(imgToText tesseract leptonica curl ${OpenCV_LIBS})
