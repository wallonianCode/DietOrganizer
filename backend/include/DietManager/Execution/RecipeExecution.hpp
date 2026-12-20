#ifndef RECIPE_EXECUTION_H
#define RECIPE_EXECUTION_H

#include "../Recipes/PreparationStep.hpp"
#include "../Recipes/RecipeId.hpp"
#include "StepExecution.hpp"

namespace DietManager::Recipes
{
class RecipeExecution
{
public:
    explicit RecipeExecution(const PreparationStep& step);

    void complete();
    void reset();

    bool isCompleted() const noexcept;


private:
		Recipe::RecipeId recipeId_;
    std::vector<StepExecution> stepExecutions_;
};
}

#endif
