#!/bin/bash

if [ -x "./build/Graph_Coloring_DA" ]; then
    BINARY="./build/Graph_Coloring_DA"
elif [ -x "./Graph_Coloring_DA" ]; then
    BINARY="./Graph_Coloring_DA"
else
    echo "Error: Graph_Coloring_DA not found. Run: cmake -B build && cmake --build build"
    exit 1
fi

REG_BASIC="tests/registers/dsatur_2reg_basic.txt"
REG_FREE="tests/registers/dsatur_2reg_free.txt"

run_test() {
    local alg_name=$1
    local ranges_file=$2
    local reg_file=$3
    local expected=$4

    echo "Testing $alg_name..."
    "$BINARY" -b "$ranges_file" "$reg_file" /tmp/test_output_alloc.txt > /tmp/test_output.txt 2> /tmp/test_error.txt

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

# Pair: Chaitin (basic) must fail; free mode must succeed via DSatur coloring.
run_basic_fail_dsatur_pass() {
    local name=$1
    local ranges_file=$2
    run_test "$name (basic, 2 reg -> fail)" "$ranges_file" "$REG_BASIC" "fail"
    run_test "$name (free/DSatur, 2 reg -> success)" "$ranges_file" "$REG_FREE" "success"
}

echo "=== DSatur: basic falha, DSatur resolve (k=2) ==="
run_basic_fail_dsatur_pass "Bipartite" "datasets/basic/ranges/bipartite_dsatur.txt"
run_basic_fail_dsatur_pass "K3,3" "datasets/basic/ranges/k33_dsatur.txt"
run_basic_fail_dsatur_pass "K4,4" "datasets/basic/ranges/k44_dsatur.txt"
run_basic_fail_dsatur_pass "K5,5" "datasets/basic/ranges/k55_dsatur.txt"

echo ""
echo "=== DSatur: grafos 3-cor com k=3 (basic e free passam) ==="
run_test "Prism (Basic, 3 Reg -> Success)" "datasets/basic/ranges/prism_dsatur.txt" "tests/registers/dsatur_prism_basic.txt" "success"
run_test "Prism (Free, 3 Reg -> Success)" "datasets/basic/ranges/prism_dsatur.txt" "tests/registers/dsatur_prism_free.txt" "success"

run_test "Other (Basic, 3 Reg -> Success)" "datasets/basic/ranges/other_dsatur.txt" "tests/registers/dsatur_other_basic.txt" "success"
run_test "Other (Free, 3 Reg -> Success)" "datasets/basic/ranges/other_dsatur.txt" "tests/registers/dsatur_other_free.txt" "success"

run_test "Wheel (Basic, 3 Reg -> Success)" "datasets/basic/ranges/wheel_dsatur.txt" "tests/registers/dsatur_wheel_basic.txt" "success"
run_test "Wheel (Free, 3 Reg -> Success)" "datasets/basic/ranges/wheel_dsatur.txt" "tests/registers/dsatur_wheel_free.txt" "success"
