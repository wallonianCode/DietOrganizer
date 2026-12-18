#ifndef RECIPE_EXECUTION_H
#define RECIPE_EXECUTION_H

#include "PreparationStep.hpp"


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
    RecipeId recipeId_;
    std::vector<StepExecution> stepExecutions_;
};
};

#endif