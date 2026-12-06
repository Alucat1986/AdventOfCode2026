/**
 * @file
 * @author Alunya
 * @brief Contains the day 01 challenge declaration.
 * @date 06.12.2026
 */

#ifndef AOC_CHALLENGE_01_HPP
#define AOC_CHALLENGE_01_HPP

// ****************************************************************************************************************** //
// ** INCLUDES                                                                                                        //
// ****************************************************************************************************************** //

#include "BaseChallenge.hpp"
#include "../Utils/ChallengeResult.hpp"

#include <cstdint>
#include <filesystem>
#include <vector>

// ****************************************************************************************************************** //
// ** DECLARATIONS                                                                                                    //
// ****************************************************************************************************************** //

namespace aoc {

/**
 * @class Challenge01
 * @brief Class for the day 01 challenge.
 *
 * The Challenge01 class implements the first challenge of the 'Advent of Code 2024'.
 */
class Challenge01 : public BaseChallenge {
public:
    Challenge01(const std::filesystem::path& filePath);
    virtual ~Challenge01() = default;

    ChallengeResult RunChallenge() override;

private:
    bool         ReadFile() override;
    std::int64_t PartI();
    std::int64_t PartII();

private:
    std::vector<std::int64_t> m_Identifiers;
};

} // namespace aoc

// ****************************************************************************************************************** //
// ** END OF FILE                                                                                                     //
// ****************************************************************************************************************** //

#endif // ifndef AOC_CHALLENGE_01_HPP
