#!/usr/bin/env bash

PROGRAM=${1:-./numguesser}
RED=$'\033[31m'
GREEN=$'\033[32m'
RESET=$'\033[0m'
passed=0
failed=0

if [[ ! -x "$PROGRAM" ]]; then
  printf 'Executable not found: %s\n' "$PROGRAM" >&2
  exit 1
fi

run_test()
{
  local name=$1 expected_code=$2 expected_output=$3 input=$4
  shift 4
  local output code

  output=$(printf '%s' "$input" | "$PROGRAM" "$@" 2>&1)
  code=$?

  printf '%-40s ' "$name"
  if [[ $code -eq $expected_code && "$output" == *"$expected_output"* ]]; then
    printf '%sPASS%s\n' "$GREEN" "$RESET"
    ((passed += 1))
  else
    printf '%sFAIL%s\n' "$RED" "$RESET"
    printf '  Expected exit code: %s\n  Actual exit code:   %s\n' "$expected_code" "$code"
    printf '  Expected text:\n%s\n  Actual output:\n%s\n' "$expected_output" "$output"
    ((failed += 1))
  fi
}

# Command-line arguments
run_test 'Short help' 0 'A simple game' '' -h
run_test 'Long help' 0 'A simple game' '' --help
run_test 'One argument' 1 'numguesser:' '' 1
run_test 'Too many arguments' 1 'numguesser:' '' 1 2 3
run_test 'Invalid start' 1 'wrong start number' '' abc 100
run_test 'Invalid end' 1 'wrong end number' '' 1 abc
run_test 'Empty start' 1 'wrong start number' '' '' 100
run_test 'Empty end' 1 'wrong end number' '' 1 ''
run_test 'Trailing characters' 1 'wrong start number' '' 1abc 100
run_test 'Start overflow' 1 'wrong start number' '' 999999999999999999999999999999 100
run_test 'End overflow' 1 'wrong end number' '' 1 999999999999999999999999999999
run_test 'Invalid range' 1 'is invalid' '' 100 1

# Gameplay: check the guessed number and successful completion together.
success='Great! Hope you had fun. See you later!'
run_test 'Default range: guess 42' 0 "Is your number 42?"$'\n'"$success" $'no\nyes\nyes\nno\nyes\nno\nno\nyes\n'
run_test 'Single number' 0 "Is your number 42?"$'\n'"$success" $'yes\n' 42 42
run_test 'Two numbers: lower' 0 "Is your number 5?"$'\n'"$success" $'no\nyes\n' 5 6
run_test 'Two numbers: upper' 0 "Is your number 6?"$'\n'"$success" $'yes\nyes\n' 5 6
run_test 'Negative range' 0 "Is your number -5?"$'\n'"$success" $'yes\nyes\n' -6 -5
run_test 'Range crossing zero' 0 "Is your number 0?"$'\n'"$success" $'no\nyes\nyes\n' -2 2
run_test 'Minimum number' 0 "Is your number 1?"$'\n'"$success" $'no\nno\nno\nyes\n' 1 8
run_test 'Maximum number' 0 "Is your number 8?"$'\n'"$success" $'yes\nyes\nyes\nyes\n' 1 8
run_test 'Wrong answer then retry' 0 $'wrong input, try again\nIs your number greater than 1?\nIs your number 2?\n'"$success" $'maybe\nyes\nyes\n' 1 2
run_test 'Empty answer then retry' 0 $'wrong input, try again\nIs your number 42?\n'"$success" $'\nyes\n' 42 42
run_test 'Rejected final guess' 1 "I give up, you're a liar!" $'no\n' 42 42
run_test 'EOF at first question' 1 'Input ended.' ''
run_test 'EOF during game' 1 'Input ended.' $'yes\n' 1 8
printf -v long_input '%256s' ''
run_test 'Too long answer' 1 "You're trying to hack me!" "$long_input"$'\n' 42 42

# A valid final line without a newline is accepted only after the EOF fix.
run_test 'Answer without final newline' 0 "Is your number 42?"$'\n'"$success" 'yes' 42 42

printf '\n%sPassed: %d%s | %sFailed: %d%s | Total: %d\n' \
  "$GREEN" "$passed" "$RESET" "$RED" "$failed" "$RESET" "$((passed + failed))"

((failed == 0))
