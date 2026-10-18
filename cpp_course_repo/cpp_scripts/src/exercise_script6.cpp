#include "fastbot_control/fastbot_class.h"

#include <iostream>
#include <vector>
#include <algorithm>

float closest_reading(std::vector<float> scan) {
    if (scan.empty()) {
        return 0.0f;                 // nothing to read
    }
    std::sort(scan.begin(), scan.end());   // ascending (7.2)
    return scan[0];                  // smallest = nearest obstacle
}

// Class: WallScanner HAS-A Fastbot (6.4 composition, 6.3 constructor)
class WallScanner {
public:
    FastbotClass fastbot;
    float stop_distance;

    WallScanner(float threshold) : stop_distance(threshold) {}

    void run();
};

// Method definition via scope operator (6.2)
void WallScanner::run() {
// ...
}

int main() {
    WallScanner scanner(0.5f);
    scanner.run();
    return 0;
}