# Ukázky OOP v C++ a Pythonu

## C++

Potřebuješ překladač s podporou C++17 a CMake 3.16 nebo novější. V kořenové složce sestav všechny ukázky:

```sh
cmake -S . -B build
cmake --build build --config Release
```

Ve složce `build` (u Visual Studia v `build/Release`) najdeš programy `priklad01` až `priklad11`. Desátý spusť ze složky `10_prostredky`, kde leží `zprava.txt`.

## Python

Použij Python 3.10 nebo novější. Přejdi do složky příkladu a spusť ho:

```sh
cd 03_nemennost
python main.py
```

Na Windows můžeš použít také `py -3 main.py`, na Linuxu a macOS `python3 main.py`.
