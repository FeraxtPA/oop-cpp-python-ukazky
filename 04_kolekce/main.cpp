#include <iostream>
#include <utility>
#include <vector>

struct DataPoint { const int x; };
using Rows = std::vector<DataPoint>;

class Dataset {
    const Rows rows_;
public:
    explicit Dataset(Rows r)
        : rows_(std::move(r)) {}
    const Rows& rows() const { return rows_; }
};

int main() {
    const Dataset a(Rows{{3}});
    const Dataset b(Rows{{a.rows()[0].x + 2}});
    std::cout << a.rows()[0].x << ' ' << b.rows()[0].x << '\n';
}
