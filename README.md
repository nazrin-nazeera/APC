# Arbitrary Precision Calculator (C)

A command-line calculator written in C that adds, subtracts, multiplies and divides numbers of **any length**, like the Linux `bc` command. Every number is stored in a **doubly linked list**, one digit per node, so results are not limited by the range of `int` or `long`.

## Build and Run

```bash
make
./a.out <operand1> <operator> <operand2>
```

Operators: `+` `-` `x` `/` (use `x` for multiplication, because the shell expands `*`). Negative operands are supported, for example `-10 + 20`.

## Examples

| Command | Result |
|---|---|
| `./a.out 123 + 68` | `191` |
| `./a.out 10 - 20` | `-10` |
| `./a.out -123 x -2` | `246` |
| `./a.out 122307 / 61` | `2005` |
| `./a.out 99999999999999999999 + 1` | `100000000000000000000` |
| `./a.out 5 / 0` | `Error : Division by zero is undefined` |

## Skills Demonstrated

**Data structures (doubly linked list)**, C programming, pointers and dynamic memory (`malloc` / `free`), multi-file projects with headers, Makefile, command-line arguments, input validation.

## Files

`main.c`, `apc.c` (list functions and validation), `sign.c` (sign handling), `add.c`, `sub.c`, `mul.c`, `div.c`, `apc.h`, `Makefile`