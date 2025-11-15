#!/usr/bin/env bash
# test_factory.sh — comprehensive test suite

EXEC=./factory

# 1) Rebuild
echo ">> Rebuilding…"
make clean && make >/dev/null
if [[ ! -x "$EXEC" ]]; then
  echo "ERROR: '$EXEC' not found or not executable."
  exit 1
fi

pass=0
fail=0

function summary {
  echo
  echo "===== SUMMARY ====="
  echo "PASS: $pass"
  echo "FAIL: $fail"
  echo "==================="
}

# Helper to run a test
# args: $1=description, $2=input-line, $3=expected-exit (0=ok,1=fail)
# After that, you can pass grep checks for stdout and stderr
function run_test {
  local name="$1"; shift
  local input="$1"; shift
  local want_ok=$1; shift

  echo "---- $name ----"
  echo "$input" > tmp.in
  "$EXEC" tmp.in >tmp.out 2>tmp.err
  code=$?

  if (( want_ok == 0 )); then
    if (( code != 0 )); then
      echo "  FAIL: expected exit 0, got $code"
      ((fail++))
      return
    fi
  else
    if (( code == 0 )); then
      echo "  FAIL: expected non-zero exit, got 0"
      ((fail++))
      return
    fi
  fi

  # optional extra grep checks
  while (( "$#" )); do
    grep -qF "$1" tmp.out tmp.err
    if [[ $? -ne 0 ]]; then
      echo "  FAIL: missing '$1'"
      ((fail++))
      return
    fi
    shift
  done

  echo "  PASS"
  ((pass++))
}

# 1. Simple valid
run_test "Test 1: one belt(3 elems)"       \
  "1 10 5 3" 0 \
  "[OK][factory_manager] Process_manager with id 10 has been created." \
  "[OK][process_manager] Process_manager with id 10 waiting to produce 3 elements." \
  "[OK][process_manager] Belt with id 10 has been created with a maximum of 5 elements." \
  "[OK][process_manager] Process_manager with id 10 has produced 3 elements." \
  "[OK][factory_manager] Process_manager with id 10 has finished." \
  "[OK][factory_manager] Finishing."

# 2. Zero elements
run_test "Test 2: zero elems"              \
  "1  5 4 0" 0 \
  "[OK][process_manager] Process_manager with id 5 waiting to produce 0 elements." \
  "[OK][process_manager] Process_manager with id 5 has produced 0 elements."

# 3. size=1, more elems
run_test "Test 3: belt size 1, 3 elems"     \
  "1 7 1 3" 0 \
  "[OK][queue] Introduced element" \
  "[OK][queue] Obtained element"

# 4. multiple belts
run_test "Test 4: three belts"              \
  "3 5 3 2 6 2 4 7 4 6" 0 \
  "[OK][factory_manager] Process_manager with id 5 has been created." \
  "[OK][factory_manager] Process_manager with id 6 has been created." \
  "[OK][factory_manager] Process_manager with id 7 has been created." \
  "[OK][factory_manager] Finishing."

# 5–10: invalid input cases
run_test "Test 5: too many belts"           \
  "2 1 1 1 2 2 2 3 3" 1 \
  "[ERROR][factory_manager] Invalid file."

run_test "Test 6: max belts zero"           \
  "0 1 1 1" 1 \
  "[ERROR][factory_manager] Invalid file."

run_test "Test 7: negative size"            \
  "1 10 -5 3" 1 \
  "[ERROR][factory_manager] Invalid file."

run_test "Test 8: negative count"           \
  "1 10 5 -3" 1 \
  "[ERROR][factory_manager] Invalid file."

run_test "Test 9: missing count"            \
  "1 10 5" 1 \
  "[ERROR][factory_manager] Invalid file."

run_test "Test 10: non-numeric"             \
  "a b c d" 1 \
  "[ERROR][factory_manager] Invalid file."

# 11. No arguments
echo "---- Test 11: no args ----"
$EXEC >tmp.out 2>tmp.err; code=$?
if (( code != 0 )) && grep -qF "[ERROR][factory_manager] Invalid file." tmp.err; then
  echo "  PASS"
  ((pass++))
else
  echo "  FAIL"
  ((fail++))
fi

# 12. empty file
echo "---- Test 12: empty file ----"
echo -n "" > tmp.in
$EXEC tmp.in >tmp.out 2>tmp.err; code=$?
if (( code != 0 )) && grep -qF "[ERROR][factory_manager] Invalid file." tmp.err; then
  echo "  PASS"
  ((pass++))
else
  echo "  FAIL"
  ((fail++))
fi

# cleanup
rm -f tmp.* 

summary

