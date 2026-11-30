#pragma once

#include <cstdint>
#include <memory>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace scene {

using Dimension = std::int64_t;
constexpr Dimension max_dimension = 1'000'000;
constexpr Dimension max_scale = 1'000;

inline Dimension dimension(Dimension value, std::string_view name) {
    if (value < 1 || value > max_dimension) {
        throw std::invalid_argument(std::string(name) + " must be an integer from 1 to 1000000");
    }
    return value;
}

inline Dimension scale_factor(Dimension value) {
    if (value < 1 || value > max_scale) {
        throw std::invalid_argument("scale must be an integer from 1 to 1000");
    }
    return value;
}

// Geometry can refer to its layer without owning it.
class Layer;
using LayerLink = std::weak_ptr<const Layer>;

class Shape {
    const std::string id_;
    const LayerLink layer_;

protected:
    Shape(std::string id, LayerLink layer)
        : id_(std::move(id)), layer_(std::move(layer)) {}

    const LayerLink& layer_link() const { return layer_; }

public:
    virtual ~Shape() = default;

    const std::string& id() const { return id_; }
    std::shared_ptr<const Layer> layer() const { return layer_.lock(); }

    virtual std::string_view kind() const = 0;
    virtual double area() const = 0;
    virtual std::unique_ptr<Shape> scaled(Dimension factor) const = 0;
};

class Square final : public Shape {
    const Dimension side_;

public:
    Square(std::string id, LayerLink layer, Dimension side)
        : Shape(std::move(id), std::move(layer)), side_(dimension(side, "side")) {}

    std::string_view kind() const override { return "square"; }
    double area() const override { return static_cast<double>(side_ * side_); }

    std::unique_ptr<Shape> scaled(Dimension factor) const override {
        factor = scale_factor(factor);
        return std::make_unique<Square>(id(), layer_link(), side_ * factor);
    }
};

class Rectangle final : public Shape {
    const Dimension width_;
    const Dimension height_;

public:
    Rectangle(std::string id, LayerLink layer, Dimension width, Dimension height)
        : Shape(std::move(id), std::move(layer)),
          width_(dimension(width, "width")), height_(dimension(height, "height")) {}

    std::string_view kind() const override { return "rectangle"; }
    double area() const override { return static_cast<double>(width_ * height_); }

    std::unique_ptr<Shape> scaled(Dimension factor) const override {
        factor = scale_factor(factor);
        return std::make_unique<Rectangle>(id(), layer_link(), width_ * factor, height_ * factor);
    }
};

class Triangle final : public Shape {
    const Dimension base_;
    const Dimension height_;

public:
    Triangle(std::string id, LayerLink layer, Dimension base, Dimension height)
        : Shape(std::move(id), std::move(layer)),
          base_(dimension(base, "base")), height_(dimension(height, "height")) {}

    std::string_view kind() const override { return "triangle"; }
    double area() const override { return static_cast<double>(base_ * height_) / 2.0; }

    std::unique_ptr<Shape> scaled(Dimension factor) const override {
        factor = scale_factor(factor);
        return std::make_unique<Triangle>(id(), layer_link(), base_ * factor, height_ * factor);
    }
};

// The list of shapes is assembled when the scene is loaded.
class Layer {
    const std::string name_;
    std::vector<std::unique_ptr<Shape>> shapes_;

public:
    explicit Layer(std::string name) : name_(std::move(name)) {}

    void add(std::unique_ptr<Shape> shape) {
        shapes_.push_back(std::move(shape));
    }

    const std::string& name() const { return name_; }
    const std::vector<std::unique_ptr<Shape>>& shapes() const { return shapes_; }
};

struct DataPoint {
    const std::string layer;
    const std::string id;
    const std::string kind;
    const double area_before;
    const double area_after;
};

using Rows = std::vector<DataPoint>;

class Dataset {
    const Rows rows_;

public:
    explicit Dataset(Rows rows) : rows_(std::move(rows)) {}
    const Rows& rows() const { return rows_; }
};

using Layers = std::vector<std::shared_ptr<const Layer>>;

inline Dataset measure(const Layers& layers, Dimension factor) {
    scale_factor(factor);
    Rows rows;
    for (const auto& layer : layers) {
        for (const auto& shape : layer->shapes()) {
            const auto parent = shape->layer();
            if (!parent || parent != layer) {
                throw std::logic_error("shape does not belong to its layer");
            }
            const auto scaled = shape->scaled(factor);
            rows.push_back({
                parent->name(), shape->id(), std::string(shape->kind()),
                shape->area(), scaled->area()
            });
        }
    }
    return Dataset(std::move(rows));
}

}  // namespace scene
