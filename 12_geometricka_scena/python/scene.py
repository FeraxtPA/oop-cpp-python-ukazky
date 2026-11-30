from __future__ import annotations

from dataclasses import dataclass, replace
from typing import ClassVar, Protocol
from weakref import ReferenceType

MAX_DIMENSION = 1_000_000
MAX_SCALE = 1_000


def integer(value: object, name: str, maximum: int) -> int:
    if type(value) is not int or not 1 <= value <= maximum:
        raise ValueError(f"{name} must be an integer from 1 to {maximum}")
    return value


class Shape(Protocol):
    @property
    def id(self) -> str: ...

    @property
    def kind(self) -> str: ...

    def layer(self) -> Layer | None: ...
    def area(self) -> float: ...
    def scaled(self, factor: int) -> Shape: ...


@dataclass(frozen=True)
class ShapeData:
    id: str
    _layer: ReferenceType[Layer]

    def layer(self) -> Layer | None:
        return self._layer()


@dataclass(frozen=True)
class Square(ShapeData):
    side: int
    kind: ClassVar[str] = "square"

    def __post_init__(self) -> None:
        integer(self.side, "side", MAX_DIMENSION)

    def area(self) -> float:
        return float(self.side * self.side)

    def scaled(self, factor: int) -> Square:
        factor = integer(factor, "scale", MAX_SCALE)
        return replace(self, side=self.side * factor)


@dataclass(frozen=True)
class Rectangle(ShapeData):
    width: int
    height: int
    kind: ClassVar[str] = "rectangle"

    def __post_init__(self) -> None:
        integer(self.width, "width", MAX_DIMENSION)
        integer(self.height, "height", MAX_DIMENSION)

    def area(self) -> float:
        return float(self.width * self.height)

    def scaled(self, factor: int) -> Rectangle:
        factor = integer(factor, "scale", MAX_SCALE)
        return replace(self, width=self.width * factor, height=self.height * factor)


@dataclass(frozen=True)
class Triangle(ShapeData):
    base: int
    height: int
    kind: ClassVar[str] = "triangle"

    def __post_init__(self) -> None:
        integer(self.base, "base", MAX_DIMENSION)
        integer(self.height, "height", MAX_DIMENSION)

    def area(self) -> float:
        return self.base * self.height / 2

    def scaled(self, factor: int) -> Triangle:
        factor = integer(factor, "scale", MAX_SCALE)
        return replace(self, base=self.base * factor, height=self.height * factor)


class Layer:
    """The list of shapes is assembled when the scene is loaded."""

    def __init__(self, name: str) -> None:
        self._name = name
        self._shapes: list[Shape] = []

    @property
    def name(self) -> str:
        return self._name

    @property
    def shapes(self) -> tuple[Shape, ...]:
        return tuple(self._shapes)

    def add(self, shape: Shape) -> None:
        self._shapes.append(shape)


@dataclass(frozen=True)
class DataPoint:
    layer: str
    id: str
    kind: str
    area_before: float
    area_after: float


@dataclass(frozen=True)
class Dataset:
    rows: tuple[DataPoint, ...]


def measure(layers: list[Layer], factor: int) -> Dataset:
    integer(factor, "scale", MAX_SCALE)
    rows: list[DataPoint] = []
    for layer in layers:
        for shape in layer.shapes:
            parent = shape.layer()
            if parent is not layer:
                raise ValueError("shape does not belong to its layer")
            scaled = shape.scaled(factor)
            rows.append(DataPoint(
                parent.name, shape.id, shape.kind, shape.area(), scaled.area(),
            ))
    return Dataset(tuple(rows))
