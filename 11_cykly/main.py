import gc
import weakref

class Node:
    pass

n = Node()
watch = weakref.ref(n)
n.back = n  # silný odkaz na sebe
del n
gc.collect()
print(int(watch() is None))
