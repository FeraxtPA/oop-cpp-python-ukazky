#include <iostream>
#include <stdexcept>

class Circle {
    const int radius_;
public:
    explicit Circle(int r) : radius_(r) {
        if (r < 0)
            throw std::invalid_argument("r");
    }
    int radius() const { return radius_; }
};

int main() {
    try { Circle c(-1); }
    catch (const std::invalid_argument&) { std::cout << "chyba\n"; }
    std::cout << Circle(3).radius() << '\n';
}
