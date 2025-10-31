cmake_minimum_required(VERSION 4.1)

project(mario
	VERSION 1.0.0
	DESCRIPTION "Mario platformer game."
	LANGUAGES CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenGL REQUIRED)

add_subdirectory(
	external/glad
	external/glfw)

add_executable(mario)

target_sources(mario PRIVATE
	src/main.cpp)

target_sources(mario PRIVATE
FILE_SET utils TYPE CXX_MODULES
FILES
	src/utils/logger.cpp)

target_sources(mario PRIVATE
FILE_SET opengl TYPE CXX_MODULES
FILES
	src/opengl/shader.cpp
	src/opengl/program.cpp)

target_sources(mario PRIVATE
FILE_SET application TYPE CXX_MODULES
FILES
	src/application/window.cpp)

target_include_directories(mario PRIVATE
	${OPENGL_INCLUDE_DIRS}
	external/glad/include
	external/glfw/include)

target_link_libraries(mario PRIVATE
	${OPENGL_LIBRARIES}
	glad
	glfw)


target_compile_definitions(mario
	PRIVATE GLFW_INCLUDE_NONE)

