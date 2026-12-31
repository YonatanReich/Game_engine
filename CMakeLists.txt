cmake_minimum_required(VERSION 3.10)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

project (GameEngine)

set(PROJECT_SOURCE_FILES
source/main.cpp
source/Game.h
source/Game.cpp
source/TestObject.h
source/TestObject.cpp
source/Player.h
source/Player.cpp
)

# Add the application
include_directories(source)
add_executable(${PROJECT_NAME} ${PROJECT_SOURCE_FILES})

add_subdirectory(Engine "${CMAKE_CURRENT_BINARY_DIR}/engine_build")
include_directories(Engine/source)
# Link engine lib
include_directories(Engine/thirdparty/stb_image)
include_directories(engine/thirdparty/json)
target_link_libraries(${PROJECT_NAME}
Engine
)

