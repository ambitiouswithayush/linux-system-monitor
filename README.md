# Linux System Monitor (C++)

A lightweight, pure C++ system monitoring tool for Linux that reads system statistics directly from the `/proc` filesystem.

## Project Overview

This project is a system diagnostics and performance monitoring application written in C++ that provides real-time CPU and memory usage statistics. It's designed for Linux system programming practice and serves as an excellent portfolio project for software engineering and ASIC engineering internships.

## Features

- **CPU Usage Monitoring**: Calculates CPU usage percentage by reading `/proc/stat`
- **Memory Usage Monitoring**: Calculates memory usage percentage by reading `/proc/meminfo`
- **Real-time Updates**: Displays statistics updating every 1 second
- **Pure C++ Standard Library**: No external dependencies beyond the C++ standard library
- **Clean Modular Code**: Well-structured with separate functions for each feature
- **Error Handling**: Proper error handling for file operations and parsing

## How It Works

### File Parsing

The program reads from two Linux virtual filesystem files:

1. **`/proc/stat`**: Contains system CPU statistics
   - Reads the aggregate CPU line: `cpu user nice system idle iowait irq softirq steal`
   - Calculates CPU usage by comparing differences between samples taken 1 second apart

2. **`/proc/meminfo`**: Contains memory information
   - Parses: `MemTotal`, `MemFree`, `MemAvailable`, `Buffers`, `Cached`
   - Memory usage = (Total - Free - Buffers - Cached) / Total * 100

### CPU Usage Calculation

```cpp
// Get first sample
CPUStats prevStats = getCPUStats();
// Wait 1 second
std::this_thread::sleep_for(std::chrono::seconds(1));
// Get second sample
CPUStats currStats = getCPUStats();
// Calculate usage
double usage = ((totalDiff - idleDiff) / totalDiff) * 100.0;
```

### Memory Usage Calculation

```cpp
// Memory usage considers buffers and cache as available memory
long long used = total - free - buffers - cached;
double usage = (used / total) * 100.0;
```

## Code Structure

```
system_monitor.cpp
├── Structures
│   ├── CPUStats         - Holds CPU time values (user, nice, system, idle, etc.)
│   └── MemoryStats     - Holds memory values (total, free, available, etc.)
├── Functions
│   ├── getCPUStats()       - Reads and parses /proc/stat
│   ├── getMemoryStats()    - Reads and parses /proc/meminfo
│   ├── calculateCPUUsage() - Calculates CPU percentage from two samples
│   ├── calculateMemoryUsage() - Calculates memory percentage
│   ├── getCPUUsage()       - Main CPU usage getter (with 1s delay)
│   ├── getMemoryUsage()    - Main memory usage getter
│   ├── displayStats()      - Formats and displays statistics
│   └── main()              - Main loop
```

## Compilation

Use the following command to compile:

```bash
g++ system_monitor.cpp -o monitor -std=c++11
```

Or with C++14/17:

```bash
g++ system_monitor.cpp -o monitor -std=c++17
```

## Running the Program

Execute the compiled binary:

```bash
./monitor
```

## Output Example

```
==============================
Linux System Monitor (C++)
==============================
CPU Usage:   15.2 %
Memory Usage: 42.8 %
==============================
```

The program will continue running and updating every second until you press `Ctrl+C` to exit.

## Requirements

- Linux operating system
- GCC/G++ compiler (version 4.8 or later recommended)
- Standard C++ library

## Technical Details

### Error Handling

- Checks if files can be opened
- Validates parsed numerical values
- Handles division by zero scenarios
- Uses try-catch blocks for exception safety

### Data Types

- Uses `long long` for large numbers (kB values in /proc)
- Uses `double` for percentage calculations
- Proper type casting to prevent overflow

### Performance

- Minimal memory footprint
- Efficient file reading (single pass parsing)
- 1-second sampling interval for CPU calculation

## Educational Value

This project demonstrates:

1. **Linux System Programming**: Reading from `/proc` filesystem
2. **File I/O**: Using `ifstream` for reading system files
3. **String Parsing**: Using `istringstream` to parse text data
4. **Time Handling**: Using C++11 `chrono` for timing
5. **Modular Design**: Clean function separation
6. **Error Handling**: Safe file operations and data validation

## Future Enhancements

Possible extensions for this project:

- Add disk I/O monitoring
- Add network statistics
- Add per-core CPU usage
- Add process listing
- Add historical data graphs (ncurses)
- Add logging to file
- Add configuration file support

## License

This project is for educational purposes.

## Author

Created for Linux system programming practice and internship portfolio projects.

---

**Note**: This program only works on Linux systems as it relies on the `/proc` filesystem which is specific to Linux.

