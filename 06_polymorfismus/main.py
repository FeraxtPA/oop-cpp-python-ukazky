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

def show(shapes: list[Shape]) -> None:
    for s in shapes:
        print(s.area())

show([Square(), Rectangle()])
