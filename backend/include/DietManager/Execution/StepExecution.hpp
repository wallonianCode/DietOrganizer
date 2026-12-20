#ifndef STEP_EXECUTION_H
#define STEP_EXECUTION_H

#include "../Recipes/PreparationStepId.hpp"

namespace DietManager::Execution
{
class StepExecution
{
public:
    explicit StepExecution(
				DietManager::Recipes::PreparationStepId stepId);

    void complete() noexcept;
    void reset() noexcept;

    bool isCompleted() const noexcept;

private:
    /**
     * Hold an ID instead of a reference. A preparation step 
     * should be allowed to go out of scope while the accompanying 
     * StepExecution remains in the persistent memory.
     * You should be able to rebuild a partial recipe execution 
     * based on the saved completion state of the different steps.
     */
		DietManager::Recipes::PreparationStepId stepId_;
    bool completed_{false};
};
}

#endif
