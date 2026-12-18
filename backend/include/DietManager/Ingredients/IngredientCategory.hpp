#ifndef INGREDIENT_CATEGORY_H
#define INGREDIENT_CATEGORY_H

namespace DietManager::Ingredients
{

/*
 * Type safety: property of a programming language or program that prevents 
 * values of incompatible types from being used interchangeably in ways 
 * that could lead to errors.
 * -> A value should not only have a representation, but also a clearly 
 *    defined meaning.
 */
enum class IngredientCategory
{
    Vegetable,
    Fruit,
    Meat,
    FishAndSeafood,
    Dairy,
    CerealsAndGrains,
    Legumes,
    HerbsAndSpices,
    OilsAndFats,
    Other
};

}

#endif