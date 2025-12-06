# Rate Monotonic Scheduling

RMS is a **real-time scheduling algorithm** based on **fixed-priority** where tasks with shorter periods are assigned higher priority. RMS is optimal among all fixed-priority schedulers for periodic, independent, preemptable tasks with deadlines equal to their periods.

> This program is probably a little bad written but it can be a good starting point.

## Necessary & Sufficient Condition

This repository contains a simple C program (main.c) that implements a necessary and sufficient condition for RMS schedulability.

Given a set of periodic tasks, each with a computation time and a period, the program evaluates whether every task in the set meets its deadline under worst-case interference from all higher-priority tasks.

* `main.c` – core program.
* `task.txt` – test dataset containing task parameters.

## Build

A Makefile is provided to simplify compilation.

To build the executable:
```
make all
```

This will generate the program `rms`.

### Run

You can run the program directly through the Makefile:
```
make run
```

### Clean

To remove object files and the compiled binary:
```
make clean
```

## Contributions

This project is open to changes and improvements.\
Feel free to reorganize the codebase, improve the logic, or expand the documentation.