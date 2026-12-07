/**
 * @file
 * @brief Contains the Challenge03 class implementation.
 * @author Alunya
 * @date 06.12.2026
 */

// ****************************************************************************************************************** //
// ** DOCUMENTATION                                                                                                   //
// ****************************************************************************************************************** //

/**
 * @class aoc::Challenge03
 * @brief A class template.
 */

// ****************************************************************************************************************** //
// ** INCLUDES                                                                                                        //
// ****************************************************************************************************************** //

#include "Challenge03.hpp"

#include "BaseChallenge.hpp"
#include "../Utils/ChallengeResult.hpp"

#include <chrono>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <print>
#include <string>
#include <vector>

// ****************************************************************************************************************** //
// ** IMPLEMENTATIONS                                                                                                 //
// ****************************************************************************************************************** //

namespace aoc {

// ****************************************************************************************************************** //
// ** HELPER                                                                                                          //
// ****************************************************************************************************************** //

namespace {

enum class PointType {
    TopLeft,
    TopRight,
    BottomLeft,
    BottomRight
};

struct Point {
    std::size_t X{};
    std::size_t Y{};
};

std::size_t getIndexForOneDimension(const Point& p, std::size_t size) noexcept
{
    return p.Y * size + p.X;
}

constexpr bool isOutOfBounds(const Point& p, std::size_t size) noexcept
{
    return p.X < 0 || p.X >= size || p.Y < 0 || p.Y >= size;
}

bool rotatePoint(Point& p, const Point& reference, std::size_t size, PointType type) noexcept
{
    bool rotated{false};

    switch (type) {
        case PointType::TopLeft:
            break;
        case PointType::TopRight:
            if (p.X != reference.X + 1 && p.Y != reference.Y + size - 1) {
                p.X     -= 1;
                p.Y     += 1;
                rotated  = true;
            }
            break;
        case PointType::BottomLeft:
            if (p.X != reference.X + size - 1 && p.Y != reference.Y + 1) {}
            break;
        case PointType::BottomRight:
            if (p.X != reference.X + size - 1 && p.Y != reference.Y + size + 1) {}
            break;
    }

    return rotated;
}

} // namespace

// ****************************************************************************************************************** //
// ** PUBLIC                                                                                                          //
// ****************************************************************************************************************** //

/**
 * @brief Constructor.
 * @param[in] filePath The path to the input file.
 */
Challenge03::Challenge03(const std::filesystem::path& filePath)
        : BaseChallenge(filePath)
{
    if (!ReadFile()) {
        std::println("Challenge 03:: Initialisation failed: {} not loaded", m_FilePath.string());
        return;
    }

    std::println("Challenge 03:: Initialised with file: {}", m_FilePath.string());
}

/**
 * @brief Runs the challenge.
 * @return The result of the challenge including their execution times.
 */
ChallengeResult Challenge03::RunChallenge()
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
bool Challenge03::ReadFile()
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

        m_ForestSize = line.size();
        m_Forest.append_range(line);

        // std::println("Added: {}.", m_BatteryBanks.back());
    }
    return true;
}

std::int64_t Challenge03::PartI()
{
    std::println("-= Part I =-");
    /*
    std::println("{}", m_Forest);
    std::println("{}", m_ForestSize);
    */

    return CountTreeSquares();
}

std::int64_t Challenge03::CountTreeSquares() const
{
    std::int64_t result{};

    for (std::size_t posY{}; posY < m_ForestSize; posY++) {
        for (std::size_t posX{}; posX < m_ForestSize; posX++) {
            if (m_Forest.at(getIndexForOneDimension({posX, posY}, m_ForestSize)) == '#') {
                // std::println("{}/{} is #", posX, posY);
                // We are starting at the biggest possible Square and go smaller.
                for (std::size_t currentSize{m_ForestSize - 1}; currentSize > 0; currentSize--) {
                    Point tempTR{.X{posX + currentSize}, .Y{posY}};
                    Point tempBR{.X{posX + currentSize}, .Y{posY + currentSize}};
                    Point tempBL{.X{posX}, .Y{posY + currentSize}};
                    if (isOutOfBounds(tempTR, m_ForestSize) || isOutOfBounds(tempBR, m_ForestSize) ||
                        isOutOfBounds(tempBL, m_ForestSize)) {
                        continue;
                    }
                    if (m_Forest.at(getIndexForOneDimension(tempTR, m_ForestSize)) == '#') {
                        if (m_Forest.at(getIndexForOneDimension(tempBR, m_ForestSize)) == '#') {
                            if (m_Forest.at(getIndexForOneDimension(tempBL, m_ForestSize)) == '#') {
                                result += 1;
                            }
                        }
                    }
                }
            }
        }
    }

    return result;
}

std::int64_t Challenge03::PartII()
{
    std::println("-= Part II =-");

    return CountTreeSquaresWithRotation();
}

std::int64_t Challenge03::CountTreeSquaresWithRotation() const
{
    std::int64_t result{};

    for (std::size_t posY{}; posY < m_ForestSize; posY++) {
        for (std::size_t posX{}; posX < m_ForestSize; posX++) {
            if (m_Forest.at(getIndexForOneDimension({posX, posY}, m_ForestSize)) == '#') {
                // std::println("{}/{} is #", posX, posY);
                // We are starting at the biggest possible Square and go smaller.
                for (std::size_t currentSize{m_ForestSize - 1}; currentSize > 0; currentSize--) {
                    Point tempTR{.X{posX + currentSize}, .Y{posY}};
                    Point tempBR{.X{posX + currentSize}, .Y{posY + currentSize}};
                    Point tempBL{.X{posX}, .Y{posY + currentSize}};
                    if (isOutOfBounds(tempTR, m_ForestSize) || isOutOfBounds(tempBR, m_ForestSize) ||
                        isOutOfBounds(tempBL, m_ForestSize)) {
                        continue;
                    }
                    if (m_Forest.at(getIndexForOneDimension(tempTR, m_ForestSize)) == '#') {
                        if (m_Forest.at(getIndexForOneDimension(tempBR, m_ForestSize)) == '#') {
                            if (m_Forest.at(getIndexForOneDimension(tempBL, m_ForestSize)) == '#') {
                                result += 1;
                            }
                        }
                    }
                }
            }
        }
    }

    return result;
}

} // namespace aoc

// ****************************************************************************************************************** //
// ** END OF FILE                                                                                                     //
// ****************************************************************************************************************** //
