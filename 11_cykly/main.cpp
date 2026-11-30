#include <iostream>
#include <memory>

struct Node { std::weak_ptr<Node> back; };
int main() {
    auto n = std::make_shared<Node>();
    std::weak_ptr<Node> watch = n;
    n->back = n;  // slabý zpětný odkaz
    n.reset();
    std::cout << watch.expired() << '\n';
}
