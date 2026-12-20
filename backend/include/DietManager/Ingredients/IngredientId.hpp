#ifndef INGREDIENT_ID_H
#define INGREDIENT_ID_H

#include <cstdint>
/*
 * A namespace has two purposes:
 * 1. Avoiding name collisions
 *      Other parts of the framework can define their own types without
 *      accidentally conflicting with ours.
 * 2. Logical organisation:
 *      Types belonging to the Ingredient domain are grouped together.
 */
namespace DietManager::Ingredients
{
class IngredientId
{
public:
    /**
     * This class represents an ingredient ID in an unique way.
     * using IngredientID = std::uint64_t;
     * using RecipeID = std::uint64_t;
     * IngredientID = 42;
     * RecipeID = IngredientID; //???
     * -> a class is necessary to avoid this type of confusion
     */
    explicit IngredientId(std::uint64_t value)
        : value_(value)
    {}

    /**
     * noexcept guarantees that the method will not throw.
     * - Expresses guarantees:
     *        If an exception nevertheless escapes the function, 
     *        C++ will call std::terminate(), normally terminating 
     *        the program.
     * - Optimisation: 
     *        The compiler may be able to make certain optimizations 
     *        based on that guarantee.
     * - Move Semantics:
     *        If the move constructor is guaranteed not to throw (noexcept),
     *        the vector can safely use it during reallocation.
     *        Otherwise, depending on the type and operation, it may prefer 
     *        copying to preserve its exception-safety guarantees.
     *        
     */
    std::uint64_t value() const noexcept
    {
        return value_;
    }

    /*
     * Default: the compiler will generate the equality comparison operator.
     *          In this case: the comparison is memberwise
     *                        the comparison is performed in the order of declaration.
     *          Advantage: if we later add another member, this member will 
     *                     be included in the comparison.
     */
    bool operator==(const IngredientId&) const noexcept = default;

private:
    std::uint64_t value_;
};
}
#endif
