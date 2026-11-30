#include <iostream>

struct Shape {
    virtual int area() const = 0;
    virtual ~Shape() = default;
};

struct Square final : Shape {
    int side = 3;
    int area() const override {
        return side * side;
    }
};

int main() {
    Square square;
    const Shape& shape = square;
    std::cout << shape.area() << '\n';
}
