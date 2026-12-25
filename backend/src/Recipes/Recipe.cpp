#include "DietManager/Recipes/PreparationStep.hpp"
#include "DietManager/Recipes/RecipeIngredient.hpp"
#include <DietManager/Recipes/Recipe.hpp>

namespace DietManager::Recipes
{

Recipe::Recipe(
    RecipeId id, std::string name, std::string description,
    std::vector<DietManager::Recipes::RecipeIngredient> ingredients,
    std::vector<DietManager::Recipes::PreparationStep> preparationSteps)
    : id_(id), name_(std::move(name)), description_(std::move(description)),
      ingredients_(std::move(ingredients)), preparationSteps_(preparationSteps)
{
}

RecipeId Recipe::getId() const noexcept
{
    return id_;
}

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
Recipe::getIngredients() const noexcept
{
    return ingredients_;
}

std::span<const DietManager::Recipes::PreparationStep>
Recipe::getPreparationSteps() const noexcept
{
    return preparationSteps_;
}

const std::string& Recipe::getName() const noexcept
{
    return name_;
}

const std::string& Recipe::getDescription() const noexcept
{
    return description_;
}

void Recipe::setName(std::string name)
{
    this->name_ = name;
}
void Recipe::setDescription(std::string description)
{
    this->description_ = description;
}
void Recipe::setIngredients(std::vector<RecipeIngredient> ingredients)
{
    this->ingredients_ = ingredients;
}
void Recipe::setPreparationSteps(
		std::vector<PreparationStep> preparationSteps)
{
    this->preparationSteps_ = preparationSteps;
}

/**
 * This function should check whether the ingredient already exists.
 * If it does, please combine the quantities.
 */
void Recipe::addIngredient(RecipeIngredient ingredient)
{
	ingredients_.push_back(ingredient);
}

void Recipe::removeIngredient(DietManager::Ingredients::IngredientId id)
{
	std::vector<RecipeIngredient>::iterator itIngredient = 
		std::find_if(ingredients_.begin(), 
								 ingredients_.end(),
								 [id](const RecipeIngredient& ingredient)
								 { return ingredient.getIngredientId() == id; }
								 );

	  if (itIngredient != ingredients_.end())
		{
			ingredients_.erase(itIngredient);
		}
}

} // namespace DietManager::Recipes
