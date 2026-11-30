from typing import Protocol

class Shape(Protocol):
    def area(self) -> int: ...

class Square:
    side = 3
    def area(self) -> int:
        return self.side ** 2

shape: Shape = Square()
print(shape.area())
