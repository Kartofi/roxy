#pragma once

#include <termios.h>

class Input
{
public:
    static constexpr char Escape = 27;
    static constexpr char CtrlC = 3;
    static constexpr char Backspace = 127;

    Input();  // enable raw terminal mode
    ~Input(); // restore terminal mode

    // Blocking read of one key. Returns 0 on end of input.
    char readKey();

private:
    termios original_{};
};
