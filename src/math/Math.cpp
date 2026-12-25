#include "../../include/math/Math.h"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <iostream>
#include <iterator>
#include <stdexcept>
#include <string>
#include <vector>

double Math::eval(std::string input)
{

    double res = 0.0;

    // Clean input (spaces)
    std::erase(input, ' ');

    std::vector<double> numbers;
    std::vector<Operation> operations;

    // Parse a buffered number and reject trailing garbage like "1.2.3".
    auto parseNumber = [](const std::string& text)
    {
        size_t pos = 0;
        double value = std::stod(text, &pos);
        if (pos != text.size())
        {
            throw std::invalid_argument("Invalid number '" + text + "'");
        }
        return value;
    };

    std::string buff = "";
    int startSub = -1;
    int skipSubClose = 0;
    int subSign = 1;

    bool lastOperation = false;
    bool lastCloseParen = false;
    for (int i = 0; i < input.size(); i++)
    {
        if (startSub != -1)
        {
            if (input[i] == '(')
            {
                skipSubClose++;
            }
            else if (input[i] == ')')
            {
                if (skipSubClose > 0)
                {
                    skipSubClose--;
                    continue;
                }

                numbers.push_back(subSign * Math::eval(input.substr(startSub + 1, i - startSub - 1)));
                startSub = -1;
                subSign = 1;
                lastOperation = false;
                lastCloseParen = true;
            }
            continue;
        }

        if (input[i] == '(')
        {
            if (!buff.empty())
            {
                if (buff == "-" || buff == "+")
                {
                    subSign = buff == "-" ? -1 : 1;
                    buff.clear();
                }
                else
                {
                    numbers.push_back(parseNumber(buff));
                    buff.clear();
                    lastCloseParen = true;
                }
            }

            // Implicit multiplication: 2(3+4) and (2)(3)
            if (lastCloseParen)
            {
                operations.push_back(Operation::Multi);
                lastCloseParen = false;
            }

            startSub = i;
            skipSubClose = 0;
            lastOperation = false;
            continue;
        }

        if (input[i] == ')')
        {
            throw std::invalid_argument("Unexpected ')'");
        }

        if (input[i] >= '0' && input[i] <= '9' || input[i] == '.' ||
            (input[i] == '-' || input[i] == '+') && (lastOperation == true || i == 0))
        {
            // Implicit multiplication: (2+3)4
            if (lastCloseParen)
            {
                operations.push_back(Operation::Multi);
                lastCloseParen = false;
            }

            buff += input[i];
            if (i == input.size() - 1)
            {
                numbers.push_back(parseNumber(buff));
                buff.clear();
            }
            lastOperation = false;
            continue;
        }
        else if (buff.length() != 0)
        {
            numbers.push_back(parseNumber(buff));
            buff.clear();
        }

        lastCloseParen = false;

        switch (input[i])
        {

        case '+':
            operations.push_back(Operation::Add);
            lastOperation = true;
            break;
        case '-':
            operations.push_back(Operation::Sub);
            lastOperation = true;
            break;
        case '*':
        case 'x':
        case 'X':
            operations.push_back(Operation::Multi);
            lastOperation = true;
            break;
        case '/':
        case ':':
            operations.push_back(Operation::Divide);
            lastOperation = true;
            break;
        case '^':
            operations.push_back(Operation::Pow);
            lastOperation = true;
            break;
        default:
            throw std::invalid_argument(std::string("Unexpected character '") + input[i] + "'");
        }
    }

    if (startSub != -1)
    {
        throw std::invalid_argument("Missing ')'");
    }

    if (numbers.empty() || numbers.size() != operations.size() + 1)
    {
        throw std::invalid_argument("Invalid expression");
    }

    Operation operation;
    double midRes = 0;

    // Pow is right-associative: 2^3^2 = 2^(3^2), so reduce from right to left.
    for (int i = (int)operations.size() - 1; i >= 0; i--)
    {
        operation = operations[i];

        switch (operation)
        {
        case Operation::Pow:

            midRes = std::pow(numbers[i], numbers[i + 1]);

            numbers.erase(numbers.begin() + i, numbers.begin() + i + 2);
            numbers.insert(numbers.begin() + i, midRes);

            operations.erase(operations.begin() + i);

            break;
        default:
            break;
        }
    }

    for (int i = 0; i < operations.size(); i++)
    {
        operation = operations[i];
        switch (operation)
        {
        case Operation::Multi:
            midRes = numbers[i] * numbers[i + 1];

            numbers.erase(numbers.begin() + i, numbers.begin() + i + 2);
            numbers.insert(numbers.begin() + i, midRes);

            operations.erase(operations.begin() + i);
            i--;

            break;
        case Operation::Divide:
            midRes = numbers[i] / numbers[i + 1];

            numbers.erase(numbers.begin() + i, numbers.begin() + i + 2);
            numbers.insert(numbers.begin() + i, midRes);

            operations.erase(operations.begin() + i);
            i--;
            break;
        default:
            break;
        }
    }

    for (int i = 0; i < operations.size(); i++)
    {
        operation = operations[i];
        switch (operation)
        {
        case Operation::Add:
            midRes = numbers[i] + numbers[i + 1];

            numbers.erase(numbers.begin() + i, numbers.begin() + i + 2);
            numbers.insert(numbers.begin() + i, midRes);
            operations.erase(operations.begin() + i);
            i--;

            break;
        case Operation::Sub:
            midRes = numbers[i] - numbers[i + 1];

            numbers.erase(numbers.begin() + i, numbers.begin() + i + 2);
            numbers.insert(numbers.begin() + i, midRes);
            operations.erase(operations.begin() + i);
            i--;

            break;
        default:
            break;
        }
    }

    return numbers[0];
}
