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

void show(const Shape& s) {
    std::cout << s.area() << '\n';
}
struct Label {};

// show(Label{});  // chyba při překladu

int main() {
    show(Square{});
    // Odkomentování tohoto řádku vyvolá chybu při překladu.
    // show(Label{});
}
