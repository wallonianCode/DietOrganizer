#include <DietManager/Recipes/RecipeIngredient.hpp>

namespace DietManager::Recipes
{
namespace Ingredient = DietManager::Ingredients;
RecipeIngredient::RecipeIngredient(
    Ingredients::IngredientId ingredientId, double quantity,
    Ingredients::MeasurementUnit unit)
    : ingredientId_(ingredientId), quantity_(quantity), unit_(unit)
{
}

Ingredients::IngredientId
RecipeIngredient::getIngredientId() const noexcept
{
    return ingredientId_;
}

double RecipeIngredient::getQuantity() const noexcept
{
    return quantity_;
}

Ingredients::MeasurementUnit
RecipeIngredient::getUnit() const noexcept
{
    return unit_;
}

} // namespace DietManager::Recipes
