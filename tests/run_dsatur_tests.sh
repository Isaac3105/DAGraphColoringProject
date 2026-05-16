#!/bin/bash

BINARY="./Graph_Coloring_DA"

run_test() {
    local alg_name=$1
    local ranges_file=$2
    local reg_file=$3
    local expected=$4

    echo "Testing $alg_name..."
    ./Graph_Coloring_DA <<INPUT > /tmp/test_output.txt
1
$ranges_file
2
$reg_file
3
7
8
9
0
INPUT
    
    if grep -q "Run Successful!" /tmp/test_output.txt && [ "$expected" == "success" ]; then
        echo "$alg_name: PASSED (Success)"
    elif grep -q "Error" /tmp/test_output.txt && [ "$expected" == "fail" ]; then
        echo "$alg_name: PASSED (Fail)"
    else
        echo "$alg_name: FAILED"
        grep -A 5 "Running..." /tmp/test_output.txt
    fi
}

echo "=== DSatur Tests ==="
run_test "Bipartite (Basic, 2 Reg -> Fail)" "datasets/basic/ranges/bipartite_dsatur.txt" "tests/registers/dsatur_bipartite_basic.txt" "fail"
run_test "Bipartite (Free, 2 Reg -> Success)" "datasets/basic/ranges/bipartite_dsatur.txt" "tests/registers/dsatur_bipartite_free.txt" "success"

run_test "Prism (Basic, 3 Reg -> Fail)" "datasets/basic/ranges/prism_dsatur.txt" "tests/registers/dsatur_prism_basic.txt" "fail"
run_test "Prism (Free, 3 Reg -> Success)" "datasets/basic/ranges/prism_dsatur.txt" "tests/registers/dsatur_prism_free.txt" "success"

run_test "Other (Basic, 3 Reg -> Fail)" "datasets/basic/ranges/other_dsatur.txt" "tests/registers/dsatur_other_basic.txt" "fail"
run_test "Other (Free, 3 Reg -> Success)" "datasets/basic/ranges/other_dsatur.txt" "tests/registers/dsatur_other_free.txt" "success"


run_test "Wheel (Basic, 3 Reg -> Fail)" "datasets/basic/ranges/wheel_dsatur.txt" "tests/registers/dsatur_wheel_basic.txt" "fail"
run_test "Wheel (Free, 3 Reg -> Success)" "datasets/basic/ranges/wheel_dsatur.txt" "tests/registers/dsatur_wheel_free.txt" "success"
