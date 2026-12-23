#include <DietManager/Ingredients/Ingredient.hpp>
#include <utility> //std::move()

namespace DietManager::Ingredients
{
/**
 * The std::move() command does not switch pointers, transfer
 * memory or move anything.
 * std::move simply convert its argument into an rvalue.
 * Conceptually, its implementation is approximately:
 * template<typename T>
         constexpr std::remove_reference_t<T>&& move(T&& arg) noexcept
         {
 return static_cast<std::remove_reference_t<T>&&>(arg);
         }
         This allows the compiler to select operations that are designed
         to work with temporary objects whose resources can be reused.
         In our case (name_(std::move(name))), a rvalue reference
         expression is produced by std::move referring to the original
         object. The compiler seeks an appropriate
         constructor for std::string, and finds the move constructor.
         The move constructor then constructs name_.
 */
Ingredient::Ingredient(IngredientId id, std::string name, IngredientCategory category,
                       MeasurementUnit defaultUnit)
    : id_(id), name_(std::move(name)), category_(category), defaultUnit_(defaultUnit)
{
}

IngredientId Ingredient::getId() const noexcept
{
    return id_;
}

const std::string& Ingredient::getName() const noexcept
{
    return name_;
}

IngredientCategory Ingredient::getCategory() const noexcept
{
    return category_;
}

MeasurementUnit Ingredient::getDefaultUnit() const noexcept
{
    return defaultUnit_;
}

/**
 * Setting simply writes the attribute again.
 * In this case, since it is a simple copy, a reference makes more sense.
 */
void Ingredient::setName(const std::string& name)
{
    /*
     * The this pointer in this case is justified by the similarity
     * between the member name and the argument of the setter.
     */
    this->name_ = name;
}

void Ingredient::setCategory(IngredientCategory category) noexcept
{
    this->category_ = category;
}

void Ingredient::setDefaultUnit(MeasurementUnit defaultUnit) noexcept
{
    this->defaultUnit_ = defaultUnit;
}

} // namespace DietManager::Ingredients
