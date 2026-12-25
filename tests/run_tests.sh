#!/bin/bash
# Builds the program, types answers into it and compares what it prints.
# Extra arguments go to the compiler, for example:
#   bash tests/run_tests.sh -fsanitize=address,undefined

cd "$(dirname "$0")/.." || exit 1
folder=$(mktemp -d)
trap 'rm -rf "$folder"' EXIT
g++ -std=c++17 -Wall -Wextra -Wpedantic -Werror "$@" -o "$folder/bank" dsa_project.cpp || exit 1

passed=0
failed=0

# check NAME INPUT EXPECTED
# The menu, the prompts and blank lines are removed before comparing.
check() {
    printf '%b' "$2" | timeout 5 "$folder/bank" 2>&1 | head -c 20000 > "$folder/output"
    status=${PIPESTATUS[1]}
    actual=$(sed -e 's/Enter [^:]*: //g' -e '/^Simple Banking System:$/d' \
                 -e '/^[1-4]\. /d' -e '/^$/d' "$folder/output")
    if [ "$status" -eq 0 ] && [ "$actual" = "$3" ]; then
        passed=$((passed + 1))
        echo "ok    $1"
    else
        failed=$((failed + 1))
        echo "FAIL  $1 (exit status $status)"
        diff <(echo "$3") <(echo "$actual") | head -8
    fi
}

check "customers are served first in, first out" \
"1\n5\nAsha Rao\n1\n7\nRavi\n3\n2\n2\n4\n" \
"Customer added: Asha Rao (ID: 5)
Customer added: Ravi (ID: 7)
Current queue of customers:
Customer ID: 5, Name: Asha Rao
Customer ID: 7, Name: Ravi
Serving customer: Asha Rao (ID: 5)
Serving customer: Ravi (ID: 7)
Exiting..."

check "an emptied queue says so and can be used again" \
"1\n5\nAsha\n2\n2\n3\n1\n7\nRavi\n3\n4\n" \
"Customer added: Asha (ID: 5)
Serving customer: Asha (ID: 5)
No customers in the queue.
No customers in the queue.
Customer added: Ravi (ID: 7)
Current queue of customers:
Customer ID: 7, Name: Ravi
Exiting..."

check "a menu choice that is not 1 to 4 is refused once" \
"abc\n2x\n9\n\n4\n" \
"Invalid choice, please try again.
Invalid choice, please try again.
Invalid choice, please try again.
Invalid choice, please try again.
Exiting..."

check "end of input at the menu exits" "" "Exiting..."

check "end of input while adding a customer exits" "1\n5\n" \
"Name cannot be empty.
Exiting..."

bad_id="Invalid ID. Use a whole number from 1 to 999999999."
check "a bad ID is refused" \
"1\nabc\n1\n5x\n1\n0\n1\n-3\n1\n99999999999\n1\n\n3\n4\n" \
"$bad_id
$bad_id
$bad_id
$bad_id
$bad_id
$bad_id
No customers in the queue.
Exiting..."

check "the largest ID is stored exactly" "1\n999999999\nAsha\n4\n" \
"Customer added: Asha (ID: 999999999)
Exiting..."

check "an empty name is refused" "1\n5\n\n1\n5\n   \n3\n4\n" \
"Name cannot be empty.
Name cannot be empty.
No customers in the queue.
Exiting..."

name99=$(printf 'A%.0s' {1..99})
check "a long name is cut to 99 characters" "1\n5\n${name99}BCD\n3\n4\n" \
"Customer added: $name99 (ID: 5)
Current queue of customers:
Customer ID: 5, Name: $name99
Exiting..."

echo "$passed passed, $failed failed"
[ "$failed" -eq 0 ]
