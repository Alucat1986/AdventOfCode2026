/**
 * @file
 * @author Alunya
 * @brief Contains the day 02 challenge implementation.
 * @date 06.12.2026
 */

// ****************************************************************************************************************** //
// ** DOCUMENTATION                                                                                                   //
// ****************************************************************************************************************** //

/**
 * @class aoc::Challenge02
 * @brief A class template.
 */

// ****************************************************************************************************************** //
// ** INCLUDES                                                                                                        //
// ****************************************************************************************************************** //

#include "Challenge02.hpp"

#include "BaseChallenge.hpp"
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
#include <unordered_map>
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
Challenge02::Challenge02(const std::filesystem::path& filePath)
        : BaseChallenge(filePath)
{
    if (!ReadFile()) {
        std::println("Challenge 02:: Initialisation failed: {} not loaded", m_FilePath.string());
        return;
    }

    std::println("Challenge 02:: Initialised with file: {}", m_FilePath.string());
}

/**
 * @brief Runs the challenge.
 * @return The result of the challenge including their execution times.
 */
ChallengeResult Challenge02::RunChallenge()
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
bool Challenge02::ReadFile()
{
    std::ifstream fileToRead(m_FilePath);

    if (!fileToRead.is_open()) {
        std::println("Failed to open {}...", m_FilePath.string());
        return false;
    }

    std::cout << "Reading file " << m_FilePath << " ...\n\n";
    while (std::getline(fileToRead, m_RobotProgram)) {
        std::println("Line: \"{}\", Length({})", m_RobotProgram, m_RobotProgram.size());
    }
    return true;
}

std::int64_t Challenge02::PartI()
{
    std::println("-= Part I =-");

    std::int64_t                                result{};
    const std::unordered_map<char, std::size_t> waypointIndices{{'r', 0}, {'o', 1}, {'y', 2},
                                                                {'g', 3}, {'b', 4}, {'v', 5}};
    std::size_t                                 currentIndex{0};

    for (const char& target : m_RobotProgram) {
        const auto targetIndex = waypointIndices.at(target);
        const auto steps       = (targetIndex - currentIndex + waypointIndices.size()) % waypointIndices.size();
        if (targetIndex == currentIndex && steps == 0) {
            result += 6;
        }
        result       += steps;
        currentIndex  = targetIndex;
    }

    return result;
}

std::int64_t Challenge02::PartII()
{
    std::println("-= Part II =-");

    std::int64_t                 result{};
    std::map<char, std::int64_t> waypointCounts{};
    std::ranges::for_each(m_RobotProgram, [&waypointCounts](char waypoint) { ++waypointCounts[waypoint]; });

    std::string newProgram{};
    std::string patternReversed{"rvbgyo"};
    std::size_t index{};
    bool        looking = true;
    while (looking) {
        char lookingFor{patternReversed[index]};
        index++;
        if (index > patternReversed.size()) {
            looking = false;
            break;
        }

        if (waypointCounts.contains(lookingFor)) {
            const auto& waypoint = waypointCounts.at(lookingFor);
            for (std::int64_t i = 0; i < waypoint; i++) {
                newProgram += lookingFor;
            }
        }
    }

    std::println("{}", m_RobotProgram);
    std::println("{}", newProgram);

    const std::unordered_map<char, std::size_t> waypointIndices{{'r', 0}, {'o', 1}, {'y', 2},
                                                                {'g', 3}, {'b', 4}, {'v', 5}};
    std::size_t                                 currentIndex{0};

    for (const auto& target : newProgram) {
        const auto targetIndex = waypointIndices.at(target);
        const auto steps       = (targetIndex - currentIndex + waypointIndices.size()) % waypointIndices.size();
        if (targetIndex == currentIndex && steps == 0) {
            result += 6;
        }
        result       += steps;
        currentIndex  = targetIndex;
    }

    return result;
}

} // namespace aoc

// ****************************************************************************************************************** //
// ** END OF FILE                                                                                                     //
// ****************************************************************************************************************** //
