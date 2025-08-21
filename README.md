# Philosophers

A dining philosophers problem implementation using threads and mutexes in C.

## Description

This project implements the classic dining philosophers problem, a synchronization problem that illustrates challenges in resource allocation and deadlock prevention. The solution uses POSIX threads and mutexes to ensure thread-safe dining behavior.

## The Problem

Five philosophers sit around a circular table with one fork between each pair of adjacent philosophers. Each philosopher needs two forks to eat. The challenge is to design a solution that prevents deadlock and starvation while allowing philosophers to eat efficiently.

## Features

- **Thread Management**: Uses POSIX threads for concurrent philosopher simulation
- **Mutex Synchronization**: Fork mutexes prevent race conditions
- **Deadlock Prevention**: Implements strategies to avoid deadlock
- **Starvation Prevention**: Ensures all philosophers get a chance to eat
- **Configurable Parameters**: Adjustable timing and philosopher count
- **Real-time Monitoring**: Tracks eating, sleeping, and thinking states
- **Thread Sanitizer Support**: Built with thread sanitizer for debugging

## Algorithm

The implementation uses a modified dining philosophers algorithm:
1. Each philosopher tries to pick up their left fork first
2. If successful, tries to pick up their right fork
3. If both forks are acquired, eats for the specified time
4. Releases both forks and sleeps
5. Repeats the cycle until the simulation ends

## Usage

```bash
./philo [number_of_philosophers] [time_to_die] [time_to_eat] [time_to_sleep] [number_of_times_each_philosopher_must_eat]
```

### Parameters

- `number_of_philosophers`: Number of philosophers (and forks)
- `time_to_die`: Time in milliseconds before a philosopher dies of starvation
- `time_to_eat`: Time in milliseconds it takes for a philosopher to eat
- `time_to_sleep`: Time in milliseconds a philosopher sleeps after eating
- `number_of_times_each_philosopher_must_eat`: Optional parameter (if not specified, simulation runs indefinitely)

### Examples

```bash
# 5 philosophers, die after 800ms, eat for 200ms, sleep for 200ms
./philo 5 800 200 200

# 4 philosophers, each must eat 3 times
./philo 4 410 200 200 3

# 2 philosophers, die after 200ms, eat for 200ms, sleep for 200ms
./philo 2 200 200 200
```

## Installation

```bash
cd philo
make
```

## Build Commands

- `make`: Build the project
- `make clean`: Remove object files
- `make fclean`: Remove object files and executable
- `make re`: Rebuild the project

## Output Format

The program outputs the state of each philosopher in real-time:

```
[timestamp] [philosopher_id] [action]
```

Actions include:
- `has taken a fork`
- `is eating`
- `is sleeping`
- `is thinking`
- `died`

Example:
```
0 1 has taken a fork
0 2 has taken a fork
0 2 is eating
200 2 is sleeping
400 1 has taken a fork
```

## Error Handling

The program handles various error cases:
- Invalid arguments (non-numeric, negative values)
- Memory allocation failures
- Thread creation failures
- Mutex initialization failures

## Thread Safety

- **Fork Mutexes**: Each fork is protected by a mutex
- **Output Mutex**: Prevents garbled output from concurrent printing
- **Meal Mutex**: Protects meal counting and timing operations
- **Atomic Operations**: Uses atomic operations where appropriate

## Performance Considerations

- **Efficient Thread Management**: Minimal thread overhead
- **Optimized Mutex Usage**: Reduces contention
- **Memory Efficient**: Minimal memory footprint
- **Real-time Performance**: Accurate timing measurements

## Testing

The program can be tested with various scenarios:
- **Deadlock Testing**: Verify no deadlocks occur
- **Starvation Testing**: Ensure all philosophers get to eat
- **Timing Accuracy**: Verify timing constraints are met
- **Edge Cases**: Single philosopher, large numbers, etc.

## Dependencies

- **POSIX Threads**: For concurrent execution
- **System Time**: For accurate timing measurements
- **Standard C Library**: For basic operations

