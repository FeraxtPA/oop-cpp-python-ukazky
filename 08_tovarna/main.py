from typing import Protocol

class Shape(Protocol):
    def area(self) -> int: ...

class Square:
    side = 3
    def area(self) -> int:
        return self.side ** 2

class Rectangle:
    width, height = 2, 3
    def area(self) -> int:
        return self.width * self.height

import json
from collections.abc import Callable

Builder = Callable[[], Shape]

class ShapeFactory:
    def __init__(self):
        self.builders: dict[str, Builder] = {}

    def register(self, name: str):
        def add(build: Builder) -> Builder:
            self.builders[name] = build
            return build
        return add

    def create(self, name: str) -> Shape:
        return self.builders[name]()

factory = ShapeFactory()

@factory.register("square")
def make_square() -> Shape:
    return Square()

config = json.loads('{"type":"square"}')
print(factory.create(config["type"]).area())
