cmake_minimum_required(VERSION 3.20)

project(cpu_renderer VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(SDL3 CONFIG REQUIRED)

add_executable(cpu_renderer
    src/main.cpp
)

target_link_libraries(cpu_renderer PRIVATE SDL3::SDL3)

# ADD this line to include project root as directory and include headers
# Ctrl + Shift + P -> CMake: Delete Cache and Reconfigure
target_include_directories(${PROJECT_NAME}
    PRIVATE
        ${CMAKE_SOURCE_DIR}
)

if(MSVC)
	target_compile_options(cpu_renderer PRIVATE /W4)
else()
	target_compile_options(cpu_renderer PRIVATE -Wall -Wextra -Wpedantic)
endif()

# Copies SDL3.dll to output directory on Windows
if(WIN32)
	add_custom_command(TARGET cpu_renderer POST_BUILD
		COMMAND ${CMAKE_COMMAND} -E copy_if_different
		$<TARGET_FILE:SDL3::SDL3>
		$<TARGET_FILE_DIR:cpu_renderer>
		VERBATIM
	)
endif()