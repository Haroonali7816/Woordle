***Wordle in C — Terminal + Quantum Mode***

 A compact C implementation of Wordle, featuring fast dictionary lookups via a trie structure, precise feedback logic, and an optional quantum mode with dual secret words. The project runs fully in the terminal and supports both normal and extended gameplay.

**Features**

 - Trie-based dictionary for efficient word validation

 - Uniform random word selection from the dictionary

 - Accurate Wordle feedback with colored Unicode squares

 - Interactive terminal gameplay with input validation

 - Quantum Wordle: two-word secret state with special feedback symbols

 - Clean, modular C code with careful memory management

 **Quick Start**
 
 ```
make
./bin/wordle_debug 5 data/5.txt       # Normal Wordle
./bin/wordle_debug 5 data/5.txt 1     # Quantum Wordle
 ```
**Highlights**

 - Linear-time feedback algorithm

 - Robust handling of repeated letters

 - Fully tested with sanitizer-safe memory usage

  
