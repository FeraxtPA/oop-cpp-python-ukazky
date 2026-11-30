#include <iostream>
#include <memory>
#include <vector>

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

struct Rectangle final : Shape {
    int width = 2, height = 3;
    int area() const override { return width * height; }
};

using Shapes =
    std::vector<std::unique_ptr<Shape>>;

void show(const Shapes& shapes) {
    for (const auto& s : shapes)
        std::cout << s->area() << '\n';
}

int main() {
    Shapes shapes;
    shapes.push_back(std::make_unique<Square>());
    shapes.push_back(std::make_unique<Rectangle>());
    show(shapes);
}
