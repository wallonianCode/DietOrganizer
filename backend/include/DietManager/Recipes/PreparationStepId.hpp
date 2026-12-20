#ifndef PREPARATION_STEP_ID
#define PREPARATION_STEP_ID

#include <cstdint>


namespace DietManager::Recipes
{

class PreparationStepId
{
public:
    explicit PreparationStepId(std::uint64_t value) noexcept
        : value_(value)
    {}

    std::uint64_t value() const noexcept
    {
        return value_;
    }

    bool operator==(const PreparationStepId&) const noexcept = default;

private:
    std::uint64_t value_;
};

}

#endif
