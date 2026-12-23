#include <DietManager/Recipes/PreparationStep.hpp>

#include <ostream>
#include <utility>

namespace DietManager::Recipes
{

PreparationStep::PreparationStep(std::string instruction,
                                 std::chrono::minutes estimatedDuration)
    : instruction_(std::move(instruction)),
      estimatedDuration_(estimatedDuration)
{
}

const std::string& PreparationStep::getInstruction() const noexcept
{
    return instruction_;
}

std::chrono::minutes PreparationStep::getEstimatedDuration() const noexcept
{
    return estimatedDuration_;
}

std::ostream& operator<<(std::ostream& os, const PreparationStep& step)
{
    os << step.getInstruction()
       << " (Estimated duration: " << step.getEstimatedDuration().count()
       << " minutes)";

    return os;
}

} // namespace DietManager::Recipes
