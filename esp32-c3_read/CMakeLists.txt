# The following five lines of boilerplate have to be in your project's
# CMakeLists in this exact order for cmake to work correctly
cmake_minimum_required(VERSION 3.22)
add_compile_options(-Wno-error=missing-field-initializers)
set(EXTRA_COMPONENT_DIRS"{CMAKE_CURRENT_LIST_DIR}/../my_library/twai")
include($ENV{IDF_PATH}/tools/cmake/project.cmake)
project(esp32-c3_read)
set(CMAKE_C_USE_RESPONSE_FILE_FOR_INCLUDES 1)
set(CMAKE_CXX_USE_RESPONSE_FILE_FOR_INCLUDES 1)
set(CMAKE_NINJA_FORCE_RESPONSE_FILE 1 CACHE INTERNAL "")
