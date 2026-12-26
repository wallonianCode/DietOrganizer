#ifndef RECIPE_REPOSITORY_H
#define RECIPE_REPOSITORY_H

#include <functional>
#include <span>
#include <vector>
#include <optional>
#include <functional> //std::reference_wrapper & std::cref

#include <DietManager/Recipes/Recipe.hpp>

namespace DietManager::Recipes
{
class RecipeRepository
{
  public:
    explicit RecipeRepository(std::vector<Recipe> recipes);

    void addRecipe(Recipe recipe);
		/*
		 * The 'nodiscard' attribute tells the compiler to warn when 
		 * the caller ignores the result.
		 */
    [[nodiscard]] bool removeRecipe(RecipeId recipeId);
		/*
		 * std::optional<T>: is an object that either contains a 
		 * value of type T, or nothing.
		 * Using an std::optional<T> as a return type for a method 
		 * helps stating explicitly that a particular function might 
		 * not return anything. If the caller tries to dereference 
		 * an empty std::optional object (which means, without having 
		 * made use of the method 'has_value()' as a guard condition), 
		 * a specific exception will be trown.
		 *
		 * std::reference_wrapper<T> is a C++ utility that allows to store 
		 * and pass references as object.
		 * Ordinary references have limitations:
		 * - They must be initialized when declared.
		 * - They cannot subsequently be made to refer to another object.a
		 * - They cannot be null.
		 * - They cannot be stored directly as elements in std containers.
		 *   (std::vector<Recipe&> is invalid).
		 * With a reference_wrapper, no object is copied. The object is 
		 * simply referred to. 
		 *  - There is a wrapper conversion to ref:
		 *  		Recipe& originalRecipe = recipeReference;
		 *  - A std::reference_wrapper must always refer to an existing 
		 *    object to be constructed.
		 *
		 * This C++ utility allows us to avoid entirely the usage of 
		 * nullable pointers whose risks while being passed down are 
		 * non-negligible.
		 */
		std::optional<std::reference_wrapper<const Recipe>> 
			getRecipe(RecipeId recipeId) const noexcept;
    std::span<const Recipe> getAllRecipes() const noexcept;

  private:
    std::vector<Recipe> recipes_;
};
}

#endif
