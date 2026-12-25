#include <DietManager/Recipes/Recipe.hpp>
#include <gtest/gtest.h>

#include <chrono>
#include <string>
#include <vector>

namespace Ingredients = DietManager::Ingredients;
namespace Recipes = DietManager::Recipes;

TEST(RecipeTests, ConstructorInitializesProperties)
{
    // Arrange
    Recipes::RecipeId id{1};
    std::string name{"Tomato Soup"};
    std::string description{"A simple tomato soup."};

    std::vector<Recipes::RecipeIngredient> ingredients{
        {Ingredients::IngredientId{1}, 800.0,
         Ingredients::MeasurementUnit::Gram}
    };

    std::vector<Recipes::PreparationStep> preparationSteps{
        {"Chop the tomatoes.", std::chrono::minutes{5}},
        {"Cook the tomatoes.", std::chrono::minutes{20}}
    };

    // Act
    Recipes::Recipe recipe{
        id, name, description, ingredients, preparationSteps
    };

    // Assert
    EXPECT_EQ(recipe.getId(), id);
    EXPECT_EQ(recipe.getName(), name);
    EXPECT_EQ(recipe.getDescription(), description);

    ASSERT_EQ(recipe.getIngredients().size(), ingredients.size());
    EXPECT_EQ(recipe.getIngredients()[0].getIngredientId(),
              ingredients[0].getIngredientId());

    ASSERT_EQ(recipe.getPreparationSteps().size(),
              preparationSteps.size());
    EXPECT_EQ(recipe.getPreparationSteps()[0].getInstruction(),
              preparationSteps[0].getInstruction());
}


TEST(RecipeTests, SetNameUpdatesName)
{
    // Arrange
    Recipes::Recipe recipe{
        Recipes::RecipeId{1}, "Tomato Soup", "Original description.",
        {}, {}
    };

    std::string newName{"Creamy Tomato Soup"};

    // Act
    recipe.setName(newName);

    // Assert
    EXPECT_EQ(recipe.getName(), newName);
}


TEST(RecipeTests, SetDescriptionUpdatesDescription)
{
    // Arrange
    Recipes::Recipe recipe{
        Recipes::RecipeId{1}, "Tomato Soup", "Original description.",
        {}, {}
    };

    std::string newDescription{"A creamy tomato soup."};

    // Act
    recipe.setDescription(newDescription);

    // Assert
    EXPECT_EQ(recipe.getDescription(), newDescription);
}


TEST(RecipeTests, SetIngredientUpdatesIngredient)
{
    // Arrange
    Recipes::Recipe recipe{
        Recipes::RecipeId{1}, "Tomato Soup", "A simple soup.",
        {}, {}
    };

    std::vector<Recipes::RecipeIngredient> newIngredients{
        {Ingredients::IngredientId{1}, 800.0,
         Ingredients::MeasurementUnit::Gram},
        {Ingredients::IngredientId{2}, 150.0,
         Ingredients::MeasurementUnit::Gram}
    };

    // Act
    recipe.setIngredients(newIngredients);

    // Assert
    ASSERT_EQ(recipe.getIngredients().size(), newIngredients.size());

    EXPECT_EQ(recipe.getIngredients()[0].getIngredientId(),
              newIngredients[0].getIngredientId());
    EXPECT_EQ(recipe.getIngredients()[1].getIngredientId(),
              newIngredients[1].getIngredientId());
}


TEST(RecipeTests, PreparationStepSetterUpdatesPreparationStep)
{
    // Arrange
    Recipes::Recipe recipe{
        Recipes::RecipeId{1}, "Tomato Soup", "A simple soup.",
        {}, {}
    };

    std::vector<Recipes::PreparationStep> newPreparationSteps{
        {"Chop the tomatoes.", std::chrono::minutes{5}},
        {"Cook the tomatoes.", std::chrono::minutes{20}}
    };

    // Act
    recipe.setPreparationSteps(newPreparationSteps);

    // Assert
		/*
		 * Unlike EXPECT_EQ, ASSERT_EQ stops the current test 
		 * immediately if the assertion fails.
		 */
    ASSERT_EQ(recipe.getPreparationSteps().size(),
              newPreparationSteps.size());

    EXPECT_EQ(recipe.getPreparationSteps()[0].getInstruction(),
              newPreparationSteps[0].getInstruction());
    EXPECT_EQ(recipe.getPreparationSteps()[1].getInstruction(),
              newPreparationSteps[1].getInstruction());
}
