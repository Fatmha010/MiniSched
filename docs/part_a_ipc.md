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
Part A: Processes & IPC

Part A: Processes & IPC

1. Closing Unused Pipe Ends

In inter-process communication, unused pipe ends must be closed properly. If a process keeps an unused write end open, the reader may not receive EOF even after the actual writer exits. Similarly, unused read ends should be closed to avoid unnecessary resources and unexpected SIGPIPE behavior when writing without readers.

2. SIGPIPE and EOF Handling

SIGPIPE is a signal generated when a process writes to a pipe or FIFO that has no readers. In our job process, SIGPIPE is ignored so the program can handle failed output operations safely. EOF occurs when no more input is available. The job process uses getline() and exits cleanly when EOF is received.

3. Why Plain POD Structures Are Used in Shared Memory

Plain POD (Plain Old Data) structures are used in shared memory because they contain simple data members and do not depend on process-specific memory addresses. Pointers are avoided because different processes may map shared memory at different virtual addresses. Therefore, fixed-size data structures make communication between processes safer and simpler.

4. Testing Results

The job process was tested using the following commands:

- "echo "RUN 5" | ./jobproc"
- "./jobproc < /dev/null"
- "bash tests/zombie_orphan.sh"

Expected output for RUN 5:

USED 5
DONE

The EOF test verifies that the process exits successfully when no input is available.

5. Conclusion

Part A implements the basic process communication components of MiniSched. It uses shared memory, FIFO communication and job process execution. The testing script checks job execution and EOF handling. Further integration testing is required to verify zombie cleanup and communication with the complete scheduler.
