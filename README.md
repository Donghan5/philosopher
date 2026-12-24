# philosophers

The dining philosophers problem in C, with one thread per philosopher and one mutex per fork. 42 project.

Score: **100/100**

## Build and run

```bash
cd philo
make
./philo number_of_philosophers time_to_die time_to_eat time_to_sleep [number_of_meals]
```

Times are in milliseconds. With the optional last argument, the simulation stops once every philosopher has eaten that many times.

```bash
./philo 5 800 200 200      # nobody should die
./philo 5 800 200 200 3    # stops after 3 meals each
./philo 4 310 200 100      # a philosopher dies
```

Each line of output is a timestamp, the philosopher's number (starting at 0) and the action.

## How it works

- **Forks:** each fork is a mutex. A philosopher locks their own fork, then their neighbour's.
- **Avoiding deadlock:** half of the philosophers start with a delay based on `time_to_eat`, so neighbours do not all reach for a fork at the same moment.
- **Death detection:** the main thread monitors the time of each philosopher's last meal and ends the simulation when `time_to_die` is exceeded.
- **Output:** a mutex keeps lines from different threads from mixing.

## Limitations

- Deadlock is avoided by timing, not by a strict lock order.
- The monitor polls continuously without sleeping, so it keeps a CPU core busy.
- The last meal time is read by the monitor without holding its mutex.
- The bonus part (processes and semaphores) is not implemented.
