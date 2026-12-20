#!/bin/bash

echo "===== MiniSched Process Testing ====="

echo ""
echo "Test 1: Job Process EOF Handling"

./jobproc < /dev/null

if [ $? -eq 0 ]; then
    echo "PASS: Job process exited successfully on EOF"
else
    echo "FAIL: Job process EOF test failed"
fi

echo ""
echo "Test 2: Job Process Execution"

output=$(echo "RUN 5" | ./jobproc)

echo "$output"

if echo "$output" | grep -q "USED 5" &&
   echo "$output" | grep -q "DONE"; then
    echo "PASS: Job execution test"
else
    echo "FAIL: Job execution test"
fi

echo ""
echo "===== Testing Completed ====="
