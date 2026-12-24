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

Each line of output is a timestamp, the philosopher's number (starting at 1) and the action.

## How it works

- **Forks:** each fork is a mutex, shared by two neighbours.
- **Avoiding deadlock:** everyone takes the fork with the lower number first. With one global order, philosophers cannot wait for each other in a circle.
- **Avoiding starvation:** philosophers with an even number start slightly later. When the number of philosophers is odd, everyone also thinks long enough for both neighbours to eat.
- **Death detection:** the main thread checks the time of every last meal about every half millisecond and ends the simulation when `time_to_die` is reached.
- **Shared state:** one mutex protects the meals, the end of the simulation and the output, so a death is always the last line printed.

## Structure

| Path | Content |
|---|---|
| `philo/srcs/main.c` | Starts and joins the threads |
| `philo/srcs/init.c` | Arguments, forks and philosophers |
| `philo/srcs/philo.c` | What a philosopher does: eat, sleep, think |
| `philo/srcs/monitor.c` | Detects a death or that everyone has eaten enough |
| `philo/srcs/utils.c` | Time, output and the end of the simulation |

The bonus part (processes and semaphores) is not implemented.
