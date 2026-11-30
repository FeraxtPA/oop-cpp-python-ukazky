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

def show(s: Shape) -> None:
    print(s.area())

class Label:
    pass

# show(Label())  # chybí metoda area()

show(Square())
# Odkomentujte pro porovnání statické kontroly a běhu.
# show(Label())
