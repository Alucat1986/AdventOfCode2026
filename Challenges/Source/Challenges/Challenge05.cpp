/**
 * @file
 * @brief Contains the Challenge05 class implementation.
 * @author Alunya
 * @date 05.12.2025
 */

// ****************************************************************************************************************** //
// ** DOCUMENTATION                                                                                                   //
// ****************************************************************************************************************** //

/**
 * @class aoc::Challenge05
 * @brief A class template.
 */

// ****************************************************************************************************************** //
// ** INCLUDES                                                                                                        //
// ****************************************************************************************************************** //

#include "Challenge05.hpp"

#include "BaseChallenge.hpp"
#include "../Utils/ChallengeResult.hpp"

#include <algorithm>
#include <chrono>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <functional>
#include <print>
#include <queue>
#include <stdexcept>
#include <string>
#include <unordered_set>
#include <variant>
#include <vector>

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
struct std::formatter<aoc::ProductRange> : std::formatter<std::string_view> {
    constexpr auto parse(std::format_parse_context& ctx) { return ctx.begin(); }

    auto           format(const aoc::ProductRange& range, std::format_context& ctx) const
    {
        std::string temp{};
        std::format_to(std::back_inserter(temp), "R=[{:>16}, {:>16}]", range.From, range.Till);
        return std::formatter<std::string_view>::format(temp, ctx);
    }
};
*/

struct AppendButton {
    std::int64_t Value{};
};

struct MultiplyButton {
    std::int64_t Value{};
};

struct DivideButton {
    std::int64_t Value{};
};

// Value is being replaced by NewValue.
struct ReplaceButton {
    std::int64_t Value{};
    std::int64_t NewValue{};
};

// Replaces the displayed value with the digits of the octal representation.
struct OctoButton {};

// Removes the rightmost digit.
struct BackspaceButton {};

using Buttons = std::variant<AppendButton, MultiplyButton, DivideButton, ReplaceButton, OctoButton, BackspaceButton>;

std::vector<Buttons>   myButtons;

constexpr std::int64_t AppendDigit(std::int64_t number, std::int64_t toAppend)
{
    return number * 10 + toAppend;
}

constexpr std::int64_t MultiplyNumber(std::int64_t number, std::int64_t factor)
{
    return number * factor;
}

constexpr std::int64_t DivideNumber(std::int64_t number, std::int64_t divisor)
{
    return number / divisor;
}

constexpr std::int64_t ReplaceDigitsInNumber(std::int64_t number, std::int64_t oldDigit, std::int64_t newDigit)
{
    std::int64_t result{}, place{1};

    if (number == 0 && oldDigit == 0) {
        return newDigit;
    }

    while (number > 0) {
        auto digit = number % 10;

        if (digit == oldDigit) {
            digit = newDigit;
        }

        result += digit * place;
        number /= 10;
        place  *= 10;
    }

    return result;
}

constexpr std::int64_t OctifyNumber(std::int64_t number)
{
    std::int64_t result{}, place{1};

    while (number > 0) {
        const auto digit  = number % 8;

        result           += digit * place;
        number           /= 8;
        place            *= 10;
    }

    return result;
}

constexpr std::int64_t RemoveRightDigit(std::int64_t number)
{
    return number / 10;
}

std::int64_t CalculateNumberBasedOnButton(const Buttons& button, std::int64_t number)
{
    if (const auto* append = std::get_if<AppendButton>(&button)) {
        return AppendDigit(number, append->Value);
    }

    if (const auto* multi = std::get_if<MultiplyButton>(&button)) {
        return MultiplyNumber(number, multi->Value);
    }

    if (const auto* divide = std::get_if<DivideButton>(&button)) {
        return DivideNumber(number, divide->Value);
    }

    if (const auto* octo = std::get_if<OctoButton>(&button)) {
        return OctifyNumber(number);
    }

    if (const auto* remove = std::get_if<BackspaceButton>(&button)) {
        return RemoveRightDigit(number);
    }

    if (const auto* replace = std::get_if<ReplaceButton>(&button)) {
        return ReplaceDigitsInNumber(number, replace->Value, replace->NewValue);
    }

    throw std::runtime_error("I shouldn't be here, some Button is wrong!");
}

void CalculateNumbers(std::int64_t currentNumber, std::unordered_set<std::int64_t>& results)
{
    std::queue<std::int64_t> toProcess;
    toProcess.push(currentNumber);
    results.insert(currentNumber);

    while (!toProcess.empty()) {
        const auto current = toProcess.front();
        toProcess.pop();

        for (const auto& button : myButtons) {
            const auto result = CalculateNumberBasedOnButton(button, current);

            if (result > 9999 || result == current) {
                continue;
            }

            if (results.insert(result).second) {
                toProcess.push(result);
            }
        }
    }
}

} // namespace

// ****************************************************************************************************************** //
// ** PUBLIC                                                                                                          //
// ****************************************************************************************************************** //

/**
 * @brief Constructor.
 * @param[in] filePath The path to the input file.
 */
Challenge05::Challenge05(const std::filesystem::path& filePath)
        : BaseChallenge(filePath)
{
    if (!ReadFile()) {
        std::println("Challenge 05:: Initialisation failed: {} not loaded", m_FilePath.string());
        return;
    }

    std::println("Challenge 05:: Initialised with file: {}", m_FilePath.string());
}

/**
 * @brief Runs the challenge.
 * @return The result of the challenge including their execution times.
 */
ChallengeResult Challenge05::RunChallenge()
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
bool Challenge05::ReadFile()
{
    std::ifstream fileToRead(m_FilePath);
    std::string   line{};

    if (!fileToRead.is_open()) {
        std::println("Failed to open {}...", m_FilePath.string());
        return false;
    }

    myButtons.clear();

    std::println("Reading file {}...", m_FilePath.string());
    while (std::getline(fileToRead, line)) {
        std::println("Line: \"{}\", Length({})", line, line.size());

        std::size_t posOpen{};
        while ((posOpen = line.find_first_of("[")) != std::string::npos) {
            line                 = line.substr(posOpen + 1);

            std::size_t posClose = line.find_first_of("]");
            if (posClose != std::string::npos) {
                std::string temp = line.substr(0, posClose);

                if (temp.starts_with("*")) {
                    myButtons.emplace_back(MultiplyButton{.Value{std::stoll(line.substr(1))}});
                }
                else if (temp.starts_with("/")) {
                    myButtons.emplace_back(DivideButton{.Value{std::stoll(line.substr(1))}});
                }
                else if (temp.contains("-")) {
                    std::size_t symPos = line.find_first_of("-");
                    myButtons.emplace_back(ReplaceButton{.Value{std::stoll(temp.substr(0, symPos))},
                                                         .NewValue{std::stoll(temp.substr(symPos + 2))}});
                }
                else if (temp == "bksp") {
                    myButtons.emplace_back(BackspaceButton{});
                }
                else if (temp == "oct") {
                    myButtons.emplace_back(OctoButton{});
                }
                else {
                    myButtons.emplace_back(AppendButton{.Value{std::stoll(temp)}});
                }
            }
        }
    }

    return true;
}

std::int64_t Challenge05::PartI()
{
    std::println("-= Part I =-");

    std::unordered_set<std::int64_t> results;
    results.reserve(1000);

    std::println("# Buttons: {}", myButtons.size());

    results.insert(0); // Zero button clicks.
    for (std::size_t a{}; a < myButtons.size(); a++) {
        std::int64_t numberOne{CalculateNumberBasedOnButton(myButtons[a], 0)};
        auto         x = results.insert(numberOne);
        if (x.second == true) {
            std::println("Uno {}: {}", a, numberOne);
        }
        for (std::size_t b{}; b < myButtons.size(); b++) {
            std::int64_t numberTwo{CalculateNumberBasedOnButton(myButtons[b], numberOne)};
            auto         y = results.insert(numberTwo);
            if (y.second == true) {
                std::println("Dos {}: {}", b, numberTwo);
            }
            for (std::size_t c{}; c < myButtons.size(); c++) {
                std::int64_t numberThree{CalculateNumberBasedOnButton(myButtons[c], numberTwo)};
                auto         z = results.insert(numberThree);
                if (z.second == true) {
                    std::println("Tre {}: {}", c, numberThree);
                }
            }
        }
    }

    std::println("# Results: {}", results.size());

    return std::ranges::fold_left(results, std::int64_t{}, std::plus{});
}

std::int64_t Challenge05::PartII()
{
    std::println("-= Part II =-");

    std::unordered_set<std::int64_t> results;
    results.reserve(1000);

    std::println("# Buttons: {}", myButtons.size());

    CalculateNumbers(0, results);

    return std::ranges::fold_left(results, std::int64_t{}, std::plus{});
}

} // namespace aoc

// ****************************************************************************************************************** //
// ** END OF FILE                                                                                                     //
// ****************************************************************************************************************** //
