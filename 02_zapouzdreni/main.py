class Circle:
    def __init__(self, r: int):
        if r < 0:
            raise ValueError("r")
        self._radius = r

    @property
    def radius(self) -> int:
        return self._radius

try:
    Circle(-1)
except ValueError:
    print("chyba")
print(Circle(3).radius)
