# interpretor pseudocod

Un interpretor de pseudocod in romana. Nu e vibecodat (human-slop).
Este format dintr-un lexer (tokenizer), un parser care formeaza un Abstract Syntax Tree (mai multe defapt) si un interpretor propriu-zis.
Are si o aplicatie in alt repo (https://github.com/luca-72/pscode-editor).

## Build

```sh
g++ -std=c++17 -Wall -Wextra -Iinclude src/lexer.cpp src/parser.cpp src/interpreter.cpp -o interpreter
```

## Run

Creati un fisier `pseudocod.txt` in folder-ul in care lucrati, apoi rulati:

```sh
./interpreter
```
