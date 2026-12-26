cmake_minimum_required(VERSION 3.16)
project(masna_alhayat LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release)
endif()
add_compile_options(-Wall -Wextra)

# raylib الجاهزة التي ينزّلها scripts/setup.sh
set(RAYLIB_DIR "${CMAKE_SOURCE_DIR}/.deps/raylib")
if(NOT EXISTS "${RAYLIB_DIR}/lib/libraylib.a")
  message(FATAL_ERROR "raylib غير موجودة. شغّل: ./scripts/setup.sh")
endif()
add_library(raylib STATIC IMPORTED)
set_target_properties(raylib PROPERTIES
  IMPORTED_LOCATION "${RAYLIB_DIR}/lib/libraylib.a"
  INTERFACE_INCLUDE_DIRECTORIES "${RAYLIB_DIR}/include")
include_directories(SYSTEM third_party)
find_package(Threads REQUIRED)
# نقبل libX11.so.6 مباشرة حتى لا نحتاج حزمة libx11-dev
find_library(X11_LIB NAMES X11 libX11.so.6 REQUIRED)
target_link_libraries(raylib INTERFACE "${X11_LIB}" m Threads::Threads ${CMAKE_DL_LIBS})

file(GLOB SOURCES CONFIGURE_DEPENDS "${CMAKE_SOURCE_DIR}/src/*.cpp")
add_executable(masna-alhayat ${SOURCES})
target_link_libraries(masna-alhayat PRIVATE raylib)

# أداة صغيرة تطبع نتيجة التشكيل، يستخدمها tests/test_arabic.py للمقارنة مع fribidi
add_executable(shape-dump tests/shape_dump.cpp src/ArabicShaper.cpp)
target_include_directories(shape-dump PRIVATE src)
