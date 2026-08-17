# Multithreaded File Processing System

A C++17 command-line application for concurrent file analysis, duplicate detection, logging, and performance measurement.

The system uses a custom thread pool to process multiple files concurrently while providing thread-safe result handling and logging.

## Features

- Multithreaded file processing
- Custom thread pool implementation
- Worker threads with synchronized task queue
- File analysis:
  - Line count
  - Word count
  - Character count
- Hash-based duplicate file detection
- Thread-safe logging
- Error handling for invalid directories and file-processing failures
- Command-line directory input
- Processing-time measurement
- Stress testing with 200+ files
- Modular OOP-based architecture
- C++17 STL and filesystem support

## Architecture

    File Processing System
             |
      Directory Scanner
             |
         Task Queue
             |
         Thread Pool
       /      |      \
    Worker  Worker  Worker
       \      |      /
        \     |     /
        File Analysis
             |
        File Hashing
             |
     Duplicate Detection
             |
           Logger

## Project Structure

    Multithreaded File Processor/
    |
    ├── include/
    │   ├── FileAnalyzer.h
    │   ├── FileHasher.h
    │   ├── Logger.h
    │   └── ThreadPool.h
    |
    ├── src/
    │   ├── FileAnalyzer.cpp
    │   ├── FileHasher.cpp
    │   ├── Logger.cpp
    │   └── ThreadPool.cpp
    |
    ├── test folder/
    │   ├── file1.txt
    │   ├── file2.txt
    │   └── file3.txt
    |
    ├── main.cpp
    ├── .gitignore
    └── README.md

## Technologies

- C++17
- Object-Oriented Programming
- STL
- std::thread
- std::mutex
- std::condition_variable
- std::queue
- std::vector
- std::unordered_map
- std::filesystem
- Lambda Expressions
- Exception Handling
- RAII

## Multithreading

The application implements a custom thread pool consisting of:

1. A shared task queue
2. Multiple worker threads
3. Mutex-based synchronization
4. A condition variable for efficient worker waiting
5. Graceful thread shutdown and joining

Files are submitted to the task queue and processed concurrently by available worker threads.

## Duplicate Detection

Each file is processed and assigned a content-based hash.

Files producing the same hash are grouped together and reported as potential duplicates.

Example:

    Duplicate group:

    -> test_1.txt
    -> duplicate_test_1.txt

## Logging

The application maintains a thread-safe log file:

    processor.log

Example:

    [INFO] Starting file processing system.
    [INFO] Found 204 files. Starting 12 worker threads.
    [INFO] Processing completed successfully. 204 files processed.
    [INFO] Processing time: 39 ms.

Logging is protected using a mutex so multiple worker threads cannot write to the log simultaneously.

## Error Handling

The application handles invalid directories without crashing.

Example:

    [ERROR] Directory scanning failed:
    filesystem error: directory iterator cannot open directory:
    No such file or directory

## Usage

### Compile

    g++ -std=c++17 main.cpp src/FileAnalyzer.cpp src/ThreadPool.cpp src/FileHasher.cpp src/Logger.cpp -o FileProcessor

### Run on Linux/macOS

    ./FileProcessor "test folder"

### Run on Windows with MinGW

    g++ -std=c++17 main.cpp src/FileAnalyzer.cpp src/ThreadPool.cpp src/FileHasher.cpp src/Logger.cpp -o FileProcessor.exe -static-libgcc -static-libstdc++

    .\FileProcessor.exe "test folder"

The directory can also be supplied as a command-line argument:

    .\FileProcessor.exe "path/to/directory"

## Performance Testing

The application was tested using a workload of more than 200 files.

Example run:

    Files processed : 204
    Worker threads  : 12
    Processing time : 39 ms

The project also includes a sequential-versus-multithreaded benchmarking implementation used during development to evaluate concurrent processing performance.

Performance depends on the system hardware, storage device, operating system, and workload.

## Key C++ Concepts Demonstrated

- Classes and objects
- Encapsulation
- Constructors and destructors
- STL containers
- Lambda functions
- RAII
- Mutex-based synchronization
- Condition variables
- Thread lifecycle management
- Concurrent task execution
- Exception handling
- Filesystem operations
- Command-line arguments
- Performance measurement

## Future Improvements

Possible future extensions include:

- Configurable worker-thread count
- Progress reporting
- Recursive directory scanning
- File-type filtering
- More advanced hashing algorithms
- Additional performance metrics
- Cross-platform build configuration

## Author

Shrutika Patil

C++ | Data Structures & Algorithms | Operating Systems | Multithreading