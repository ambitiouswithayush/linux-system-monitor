/**
 * Linux System Monitor
 * 
 * A C++ program that monitors Linux system performance by reading
 * from the /proc filesystem (specifically /proc/stat and /proc/meminfo).
 * 
 * Features:
 * - CPU usage monitoring with percentage calculation
 * - Memory usage monitoring with percentage calculation
 * - Real-time display updating every 1 second
 * 
 * Author: System Monitor Project
 * For: Linux System Programming Practice & Internship Projects
 */

#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <iomanip>
#include <chrono>
#include <thread>
#include <vector>
#include <algorithm>

// Constants for file paths
const std::string PROC_STAT = "/proc/stat";
const std::string PROC_MEMINFO = "/proc/meminfo";

// Structure to hold CPU statistics
struct CPUStats {
    long long user;
    long long nice;
    long long system;
    long long idle;
    long long iowait;
    long long irq;
    long long softirq;
    long long steal;
    
    // Total time (all states except idle and iowait)
    long long total() const {
        return user + nice + system + idle + iowait + irq + softirq + steal;
    }
    
    // Idle time (idle + iowait)
    long long idleTime() const {
        return idle + iowait;
    }
};

// Structure to hold Memory statistics
struct MemoryStats {
    long long total;
    long long free;
    long long available;
    long long buffers;
    long long cached;
    
    // Used memory calculation
    long long used() const {
        return total - free - buffers - cached;
    }
};

/**
 * Parses the /proc/stat file to get CPU statistics
 * 
 * The /proc/stat file format for cpu line:
 * cpu  user nice system idle iowait irq softirq steal guest guest_nice
 * 
 * @return CPUStats structure containing CPU time values
 */
CPUStats getCPUStats() {
    std::ifstream file(PROC_STAT);
    CPUStats stats = {0, 0, 0, 0, 0, 0, 0, 0};
    
    if (!file.is_open()) {
        std::cerr << "Error: Cannot open " << PROC_STAT << std::endl;
        return stats;
    }
    
    std::string line;
    // Read the first line which contains aggregated CPU stats
    while (std::getline(file, line)) {
        // Look for the line starting with "cpu " (aggregate CPU)
        if (line.compare(0, 4, "cpu ") == 0) {
            std::istringstream iss(line);
            std::string cpuLabel;
            
            // Read "cpu" label and discard it
            iss >> cpuLabel;
            
            // Read all CPU time values
            iss >> stats.user >> stats.nice >> stats.system 
                >> stats.idle >> stats.iowait;
                
            // Try to read additional fields if they exist
            iss >> stats.irq >> stats.softirq >> stats.steal;
            
            break;
        }
    }
    
    file.close();
    return stats;
}

/**
 * Calculates CPU usage percentage by comparing two samples
 * 
 * This function takes two CPUStats samples (previous and current)
 * and calculates the CPU usage percentage based on the difference.
 * 
 * @param prevStats Previous CPU statistics sample
 * @param currStats Current CPU statistics sample
 * @return CPU usage percentage (0.0 to 100.0)
 */
double calculateCPUUsage(const CPUStats& prevStats, const CPUStats& currStats) {
    // Calculate deltas
    long long prevTotal = prevStats.total();
    long long currTotal = currStats.total();
    
    long long prevIdle = prevStats.idleTime();
    long long currIdle = currStats.idleTime();
    
    // Calculate differences
    long long totalDiff = currTotal - prevTotal;
    long long idleDiff = currIdle - prevIdle;
    
    // Prevent division by zero
    if (totalDiff == 0) {
        return 0.0;
    }
    
    // Calculate CPU usage percentage
    // Usage = (total - idle) / total * 100
    double usage = ((double)(totalDiff - idleDiff) / (double)totalDiff) * 100.0;
    
    // Clamp to valid range (0-100)
    if (usage < 0.0) usage = 0.0;
    if (usage > 100.0) usage = 100.0;
    
    return usage;
}

/**
 * Gets CPU usage by taking two samples and calculating the difference
 * This is the main function that should be called to get CPU usage
 * 
 * @return CPU usage percentage (0.0 to 100.0)
 */
double getCPUUsage() {
    // Get first sample
    CPUStats prevStats = getCPUStats();
    
    // Wait 1 second to get second sample
    std::this_thread::sleep_for(std::chrono::seconds(1));
    
    // Get second sample
    CPUStats currStats = getCPUStats();
    
    // Calculate and return CPU usage
    return calculateCPUUsage(prevStats, currStats);
}

/**
 * Parses the /proc/meminfo file to get memory statistics
 * 
 * The /proc/meminfo file contains lines like:
 * MemTotal:       16384000 kB
 * MemFree:        4096000 kB
 * MemAvailable:  8192000 kB
 * Buffers:        524288 kB
 * Cached:         4194304 kB
 * 
 * @return MemoryStats structure containing memory values
 */
MemoryStats getMemoryStats() {
    std::ifstream file(PROC_MEMINFO);
    MemoryStats stats = {0, 0, 0, 0, 0};
    
    if (!file.is_open()) {
        std::cerr << "Error: Cannot open " << PROC_MEMINFO << std::endl;
        return stats;
    }
    
    std::string line;
    while (std::getline(file, line)) {
        std::istringstream iss(line);
        std::string key;
        long long value;
        std::string unit;
        
        iss >> key >> value >> unit;
        
        // Parse each relevant field
        if (key == "MemTotal:") {
            stats.total = value;
        } else if (key == "MemFree:") {
            stats.free = value;
        } else if (key == "MemAvailable:") {
            stats.available = value;
        } else if (key == "Buffers:") {
            stats.buffers = value;
        } else if (key == "Cached:") {
            stats.cached = value;
        }
    }
    
    file.close();
    return stats;
}

/**
 * Calculates memory usage percentage
 * 
 * Memory usage is calculated as:
 * (Total - Free - Buffers - Cached) / Total * 100
 * 
 * This gives a more accurate picture of actual memory usage
 * as Linux uses available memory for caching.
 * 
 * @param stats Memory statistics
 * @return Memory usage percentage (0.0 to 100.0)
 */
double calculateMemoryUsage(const MemoryStats& stats) {
    // Prevent division by zero
    if (stats.total == 0) {
        return 0.0;
    }
    
    // Calculate used memory
    long long used = stats.used();
    
    // Calculate percentage
    double usage = ((double)used / (double)stats.total) * 100.0;
    
    // Clamp to valid range
    if (usage < 0.0) usage = 0.0;
    if (usage > 100.0) usage = 100.0;
    
    return usage;
}

/**
 * Gets memory usage by reading /proc/meminfo and calculating percentage
 * 
 * @return Memory usage percentage (0.0 to 100.0)
 */
double getMemoryUsage() {
    MemoryStats stats = getMemoryStats();
    return calculateMemoryUsage(stats);
}

/**
 * Displays the system statistics in a formatted output
 * 
 * This function displays the header and current CPU/Memory usage
 * in the specified format.
 * 
 * @param cpuUsage Current CPU usage percentage
 * @param memoryUsage Current memory usage percentage
 */
void displayStats(double cpuUsage, double memoryUsage) {
    // Set output formatting
    std::cout << std::fixed << std::setprecision(1);
    
    // Display header
    std::cout << "==============================" << std::endl;
    std::cout << "Linux System Monitor (C++)" << std::endl;
    std::cout << "==============================" << std::endl;
    
    // Display CPU usage
    std::cout << "CPU Usage: " << std::setw(6) << cpuUsage << " %" << std::endl;
    
    // Display Memory usage
    std::cout << "Memory Usage: " << std::setw(5) << memoryUsage << " %" << std::endl;
    
    // Display footer
    std::cout << "==============================" << std::endl;
}

/**
 * Displays detailed memory information
 * Useful for debugging and understanding memory allocation
 */
void displayDetailedMemory() {
    MemoryStats stats = getMemoryStats();
    
    std::cout << "\n--- Detailed Memory Info ---" << std::endl;
    std::cout << "Total:     " << stats.total << " kB" << std::endl;
    std::cout << "Free:      " << stats.free << " kB" << std::endl;
    std::cout << "Available: " << stats.available << " kB" << std::endl;
    std::cout << "Buffers:   " << stats.buffers << " kB" << std::endl;
    std::cout << "Cached:    " << stats.cached << " kB" << std::endl;
    std::cout << "Used:      " << stats.used() << " kB" << std::endl;
}

/**
 * Main function - Entry point of the program
 * 
 * Continuously monitors and displays system statistics
 * Press Ctrl+C to exit
 */
int main() {
    std::cout << "Starting Linux System Monitor..." << std::endl;
    std::cout << "Press Ctrl+C to exit" << std::endl;
    
    // Main monitoring loop
    // Note: First iteration will show 0% for CPU because we need
    // to take two samples to calculate CPU usage
    while (true) {
        try {
            // Get CPU usage (this takes 1 second internally)
            double cpuUsage = getCPUUsage();
            
            // Get memory usage
            double memoryUsage = getMemoryUsage();
            
            // Display statistics
            displayStats(cpuUsage, memoryUsage);
            
        } catch (const std::exception& e) {
            std::cerr << "Error during monitoring: " << e.what() << std::endl;
        } catch (...) {
            std::cerr << "Unknown error occurred" << std::endl;
        }
    }
    
    return 0;
}

