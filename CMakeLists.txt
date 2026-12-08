cmake_minimum_required(VERSION 3.20)
project(AlgoVision LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Adjust this path to your actual SFML 3.0.0 install if different
set(SFML_DIR "C:/SFML-3.0.0/lib/cmake/SFML" CACHE PATH "SFML 3 cmake dir")
find_package(SFML 3.0.0 COMPONENTS Graphics Window System REQUIRED)

add_executable(AlgoVision
    src/main.cpp
    src/App.cpp
    src/HomeScreen.cpp
    src/ModuleScreen.cpp
    src/SettingsScreen.cpp
    src/Sidebar.cpp
    src/Button.cpp
    src/Card.cpp
    src/AssetManager.cpp
    src/SortingAlgorithms.cpp
    src/SortingVisualizer.cpp
    src/AnimationController.cpp
    src/SortingScreen.cpp
    src/SearchAlgorithms.cpp
    src/SearchingScreen.cpp
    src/SearchAnimationController.cpp
        src/DataStructures.cpp
    src/StackQueueScreen.cpp
        src/LinkedListStructures.cpp
    src/LinkedListScreen.cpp
        src/BSTStructures.cpp
    src/BSTScreen.cpp
        src/GraphStructures.cpp
    src/GraphScreen.cpp
        src/SettingsManager.cpp
    src/SettingsScreen.cpp
)
target_include_directories(AlgoVision PRIVATE include)
target_link_libraries(AlgoVision PRIVATE SFML::Graphics SFML::Window SFML::System)

# Copy assets next to the executable so runtime lookups work
add_custom_command(TARGET AlgoVision POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/assets
        $<TARGET_FILE_DIR:AlgoVision>/assets
    COMMENT "Copying assets to build directory"
)

# Windows: avoid console window in release (optional)
if (WIN32)
    set_target_properties(AlgoVision PROPERTIES
        WIN32_EXECUTABLE $<CONFIG:Release>)
endif()