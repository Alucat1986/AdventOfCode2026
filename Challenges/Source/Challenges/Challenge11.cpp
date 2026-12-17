/**
 * @file
 * @brief Contains the Challenge11 class implementation.
 * @author Alunya
 * @date 17.12.2025
 */

// ****************************************************************************************************************** //
// ** DOCUMENTATION                                                                                                   //
// ****************************************************************************************************************** //

/**
 * @class aoc::Challenge11
 * @brief A class template.
 */

// ****************************************************************************************************************** //
// ** INCLUDES                                                                                                        //
// ****************************************************************************************************************** //

#include "Challenge11.hpp"

#include "BaseChallenge.hpp"
#include "../Utils/ChallengeResult.hpp"

#include <algorithm>
#include <chrono>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <print>
#include <ranges>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

// ****************************************************************************************************************** //
// ** IMPLEMENTATIONS                                                                                                 //
// ****************************************************************************************************************** //

namespace aoc {

// ****************************************************************************************************************** //
// ** HELPER                                                                                                          //
// ****************************************************************************************************************** //

namespace {

enum class CommandType {
    Addition,
    Substraction
};

enum class ConditionType {
    None,
    Greater,
    Less
};

struct Command {
    CommandType   Type{CommandType::Addition};
    std::int64_t  OpValue{};
    bool          Minuend{true}; // Looks bit ugly to me but I'll roll with it for now.
    ConditionType Condition{ConditionType::None};
    std::int64_t  ConValue{};
};

Command GenerateCommand(std::string_view instruction)
{
    Command result{};

    if (instruction.contains("if")) {
        std::size_t pos{};
        if (instruction.contains('>')) {
            result.Condition = ConditionType::Greater;
            pos              = instruction.find_first_of('>');
        }
        else if (instruction.contains('<')) {
            result.Condition = ConditionType::Less;
            pos              = instruction.find_first_of('<');
        }
        result.ConValue = std::stoll(std::string(instruction.substr(pos + 1)));
    }

    std::string_view shortened = instruction | std::views::drop(6);
    if (instruction.contains('+')) {
        result.Type     = CommandType::Addition;
        std::size_t pos = shortened.find_first_of('+');
        if (shortened.starts_with("acc")) {
            std::string_view evenShorter = shortened | std::views::drop(pos + 2);
            std::size_t      posSpace    = evenShorter.find_first_of(' ');
            result.OpValue               = std::stoll(std::string(evenShorter.substr(0, posSpace)));
        }
        else {
            std::size_t posSpace = shortened.find_first_of(' ');
            result.OpValue       = std::stoll(std::string(shortened.substr(0, posSpace)));
        }
    }
    else if (instruction.contains('-')) {
        result.Type     = CommandType::Substraction;
        std::size_t pos = shortened.find_first_of('-');
        if (shortened.starts_with("acc")) {
            result.Minuend               = false;
            std::string_view evenShorter = shortened | std::views::drop(pos + 2);
            std::size_t      posSpace    = evenShorter.find_first_of(' ');
            result.OpValue               = std::stoll(std::string(evenShorter.substr(0, posSpace)));
        }
        else {
            // result.Minuend       = true;
            std::size_t posSpace = shortened.find_first_of(' ');
            result.OpValue       = std::stoll(std::string(shortened.substr(0, posSpace)));
        }
    }

    return result;
}

[[nodiscard]] std::int64_t RunCommand(std::int64_t accumulator, const Command& command)
{
    switch (command.Type) {
        case CommandType::Addition:
            return accumulator + command.OpValue;
            break;
        case CommandType::Substraction:
            if (command.Minuend) {
                return command.OpValue - accumulator;
            }
            else {
                return accumulator - command.OpValue;
            }
            break;
    }

    // Should never be here.
    return 0;
}

} // namespace

// ****************************************************************************************************************** //
// ** PUBLIC                                                                                                          //
// ****************************************************************************************************************** //

/**
 * @brief Constructor.
 * @param[in] filePath The path to the input file.
 */
Challenge11::Challenge11(const std::filesystem::path& filePath)
        : BaseChallenge(filePath)
{
    if (!ReadFile()) {
        std::println("Challenge 11:: Initialisation failed: {} not loaded", m_FilePath.string());
        return;
    }

    std::println("Challenge 11:: Initialised with file: {}", m_FilePath.string());
}

/**
 * @brief Runs the challenge.
 * @return The result of the challenge including their execution times.
 */
ChallengeResult Challenge11::RunChallenge()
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
bool Challenge11::ReadFile()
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
        m_Instructions.push_back(line);
    }
    return true;
}

std::int64_t Challenge11::PartI()
{
    std::println("-= Part I =-");

    std::int64_t accumulator{2026};

    for (auto& instruction : m_Instructions) {
        Command currentCommand = GenerateCommand(instruction);

        switch (currentCommand.Condition) {
            case ConditionType::None:
                accumulator = RunCommand(accumulator, currentCommand);
                break;
            case ConditionType::Greater:
                if (accumulator > currentCommand.ConValue) {
                    accumulator = RunCommand(accumulator, currentCommand);
                }
                break;
            case ConditionType::Less:
                if (accumulator < currentCommand.ConValue) {
                    accumulator = RunCommand(accumulator, currentCommand);
                }
                break;
        }
    }

    return accumulator;
}

std::int64_t Challenge11::PartII()
{
    std::println("-= Part II =-");

    std::int64_t result{};

    return result;
}

} // namespace aoc

// ****************************************************************************************************************** //
// ** END OF FILE                                                                                                     //
// ****************************************************************************************************************** //
