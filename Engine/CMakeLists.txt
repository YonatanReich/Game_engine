cmake_minimum_required(VERSION 3.10)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

project(Engine)
set(ASSETS_DIR "${CMAKE_SOURCE_DIR}/assets")

configure_file(
	${PROJECT_SOURCE_DIR}/config.h.in
	${PROJECT_BINARY_DIR}/config.h
)

set(PROJECT_SOURCE_FILES
	source/Engine.h
	source/Engine.cpp
	source/Application.h
	source/Application.cpp
	source/Common.h
	source/input/InputManager.h
	source/input/InputManager.cpp
	source/graphics/ShaderProgram.h
	source/graphics/ShaderProgram.cpp
	source/graphics/GraphicsAPI.h
	source/graphics/GraphicsAPI.cpp
	source/graphics/Texture.h
	source/graphics/Texture.cpp
	source/render/Material.h
	source/render/Material.cpp
	source/render/Mesh.h
	source/render/Mesh.cpp
	source/render/RenderQueue.h
	source/render/RenderQueue.cpp
	source/Scene/GameObject.h
	source/Scene/GameObject.cpp
	source/Scene/Scene.h
	source/Scene/Scene.cpp
	source/Scene/Component.h
	source/Scene/Component.cpp
	source/Scene/components/MeshComponent.h
	source/Scene/components/MeshComponent.cpp
	source/Scene/components/CameraComponent.h
	source/Scene/components/CameraComponent.cpp
	source/Scene/components/PlayerControllerComponent.h
	source/Scene/components/PlayerControllerComponent.cpp
	source/Scene/components/LightComponent.cpp
	source/Scene/components/AnimationComponent.h
	source/Scene/components/AnimationComponent.cpp
	source/io/FileSystem.h
	source/io/FileSystem.cpp
	
)

include_directories(source)
add_library(${PROJECT_NAME} ${PROJECT_SOURCE_FILES})

# Add GLFW library
set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
add_subdirectory(thirdparty/glfw-3.4 "${CMAKE_CURRENT_BINARY_DIR}/glfw_build")
include_directories(thirdparty/glfw-3.4/include)

# Add Glew library
set(BUILD_UTILS OFF CACHE BOOL "utilities" FORCE)
add_subdirectory(thirdparty/glew/build/cmake "${CMAKE_CURRENT_BINARY_DIR}/glew_build" EXCLUDE_FROM_ALL)
include_directories(thirdparty/glew/include)
set_property(TARGET glew_s PROPERTY FOLDER GLEW)
set_property(TARGET glew PROPERTY FOLDER GLEW)


#ADD std_Image
include_directories(thirdparty/stb_image)

#include Json lib
include_directories(thirdparty/json)
include_directories(thirdparty/cgltf)

# PUBLIC so the game target sees glew/glm headers via eng.h
target_include_directories(${PROJECT_NAME} PUBLIC
	${CMAKE_CURRENT_SOURCE_DIR}/thirdparty/glew/include
	${CMAKE_CURRENT_SOURCE_DIR}/thirdparty/glm
	${CMAKE_CURRENT_SOURCE_DIR}/thirdparty/json
)

target_include_directories(${PROJECT_NAME} PRIVATE ${PROJECT_BINARY_DIR})

# Link all thirdparty libraries
target_link_libraries(${PROJECT_NAME} 
    glfw 
    glew_s
)
# glew_s is the static build; without this, linker looks for __imp_ DLL symbols
target_compile_definitions(${PROJECT_NAME} PUBLIC GLEW_STATIC)

add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
COMMAND ${CMAKE_COMMAND} -E copy_directory
${ASSETS_DIR}
${CMAKE_BINARY_DIR}/assets
)

