#include <iostream>
#include <vector>
#include <algorithm>
#include <iomanip>
#include <string>

#ifdef _WIN32
#include <windows.h>
#endif

// ANSI Color Codes
#define COLOR_RESET   "\033[0m"
#define COLOR_BOLD    "\033[1m"
#define COLOR_RED     "\033[31m"
#define COLOR_GREEN   "\033[32m"
#define COLOR_YELLOW  "\033[33m"
#define COLOR_BLUE    "\033[34m"
#define COLOR_MAGENTA "\033[35m"
#define COLOR_CYAN    "\033[36m"
#define COLOR_WHITE   "\033[37m"

void enableColors() {
#ifdef _WIN32
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    if (hOut != INVALID_HANDLE_VALUE) {
        DWORD dwMode = 0;
        if (GetConsoleMode(hOut, &dwMode)) {
            dwMode |= 0x0007; // ENABLE_VIRTUAL_TERMINAL_PROCESSING
            SetConsoleMode(hOut, dwMode);
        }
    }
#endif
}

struct Process {
    int id;
    int burst_time;
    int priority;
    int completion_time;
    int turnaround_time;
    int waiting_time;
};

struct GanttBlock {
    std::string id;
    int start_time;
    int end_time;
};

void printGanttChart(const std::vector<GanttBlock>& blocks) {
    if (blocks.empty()) return;
    
    std::cout << COLOR_BOLD << COLOR_YELLOW << "\n--- Gantt Chart ---" << COLOR_RESET << "\n";
    
    // Top border
    std::cout << "+";
    for (const auto& b : blocks) {
        int width = std::max(6, (int)b.id.length() + 2);
        for (int i = 0; i < width; ++i) std::cout << "-";
        std::cout << "+";
    }
    std::cout << "\n|";
    
    // Process IDs
    for (const auto& b : blocks) {
        int width = std::max(6, (int)b.id.length() + 2);
        int pad = (width - b.id.length()) / 2;
        for (int i = 0; i < pad; ++i) std::cout << " ";
        std::cout << COLOR_GREEN << b.id << COLOR_RESET;
        for (int i = 0; i < width - pad - b.id.length(); ++i) std::cout << " ";
        std::cout << "|";
    }
    std::cout << "\n+";
    
    // Bottom border
    for (const auto& b : blocks) {
        int width = std::max(6, (int)b.id.length() + 2);
        for (int i = 0; i < width; ++i) std::cout << "-";
        std::cout << "+";
    }
    std::cout << "\n";
    
    // Timeline numbers
    int current_pos = 0;
    std::cout << blocks[0].start_time;
    current_pos += std::to_string(blocks[0].start_time).length();
    
    int accum_width = 0;
    for (const auto& b : blocks) {
        int block_width = std::max(6, (int)b.id.length() + 2) + 1; // +1 for the '+'
        accum_width += block_width;
        int target_pos = accum_width;
        int spaces_needed = target_pos - current_pos;
        for (int i = 0; i < spaces_needed; ++i) {
            std::cout << " ";
        }
        std::cout << b.end_time;
        current_pos = target_pos + std::to_string(b.end_time).length();
    }
    std::cout << "\n\n";
}

int main() {
    enableColors();
    std::cout << COLOR_BOLD << COLOR_CYAN << "==================================================" << COLOR_RESET << "\n";
    std::cout << COLOR_BOLD << COLOR_CYAN << "       Non-Preemptive Priority Scheduling        " << COLOR_RESET << "\n";
    std::cout << COLOR_BOLD << COLOR_CYAN << "==================================================" << COLOR_RESET << "\n\n";

    int n;
    std::cout << "Enter the number of processes: ";
    if (!(std::cin >> n) || n <= 0) {
        std::cout << COLOR_RED << "Invalid number of processes.\n" << COLOR_RESET;
        return 1;
    }

    std::vector<Process> processes(n);
    for (int i = 0; i < n; ++i) {
        std::cout << "\nFor Process " << i + 1 << ":\n";
        std::cout << "  Enter Process ID (integer): ";
        std::cin >> processes[i].id;
        std::cout << "  Enter Burst Time:           ";
        std::cin >> processes[i].burst_time;
        std::cout << "  Enter Priority (lower=high):";
        std::cin >> processes[i].priority;
        
        if (processes[i].burst_time <= 0) {
            std::cout << COLOR_RED << "Burst time must be > 0.\n" << COLOR_RESET;
            return 1;
        }
    }

    // Sort by Priority (lower value = higher priority). If priorities are equal, sort by process ID.
    std::sort(processes.begin(), processes.end(), [](const Process& a, const Process& b) {
        if (a.priority == b.priority)
            return a.id < b.id;
        return a.priority < b.priority;
    });

    int current_time = 0;
    std::vector<GanttBlock> gantt;
    std::vector<int> execution_order;
    double total_wt = 0;
    double total_tat = 0;

    for (int i = 0; i < n; ++i) {
        int start = current_time;
        current_time += processes[i].burst_time;
        processes[i].completion_time = current_time;
        processes[i].turnaround_time = processes[i].completion_time; // arrival is 0
        processes[i].waiting_time = start; // arrival is 0
        
        total_wt += processes[i].waiting_time;
        total_tat += processes[i].turnaround_time;
        
        execution_order.push_back(processes[i].id);
        gantt.push_back({"P" + std::to_string(processes[i].id), start, current_time});
    }

    // Display Execution Order
    std::cout << "\n" << COLOR_BOLD << COLOR_YELLOW << "Execution Order: " << COLOR_RESET;
    for (size_t i = 0; i < execution_order.size(); ++i) {
        std::cout << COLOR_BOLD << "P" << execution_order[i] << COLOR_RESET;
        if (i < execution_order.size() - 1) std::cout << " -> ";
    }
    std::cout << "\n";

    // Sort back by ID for output table presentation
    std::vector<Process> display_list = processes;
    std::sort(display_list.begin(), display_list.end(), [](const Process& a, const Process& b) {
        return a.id < b.id;
    });

    std::cout << "\n" << COLOR_BOLD << COLOR_CYAN;
    std::cout << "-----------------------------------------------------------------------\n";
    std::cout << "| Process ID | Priority | Burst Time | Completion | Turnaround | Waiting |\n";
    std::cout << "-----------------------------------------------------------------------\n" << COLOR_RESET;
    
    for (const auto& p : display_list) {
        std::cout << "|     P" << std::left << std::setw(5) << p.id 
                  << " | " << std::right << std::setw(8) << p.priority 
                  << " | " << std::setw(10) << p.burst_time 
                  << " | " << std::setw(10) << p.completion_time 
                  << " | " << std::setw(10) << p.turnaround_time 
                  << " | " << std::setw(7) << p.waiting_time << " |\n";
    }
    std::cout << COLOR_BOLD << COLOR_CYAN << "-----------------------------------------------------------------------\n" << COLOR_RESET;

    std::cout << std::fixed << std::setprecision(2);
    std::cout << COLOR_BOLD << COLOR_GREEN << "\nAverage Waiting Time    : " << total_wt / n << " ms\n";
    std::cout << "Average Turnaround Time : " << total_tat / n << " ms\n" << COLOR_RESET;

    printGanttChart(gantt);

    return 0;
}
