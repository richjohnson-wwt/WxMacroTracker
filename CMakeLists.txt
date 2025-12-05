cmake_minimum_required(VERSION 3.10)

project(MyWxMacros)

set(CMAKE_CXX_STANDARD 17)

# Use local wxWidgets
set(wxWidgets_ROOT_DIR "${CMAKE_SOURCE_DIR}/wxWidgets-3.3.1")
set(wxWidgets_LIB_DIR "${CMAKE_SOURCE_DIR}/wxWidgets-3.3.1/build/lib")
set(wxWidgets_INCLUDE_DIRS "${CMAKE_SOURCE_DIR}/wxWidgets-3.3.1/include")

find_package(wxWidgets REQUIRED)

include_directories(include)
include_directories(${wxWidgets_INCLUDE_DIRS})

add_executable(MyWxMacros src/main.cpp src/mainframe.cpp src/database.cpp src/piechart.cpp src/dialogs.cpp src/diarytab.cpp src/foodstab.cpp)

target_link_libraries(MyWxMacros ${wxWidgets_LIBRARIES} sqlite3)

# Unit tests
add_executable(tests tests/test_main.cpp src/database.cpp)
target_link_libraries(tests sqlite3)
