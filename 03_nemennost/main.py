from dataclasses import dataclass

@dataclass(frozen=True)
class Point:
    x: int

    def shifted(self, dx: int) -> "Point":
        return Point(self.x + dx)

a = Point(3)
b = a.shifted(2)
print(a.x, b.x)
