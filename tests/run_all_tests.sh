#!/bin/bash

BINARY="./Graph_Coloring_DA"
RANGES="datasets/basic/ranges/ranges6.txt"

run_test() {
    local alg_name=$1
    local reg_file=$2
    local expected=$3

    echo "Testing $alg_name..."
    ./Graph_Coloring_DA -b $RANGES $reg_file /tmp/test_output_alloc.txt > /tmp/test_output.txt 2> /tmp/test_error.txt
    
    if grep -q "Run Successful!" /tmp/test_output.txt && [ "$expected" == "success" ]; then
        echo "$alg_name: PASSED (Success)"
    elif grep -q "Error" /tmp/test_error.txt && [ "$expected" == "fail" ]; then
        echo "$alg_name: PASSED (Fail)"
    else
        echo "$alg_name: FAILED"
        cat /tmp/test_error.txt
        cat /tmp/test_output.txt
    fi
}

run_test "Basic (2 reg - Should Fail)" "tests/registers/basic_fail.txt" "fail"
run_test "Spilling (2 reg - Should Succeed)" "tests/registers/spilling_test.txt" "success"
run_test "Splitting (2 reg - Should Succeed)" "tests/registers/splitting_test.txt" "success"
run_test "Free (Should Succeed)" "tests/registers/free_test.txt" "success"
