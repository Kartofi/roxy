#include "include/display/Display.h"
#include "include/math/Math.h"
#include <exception>
#include <iostream>

int main()
{
    std::string input;

    std::getline(std::cin, input);
    try
    {
        double res = Math::eval(input);
        std::string formatted = Display::formatNum(res);

        std::cout << formatted;
    }
    catch (const std::exception& e)
    {
        std::cerr << "Error: " << e.what() << '\n';
        return 1;
    }
    return 0;
}
