#include "include/display/Display.h"
#include "include/input/Input.h"
#include "include/math/Math.h"
#include <exception>
#include <iostream>
#include <string>

int main()
{
    Input input;
    std::string expression;

    std::cout << "Roxy calculator (Enter = evaluate, Esc = quit)\n> " << std::flush;

    while (true)
    {
        char c = input.readKey();
        if (c == 0 || c == Input::Escape || c == Input::CtrlC)
        {
            break;
        }

        if (c == '\r' || c == '\n')
        {
            std::cout << '\n';
            if (!expression.empty())
            {
                try
                {
                    double res = Math::eval(expression);
                    std::cout << Display::formatNum(res) << '\n';
                }
                catch (const std::exception& e)
                {
                    std::cout << "Error: " << e.what() << '\n';
                }
                expression.clear();
            }
            std::cout << "> " << std::flush;
        }
        else if (c == Input::Backspace || c == '\b')
        {
            if (!expression.empty())
            {
                expression.pop_back();
                std::cout << "\b \b" << std::flush;
            }
        }
        else if (c >= 32 && c < 127)
        {
            expression += c;
            std::cout << c << std::flush;
        }
    }

    std::cout << '\n';
    return 0;
}
