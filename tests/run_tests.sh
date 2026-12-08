#!/bin/bash
# Simple test runner for APC.  Usage: ./tests/run_tests.sh

BIN=./apc
pass=0
fail=0

check() {
    local expected="$1"; shift
    local actual
    actual=$("$BIN" "$@" 2>&1 | head -n 1)
    if [ "$actual" == "$expected" ]; then
        pass=$((pass + 1))
    else
        fail=$((fail + 1))
        echo "FAIL: $* -> got '$actual', expected '$expected'"
    fi
}

# Addition
check "579"                     123 + 456
check "1000"                    999 + 1
check "1111111111111111111"     123456789987654321 + 987654321123456790
check "-2"                      -5 + 3

# Subtraction
check "99"                      100 - 1
check "-5"                      5 - 10
check "0"                       10 - 10
check "15"                      10 - -5

# Multiplication
check "56088"                   123 '*' 456
check "-36"                     -12 '*' 3
check "121932631137021795226185032733622923332237463801111263526900" \
      123456789012345678901234567890 '*' 987654321098765432109876543210

# Division
check "100"                     1000 / 10
check "2"                       7 / 3
check "0"                       5 / 10
check "-4"                      -12 / 3
check "12345678901234567890"    121932631124828532111263526900 / 9876543210

# Zero operands
check "5"                       0 + 5
check "0"                       5 '*' 0
check "0"                       -5 '*' 0
check "0"                       0 / 5
check "0"                       000 - 0

# Leading zeros
check "15"                      00012 + 3

# Invalid input
check "Invalid number of arguments"       12 +
check "Invalid operand1"                  12a + 3
check "Invalid operator"                  12 x 3
check "Invalid operand2"                  12 + -
check "Division by zero is not possible"  12 / 000

echo "Passed: $pass  Failed: $fail"
[ "$fail" -eq 0 ]
