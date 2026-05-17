.#!/bin/bash

if [ -x "./build/Graph_Coloring_DA" ]; then
    BINARY="./build/Graph_Coloring_DA"
elif [ -x "./Graph_Coloring_DA" ]; then
    BINARY="./Graph_Coloring_DA"
else
    echo "Error: Graph_Coloring_DA not found. Run: cmake -B build && cmake --build build"
    exit 1
fi

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"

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

echo "=== Unit tests (tests/registers) ==="
run_test "Basic (2 reg - Should Fail)" "datasets/basic/ranges/ranges6.txt" "tests/registers/basic_fail.txt" "fail"
run_test "Spilling (2 reg - Should Succeed)" "datasets/basic/ranges/ranges6.txt" "tests/registers/spilling_test.txt" "success"
run_test "Splitting (2 reg - Should Succeed)" "datasets/basic/ranges/ranges6.txt" "tests/registers/splitting_test.txt" "success"
run_test "Free (Should Succeed)" "datasets/basic/ranges/ranges6.txt" "tests/registers/free_test.txt" "success"

echo ""
echo "=== datasets/basic ==="
run_test "basic ranges1 + registers2" "datasets/basic/ranges/ranges1.txt" "datasets/basic/registers/registers2.txt" "success"
run_test "basic ranges2 + registers2" "datasets/basic/ranges/ranges2.txt" "datasets/basic/registers/registers2.txt" "success"
run_test "basic ranges3 + registers2" "datasets/basic/ranges/ranges3.txt" "datasets/basic/registers/registers2.txt" "success"
run_test "basic ranges4 + registers1" "datasets/basic/ranges/ranges4.txt" "datasets/basic/registers/registers1.txt" "success"
run_test "basic ranges5 + registers1" "datasets/basic/ranges/ranges5.txt" "datasets/basic/registers/registers1.txt" "success"
run_test "basic ranges6 + registers3" "datasets/basic/ranges/ranges6.txt" "datasets/basic/registers/registers3.txt" "success"

echo ""
echo "=== datasets/splitting ==="
run_test "splitting ranges1 + registers2" "datasets/splitting/ranges/ranges1.txt" "datasets/splitting/registers/registers2.txt" "success"
run_test "splitting ranges2 + registers2" "datasets/splitting/ranges/ranges2.txt" "datasets/splitting/registers/registers2.txt" "success"
run_test "splitting ranges3 + registers2 (fail)" "datasets/splitting/ranges/ranges3.txt" "datasets/splitting/registers/registers2.txt" "fail"
run_test "splitting ranges4 + registers2 (fail)" "datasets/splitting/ranges/ranges4.txt" "datasets/splitting/registers/registers2.txt" "fail"
run_test "splitting ranges5 + registers2 (fail)" "datasets/splitting/ranges/ranges5.txt" "datasets/splitting/registers/registers2.txt" "fail"
run_test "splitting ranges1 + registers1 basic (fail)" "datasets/splitting/ranges/ranges1.txt" "datasets/splitting/registers/registers1.txt" "fail"
run_test "splitting ranges2 + registers1 basic (fail)" "datasets/splitting/ranges/ranges2.txt" "datasets/splitting/registers/registers1.txt" "fail"
run_test "splitting ranges3 + registers1 basic (fail)" "datasets/splitting/ranges/ranges3.txt" "datasets/splitting/registers/registers1.txt" "fail"
run_test "splitting ranges4 + registers1 basic (fail)" "datasets/splitting/ranges/ranges4.txt" "datasets/splitting/registers/registers1.txt" "fail"
run_test "splitting ranges5 + registers1 basic (fail)" "datasets/splitting/ranges/ranges5.txt" "datasets/splitting/registers/registers1.txt" "fail"
run_test "splitting ranges1 + registers3" "datasets/splitting/ranges/ranges1.txt" "datasets/splitting/registers/registers3.txt" "success"

echo ""
echo "=== DSatur (datasets/basic) ==="
bash "$SCRIPT_DIR/run_dsatur_tests.sh"
