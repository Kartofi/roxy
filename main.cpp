#include "include/math/Math.h"
#include "include/display/Display.h"
#include <iostream>

int main()
{
    double res = Math::eval("15/16");
    std::string formatted = Display::formatNum(res);

  std::cout << formatted;
    return 0;
}
