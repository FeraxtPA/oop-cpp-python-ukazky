#include <iostream>

class Counter {
    int value_ = 0;
public:
    void tick() { ++value_; }
    int value() const { return value_; }
};

int main() {
    Counter a, b;
    a.tick();
    std::cout << a.value() << ' ' << b.value() << '\n';
}
