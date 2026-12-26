cmake_minimum_required(VERSION 3.20)

#[[
	Configure the targets to be compiled according to the C++ 20
	language standard.
	Concretely, CMake will translate this requirement into the 
	appropriate compiler options.
	For gcc, this typically means -std=c++20.
]]
set(CMAKE_CXX_STANDARD 20)

#[[
	Prevents CMake from silently falling back to an older stanard.
	(in case the compiler selected by CMake does not support C++20).
]]
set(CMAKE_CXX_STANDARD_REQUIRED ON)

#[[
	A compiler extension is a language feature or behaviour implemented 
	by a compiler that goes beyond the requirements of the official 
	C++ standard.
	This command tells CMake to request the standard C++ dialect rather 
	than the compiler-specific extended dialect.
	For GCC, the difference is typically:
	Extensions ON: 	-std=gnu++20
	Extensions OFF: -std=c++20
]]
set(CMAKE_CXX_EXTENSIONS OFF)


project(DietManager LANGUAGES CXX)


set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

#[[
 Loads CMake's FetchContent module, which provides the commands 
 for retrieving external dependencies.
]]

include(FetchContent)

# GoogleTest configuration
if(MSVC)
		# Helps avoid runtime-library mismatches.
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
endif()

#[[
	Declares the dependency and specifies where to retrieve it.
]]
FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG v1.18.0
)

#[[
  First configuration: the first time CMake is executed after GoogleTest 
	has been introduced as a dependency. If you remove the build/ folder, 
	you will find yourself in this case.

	On the first configuration:
	CMake downloads the repository into the build directory, typically 
	under "build/_deps/googletest-src/".


]]
FetchContent_MakeAvailable(googletest)

# Enable testing
enable_testing()

# Project components
add_subdirectory(backend)
add_subdirectory(frontend)

# cmake -S . -B build -G Ninja -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
