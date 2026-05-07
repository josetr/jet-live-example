#include "greeter.hpp"

#include <string>

std::string makeGreeting(int frame)
{
    return "Hello from the original C++ function. Frame: " + std::to_string(frame);
}
