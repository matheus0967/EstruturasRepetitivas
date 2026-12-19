#!/bin/sh
# Compiles estruturas.c with warnings as errors and checks valid,
# invalid and edge-case input. Run from the repository root:
#   sh tests/test_estruturas.sh
set -eu

CC=${CC:-cc}
BIN=$(mktemp)
trap 'rm -f "$BIN"' EXIT

"$CC" -std=c11 -Wall -Wextra -Wpedantic -Werror estruturas.c -o "$BIN" -lm

pass=0
check() {
    name=$1 input=$2 expected=$3
    output=$(printf '%s' "$input" | "$BIN")
    case "$output" in
        *"$expected"*) pass=$((pass + 1)); echo "ok - $name" ;;
        *) echo "FAIL - $name: expected to contain '$expected', got:"; echo "$output"; exit 1 ;;
    esac
}

check "0 C is 32 F"            '0
n
' "Equivalente em Fahrenheit: 32.0"
check "100 C is 212 F"         '100
n
' "Equivalente em Fahrenheit: 212.0"
check "-40 C is -40 F"         '-40
n
' "Equivalente em Fahrenheit: -40.0"
check "absolute zero accepted" '-273.15
n
' "Equivalente em Fahrenheit: -459.7"
check "below absolute zero rejected, then valid input works" '-300
0
n
' "zero absoluto"
check "non-numeric input rejected, then valid input works" 'abc
0
n
' "Entrada invalida"
check "nan rejected"           'nan
0
n
' "numero finito"
check "inf rejected"           'inf
0
n
' "numero finito"
check "trailing junk rejected" '10abc
0
n
' "Entrada invalida"
check "uppercase S repeats"    '100
S
0
n
' "Equivalente em Fahrenheit: 32.0"
check "invalid answer reprompts" '0
x
n
' "Responda apenas s ou n."
check "EOF ends cleanly"       '' "Digite a temperatura em Celsius: "

echo "All $pass tests passed."
