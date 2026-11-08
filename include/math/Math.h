#pragma once

#include <string>

class Math
{
public:
    static double eval(std::string input);
};


enum Operation{
  None = 0,
  Add = 1,
  Sub = 2,
  Multi = 3,
  Divide = 4,
  Pow = 5,
  Root = 6
};
