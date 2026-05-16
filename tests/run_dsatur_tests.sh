#!/bin/bash

BINARY="./Graph_Coloring_DA"

run_test() {
    local alg_name=$1
    local ranges_file=$2
    local reg_file=$3
    local expected=$4

    echo "Testing $alg_name..."
    ./Graph_Coloring_DA -b $ranges_file $reg_file /tmp/test_output_alloc.txt > /tmp/test_output.txt 2> /tmp/test_error.txt
    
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

echo "=== DSatur Tests ==="
run_test "Bipartite (Basic, 2 Reg -> Fail)" "datasets/basic/ranges/bipartite_dsatur.txt" "tests/registers/dsatur_bipartite_basic.txt" "fail"
run_test "Bipartite (Free, 2 Reg -> Success)" "datasets/basic/ranges/bipartite_dsatur.txt" "tests/registers/dsatur_bipartite_free.txt" "success"

# Prism/other/wheel: live-range interference graphs are 3-colorable with K=3 (basic simplify succeeds).
run_test "Prism (Basic, 3 Reg -> Success)" "datasets/basic/ranges/prism_dsatur.txt" "tests/registers/dsatur_prism_basic.txt" "success"
run_test "Prism (Free, 3 Reg -> Success)" "datasets/basic/ranges/prism_dsatur.txt" "tests/registers/dsatur_prism_free.txt" "success"

run_test "Other (Basic, 3 Reg -> Success)" "datasets/basic/ranges/other_dsatur.txt" "tests/registers/dsatur_other_basic.txt" "success"
run_test "Other (Free, 3 Reg -> Success)" "datasets/basic/ranges/other_dsatur.txt" "tests/registers/dsatur_other_free.txt" "success"


run_test "Wheel (Basic, 3 Reg -> Success)" "datasets/basic/ranges/wheel_dsatur.txt" "tests/registers/dsatur_wheel_basic.txt" "success"
run_test "Wheel (Free, 3 Reg -> Success)" "datasets/basic/ranges/wheel_dsatur.txt" "tests/registers/dsatur_wheel_free.txt" "success"
