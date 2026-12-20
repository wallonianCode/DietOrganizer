#ifndef RECIPE_ID_H
#define RECIPE_ID_H

#include <cstdint>

namespace DietManager::Recipes
{
class RecipeId {
public:
    /**
     * C++ converts integers automatically into RecipeId data whenever 
     * such a conversion is permitted by the context.
     * This is a potential source of bugs:
     *   RecipeId recipeId(42)
     *   printIngredient(recipeId.value())
     * -> we would like to prevent accidental interchange of identifiers.
     *      
     */
    explicit RecipeId (std::uint64_t value) noexcept : 
        value_(value) {}


    std::uint64_t value() const noexcept {
        return value_;
    }

    /*
     * Passing an rvalue to a const ref: in this case the funciton 
     * will create a temporary object and bind the ref to it.
     * Therefore in this case, passing an lvalue is slightly more efficient.
     * 
     * An rvalue-reference operator (also called "rvalue reference declarator")
     * cannot bind to an lvalue.
     */
    bool operator==(const RecipeId&) const noexcept = default;
private:
    std::uint64_t value_;
};
}
#endif
