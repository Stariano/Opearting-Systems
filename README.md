# Operating Systems Practice

Every lab has its own folder. The source code is plain C so you can compile it on Linux with `gcc`, and each folder includes the instructor PDFs for the submissions.

## `binary-file-prep`
- Inside `file_creator/` you will find `file_creator.c`, `file_creator` (built binary), and the English/Spanish readmes which explain how to generate the binary files that `combine.c` (delivered in `ssoo_p1_initial_code/`) expects.
- Compile it with `gcc file_creator.c -o file_creator`, then run `./file_creator data.bin` to generate the binary structures the grader wants. The zipped reports and the `ssoo_p1_...` archive document the submission.

## `custom-shell-tools`
- Implements two utilities: `mygrep.c` for searching text in a file and `scripter.c` for parsing commands with pipes, redirection, background execution, and quoted arguments.
- There is a `Makefile` plus a helper script `bash.sh` that shows how to run the tools, and `test_log.txt` records one of the sample sessions.

## `factory-simulator`
- Implements the multithreaded factory simulator: `ssoo_p3_factory/` has `factory_manager.c`, `process_manager.c`, and the `queue` implementation that uses POSIX mutexes, semaphores, and condition variables.
- `ssoo_p3_tester/` holds the `tester.sh` harness, expected output files, and `Readme-ENG.md`/`Readme-ESP.md` that explain how to use the tester.
- `memory.pdf` documents the threading/race conditions covered in this chapter.
