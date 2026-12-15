/**
 * @file
 * @brief Contains the Challenge08 class declaration.
 * @author Alunya
 * @date 15.12.2025
 */

#ifndef AOC_CHALLENGE_08_HPP
#define AOC_CHALLENGE_08_HPP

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

class Challenge08 : public BaseChallenge {
public:
    Challenge08(const std::filesystem::path& filePath);

    ChallengeResult RunChallenge() override;

private:
    bool         ReadFile() override;
    std::int64_t PartI();
    void         ExtendSeed(std::string& result) const;
    std::int64_t PartII();
    void         ExtendSeedTwo(std::string& result);

private:
    std::string m_Seed{};
    std::size_t m_PasswordStart{};
    std::size_t m_PasswordLength{};
};

} // namespace aoc

// ****************************************************************************************************************** //
// ** END OF FILE                                                                                                     //
// ****************************************************************************************************************** //

#endif // #ifndef AOC_CHALLENGE_08_HPP
