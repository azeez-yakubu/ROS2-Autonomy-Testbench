#include "fastbot_control/fastbot_class.h"

#include <iostream>
#include <string>

class RobotMove {
public:
    FastbotClass fastbot;         // composition: RobotMove HAS-A Fastbot
    std::string left_or_right;

    RobotMove(std::string dir) : left_or_right(dir) {}   // initializer list (6.3)

    void avoid_wall();            // declared here, defined below
};

// Your avoid_wall() definition here

int main() {
    // Create a RobotMove and call avoid_wall()
    return 0;
}