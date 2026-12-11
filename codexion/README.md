# Codexion

*Created as part of the 42 curriculum by fdedieu.*

Codexion is a multithreaded C simulation in which coders share dongles to compile, debug, and refactor code. It uses POSIX threads and mutexes to coordinate access to shared resources and prevent data races.

## Features

- One thread per coder, plus a monitor thread.
- Mutexes protect dongles and shared coder data.
- FIFO and EDF scheduling strategies.
- Deadlock prevention through alternating dongle acquisition order.
- Stops when all required compilations are complete or a coder reaches the burnout limit.

## Build and run

Build the program:

```bash
make all
```

Run it with the following arguments:

```bash
./codexion number_of_coders time_to_burnout time_to_compile time_to_debug time_to_refactor number_of_compiles_required dongle_cooldown scheduler
```

The `scheduler` argument accepts `fifo` or `edf`. Time values are expressed in milliseconds.

## Synchronization

Each coder runs in its own thread. A coder acquires two dongles before compiling, then releases them before debugging and refactoring. Mutexes protect shared resources and state. A separate monitor checks burnout deadlines and whether the required number of compilations has been reached.

The program releases any dongle already acquired if the coder cannot acquire the other one, so another thread can use it.

## Memory and race checks

Check for memory leaks with Valgrind:

```bash
valgrind ./codexion ...
```

Check thread synchronization with Helgrind:

```bash
valgrind --tool=helgrind ./codexion ...
```

Remove generated files:

```bash
make fclean
```

## Resources

- IBM documentation: `pthread_mutex_init` and `pthread_mutex_destroy`
- Multithreaded programming in C with pthreads — franckh.developpez.com

AI tools were used to discuss the project structure, support learning about threads, and assist with debugging. The implementation was reviewed and tested by the author.