#!/bin/bash
# Test Suite for Scripter and mygrep
# This script covers basic execution, pipelines, redirections, background execution,
# error handling, blank line detection, long line handling, non-existent files,
# combined integration, stress testing, and more.

LOGFILE="test_log.txt"
> "$LOGFILE" # Clear log file

echo "Test Suite for Scripter and mygrep" | tee -a "$LOGFILE"
echo "-----------------------------------" | tee -a "$LOGFILE"

#############################
# Test 1: Basic Command Execution (Scripter)
#############################
echo "Test 1: Basic Command Execution (Scripter)" | tee -a "$LOGFILE"
cat <<EOF > test_script1.txt
## Script de SSOO
echo "Hello World"
EOF
echo "Command: echo \"Hello World\"" | tee -a "$LOGFILE"
EXPECTED1="Hello World"
./scripter test_script1.txt > output1.txt 2> error1.txt
ACTUAL1=$(cat output1.txt | tr -d '\r\n')
echo "Expected Output: '$EXPECTED1'" | tee -a "$LOGFILE"
echo "Actual Output:   '$ACTUAL1'" | tee -a "$LOGFILE"
if [ "$EXPECTED1" == "$ACTUAL1" ]; then
    echo "Result: PASS" | tee -a "$LOGFILE"
else
    echo "Result: FAIL" | tee -a "$LOGFILE"
fi
echo "" | tee -a "$LOGFILE"

#############################
# Test 2: Pipeline Execution (Scripter)
#############################
echo "Test 2: Pipeline Execution (Scripter)" | tee -a "$LOGFILE"
cat <<EOF > test_script2.txt
## Script de SSOO
echo -e "line1\nline2\nline3" | grep line2 | wc -l
EOF
echo "Command: echo -e \"line1\nline2\nline3\" | grep line2 | wc -l" | tee -a "$LOGFILE"
EXPECTED2="1"
./scripter test_script2.txt > output2.txt 2> error2.txt
ACTUAL2=$(cat output2.txt | tr -d '[:space:]')
echo "Expected Output: '$EXPECTED2'" | tee -a "$LOGFILE"
echo "Actual Output:   '$ACTUAL2'" | tee -a "$LOGFILE"
if [ "$EXPECTED2" == "$ACTUAL2" ]; then
    echo "Result: PASS" | tee -a "$LOGFILE"
else
    echo "Result: FAIL" | tee -a "$LOGFILE"
fi
echo "" | tee -a "$LOGFILE"

#############################
# Test 3: Redirection Handling (Scripter)
#############################
echo "Test 3: Redirection Handling (Scripter)" | tee -a "$LOGFILE"
# Create an input file for redirection
echo "Redirection Test Line 1" > input.txt
echo "Redirection Test Line 2" >> input.txt
cat <<EOF > test_script3.txt
## Script de SSOO
cat < input.txt > output_redir.txt
EOF
./scripter test_script3.txt > output3.txt 2> error3.txt
EXPECTED3=$(cat input.txt | tr -d '\r\n')
ACTUAL3=$(cat output_redir.txt | tr -d '\r\n')
echo "Expected Output File (output_redir.txt): '$EXPECTED3'" | tee -a "$LOGFILE"
echo "Actual Output File (output_redir.txt):   '$ACTUAL3'" | tee -a "$LOGFILE"
if [ "$EXPECTED3" == "$ACTUAL3" ]; then
    echo "Result: PASS" | tee -a "$LOGFILE"
else
    echo "Result: FAIL" | tee -a "$LOGFILE"
fi
echo "" | tee -a "$LOGFILE"

#############################
# Test 4: Background Execution (Scripter)
#############################
echo "Test 4: Background Execution (Scripter)" | tee -a "$LOGFILE"
cat <<EOF > test_script4.txt
## Script de SSOO
sleep 1 &
echo "Foreground Command"
EOF
./scripter test_script4.txt > output4.txt 2> error4.txt
# Expect the first line to be the PID (a number), and the following line to be "Foreground Command"
BG_PID=$(head -n 1 output4.txt)
FG_OUTPUT=$(tail -n +2 output4.txt | tr -d '\r\n')
echo "Background PID (should be a number): '$BG_PID'" | tee -a "$LOGFILE"
echo "Foreground Output: '$FG_OUTPUT'" | tee -a "$LOGFILE"
if [[ "$BG_PID" =~ ^[0-9]+$ ]] && [ "$FG_OUTPUT" == "Foreground Command" ]; then
    echo "Result: PASS" | tee -a "$LOGFILE"
else
    echo "Result: FAIL" | tee -a "$LOGFILE"
fi
echo "" | tee -a "$LOGFILE"

#############################
# Test 5: Error Handling - Non-existent Command (Scripter)
#############################
echo "Test 5: Error Handling - Non-existent Command (Scripter)" | tee -a "$LOGFILE"
cat <<EOF > test_script5.txt
## Script de SSOO
nonexistentcmd
EOF
./scripter test_script5.txt > output5.txt 2> error5.txt
echo "Error output:" | tee -a "$LOGFILE"
cat error5.txt | tee -a "$LOGFILE"
if grep -q "execvp" error5.txt; then
    echo "Result: PASS" | tee -a "$LOGFILE"
else
    echo "Result: FAIL" | tee -a "$LOGFILE"
fi
echo "" | tee -a "$LOGFILE"

#############################
# Test 6: Blank Line Handling (Scripter)
#############################
echo "Test 6: Blank Line Handling (Scripter)" | tee -a "$LOGFILE"
cat <<EOF > test_script6.txt
## Script de SSOO
echo "First Command"

echo "This should not execute"
EOF
./scripter test_script6.txt > output6.txt 2> error6.txt
echo "Error output:" | tee -a "$LOGFILE"
cat error6.txt | tee -a "$LOGFILE"
if grep -q "Error: Empty line encountered" error6.txt; then
    echo "Result: PASS" | tee -a "$LOGFILE"
else
    echo "Result: FAIL" | tee -a "$LOGFILE"
fi
echo "" | tee -a "$LOGFILE"

#############################
# Test 7: mygrep Basic Functionality
#############################
echo "Test 7: mygrep Basic Functionality" | tee -a "$LOGFILE"
cat <<EOF > sample.txt
This is a test file.
It contains multiple lines.
The search term is present in this line.
Another line without it.
EOF
echo "Running: ./mygrep sample.txt 'search term'" | tee -a "$LOGFILE"
./mygrep sample.txt "search term" > mygrep_output1.txt 2> mygrep_error1.txt
# Expected output: The line containing "search term"
EXPECTED7="The search term is present in this line."
ACTUAL7=$(cat mygrep_output1.txt | tr -d '\r\n')
echo "Expected: '$EXPECTED7'" | tee -a "$LOGFILE"
echo "Actual:   '$ACTUAL7'" | tee -a "$LOGFILE"
if [[ "$ACTUAL7" == *"search term"* ]]; then
    echo "Result: PASS" | tee -a "$LOGFILE"
else
    echo "Result: FAIL" | tee -a "$LOGFILE"
fi
echo "" | tee -a "$LOGFILE"

#############################
# Test 8: mygrep Handling Long Lines
#############################
echo "Test 8: mygrep Handling Long Lines" | tee -a "$LOGFILE"
# Generate a long line (1500 characters) and append a unique search term.
LONG_LINE=$(head -c 1500 /dev/urandom | tr -dc 'a-zA-Z0-9 ')
echo "$LONG_LINE UNIQUE_SEARCH_TERM" > longline.txt
./mygrep longline.txt "UNIQUE_SEARCH_TERM" > mygrep_output2.txt 2> mygrep_error2.txt
ACTUAL8=$(cat mygrep_output2.txt)
echo "Expected to find 'UNIQUE_SEARCH_TERM' in the output." | tee -a "$LOGFILE"
echo "Actual Output: '$ACTUAL8'" | tee -a "$LOGFILE"
if grep -q "UNIQUE_SEARCH_TERM" mygrep_output2.txt; then
    echo "Result: PASS" | tee -a "$LOGFILE"
else
    echo "Result: FAIL" | tee -a "$LOGFILE"
fi
echo "" | tee -a "$LOGFILE"

#############################
# Test 9a: mygrep - Non-existent File
#############################
echo "Test 9a: mygrep with non-existent file" | tee -a "$LOGFILE"
./mygrep nosuchfile.txt "anything" > mygrep_output3.txt 2> mygrep_error3.txt
if grep -q "fopen" mygrep_error3.txt; then
    echo "Non-existent file test: PASS" | tee -a "$LOGFILE"
else
    echo "Non-existent file test: FAIL" | tee -a "$LOGFILE"
fi
echo "" | tee -a "$LOGFILE"

#############################
# Test 9b: mygrep - No Matching Term
#############################
echo "Test 9b: mygrep with no matching search term" | tee -a "$LOGFILE"
./mygrep sample.txt "nomatchstring" > mygrep_output4.txt 2> mygrep_error4.txt
EXPECTED9b="nomatchstring not found."
ACTUAL9b=$(cat mygrep_output4.txt | tr -d '\r\n')
echo "Expected: '$EXPECTED9b'" | tee -a "$LOGFILE"
echo "Actual:   '$ACTUAL9b'" | tee -a "$LOGFILE"
if [ "$EXPECTED9b" == "$ACTUAL9b" ]; then
    echo "No-match test: PASS" | tee -a "$LOGFILE"
else
    echo "No-match test: FAIL" | tee -a "$LOGFILE"
fi
echo "" | tee -a "$LOGFILE"

#############################
# Test 10: Combined Advanced Integration Test
#############################
echo "Test 10: Combined Advanced Integration Test" | tee -a "$LOGFILE"
cat <<EOF > test_script10.txt
## Script de SSOO
ls -l | grep ".c" > list.txt
cat list.txt | mygrep "scripter" > filtered.txt
sleep 1 &
echo "Finished processing"
EOF
./scripter test_script10.txt > output10.txt 2> error10.txt
FG_OUTPUT10=$(grep "Finished processing" output10.txt | tr -d '\r\n')
echo "Expected: 'Finished processing'" | tee -a "$LOGFILE"
echo "Actual:   '$FG_OUTPUT10'" | tee -a "$LOGFILE"
if [ "$FG_OUTPUT10" == "Finished processing" ]; then
    echo "Result: PASS" | tee -a "$LOGFILE"
else
    echo "Result: FAIL" | tee -a "$LOGFILE"
fi
echo "" | tee -a "$LOGFILE"

#############################
# Test 11: Stress/Performance and Resource Test
#############################
echo "Test 11: Stress Test - Generating large script with multiple commands" | tee -a "$LOGFILE"
{
  echo "## Script de SSOO"
  for i in {1..100}
  do
    echo "echo Command \$i: Test"
  done
} > test_script_stress.txt
./scripter test_script_stress.txt > output_stress.txt 2> error_stress.txt
if grep -q "Command 100: Test" output_stress.txt; then
    echo "Stress Test: PASS" | tee -a "$LOGFILE"
else
    echo "Stress Test: FAIL" | tee -a "$LOGFILE"
fi
echo "" | tee -a "$LOGFILE"

#############################
# Test 12: Concurrent Background Execution
#############################
echo "Test 12: Concurrent Background Execution" | tee -a "$LOGFILE"
cat <<EOF > test_script12.txt
## Script de SSOO
sleep 2 &
sleep 2 &
echo "Concurrent Background Test"
EOF
./scripter test_script12.txt > output12.txt 2> error12.txt
BG_LINES=$(head -n 2 output12.txt | wc -l)
FG_LINE=$(tail -n +3 output12.txt | tr -d '\r\n')
echo "Background PIDs (should be 2 lines):" | tee -a "$LOGFILE"
head -n 2 output12.txt | tee -a "$LOGFILE"
echo "Foreground Output: '$FG_LINE'" | tee -a "$LOGFILE"
if [ "$BG_LINES" -eq 2 ] && [ "$FG_LINE" == "Concurrent Background Test" ]; then
    echo "Result: PASS" | tee -a "$LOGFILE"
else
    echo "Result: FAIL" | tee -a "$LOGFILE"
fi
echo "" | tee -a "$LOGFILE"

#############################
# Test 13: Edge Cases with Special Characters and Whitespace
#############################
echo "Test 13: Edge Cases - Special Characters and Whitespace" | tee -a "$LOGFILE"
cat <<EOF > test_script13.txt
## Script de SSOO
echo "hello   world" | tr -s " " " "
EOF
./scripter test_script13.txt > output13.txt 2> error13.txt
EXPECTED13="hello world"
ACTUAL13=$(cat output13.txt | tr -d '\r\n')
echo "Expected: '$EXPECTED13'" | tee -a "$LOGFILE"
echo "Actual:   '$ACTUAL13'" | tee -a "$LOGFILE"
if [ "$EXPECTED13" == "$ACTUAL13" ]; then
    echo "Result: PASS" | tee -a "$LOGFILE"
else
    echo "Result: FAIL" | tee -a "$LOGFILE"
fi
echo "" | tee -a "$LOGFILE"

#############################
# Cleanup temporary test files
#############################
rm -f test_script*.txt input.txt list.txt filtered.txt sample.txt longline.txt
rm -f output*.txt error*.txt mygrep_output*.txt mygrep_error*.txt test_script_stress.txt test_script12.txt test_script13.txt

echo "Detailed test log saved in $LOGFILE"

