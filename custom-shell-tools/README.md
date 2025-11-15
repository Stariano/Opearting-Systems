# Custom Shell Tools (OS Project 2)

Project 2 includes two utilities that mimic Unix commands: `mygrep` for searching inside files and `scripter` for parsing shell scripts with pipelines, redirection, and background execution.

## Files
- `mygrep.c` reads a file line by line and prints any line containing the search string (case-sensitive).
- `scripter.c` implements a simple shell that handles piped commands, `<`, `>`, `!>` redirection, background jobs (`&`), and quoted arguments via `fix_arguments()`.
- `Makefile` and `bash.sh` provide quick builds and sample invocations.
- `scripter.o`, `mygrep.o`, and the zipped tester (`ssoo_p2_tester.zip`) document the compiled binaries for grading.

## To run
```bash
make
./mygrep myfile.txt pattern
bash bash.sh
```
`bash.sh` shows how `scripter` behaves when combining pipes and background execution, and `test_log.txt` records one of the validation runs.
