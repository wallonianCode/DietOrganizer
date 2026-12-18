#ifndef INGREDIENT_H
#define INGREDIENT_H


#include <string>

#include "IngredientId.hpp"
#include "IngredientCategory.hpp"
#include "MeasurementUnit.hpp"

namespace DietManager::Ingredients
{

class Ingredient
{
public:
    /**
     * Parameters given by value: make sense from the constructor's side.
     * Construction constructs the attributes from scratch.
     * In this case, a const ref makes no sense because a copy will still be 
     * made during member initialization.
     * Pass-by-value:
     *  - If parameter is an L-Value: the parameter simply is copy-constructed inside the 
     *                                parameter's container.
     *                               (1 copy + 1 move ---- name_(std::move(name)))
     *   -> constructor constructs a new std::string from argument, because initial object 
     *      has to be preserved.
     *   -> move constructor is called.
     *  - If parameter is an rvalue: the parameter is move-constructed.
     *  - If parameter is a litteral: an appropriate temporary object is created, 
     *                                that gets afterwards move-constructed.
     * Pass by ref:
     *  - lvalue: 1 copy
     *  - rvalue: 1 copy, no move because the object's container has to be 
     *            preserved.
     * If you 
     */
    Ingredient(
        IngredientId id,
        std::string name,
        IngredientCategory category,
        MeasurementUnit defaultUnit
    );

    IngredientId getId() const;
    const std::string& getName() const;
    IngredientCategory getCategory() const;
    MeasurementUnit getDefaultUnit() const;

    /**
     * Setting simply writes the attribute again.
     * In this case, since it is a simple copy, a reference makes more sense.
     */
    void setName(const std::string& name);

private:

    IngredientId id_;
    /**
     * An ingredient name should be modifiable, for example to leave the possibility 
     * of correcting a spelling mistake.
     */
    std::string name_;
    IngredientCategory category_; // vegetable, meat etc
    MeasurementUnit defaultUnit_; // preferred or default unit of measurement
};

}

#endif