#ifndef PREPARATION_STEP_H
#define PREPARATION_STEP_H

#include <chrono>
/**
 * Declarations present in the header file are compiled separately from 
 * the definitons from the implementation files.
 * Therefore, including <iostream> at this level would duplicate the 
 * compilation of the definitions present in these files.
 *
 */
#include <iosfwd> //provides the forward declaration of std::ostream

#include <string>

namespace DietManager::Recipes
{

class PreparationStep
{
public:
    PreparationStep(
        std::string instruction,
        std::chrono::minutes estimatedDuration
    );

    const std::string& getInstruction() const noexcept;
    std::chrono::minutes getEstimatedDuration() const noexcept;
 
    //TODO
    /*
     * develop a RecipeExecution class that records a completion status.
     */


private:
    std::string instruction_;
    std::chrono::minutes estimatedDuration_;
};

/**
* Why is the first argument a reference?
*
* - streams cannot be passed by value because std::ostream hast its copy
*   constructor deleted.
* - The original stream has to be modified.
* - to void the copy as such (efficiency concern)
*/
std::ostream& operator<<(std::ostream& os,
                        const PreparationStep& step);
}

#endif
