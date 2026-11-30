# Ukázky OOP v C++ a Pythonu

## C++

Pro jednotlivé příklady stačí překladač s podporou C++17. Z kořenové složky repozitáře můžeš například přeložit ukázku neměnnosti:

```sh
cd 03_nemennost
g++ -std=c++17 main.cpp -o priklad
```

Na Windows spusť `.\priklad.exe`, na Linuxu a macOS `./priklad`. S Clangem použij místo `g++` příkaz `clang++`. Jen v ukázce `08_tovarna` přidej k překladu `-I../third_party` kvůli přiložené knihovně JSON.

Pokud chceš sestavit všech 11 příkladů najednou, můžeš v kořenové složce použít CMake 3.16 nebo novější:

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
