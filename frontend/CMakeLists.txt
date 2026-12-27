# Find Qt dependencies
# REQUIRED means configuration fails if Qt cannot be found.
find_package(Qt6 REQUIRED COMPONENTS Widgets)

# Define application executable
#[[
	The backend has no application executable. It is a library that 
	provides functionality to other parts of the projects.
	The main() function belongs to the application entry point in the 
	frontend.
]]
add_executable(DietManager)

# Application source files
target_sources(DietManager
    PRIVATE
        src/main.cpp
)

# Link dependencies
target_link_libraries(DietManager
    PRIVATE
        DietManagerBackend
        Qt6::Widgets
)

# in order to be able to refer to include files in this way:
# <DietManager/include/X.hpp>
target_include_directories(DietManager
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# C++ standard
target_compile_features(DietManager
    PRIVATE
        cxx_std_20
)

# Qt build tools
#[[
	AUTOMOC: Processes Qt meta-object information, particularly classes 
				   using Q_OBJECT.
	AUTOUIC: Processes Qt Designer .ui files.
	AUTORCC: Processes Qt resource files (.qtc).

	Qt's meta-object system is an additional layer of information and 
	functionality that Qt provides on top of standard C++.
	It allows Qt to inspect certain properties of classes at runtime and 
	provides mechanisms that ordinary C++ does not natively offer in the 
	same form.

	Standard C++ provides classes, inheritance, virtual functions, 
	templates and RTTI.

	However, it does not natively provide Qt's particular mechanisms for:
	- Connecting an event in one object to a function in another object.
		(Signal & Slot mechanism).
	- Inspecting an object's properties by name at runtime.
	- Dynamically invoking certain methods using their names.
	Qt implements these capabilities through its meta-object system.

	The Q_OBJECT macro tells Qt's build system that this class requires 
	additional meta-object information.

	Qt's Meta-Object Compiler (MOC) processes the class declaration and 
	generates additional C++ source code.

	The MOC is a code generator provided by Qt.
	Its purpose is to generate additional C++ code that enables classes 
	to participate in Qt's meta-object system.
]]
set_target_properties(DietManager PROPERTIES
    AUTOMOC ON
    AUTOUIC ON
    AUTORCC ON
)
