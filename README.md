# Roxy

A simple command-line calculator written in C++20.

## Build

Requires CMake (4.4+) and a C++20 compiler.

```sh
cmake -B build
cmake --build build
```

## Usage

```sh
./build/Roxy
```

Type an expression and press Enter to evaluate. Backspace deletes a character, and Esc quits.

```
2+3*4
```

Supported operators: `+`, `-`, `*`, `/`, `:`, `^`, parentheses `()`, and `x`/`X` as multiplication.

## Arch Linux

```sh
makepkg -si
```
