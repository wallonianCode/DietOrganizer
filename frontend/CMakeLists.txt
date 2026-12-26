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
]]
set_target_properties(DietManager PROPERTIES
    AUTOMOC ON
    AUTOUIC ON
    AUTORCC ON
)
