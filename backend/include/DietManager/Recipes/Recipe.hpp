#ifndef RECIPE_H
#define RECIPE_H

#include <span>
#include <string>
#include <vector>

#include "../Ingredients/IngredientId.hpp"
#include "PreparationStep.hpp"
#include "RecipeId.hpp"
#include "RecipeIngredient.hpp"

namespace DietManager::Recipes
{
class Recipe
{
  public:
    /**
     * Moving or copying an std::vector might be a cause of exception
     * throwing. Therefore, no "noexcept" keyword is added to this
     * constructor.
     */
    explicit Recipe(
        RecipeId id, std::string name, std::string description,
        std::vector<DietManager::Recipes::RecipeIngredient> ingredients,
				std::vector<DietManager::Recipes::PreparationStep> 
				preparationSteps);

    RecipeId getId() const noexcept;

    /*
     * Alternative to returning a const reference:
     * std::span is an object that can refer to a contiguous sequence of
     * objects with the first element of the sequence is at position zero.
     * This has several advantages:
     *  - the caller cannot modify the elements
     *  - no vector copy is performed
     *  - the caller does not need to know whether the underlying collection
     *    is a vector or another contiguous container.
     */
    std::span<const DietManager::Recipes::RecipeIngredient>
    getIngredients() const noexcept;
    std::span<const DietManager::Recipes::PreparationStep>
    getPreparationSteps() const noexcept;

    const std::string& getName() const noexcept;
    const std::string& getDescription() const noexcept;

    void setName(std::string name);
    void setDescription(std::string description);
    void setIngredients(std::vector<RecipeIngredient> ingredients);
    void setPreparationSteps(std::vector<PreparationStep> preparationSteps);

    /**
     * This function should check whether the ingredient already exists.
     * If it does, please combine the quantities.
     */
    void addIngredient(RecipeIngredient ingredient);
    void removeIngredient(DietManager::Ingredients::IngredientId id);

  private:
    RecipeId id_;
    std::string name_;
    std::string description_;
    std::vector<PreparationStep> preparationSteps_;
    std::vector<RecipeIngredient> ingredients_;
};
} // namespace DietManager::Recipes
#endif
