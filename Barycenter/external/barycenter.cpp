#include <cmath>
#include <iomanip>
#include <iostream>

int main() {

    int count;
    if (!(std::cin >> count) || count <= 0) return 1;

    double sumX = 0.0, sumY = 0.0, sumZ = 0.0;
    for (int i = 0; i < count; ++i) {
        double x, y, z;
        if (!(std::cin >> x >> y >> z)) return 1;
        sumX += x;
        sumY += y;
        sumZ += z;
    }
    std::cin >> std::ws;
    if (!std::cin.eof() || std::cin.bad()) return 1;
    if (!std::isfinite(sumX) || !std::isfinite(sumY) || !std::isfinite(sumZ)) return 1;

    std::cout << std::setprecision(12) << sumX / count << " A "
              << sumY / count << " A " << sumZ / count << " A" << std::endl;
    return std::cout ? 0 : 1;

}
