from dataclasses import dataclass

@dataclass(frozen=True)
class DataPoint:
    x: int

@dataclass(frozen=True)
class Dataset:
    rows: tuple[DataPoint, ...]

a = Dataset((DataPoint(3),))
b = Dataset(tuple(DataPoint(p.x + 2) for p in a.rows))
print(a.rows[0].x, b.rows[0].x)
