/**
 * @file
 * @author Alunya
 * @brief Contains the day 02 challenge declaration.
 * @date 06.12.2026
 */

#ifndef AOC_CHALLENGE_02_HPP
#define AOC_CHALLENGE_02_HPP

// ****************************************************************************************************************** //
// ** INCLUDES                                                                                                        //
// ****************************************************************************************************************** //

#include "BaseChallenge.hpp"
#include "../Utils/ChallengeResult.hpp"

#include <cstdint>
#include <filesystem>
#include <string>

// ****************************************************************************************************************** //
// ** DECLARATIONS                                                                                                    //
// ****************************************************************************************************************** //

namespace aoc {

/**
 * @class Challenge02
 * @brief Class for the day 02 challenge.
 *
 * The Challenge01 class implements the first challenge of the 'Advent of Code 2024'.
 */
class Challenge02 : public BaseChallenge {
public:
    Challenge02(const std::filesystem::path& filePath);

    ChallengeResult RunChallenge() override;

private:
    bool         ReadFile() override;
    std::int64_t PartI();
    std::int64_t PartII();

private:
    std::string m_RobotProgram;
};

} // namespace aoc

// ****************************************************************************************************************** //
// ** END OF FILE                                                                                                     //
// ****************************************************************************************************************** //

#endif // ifndef AOC_CHALLENGE_02_HPP
