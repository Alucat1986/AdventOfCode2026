/**
 * @file
 * @brief Contains the Challenge03 class declaration.
 * @author Alunya
 * @date 06.12.2026
 */

#ifndef AOC_CHALLENGE_03_HPP
#define AOC_CHALLENGE_03_HPP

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

class Challenge03 : public BaseChallenge {
public:
    Challenge03(const std::filesystem::path& filePath);

    ChallengeResult RunChallenge() override;

private:
    bool         ReadFile() override;
    std::int64_t PartI();
    std::int64_t CountTreeSquares() const;
    std::int64_t PartII();
    std::int64_t CountTreeSquaresWithRotation() const;

private:
    std::vector<char> m_Forest;
    std::size_t       m_ForestSize{};
};

} // namespace aoc

// ****************************************************************************************************************** //
// ** END OF FILE                                                                                                     //
// ****************************************************************************************************************** //

#endif // #ifndef AOC_CHALLENGE_03_HPP
