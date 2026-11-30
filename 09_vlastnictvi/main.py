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

a = Square()
v: list[Shape] = [a]

print(int(v[0] is a))
del a
print(v[0].area())
