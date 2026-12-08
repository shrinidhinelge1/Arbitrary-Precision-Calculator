# Arbitrary Precision Calculator (APC)

A command-line calculator in C that performs **addition, subtraction, multiplication and division on integers of any size**, far beyond the limits of `int` or `long long`.

Each number is stored as a **doubly linked list**, with one decimal digit per node, and the arithmetic is done digit by digit, the same way you would by hand.

## Features

- Supports `+`, `-`, `*` and `/` on arbitrarily large integers
- Handles positive and negative operands (`-123`, `+45`)
- Removes leading zeros (`00012` is treated as `12`)
- Integer division (quotient only), with division-by-zero detection
- Validates all command-line input with clear error messages
- Frees all dynamically allocated memory (checked with AddressSanitizer)

## Project Structure

```
APC/
├── include/
│   └── apc.h          # Node structure, macros and function prototypes
├── src/
│   ├── main.c         # Entry point: validate → build lists → compute → print
│   ├── apc.c          # Validation, linked list utilities, sign handling
│   ├── add.c          # Addition
│   ├── sub.c          # Subtraction
│   ├── mul.c          # Multiplication
│   └── div.c          # Division
├── tests/
│   └── run_tests.sh   # Automated test cases
├── Makefile
└── README.md
```

## How It Works

| Operation | Method |
|-----------|--------|
| Addition | Add digits from the tail (least significant) towards the head, carrying over values above 9 |
| Subtraction | Subtract the smaller magnitude from the larger one, borrowing from the next non-zero digit |
| Multiplication | Long multiplication: build a partial product for each digit, shift it, and add it to a running total |
| Division | Long division: bring down one digit at a time and count how many times the divisor can be subtracted |

**Sign handling:** `a - b` is treated as `a + (-b)`. If both signs match, the magnitudes are added; otherwise the smaller is subtracted from the larger, and the result takes the sign of the larger. For `*` and `/`, the result sign is `sign1 × sign2`.

## Build and Run

**Requirements:** GCC and Make (Linux, macOS, or Windows with MinGW/WSL)

```bash
make                      # build the executable "apc"
./apc <operand1> <operator> <operand2>
make test                 # run all test cases
make clean                # remove build files
```

> Put `*` in quotes (`'*'`), otherwise the shell expands it into a list of file names.

## Examples

```bash
$ ./apc 123456789987654321 + 987654321123456790
1111111111111111111

$ ./apc 5 - 10
-5

$ ./apc 123456789012345678901234567890 '*' 987654321098765432109876543210
121932631137021795226185032733622923332237463801111263526900

$ ./apc 121932631124828532111263526900 / 9876543210
12345678901234567890

$ ./apc 12 / 0
Division by zero is not possible
```

## Concepts Used

Doubly linked lists · Dynamic memory allocation (`malloc` / `free`) · Pointers and pointers to pointers · Command-line arguments · Modular programming with multiple source files · Makefile

## Author

**Shrinidhi Nelge**: [GitHub](https://github.com/shrinidhinelge1)
