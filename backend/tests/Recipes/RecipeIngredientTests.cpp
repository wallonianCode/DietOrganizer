#include <DietManager/Recipes/RecipeIngredient.hpp>
#include <gtest/gtest.h>

namespace Ingredients = DietManager::Ingredients;

TEST(RecipeIngredientTests, ConstructorInitializesProperties)
{
    // Arrange
    Ingredients::IngredientId id{1};
    double quantity{800.0};
    Ingredients::MeasurementUnit unit{Ingredients::MeasurementUnit::Gram};

    // Act
		DietManager::Recipes::RecipeIngredient recipeIngredient{id, quantity, unit};

    // Assert
    EXPECT_EQ(recipeIngredient.getIngredientId(), id);
    EXPECT_DOUBLE_EQ(recipeIngredient.getQuantity(), quantity);
    EXPECT_EQ(recipeIngredient.getUnit(), unit);
}
