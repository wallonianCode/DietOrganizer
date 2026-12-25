#include "DietManager/Ingredients/IngredientCategory.hpp"
#include "DietManager/Ingredients/MeasurementUnit.hpp"
#include <DietManager/Ingredients/Ingredient.hpp>
#include <gtest/gtest.h>

namespace Ingredients = DietManager::Ingredients;

TEST(IngredientTests, ConstructorInitializesProperties)
{
    /**
     * Arrange - Prepare the test environment
     */
    Ingredients::IngredientId id{1};
    std::string name{"Tomato"};
    DietManager::Ingredients::IngredientCategory category{
        Ingredients::IngredientCategory::Vegetable};
    Ingredients::MeasurementUnit unit{Ingredients::MeasurementUnit::Gram};

    // Act - Execute the operation being tested
    Ingredients::Ingredient ingredient(id, name, category, unit);

    // Assert - Verify the result
    EXPECT_EQ(ingredient.getId(), id);
    EXPECT_EQ(ingredient.getName(), name);
    EXPECT_EQ(ingredient.getCategory(), category);
    EXPECT_EQ(ingredient.getDefaultUnit(), unit);
}

TEST(IngredientTests, SetNameUpdatesName)
{
    // Arrange
    Ingredients::IngredientId id{1};
    std::string name{"Tomato"};
    DietManager::Ingredients::IngredientCategory category{
        Ingredients::IngredientCategory::Vegetable};
    Ingredients::MeasurementUnit unit{Ingredients::MeasurementUnit::Gram};

    std::string newName{"Cherry Tomato"};
    Ingredients::Ingredient ingredient(id, name, category, unit);

    // Act
    ingredient.setName(newName);

    // Assert
    EXPECT_EQ(ingredient.getName(), newName);
}

TEST(IngredientTests, SetCategoryUpdatesCategory)
{
    // Arrange
    Ingredients::IngredientId id{1};
    std::string name{"Tomato"};
    DietManager::Ingredients::IngredientCategory category{
        Ingredients::IngredientCategory::Vegetable};
    Ingredients::MeasurementUnit unit{Ingredients::MeasurementUnit::Gram};

    Ingredients::Ingredient ingredient(id, name, category, unit);

    Ingredients::IngredientCategory newCategory{
        Ingredients::IngredientCategory::FishAndSeafood};

    // Act
    ingredient.setCategory(newCategory);

    // Assert
    EXPECT_EQ(ingredient.getCategory(), newCategory);
}

TEST(IngredientTests, SetDefaultUnitUpdatesUnit)
{
    // Arrange
    Ingredients::IngredientId id{1};
    std::string name{"Tomato"};
    DietManager::Ingredients::IngredientCategory category{
        Ingredients::IngredientCategory::Vegetable};
    Ingredients::MeasurementUnit unit{Ingredients::MeasurementUnit::Gram};

    Ingredients::Ingredient ingredient(id, name, category, unit);

    Ingredients::MeasurementUnit newUnit{
        Ingredients::MeasurementUnit::Millilitre};
    // Act
    ingredient.setDefaultUnit(newUnit);

    // Assert
    EXPECT_EQ(ingredient.getDefaultUnit(), newUnit);
}
