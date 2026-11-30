#include <iostream>
#include <memory>
#include <utility>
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

int main() {
    auto a = std::make_unique<Square>();
    std::vector<std::unique_ptr<Shape>> v;
    v.push_back(std::move(a));

    std::cout << (a == nullptr) << '\n';
    std::cout << v[0]->area() << '\n';
}
