/**
 * @file
 * @brief Contains the Challenge07 class implementation.
 * @author Alunya
 * @date 15.12.2025
 */

// ****************************************************************************************************************** //
// ** DOCUMENTATION                                                                                                   //
// ****************************************************************************************************************** //

/**
 * @class aoc::Challenge07
 * @brief A class template.
 */

// ****************************************************************************************************************** //
// ** INCLUDES                                                                                                        //
// ****************************************************************************************************************** //

#include "Challenge07.hpp"

#include "BaseChallenge.hpp"
#include "../Utils/ChallengeResult.hpp"

#include <algorithm>
#include <chrono>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <print>
#include <string>
#include <string_view>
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

struct Coordinates {
    std::int64_t X{};
    std::int64_t Y{};
};

struct Between {
    std::string A{};
    std::string B{};
};

struct From {
    std::string Name{};
    Coordinates Difference{};
};

struct PositionInfo {
    std::string                              Name{};
    std::variant<Coordinates, Between, From> Data;
};

PositionInfo constructPositionInfo(std::string_view instruction)
{
    auto         found = instruction.find_first_of(" ");
    PositionInfo result{.Name{instruction.substr(0, found)}};
    instruction = instruction.substr(found + 1);
    found       = instruction.find_first_of(" ");
    instruction = instruction.substr(found + 1);
    if (instruction.starts_with("at")) {
        found           = instruction.find_first_of(" ");
        instruction     = instruction.substr(found + 1);
        auto        pos = instruction.find_first_of(",");
        Coordinates coords{.X{std::stoll(std::string(instruction.substr(0, pos)))},
                           .Y{std::stoll(std::string(instruction.substr(pos + 1)))}};
        result.Data = coords;
    }
    else if (instruction.starts_with("between")) {
        found       = instruction.find_first_of(" ");
        instruction = instruction.substr(found + 1);
        found       = instruction.find_first_of(" ");
        Between between{.A{instruction.substr(0, found)}};
        instruction = instruction.substr(found + 1);
        found       = instruction.find_first_of(" ");
        between.B   = instruction.substr(found + 1);
        result.Data = between;
    }
    else {
        found = instruction.find_first_of(",");
        From from{.Difference{.X{std::stoll(std::string(instruction.substr(0, found)))}}};
        instruction       = instruction.substr(found + 1);
        found             = instruction.find_first_of(" ");
        from.Difference.Y = std::stoll(std::string(instruction.substr(0, found)));
        instruction       = instruction.substr(found + 1);
        found             = instruction.find_first_of(" ");
        instruction       = instruction.substr(found + 1);
        from.Name         = instruction;
        result.Data       = from;
    }
    return result;
}

void printPositionInfo(const PositionInfo& info)
{
    std::println("Name: \"{}\"", info.Name);
    if (const auto* coords = std::get_if<Coordinates>(&info.Data)) {
        std::println("Coordinates: ({}/{})", coords->X, coords->Y);
    }
    else if (const auto* between = std::get_if<Between>(&info.Data)) {
        std::println("Between \"{}\" and \"{}\"", between->A, between->B);
    }
    else if (const auto* from = std::get_if<From>(&info.Data)) {
        std::println("{}, {} from \"{}\"", from->Difference.X, from->Difference.Y, from->Name);
    }
}

Coordinates resolvePosition(std::string_view name, const std::vector<std::string>& instructions)
{
    const auto found = std::ranges::find_if(instructions, [name](const std::string_view instruction) {
        return instruction.starts_with(std::string(name) + " "); // Cheaty :3
    });

    if (found == instructions.end()) {
        std::println("Instruction \"{}\" not found!", name);
        return {};
    }

    const PositionInfo info = constructPositionInfo(*found);
    printPositionInfo(info);

    if (const auto* coords = std::get_if<Coordinates>(&info.Data)) {
        return *coords;
    }
    else if (const auto* between = std::get_if<Between>(&info.Data)) {
        const Coordinates a = resolvePosition(between->A, instructions);
        const Coordinates b = resolvePosition(between->B, instructions);

        printPositionInfo({.Name{between->A}, .Data{a}});
        printPositionInfo({.Name{between->B}, .Data{b}});

        return Coordinates{.X{(a.X + b.X) / 2}, .Y{(a.Y + b.Y) / 2}};
    }
    else if (const auto* from = std::get_if<From>(&info.Data)) {
        const Coordinates origin = resolvePosition(from->Name, instructions);

        printPositionInfo({.Name{from->Name}, .Data{origin}});

        return Coordinates{.X{origin.X + from->Difference.X}, .Y{origin.Y + from->Difference.Y}};
    }
    else {
        std::println("Unknown Position \"{}\"!", name);
        return {};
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
Challenge07::Challenge07(const std::filesystem::path& filePath)
        : BaseChallenge(filePath)
{
    if (!ReadFile()) {
        std::println("Challenge 07:: Initialisation failed: {} not loaded", m_FilePath.string());
        return;
    }

    std::println("Challenge 07:: Initialised with file: {}", m_FilePath.string());
}

/**
 * @brief Runs the challenge.
 * @return The result of the challenge including their execution times.
 */
ChallengeResult Challenge07::RunChallenge()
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
bool Challenge07::ReadFile()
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

std::int64_t Challenge07::PartI()
{
    std::println("-= Part I =-");

    std::int64_t result{};
    std::string  searchFor{"SHOVEL"};

    std::println("Part I starts...");
    const auto found = std::ranges::find_if(m_Instructions, [&searchFor](const std::string_view instruction) {
        return instruction.starts_with(searchFor);
    });

    std::println("Found: {}", *found);
    PositionInfo Shovel = constructPositionInfo(*found);
    printPositionInfo(Shovel);

    Shovel.Data = resolvePosition(Shovel.Name, m_Instructions);
    printPositionInfo(Shovel);
    return result;
}

std::int64_t Challenge07::PartII()
{
    std::println("-= Part II =-");

    std::int64_t result{};
    std::string  searchFor{"X"};

    std::println("Part II starts...");
    const auto found = std::ranges::find_if(m_Instructions, [&searchFor](const std::string_view instruction) {
        return instruction.starts_with(searchFor);
    });
    /*
    std::println("Found: {}", *found);
    PositionInfo X = constructPositionInfo(*found);
    printPositionInfo(X);

    X.Data = resolvePosition(X.Name, m_Instructions);
    printPositionInfo(X);
    */
    return result;
}

} // namespace aoc

// ****************************************************************************************************************** //
// ** END OF FILE                                                                                                     //
// ****************************************************************************************************************** //
