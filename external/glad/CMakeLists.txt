cmake_minimum_required(VERSION 4.1)

project(glad
	VERSION 1.0.0
	DESCRIPTION "OpenGL bindings"
	LANGUAGES C)

add_library(glad STATIC)

target_sources(glad PRIVATE src/gl.c)

target_include_directories(glad PRIVATE include)
