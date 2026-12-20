#[[
	Creates our backend library.
	The STATIC keyword means that the compiled implementation will 
	eventually be packaged into a static library.
]]


add_library(DietManagerBackend STATIC)

#[[
	PUBLIC: any target that subsequently links against 
				  DietManagerBackend will also inherit the C++20 
					requirement.
]]
target_compile_features(DietManagerBackend PUBLIC cxx_std_20)

#[[
	Makes the backend/include directory available to the backend itself
	and its consumers.
	Consequently, instead of writing:
		#include "../Ingredients/Ingredient.hpp"
	we can eventually write:
		#include <DietManager/Ingredients/Ingredient.hpp>
	This is considerably cleaner and independant of the location of the 
	including file
]]


target_include_directories(DietManagerBackend
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)
