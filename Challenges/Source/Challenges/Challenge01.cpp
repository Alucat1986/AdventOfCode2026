/**
 * @file
 * @author Alunya
 * @brief Contains the day 01 challenge implementation.
 * @date 06.12.2026
 */

// ****************************************************************************************************************** //
// ** DOCUMENTATION                                                                                                   //
// ****************************************************************************************************************** //

/**
 * @class aoc::Challenge01
 * @brief A class template.
 */

// ****************************************************************************************************************** //
// ** INCLUDES                                                                                                        //
// ****************************************************************************************************************** //

#include "Challenge01.hpp"

#include "BaseChallenge.hpp"
#include "../Debug/Debug.hpp"
#include "../Utils/ChallengeResult.hpp"

#include <algorithm>
#include <chrono>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <functional>
#include <iostream>
#include <map>
#include <print>
#include <string>
#include <utility>
#include <vector>

// ****************************************************************************************************************** //
// ** IMPLEMENTATIONS                                                                                                 //
// ****************************************************************************************************************** //

namespace aoc {

// ****************************************************************************************************************** //
// ** PUBLIC                                                                                                          //
// ****************************************************************************************************************** //

/**
 * @brief Constructor.
 * @param[in] filePath The path to the input file.
 */
Challenge01::Challenge01(const std::filesystem::path& filePath)
        : BaseChallenge(filePath)
{
    if (!ReadFile()) {
        debug::logMessage("Challenge 01:: Initialisation failed: File not loaded", m_FilePath);
        return;
    }

    debug::logMessage("Challenge 01:: Initialised with file: ", m_FilePath);
}

/**
 * @brief Runs the challenge.
 * @return The result of the challenge including their execution times.
 */
ChallengeResult Challenge01::RunChallenge()
{
    const auto partOneStart     = std::chrono::system_clock::now();
    m_Result.partI              = PartI();
    const auto partOneEnd       = std::chrono::system_clock::now();
    m_Result.executionTimePartI = std::chrono::duration_cast<std::chrono::microseconds>(partOneEnd - partOneStart);

    m_Identifiers.clear();
    if (!ReadFile()) {
        debug::logMessage("Challenge 01:: Initialisation failed: File not loaded", m_FilePath);
    }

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
bool Challenge01::ReadFile()
{
    std::ifstream fileToRead(m_FilePath);
    std::string   line{};

    if (!fileToRead.is_open()) {
        std::cout << "Failed to open " << m_FilePath << " ...\n";
        return false;
    }

    std::cout << "Reading file " << m_FilePath << " ...\n\n";
    while (std::getline(fileToRead, line)) {
        debug::logMessage("Line read: ", line, " Length(", line.size(), "): ");

        m_Identifiers.emplace_back(std::stoll(line));
    }
    return true;
}

std::int64_t Challenge01::PartI()
{
    std::println("-= Part I =-");

    std::map<std::int64_t, std::int64_t> identifierCounts{};
    std::ranges::for_each(m_Identifiers, [&identifierCounts](std::int64_t id) { ++identifierCounts[id]; });

    std::vector<std::pair<std::int64_t, std::int64_t>> sortedCounts{identifierCounts.begin(), identifierCounts.end()};
    std::ranges::sort(sortedCounts, std::ranges::greater{}, &std::pair<std::int64_t, std::int64_t>::second);

    std::println("{:}", m_Identifiers);
    std::println("{:}", identifierCounts);
    std::println("{:}", sortedCounts);

    return sortedCounts[0].first * sortedCounts[1].first * sortedCounts[2].first;
}

std::int64_t Challenge01::PartII()
{
    std::println("-= Part II =-");

    std::map<std::int64_t, std::int64_t> identifierCounts{};
    std::ranges::for_each(m_Identifiers, [&identifierCounts](std::int64_t id) { ++identifierCounts[id]; });

    std::vector<std::pair<std::int64_t, std::int64_t>> sortedCounts{identifierCounts.begin(), identifierCounts.end()};
    std::ranges::sort(sortedCounts, std::ranges::less{}, &std::pair<std::int64_t, std::int64_t>::second);

    std::println("{:}", m_Identifiers);
    std::println("{:}", identifierCounts);
    std::println("{:}", sortedCounts);

    return sortedCounts[0].first * sortedCounts[1].first * sortedCounts[2].first;
}

} // namespace aoc

// ****************************************************************************************************************** //
// ** END OF FILE                                                                                                     //
// ****************************************************************************************************************** //
