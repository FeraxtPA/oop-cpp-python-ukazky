class Counter:
    def __init__(self):
        self.value = 0

    def tick(self):
        self.value += 1

a, b = Counter(), Counter()
a.tick()
print(a.value, b.value)
