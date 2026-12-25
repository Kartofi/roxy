#include <../../include/display/Display.h>
#include <cmath>
#include <format>
#include <iostream>
#include <numeric>

std::string Display::formatNum(double num, int maxDepth)
{
    if (!std::isfinite(num))
    {
        return std::format("{}", num);
    }

    if (maxDepth <= 0)
    {
        maxDepth = 1;
    }

    bool negative = num < 0;
    double absNum = std::fabs(num);

    double wholePart = std::trunc(absNum);
    double fractionalPart = absNum - wholePart;

    std::string output = std::format("{:.0f}", num);

    if (fractionalPart != 0)
    {
        output = std::format("{:.10f}  = ", num);

        long numerator = std::lround(fractionalPart * maxDepth);
        long denumerator = maxDepth;
        long long whole = static_cast<long long>(wholePart);

        if (numerator >= denumerator)
        {
            whole++;
            numerator -= denumerator;
        }

        long common = std::gcd(numerator, denumerator);
        numerator /= common;
        denumerator /= common;

        if (negative)
        {
            output += "-";
        }

        if (numerator == 0)
        {
            output += std::format("{}", whole);
        }
        else if (whole != 0)
        {
            output += std::format("{} {}/{}", whole, numerator, denumerator);
        }
        else
        {
            output += std::format("{}/{}", numerator, denumerator);
        }
    }

    return output;
}
