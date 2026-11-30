#include <iostream>

struct Point {
    const int x;

    Point shifted(int dx) const {
        return Point{x + dx};
    }
};

int main() {
    const Point a{3};
    const auto b = a.shifted(2);
    std::cout << a.x << ' ' << b.x << '\n';
}
