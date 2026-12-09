cmake_minimum_required(VERSION 3.10)

project(MyWxMacros)

set(CMAKE_CXX_STANDARD 17)

find_package(wxWidgets REQUIRED COMPONENTS core base adv aui xrc)

# Import compile flags, definitions, and include directories discovered via wx-config
include(${wxWidgets_USE_FILE})

find_package(SQLite3 REQUIRED)

include_directories(include)

add_executable(MyWxMacros src/main.cpp src/mainframe.cpp src/database.cpp src/piechart.cpp src/dialogs.cpp src/diarytab.cpp src/foodstab.cpp)

target_link_libraries(MyWxMacros ${wxWidgets_LIBRARIES} SQLite::SQLite3)

# Unit tests with Catch2
find_package(Catch2 3 QUIET)

if(Catch2_FOUND)
    add_executable(unit_tests 
        tests/test_main.cpp 
        tests/test_database.cpp
        tests/test_food_calculations.cpp
        tests/test_meal_calculations.cpp
        src/database.cpp
    )
    target_link_libraries(unit_tests PRIVATE Catch2::Catch2WithMain SQLite::SQLite3)
    
    # Enable CTest integration
    include(CTest)
    include(Catch)
    catch_discover_tests(unit_tests)
    
    message(STATUS "Catch2 found - unit tests enabled")
else()
    message(WARNING "Catch2 not found - unit tests disabled. Install via: conan install . --build=missing")
endif()
