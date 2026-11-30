from __future__ import annotations

import csv
import json
from collections.abc import Callable
from pathlib import Path
import sys
import weakref

from scene import (
    MAX_DIMENSION,
    MAX_SCALE,
    Dataset,
    Layer,
    Rectangle,
    Shape,
    Square,
    Triangle,
    integer,
    measure,
)


def field(spec: object, name: str) -> object:
    if not isinstance(spec, dict) or name not in spec:
        raise ValueError(f"missing field: {name}")
    return spec[name]


def array_field(spec: object, name: str) -> list[object]:
    value = field(spec, name)
    if not isinstance(value, list):
        raise ValueError(f"{name} must be an array")
    return value


def text_field(spec: object, name: str) -> str:
    value = field(spec, name)
    if not isinstance(value, str) or not value or any(ch in value for ch in "\r\n\0"):
        raise ValueError(f"{name} must be nonempty text on one line")
    try:
        value.encode("utf-8")
    except UnicodeEncodeError as error:
        raise ValueError("invalid JSON") from error
    return value


Builder = Callable[[object, weakref.ReferenceType[Layer]], Shape]


class ShapeFactory:
    def __init__(self) -> None:
        self._builders: dict[str, Builder] = {}

    def register(self, name: str) -> Callable[[Builder], Builder]:
        def add(build: Builder) -> Builder:
            self._builders[name] = build
            return build
        return add

    def create(self, spec: object, layer: Layer) -> Shape:
        kind = text_field(spec, "type")
        build = self._builders.get(kind)
        if build is None:
            raise ValueError(f"unknown shape type: {kind}")
        return build(spec, weakref.ref(layer))


factory = ShapeFactory()


@factory.register("square")
def make_square(spec: object, layer: weakref.ReferenceType[Layer]) -> Shape:
    identifier = text_field(spec, "id")
    side = integer(field(spec, "side"), "side", MAX_DIMENSION)
    return Square(identifier, layer, side)


@factory.register("rectangle")
def make_rectangle(spec: object, layer: weakref.ReferenceType[Layer]) -> Shape:
    identifier = text_field(spec, "id")
    width = integer(field(spec, "width"), "width", MAX_DIMENSION)
    height = integer(field(spec, "height"), "height", MAX_DIMENSION)
    return Rectangle(identifier, layer, width, height)


@factory.register("triangle")
def make_triangle(spec: object, layer: weakref.ReferenceType[Layer]) -> Shape:
    identifier = text_field(spec, "id")
    base = integer(field(spec, "base"), "base", MAX_DIMENSION)
    height = integer(field(spec, "height"), "height", MAX_DIMENSION)
    return Triangle(identifier, layer, base, height)


def invalid_constant(_: str) -> object:
    raise ValueError("invalid JSON")


def read_config(path: Path) -> object:
    try:
        with path.open(encoding="utf-8-sig") as file:
            config = json.load(file, parse_constant=invalid_constant)
        return config
    except OSError as error:
        raise ValueError("cannot read input") from error
    except (ValueError, RecursionError) as error:
        raise ValueError("invalid JSON") from error


def load_layers(config: object) -> list[Layer]:
    layers: list[Layer] = []
    for spec in array_field(config, "layers"):
        layer = Layer(text_field(spec, "name"))
        for shape in array_field(spec, "shapes"):
            layer.add(factory.create(shape, layer))
        layers.append(layer)
    return layers


def same_file(input_path: Path, output_path: Path) -> bool:
    try:
        return input_path.samefile(output_path)
    except OSError:
        return False


def write_report(path: Path, data: Dataset) -> str:
    before = after = 0.0
    try:
        with path.open("w", encoding="utf-8", newline="") as file:
            writer = csv.writer(file, lineterminator="\n")
            writer.writerow(("layer", "id", "type", "area_before", "area_after"))
            for row in data.rows:
                writer.writerow((
                    row.layer, row.id, row.kind,
                    f"{row.area_before:.1f}", f"{row.area_after:.1f}",
                ))
                before += row.area_before
                after += row.area_after
    except OSError as error:
        raise ValueError("cannot write output") from error
    return f"shapes={len(data.rows)} before={before:.1f} after={after:.1f}"


def main(args: list[str]) -> int:
    if len(args) != 2:
        print("Usage: scene INPUT.json OUTPUT.csv", file=sys.stderr)
        return 2
    input_path, output_path = map(Path, args)
    try:
        config = read_config(input_path)
        factor = integer(field(config, "scale"), "scale", MAX_SCALE)
        if same_file(input_path, output_path):
            raise ValueError("input and output must be different files")
        layers = load_layers(config)
        observers = [weakref.ref(layer) for layer in layers]
        data = measure(layers, factor)
        layers.clear()
        freed = sum(observer() is None for observer in observers)
        print(write_report(output_path, data))
        print(f"layers_released={freed}/{len(observers)}")
    except ValueError as error:
        print(f"Error: {error}", file=sys.stderr)
        return 1
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
