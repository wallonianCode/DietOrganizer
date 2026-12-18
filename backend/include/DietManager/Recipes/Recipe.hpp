#ifndef RECIPE_H 
#define RECIPE_H

#include <vector>
#include <span>
#include <string>


#include "..\Ingredients\Ingredient.hpp"
#include "RecipeId.hpp"


namespace DietManager::Recipe
{
class Recipe
{
public:
    /**
     * Moving or copying an std::vector might be a cause of exception 
     * throwing. Therefore, no "noexcept" keyword is added to this
     * constructor.
    */
    explicit Recipe(RecipeId_ id, 
                    std::string name,
                    std::string description,
                    std::vector<IngredientId> ingredients);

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
    std::span<const IngredientId> getIngredients() const noexcept;

    const std::string& getName() const noexcept;
    const std::string& getDescription() const noexcept;

    void setName(std::string name);
    void setDescription(std::string description);

private:
    RecipeId id_;
    std::string name_;
    std::string description_;
    std::vector<IngredientId> ingredients;
    
};
}
#endif