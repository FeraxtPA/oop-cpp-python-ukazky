#include <iostream>
#include <functional>
#include <map>
#include <memory>
#include <string>
#include <utility>
#include <nlohmann/json.hpp>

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

using Builder = std::function<std::unique_ptr<Shape>()>;
using Registry = std::map<std::string, Builder>;
class ShapeFactory {
    Registry builders;
public:
    explicit ShapeFactory(Registry r) : builders(std::move(r)) {}
    std::unique_ptr<Shape> create(const std::string& name) const {
        return builders.at(name)();
    }
};

ShapeFactory factory({
    {"square", [] {
        return std::make_unique<Square>();
    }}
});

int main() {
    const auto config = nlohmann::json::parse(R"({"type":"square"})");
    const auto shape = factory.create(config.at("type").get<std::string>());
    std::cout << shape->area() << '\n';
}
