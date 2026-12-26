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
	CMAKE_CXX_STANDARD & target_compile_features() serve slightly 
	different architectural purposes.

	CMAKE_CXX_STANDARD: project-wide configuration
	target_compile_features(): ensures, in the PUBLIC case, that 
													   the requirement is propagated to
														 any target linking against 
														 DietManagerBackend.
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

#[[
### PUBLIC and PRIVATE

With the `PUBLIC` keyword, target properties are propagated to targets 
that depend on the library.

With the `PRIVATE` keyword, they are not propagated.

"Propagated" means "made available to dependent targets".

In the context of `target_sources()`, this means that source files are 
added to the target itself and, in the case of `PUBLIC`, are also 
propagated to its dependent targets.

In concrete terms, this means that the file can be compiled again 
as part of those dependent targets. CMakes makes the source files 
part of the build requirements of dependent targets.

"Being part of the build requirements" means that the source file 
will be compiled again as part of the dependent targets.

The purpose of the PRIVATE keyword is to prevent that from 
happening.

Note: there is a separate optimisation at the linking stage called dead 
code elimination, which can remove unused compiled code under appropriate conditions.


### The meaning of linking an object file

When `main.cpp` is compiled, the compiler processes the header files 
included in its preamble.

If a function is declared in one of these headers, the compiler can check whether the function call is valid.

However, the header only provides the declaration, not necessarily the 
implementation.

The compiler therefore generates a reference to the function and writes 
it into the resulting object file (`main.o`).

At the next stage, called linking, the linker resolves these references 
by finding the corresponding compiled implementations in other object 
files or libraries.

It then combines the necessary compiled code to produce a coherent 
executable.

### What is a target?

A target is a build-system entity representing a component of your 
software, such as a library or executable. It is the central building 
block around which CMake organises compilation, linking and dependencies.
]]


target_sources(DietManagerBackend
    PRIVATE
        # Ingredients
        src/Ingredients/IngredientId.cpp
        src/Ingredients/Ingredient.cpp
        src/Ingredients/MeasurementUnit.cpp
        src/Ingredients/IngredientCategory.cpp

        # CostCalculation
        src/CostCalculation/CostCalculator.cpp

        # Planning
        src/Planning/WeeklyPlan.cpp

        # Recipes
        src/Recipes/PreparationStepId.cpp
        src/Recipes/RecipeIngredient.cpp
        src/Recipes/Recipe.cpp
        src/Recipes/RecipeId.cpp
        src/Recipes/PreparationStep.cpp

        # Suppliers
        src/Suppliers/Suppliers.cpp

        # Execution
        src/Execution/StepExecution.cpp
        src/Execution/RecipeExecution.cpp

        # Shopping
        src/Shopping/ShoppingList.cpp
)


add_executable(DietManagerBackendTests
    tests/Ingredients/IngredientTests.cpp
		tests/Recipes/RecipeIngredientTests.cpp
    tests/Recipes/PreparationStepTests.cpp
    tests/Recipes/RecipeTests.cpp
)


#[[
	In CMake, a target represents a build artifact or 
	a logical build component.
	add_library() creates a library target.
	add_executable() creates an executable target.

	target_link_libraries() declares which libraries a 
	target depends on.
]]
target_link_libraries(DietManagerBackendTests
    PRIVATE
        DietManagerBackend
        GTest::gtest_main
)

#[[
	Loads a CMake module supplied by GoogleTest.
	This provides additional CMake functions, notably:
		gtest_discover_tests()
	The target "GTest::gtest_main" has already been made 
	available by fetch_content() in the top-level CMakeLists file.

]]
include(GoogleTest)

gtest_discover_tests(DietManagerBackendTests)


#[[
	This build process produces two main artifacts:
		-> libDietManagerBackend.a - the static library containing the 
			  												 backend implementation
		-> DietManagerBackendTests - an executable containing the unit 
																 tests, linked against the backend 
																 library and GoogleTest.
]]
