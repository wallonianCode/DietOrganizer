#include <DietManager/Recipes/Recipe.hpp>
#include <DietManager/Recipes/RecipeRepository.hpp>
#include <functional>
#include <optional>
#include <utility>
#include <algorithm>
#include <stdexcept>

namespace Recipes = DietManager::Recipes;

Recipes::RecipeRepository::RecipeRepository(std::vector<Recipe> recipes)
    : recipes_(std::move(recipes))
{
}


/*
 * At the object level, during move construction:
 * - The new Recipe object is constructed in the memory allocated
 *   by the vector.
 * - Its members are initialized from the corresponding members of
 *   the source object, using their respective copy or move
 *   constructors.
 * -> an object in the vector might own memory outside of the vector.
 *    In the case the members are move-constructed, 
 *   	the Recipe object and its member subobjects are constructed 
 *   	in the vector's storage, while their dynamically allocated 
 *   	resources may reside elsewhere.
 *    */
void Recipes::RecipeRepository::addRecipe(Recipe recipe)
{
    auto it = std::find_if(
        recipes_.begin(),
        recipes_.end(),
        [&recipe](const Recipe& existingRecipe)
        {
            return existingRecipe.getId() == recipe.getId();
        }
    );
		/*
		 * The presence of duplicated IDs violates a class invariant:
		 * that an ID is unique. This could cause all sorts of problems:
		 * - the wrong recipe being later returned or removed, etc.
		 * Therefore, throwing an exception in this case is fully justified.
		 */
    if (it != recipes_.end())
    {
        throw std::invalid_argument(
            "A recipe with this ID already exists."
        );
    }

    recipes_.push_back(std::move(recipe));
}


bool Recipes::RecipeRepository::removeRecipe(RecipeId recipeId)
{
    std::vector<Recipes::Recipe>::iterator itRecipeFound;
    itRecipeFound = std::find_if(recipes_.begin(),
                                 recipes_.end(),
                                 [recipeId](const Recipe& recipe)
                                 { return recipe.getId() == recipeId; });
    if (itRecipeFound != recipes_.end())
    {
        recipes_.erase(itRecipeFound);
				return true;
    }
		return false;
}

/*
 * Keeping the keyword "noexcept" in the definition of the function
 * (instead of merely specifying it in the header).
 * The general rule is that the declaration and definition must have
 * matching exception specifications.
 * noexcept is part of the function's type in
 * modern C++.
 * It is therefore not merely documentation or an optional annotation.
 *
 * Trying to get a recipe and not finding it does not justify the 
 * throwing of an exception. Exceptions should be reserved for 
 * truly exceptional cases.
 */
std::optional<std::reference_wrapper<const Recipes::Recipe>>
Recipes::RecipeRepository::getRecipe(RecipeId recipeId) const noexcept
{
    std::vector<Recipes::Recipe>::const_iterator itRecipeFound;
    itRecipeFound = std::find_if(recipes_.begin(),
                                 recipes_.end(),
                                 [recipeId](const Recipe& recipe)
                                 { return recipe.getId() == recipeId; });
    if (itRecipeFound != recipes_.end())
    {
			return std::cref(*itRecipeFound);
    }
		/*
		 * Cases where an ID does not correspond to anything in storage:
		 * 	- A user searches for a recipe that has been deleted.
		 *  - A saved weekly plan refers to a recipe that no longer exists.
     *  - A GUI component attempts to display a recipe that has since 
		 *  	been removed.
		 *  - An ID is retrieved from an external data source that contains 		 *		outdated information.
		 */
		return std::nullopt;
}


std::span<const Recipes::Recipe>
Recipes::RecipeRepository::getAllRecipes() const noexcept
{
	return std::span(recipes_);
}
