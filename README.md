🧵 Deadlock Simulation & Banker’s Algorithm (Operating Systems – C)
This project demonstrates deadlock in multithreaded systems and different strategies to detect, prevent, and avoid deadlock, along with an implementation of Banker’s Algorithm for deadlock avoidance in Operating Systems.
The goal of this project is to bridge OS theory with practical multithreaded programming in C using POSIX threads (pthread).

📁 Project Files
| File Name         | Description                                                                                                                                                                  |
| ----------------- | ---------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| `deadlock_demo.c` | Simulates **natural deadlock** between two concurrent tasks using mutexes. Includes a **watchdog thread** that detects lack of progress and reports deadlock.                |
| `deadlock_free.c` | Demonstrates **deadlock prevention** by enforcing a **global resource ordering** strategy (all tasks acquire resources in the same order), ensuring deadlock-free execution. |
| `bankers_algo.c`  | Implements **Banker’s Algorithm** to check whether the system is in a **safe state** and prints a **safe sequence** for given resource allocation matrices.                  |

🧠 Concepts Demonstrated
Deadlock and Coffman conditions
Circular wait in concurrent systems
Deadlock detection using progress monitoring (watchdog)
Deadlock prevention using global resource ordering
Deadlock avoidance using Banker’s Algorithm
Mapping Operating Systems theory to practical code

⚙️ How to Build & Run (Linux)
Requires GCC and POSIX threads support.
Compile & Run Deadlock Demo
gcc deadlock_demo.c -o deadlock_demo -lpthread
./deadlock_demo

Expected behavior:
Program runs normally for some time.
Due to timing and scheduling, a deadlock may occur.
Watchdog reports lack of progress indicating deadlock.

Compile & Run Deadlock-Free Version
gcc deadlock_free.c -o deadlock_free -lpthread
./deadlock_free

Expected behavior:
Continuous, smooth output.
No deadlock occurs due to enforced resource ordering.

Compile & Run Banker’s Algorithm
gcc bankers_algo.c -o bankers_algo
./bankers_algo

Expected output (example):
✅ System is in SAFE state  
Safe sequence: P1 P3 P4 P0 P2

🎯 Learning Outcomes
Practical understanding of how deadlocks occur in real multithreaded systems
Implemented deadlock detection using a watchdog mechanism
Applied deadlock prevention through design constraints
Implemented Banker’s Algorithm for OS-level deadlock avoidance
Improved understanding of synchronization using mutexes and threads

🚀 Possible Extensions
Add deadlock recovery (restart a task on detection)
Implement trylock + timeout based deadlock avoidance
Add user input support to Banker’s Algorithm
Log deadlock events with timestamps
Visualize resource allocation and wait-for graph

👤 Author
Suhas R Hatti
