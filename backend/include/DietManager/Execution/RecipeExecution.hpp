#ifndef RECIPE_EXECUTION_H
#define RECIPE_EXECUTION_H

#include <vector>
#include "../Recipes/PreparationStep.hpp"
#include "../Recipes/RecipeId.hpp"
#include "StepExecution.hpp"

namespace DietManager::Execution
{
class RecipeExecution
{
public:
    explicit RecipeExecution(
				const DietManager::Recipes::PreparationStep& step);

    void complete();
    void reset();

    bool isCompleted() const noexcept;


private:
		DietManager::Recipes::RecipeId recipeId_;
    std::vector<StepExecution> stepExecutions_;
};
}

#endif
