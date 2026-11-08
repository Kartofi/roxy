#include "../../include/math/Math.h"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <iostream>
#include <iterator>
#include <string>
#include <vector>

double Math::eval(std::string input)
{

    double res = 0.0;

    // Clean input (spaces)
    std::erase(input, ' ');

    std::vector<double> numbers;
    std::vector<Operation> operations;

    std::string buff = "";
    int startSub = -1;
    int skipSubClose = 0;

    bool lastOperation = false;
    for (int i = 0; i < input.size(); i++)
    {

        if (input[i] == '(')

        {
            if (startSub != -1)
            {
                skipSubClose++;
                continue;
            }
            startSub = i;
            continue;
        }
        if (input[i] == ')')
        {
            if (skipSubClose > 0)
            {
                skipSubClose--;
                continue;
            }
            numbers.push_back(Math::eval(input.substr(startSub + 1, i - startSub - 1)));
            startSub = -1;

            continue;
        }
        if (startSub != -1)
        {
            continue;
        }

        if (input[i] >= '0' && input[i] <= '9' || input[i] == '.' ||
            input[i] == '-' && (lastOperation == true || i == 0))
        {
            buff += input[i];
            if (i == input.size() - 1)
            {

                numbers.push_back(std::stod(buff));
                buff.clear();
            }
            lastOperation = false;
            continue;
        }
        else if (buff.length() != 0)
        {

            numbers.push_back(std::stod(buff));
            buff.clear();
        }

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
            lastOperation = false;
            break;
        }
    }

    Operation operation;
    double midRes = 0;

    for (int i = 0; i < operations.size(); i++)
    {
        operation = operations[i];

        switch (operation)
        {
        case Operation::Pow:

            midRes = std::pow(numbers[i], numbers[i + 1]);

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
