#include <DietManager/Recipes/PreparationStep.hpp>
#include <gtest/gtest.h>


namespace Recipes = DietManager::Recipes;

TEST(PreparationStepTests, ConstructorInitializesProperties)
{
    // Arrange
    std::string instruction{"Chop the tomatoes."};
    std::chrono::minutes duration{5};

    // Act
    Recipes::PreparationStep step{instruction, duration};

    // Assert
    EXPECT_EQ(step.getInstruction(), instruction);
    EXPECT_EQ(step.getEstimatedDuration(), duration);
}
