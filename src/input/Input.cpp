#include "../../include/input/Input.h"

#include <unistd.h>

Input::Input()
{
    tcgetattr(STDIN_FILENO, &original_);

    termios raw = original_;
    raw.c_lflag &= ~(ICANON | ECHO | ISIG);
    raw.c_cc[VMIN] = 1;
    raw.c_cc[VTIME] = 0;
    tcsetattr(STDIN_FILENO, TCSANOW, &raw);
}

Input::~Input()
{
    tcsetattr(STDIN_FILENO, TCSANOW, &original_);
}

char Input::readKey()
{
    char c = 0;
    if (read(STDIN_FILENO, &c, 1) <= 0)
    {
        return 0;
    }
    return c;
}
