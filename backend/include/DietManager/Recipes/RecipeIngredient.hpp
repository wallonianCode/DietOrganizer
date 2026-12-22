#ifndef RECIPE_INGREDIENT_H
#define RECIPE_INGREDIENT_H

#include "../Ingredients/IngredientId.hpp"
#include "../Ingredients/MeasurementUnit.hpp"

/**
 * Bean: object that exposes its internal data through accessors and 
 *       mutators without providing meaningful behaviour of its own.
 *       Robert C. Martin argues that this approach introduces 
 *       functional programming disguised as OOP: other classes 
 *       manipulate the data while the object itself contributes little 
 *       behavior.
 * In this case, RecipeIngredient is responsible for ensuring that:
 *  - 
 * Henceforth, this is not really a bean.
 */
namespace DietManager::Recipes
{

/**
 * Describes the relationship between a recipe and an ingredient,
 * including the required quantity & unit.
 */
class RecipeIngredient
{
public:
    RecipeIngredient(
        DietManager::Ingredients::IngredientId ingredientId,
        double quantity,
        DietManager::Ingredients::MeasurementUnit unit
    );

		DietManager::Ingredients::IngredientId getIngredientId() const noexcept;
    double getQuantity() const noexcept;
		DietManager::Ingredients::MeasurementUnit getUnit() const noexcept;

private:
		DietManager::Ingredients::IngredientId ingredientId_;
    double quantity_;
    /**
     * the unit as described in a recipe might differ from the 
     * default unit defined in the Ingredient object whose ID is hold.
     */ 
		DietManager::Ingredients::MeasurementUnit unit_;
};

}

#endif
