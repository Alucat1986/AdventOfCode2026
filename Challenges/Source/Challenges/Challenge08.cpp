/**
 * @file
 * @brief Contains the Challenge08 class implementation.
 * @author Alunya
 * @date 15.12.2025
 */

// ****************************************************************************************************************** //
// ** DOCUMENTATION                                                                                                   //
// ****************************************************************************************************************** //

/**
 * @class aoc::Challenge08
 * @brief A class template.
 */

// ****************************************************************************************************************** //
// ** INCLUDES                                                                                                        //
// ****************************************************************************************************************** //

#include "Challenge08.hpp"

#include "BaseChallenge.hpp"
#include "../Utils/ChallengeResult.hpp"

#include <chrono>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <print>
#include <string>
#include <string_view>

// ****************************************************************************************************************** //
// ** IMPLEMENTATIONS                                                                                                 //
// ****************************************************************************************************************** //

namespace aoc {

// ****************************************************************************************************************** //
// ** HELPER                                                                                                          //
// ****************************************************************************************************************** //

namespace {

/*
// https://www.cppstories.com/2022/custom-stdformat-cpp20/
template<>
struct std::formatter<aoc::Vec3> : std::formatter<std::string_view> {
    constexpr auto parse(std::format_parse_context& ctx) { return ctx.begin(); }

    auto           format(const aoc::Vec3& vec, std::format_context& ctx) const
    {
        std::string temp{};
        std::format_to(std::back_inserter(temp), "({:>6}, {:>6}, {:>6})", vec.X, vec.Y, vec.Z);
        return std::formatter<std::string_view>::format(temp, ctx);
    }
};
*/

} // namespace

// ****************************************************************************************************************** //
// ** PUBLIC                                                                                                          //
// ****************************************************************************************************************** //

/**
 * @brief Constructor.
 * @param[in] filePath The path to the input file.
 */
Challenge08::Challenge08(const std::filesystem::path& filePath)
        : BaseChallenge(filePath)
{
    if (!ReadFile()) {
        std::println("Challenge 08:: Initialisation failed: {} not loaded", m_FilePath.string());
        return;
    }

    std::println("Challenge 08:: Initialised with file: {}", m_FilePath.string());
}

/**
 * @brief Runs the challenge.
 * @return The result of the challenge including their execution times.
 */
ChallengeResult Challenge08::RunChallenge()
{
    const auto partOneStart      = std::chrono::system_clock::now();
    m_Result.partI               = PartI();
    const auto partOneEnd        = std::chrono::system_clock::now();
    m_Result.executionTimePartI  = std::chrono::duration_cast<std::chrono::microseconds>(partOneEnd - partOneStart);

    const auto partTwoStart      = std::chrono::system_clock::now();
    m_Result.partII              = PartII();
    const auto partTwoEnd        = std::chrono::system_clock::now();
    m_Result.executionTimePartII = std::chrono::duration_cast<std::chrono::microseconds>(partTwoEnd - partTwoStart);

    return m_Result;
}

// ****************************************************************************************************************** //
// ** PROTECTED                                                                                                       //
// ****************************************************************************************************************** //

/** Do some protected implementations here. */

// ****************************************************************************************************************** //
// ** PRIVATE                                                                                                         //
// ****************************************************************************************************************** //

/**
 * @brief Reads the input file and populates the left and right vectors.
 * @return true When the file was read successfully, otherwise false.
 */
bool Challenge08::ReadFile()
{
    std::ifstream fileToRead(m_FilePath);
    std::string   line{};

    if (!fileToRead.is_open()) {
        std::println("Failed to open {}...", m_FilePath.string());
        return false;
    }

    std::println("Reading file {}...", m_FilePath.string());
    while (std::getline(fileToRead, line)) {
        std::println("Line: \"{}\", Length({})", line, line.size());

        if (line.starts_with("Seed:")) {
            m_Seed = line.substr(line.find_first_of(" ") + 1);
            std::println("Seed: \"{}\"", m_Seed);
        }
        else if (line.starts_with("Password start:")) {
            m_PasswordStart = std::stoull(line.substr(line.find_last_of(" ")));
            std::println("Start: \"{}\"", m_PasswordStart);
        }
        else if (line.starts_with("Password length:")) {
            m_PasswordLength = std::stoull(line.substr(line.find_last_of(" ")));
            std::println("Length: \"{}\"", m_PasswordLength);
        }
    }
    return true;
}

std::int64_t Challenge08::PartI()
{
    std::println("-= Part I =-");

    std::int64_t result{};
    std::string  password{m_Seed};

    ExtendSeed(password);
    std::println("Password: \"{}\"", password);
    std::println("Password: \"{}\"", password.substr(m_PasswordStart - 1, m_PasswordLength));
    // std::println("SizeOf: \"{} - {}\" : \"{}\"", sizeof(std::size_t), sizeof(std::uint64_t), UINT64_MAX);
    std::println("Max Len: {}", password.max_size());
    return result;
}

void Challenge08::ExtendSeed(std::string& result) const
{
    for (std::size_t count{}; result.size() < m_PasswordStart + m_PasswordLength; count++) {
        std::string part{result.substr(count, count + 1)};
        result.append(part.rbegin(), part.rend());
    }
}

std::int64_t Challenge08::PartII()
{
    std::println("-= Part II =-");

    std::int64_t result{};
    std::string  password{m_Seed};
    m_PasswordStart += 100'000'000'000'000;
    // Goes out of Memory, don't know how to fix it yet.
    // ExtendSeed(password);
    std::println("Password: \"{}\"", password);
    // std::println("Password: \"{}\"", password.substr(m_PasswordStart - 1, m_PasswordLength));
    return result;
}

void Challenge08::ExtendSeedTwo(std::string& result)
{
    for (std::size_t pos{}, count{}; result.size() < m_PasswordStart + m_PasswordLength; pos++, count++) {
        std::string part{result.substr(pos, count + 1)};
        result.append(part.rbegin(), part.rend());
        if (pos == 2000) {
            result           = result.substr(pos);
            m_PasswordStart -= pos;
            pos              = 0;
        }
    }
}

} // namespace aoc

// ****************************************************************************************************************** //
// ** END OF FILE                                                                                                     //
// ****************************************************************************************************************** //
