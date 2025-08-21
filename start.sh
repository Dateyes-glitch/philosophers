#!/bin/bash

# Philosophers Startup Script

echo "=== Philosophers Startup Script ==="
echo "Building Philosophers..."

# Check if we're in the right directory
if [ ! -f "philo/Makefile" ]; then
    echo "Error: Makefile not found. Please run this script from the philosophers directory."
    exit 1
fi

# Change to philo directory
cd philo

# Clean previous build
echo "Cleaning previous build..."
make fclean

# Build the project
echo "Building project..."
make

# Check if build was successful
if [ $? -eq 0 ]; then
    echo "Build successful!"
    echo ""
    echo "Usage: ./philo [number_of_philosophers] [time_to_die] [time_to_eat] [time_to_sleep] [number_of_times_each_philosopher_must_eat]"
    echo ""
    echo "Example test cases:"
    echo ""
    echo "1. Basic test (5 philosophers):"
    echo "   ./philo 5 800 200 200"
    echo ""
    echo "2. Test with meal limit (4 philosophers, 3 meals each):"
    echo "   ./philo 4 410 200 200 3"
    echo ""
    echo "3. Edge case (2 philosophers):"
    echo "   ./philo 2 200 200 200"
    echo ""
    echo "4. Single philosopher:"
    echo "   ./philo 1 800 200 200"
    echo ""
    echo "5. Large number of philosophers:"
    echo "   ./philo 10 800 200 200"
    echo ""
    echo "6. Quick death scenario:"
    echo "   ./philo 5 200 200 200"
    echo ""
    
    # Check if arguments were provided
    if [ $# -ge 4 ]; then
        echo "Starting simulation with provided arguments:"
        echo "   ./philo $@"
        echo ""
        ./philo "$@"
    else
        echo "To run a test, provide the required arguments."
        echo "Example: ./philo 5 800 200 200"
    fi
else
    echo "Build failed! Please check for compilation errors."
    exit 1
fi 