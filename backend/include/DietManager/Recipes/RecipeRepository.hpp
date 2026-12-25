#ifndef RECIPE_REPOSITORY_H
#define RECIPE_REPOSITORY_H

#include <vector>
#include <DietManager/Recipes/Recipe.hpp>

namespace Recipes = DietManager::Recipes;

class RecipeRepository
{
  public:
		void addRecipe(const Recipes::Recipe& recipe);
		void removeRecipe(const Recipes::RecipeId& recipeId);
	private:
		std::vector<Recipes::Recipe> recipes_;
};

#endif
