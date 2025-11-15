# Binary File Prep (OS Project 1)

Project 1 provides the helper binary generator for the `combine.c` exercise from the operating systems course.

## Structure
- `file_creator.c` builds a binary list of `students` records; editing the `struct alumnos lista[]` array at the top lets you produce different input files.
- `file_creator` is a precompiled binary, and `file_creator.c` compiles with `gcc file_creator.c -o file_creator`.
- `Readme-EN.md`/`Readme-ES.md` explain how to run the tool and why multiple lists are needed for testing `combine.c`.
- `ssoo_p1_*` directories archive the original submission, initial code, and the official PDF/zip that accompanied the lab.

## Usage
```bash
gcc file_creator.c -o file_creator
./file_creator students.bin
```
Run it twice with different arrays in `lista[]` to generate two input files for `combine.c`.
