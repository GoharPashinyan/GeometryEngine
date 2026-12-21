#!/bin/bash

passed=0
failed=0

for test in integration_tests/tests/*_test.js; do
    echo "Running $test"

    if node "$test"; then
        ((passed++))
    else
        ((failed++))
    fi

    echo "--------------------------------"
done

echo "Integration Test Summary"
echo "Total test files: $((passed + failed))"
echo "Passed test files: $passed"
echo "Failed test files: $failed"

if [ "$failed" -gt 0 ]; then
    exit 1
fi

