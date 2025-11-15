# Factory Simulator (OS Project 3)

This project is the concurrent factory simulation featuring threads, semaphores, and a blocking queue.

## Structure
- `ssoo_p3_factory/` contains the factory manager (`factory_manager.c`), the process manager/queue implementation, and scripts to run the simulation with predefined inputs.
- `ssoo_p3_tester/` holds the tester harness (`tester.sh`), helper Python validator, expected outputs, and the `Readme-ENG.md`/`Readme-ESP.md` instructions.
- `memory.pdf` documents the multithreading concepts, and the zipped submissions prove the state of the work when submitted.

## Running the simulator
```bash
make -C ssoo_p3_factory
./ssoo_p3_factory/factory_manager in1.txt
```
Use `tester.sh` with the zipped submission to compare outputs against `ExpectedOutputs/`. The tester README explains the command line.
