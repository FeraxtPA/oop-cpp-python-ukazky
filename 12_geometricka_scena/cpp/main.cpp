#include "scene.hpp"

#include <nlohmann/json.hpp>

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <functional>
#include <iomanip>
#include <iostream>
#include <map>
#include <sstream>

namespace {

using namespace scene;
using Json = nlohmann::json;

const Json& field(const Json& object, std::string_view name) {
    if (!object.is_object() || !object.contains(name)) {
        throw std::invalid_argument("missing field: " + std::string(name));
    }
    return object.at(name);
}

const Json& array_field(const Json& object, std::string_view name) {
    const auto& value = field(object, name);
    if (!value.is_array()) {
        throw std::invalid_argument(std::string(name) + " must be an array");
    }
    return value;
}

std::string text_field(const Json& object, const std::string& name) {
    const auto& value = field(object, name);
    if (!value.is_string()) {
        throw std::invalid_argument(name + " must be nonempty text on one line");
    }
    const auto& text = value.get_ref<const std::string&>();
    if (text.empty() || text.find_first_of("\r\n") != std::string::npos ||
        text.find('\0') != std::string::npos) {
        throw std::invalid_argument(name + " must be nonempty text on one line");
    }
    return text;
}

Dimension integer_field(const Json& object, const std::string& name, Dimension maximum) {
    const auto& value = field(object, name);
    if (value.is_number_integer()) {
        const auto numeric = value.get<double>();
        if (numeric >= 1 && numeric <= maximum) {
            return value.get<Dimension>();
        }
    }
    throw std::invalid_argument(name + " must be an integer from 1 to " + std::to_string(maximum));
}

using Builder = std::function<std::unique_ptr<Shape>(const Json&, LayerLink)>;
using Registry = std::map<std::string, Builder>;

class ShapeFactory {
    const Registry builders_;

public:
    explicit ShapeFactory(Registry builders) : builders_(std::move(builders)) {}

    std::unique_ptr<Shape> create(const Json& spec, LayerLink layer) const {
        const std::string type = text_field(spec, "type");
        const auto builder = builders_.find(type);
        if (builder == builders_.end()) {
            throw std::invalid_argument("unknown shape type: " + type);
        }
        return builder->second(spec, std::move(layer));
    }
};

ShapeFactory make_factory() {
    return ShapeFactory({
        {"square", [](const Json& spec, LayerLink layer) {
             const auto id = text_field(spec, "id");
             const auto side = integer_field(spec, "side", max_dimension);
             return std::make_unique<Square>(id, std::move(layer), side);
         }},
        {"rectangle", [](const Json& spec, LayerLink layer) {
             const auto id = text_field(spec, "id");
             const auto width = integer_field(spec, "width", max_dimension);
             const auto height = integer_field(spec, "height", max_dimension);
             return std::make_unique<Rectangle>(id, std::move(layer), width, height);
         }},
        {"triangle", [](const Json& spec, LayerLink layer) {
             const auto id = text_field(spec, "id");
             const auto base = integer_field(spec, "base", max_dimension);
             const auto height = integer_field(spec, "height", max_dimension);
             return std::make_unique<Triangle>(id, std::move(layer), base, height);
         }}
    });
}

Json read_config(const char* path) {
    std::ifstream input(path, std::ios::binary);
    if (!input) {
        throw std::runtime_error("cannot read input");
    }
    try {
        return Json::parse(input);
    } catch (const Json::exception&) {
        throw std::invalid_argument("invalid JSON");
    }
}

Layers load_layers(const Json& config, const ShapeFactory& factory) {
    Layers layers;
    for (const auto& spec : array_field(config, "layers")) {
        auto layer = std::make_shared<Layer>(text_field(spec, "name"));
        for (const auto& shape : array_field(spec, "shapes")) {
            auto item = factory.create(shape, layer);
            layer->add(std::move(item));
        }
        layers.push_back(std::move(layer));
    }
    return layers;
}

std::string csv_field(const std::string& text) {
    if (text.find_first_of(",\"") == std::string::npos) {
        return text;
    }
    std::string escaped = "\"";
    for (char ch : text) {
        if (ch == '"') {
            escaped += '"';
        }
        escaped += ch;
    }
    return escaped + '"';
}

std::string write_report(const char* path, const Dataset& data) {
    std::ofstream output(path, std::ios::binary);
    if (!output) {
        throw std::runtime_error("cannot write output");
    }
    output << "layer,id,type,area_before,area_after\n" << std::fixed << std::setprecision(1);
    double before = 0;
    double after = 0;
    for (const auto& row : data.rows()) {
        output << csv_field(row.layer) << ',' << csv_field(row.id) << ',' << row.kind
               << ',' << row.area_before << ',' << row.area_after << '\n';
        before += row.area_before;
        after += row.area_after;
    }
    output.close();
    if (!output) {
        throw std::runtime_error("cannot write output");
    }
    std::ostringstream summary;
    summary << "shapes=" << data.rows().size() << std::fixed << std::setprecision(1)
            << " before=" << before << " after=" << after;
    return summary.str();
}

}  // namespace

int main(int argc, char** argv) {
    if (argc != 3) {
        std::cerr << "Usage: scene INPUT.json OUTPUT.csv\n";
        return 2;
    }
    try {
        const auto config = read_config(argv[1]);
        const auto factor = integer_field(config, "scale", scene::max_scale);
        std::error_code path_error;
        if (std::filesystem::equivalent(argv[1], argv[2], path_error)) {
            throw std::invalid_argument("input and output must be different files");
        }
        auto layers = load_layers(config, make_factory());
        const std::vector<scene::LayerLink> observers(layers.begin(), layers.end());
        const auto data = scene::measure(layers, factor);
        layers.clear();
        const auto freed = std::count_if(observers.begin(), observers.end(),
                                         [](const auto& link) { return link.expired(); });
        std::cout << write_report(argv[2], data) << '\n';
        std::cout << "layers_released=" << freed << '/' << observers.size() << '\n';
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }
}
