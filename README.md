# Philosophers

This project models the dining philosophers problem in C. Philosophers sit around a table, alternate between eating, sleeping, and thinking, and need two forks to eat. The simulation demonstrates concurrency, synchronization, and timing while preventing multiple philosophers from using the same fork at once.

The repository contains two implementations:

- [`philo/`](./philo) uses POSIX threads and mutexes.
- [`philo_bonus/`](./philo_bonus) uses one process per philosopher and POSIX semaphores.

## Requirements

- A Unix-like system with a C compiler and GNU Make.
- POSIX threads and semaphores.

Both implementations are standalone and have their own `Makefile`.

## Build

Build the thread-and-mutex version:

```sh
cd philo
make
```

Build the process-and-semaphore version:

```sh
cd philo_bonus
make
```

Each build creates an executable in its respective directory: `philo/philo` or `philo_bonus/philo_bonus`.

## Run

Both programs take the same arguments:

```text
./<program> number_of_philosophers time_to_die time_to_eat time_to_sleep \
    [number_of_times_each_philosopher_must_eat]
```

All time values are in milliseconds. The optional final argument limits the simulation: it ends after every philosopher has eaten at least that many times. If omitted, the philosophers continue until one dies.

For example, from the repository root:

```sh
./philo/philo 5 800 200 200
./philo_bonus/philo_bonus 5 800 200 200 7
```

The first command runs the thread version until a philosopher dies. The second runs the process version until each philosopher has eaten seven times, unless one dies first.

## Output

Each event is printed as elapsed time in milliseconds, philosopher ID, and action:

```text
12 1 has taken a fork
13 1 is eating
```

Possible actions include `has taken a fork`, `is eating`, `is sleeping`, `is thinking`, and `died`.

## Implementations

### `philo`: Threads and Mutexes

The program creates one thread per philosopher. Each fork is protected by a mutex, and additional mutexes protect shared simulation state and log output. A monitor checks whether a philosopher has exceeded the allowed time without eating and whether all philosophers have reached the optional meal limit.

### `philo_bonus`: Processes and Semaphores

The program forks one process per philosopher. Named semaphores coordinate access to the shared fork pool and synchronize shared operations. Each philosopher process checks its own time since its last meal, and the parent process waits for child processes and cleans up the semaphores.

## Makefile Targets

Run these targets from either implementation directory:

```sh
make        # Build the executable
make clean  # Remove object files
make fclean # Remove object files and executable
make re     # Clean and rebuild
```

Both Makefiles also provide optional `val`, `fsa`, and `gdb` targets for Valgrind, sanitizer, and debugger runs, respectively. For example:

```sh
make val ARGS="5 800 200 200"
```