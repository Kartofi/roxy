#include <../../include/display/Display.h>
#include <cmath>
#include <format>
#include <iostream>
#include <numeric>

std::string Display::formatNum(double num, int maxDepth)
{
    std::string output = std::format("{:.0f}", num);

    double wholePart = (int)num;
    double fractionalPart = num - wholePart;

    if (fractionalPart != 0)
    {
        output = std::format("{:.10f}  = ", num);

        long numerator = std::round(fractionalPart * maxDepth);
        long denumerator = maxDepth;

        long common = std::gcd(numerator, denumerator);
        numerator /= common;
        denumerator /= common;

        output += std::format("{} {}/{}",wholePart, numerator, denumerator);
    }

    return output;
}
