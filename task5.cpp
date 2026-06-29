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

struct InputProcess {
    int id;
    int burst_time;
    int priority;
};

struct ProcessResult {
    int id;
    int burst_time;
    int priority;
    int waiting_time;
    int turnaround_time;
};

// Returns {avg_wt, avg_tat}
std::pair<double, double> runFCFS(const std::vector<InputProcess>& inputs, bool verbose = false) {
    int n = inputs.size();
    std::vector<ProcessResult> results(n);
    for (int i = 0; i < n; ++i) {
        results[i].id = inputs[i].id;
        results[i].burst_time = inputs[i].burst_time;
        results[i].priority = inputs[i].priority;
    }
    // FCFS: order as inputted
    int current_time = 0;
    double total_wt = 0, total_tat = 0;
    for (int i = 0; i < n; ++i) {
        results[i].waiting_time = current_time;
        current_time += results[i].burst_time;
        results[i].turnaround_time = current_time;
        total_wt += results[i].waiting_time;
        total_tat += results[i].turnaround_time;
    }
    return {total_wt / n, total_tat / n};
}

// Returns {avg_wt, avg_tat}
std::pair<double, double> runSJF(const std::vector<InputProcess>& inputs, bool verbose = false) {
    int n = inputs.size();
    std::vector<ProcessResult> results(n);
    for (int i = 0; i < n; ++i) {
        results[i].id = inputs[i].id;
        results[i].burst_time = inputs[i].burst_time;
        results[i].priority = inputs[i].priority;
    }
    // Sort by burst time
    std::sort(results.begin(), results.end(), [](const ProcessResult& a, const ProcessResult& b) {
        if (a.burst_time == b.burst_time)
            return a.id < b.id;
        return a.burst_time < b.burst_time;
    });
    
    int current_time = 0;
    double total_wt = 0, total_tat = 0;
    for (int i = 0; i < n; ++i) {
        results[i].waiting_time = current_time;
        current_time += results[i].burst_time;
        results[i].turnaround_time = current_time;
        total_wt += results[i].waiting_time;
        total_tat += results[i].turnaround_time;
    }
    return {total_wt / n, total_tat / n};
}

// Returns {avg_wt, avg_tat}
std::pair<double, double> runPriority(const std::vector<InputProcess>& inputs, bool verbose = false) {
    int n = inputs.size();
    std::vector<ProcessResult> results(n);
    for (int i = 0; i < n; ++i) {
        results[i].id = inputs[i].id;
        results[i].burst_time = inputs[i].burst_time;
        results[i].priority = inputs[i].priority;
    }
    // Sort by priority (lower number = higher priority)
    std::sort(results.begin(), results.end(), [](const ProcessResult& a, const ProcessResult& b) {
        if (a.priority == b.priority)
            return a.id < b.id;
        return a.priority < b.priority;
    });
    
    int current_time = 0;
    double total_wt = 0, total_tat = 0;
    for (int i = 0; i < n; ++i) {
        results[i].waiting_time = current_time;
        current_time += results[i].burst_time;
        results[i].turnaround_time = current_time;
        total_wt += results[i].waiting_time;
        total_tat += results[i].turnaround_time;
    }
    return {total_wt / n, total_tat / n};
}

int main() {
    enableColors();
    std::cout << COLOR_BOLD << COLOR_CYAN << "==================================================" << COLOR_RESET << "\n";
    std::cout << COLOR_BOLD << COLOR_CYAN << "        Comparison of Scheduling Algorithms       " << COLOR_RESET << "\n";
    std::cout << COLOR_BOLD << COLOR_CYAN << "==================================================" << COLOR_RESET << "\n\n";
    std::cout << COLOR_YELLOW << "* Note: Arrival time is assumed to be 0 for all algorithms\n"
              << "  to ensure a standardized, direct comparison of scheduling order.\n\n" << COLOR_RESET;

    int n;
    std::cout << "Enter the number of processes: ";
    if (!(std::cin >> n) || n <= 0) {
        std::cout << COLOR_RED << "Invalid number of processes.\n" << COLOR_RESET;
        return 1;
    }

    std::vector<InputProcess> inputs(n);
    for (int i = 0; i < n; ++i) {
        inputs[i].id = i + 1;
        std::cout << "\nProcess P" << inputs[i].id << ":\n";
        std::cout << "  Burst Time:           ";
        std::cin >> inputs[i].burst_time;
        std::cout << "  Priority (lower=high): ";
        std::cin >> inputs[i].priority;
        
        if (inputs[i].burst_time <= 0) {
            std::cout << COLOR_RED << "Burst time must be > 0.\n" << COLOR_RESET;
            return 1;
        }
    }

    auto fcfs_res = runFCFS(inputs);
    auto sjf_res = runSJF(inputs);
    auto priority_res = runPriority(inputs);

    // Print Comparison Table
    std::cout << "\n" << COLOR_BOLD << COLOR_CYAN;
    std::cout << "---------------------------------------------------------\n";
    std::cout << "|   Algorithm   | Average Waiting Time | Average Turnaround |\n";
    std::cout << "---------------------------------------------------------\n" << COLOR_RESET;
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "| FCFS          | " << std::right << std::setw(17) << fcfs_res.first << " ms | " << std::setw(15) << fcfs_res.second << " ms |\n";
    std::cout << "| SJF           | " << std::setw(17) << sjf_res.first << " ms | " << std::setw(15) << sjf_res.second << " ms |\n";
    std::cout << "| Priority      | " << std::setw(17) << priority_res.first << " ms | " << std::setw(15) << priority_res.second << " ms |\n";
    std::cout << COLOR_BOLD << COLOR_CYAN << "---------------------------------------------------------\n" << COLOR_RESET;

    // Determine the best algorithm
    double min_wt = std::min({fcfs_res.first, sjf_res.first, priority_res.first});
    std::vector<std::string> best_algos;
    if (fcfs_res.first == min_wt) best_algos.push_back("FCFS");
    if (sjf_res.first == min_wt) best_algos.push_back("SJF");
    if (priority_res.first == min_wt) best_algos.push_back("Priority");

    std::cout << "\n" << COLOR_BOLD << COLOR_GREEN << ">>> Best Performing Algorithm(s) (Lowest Avg WT): ";
    for (size_t i = 0; i < best_algos.size(); ++i) {
        std::cout << best_algos[i];
        if (i < best_algos.size() - 1) std::cout << ", ";
    }
    std::cout << " (" << min_wt << " ms)\n" << COLOR_RESET;

    return 0;
}
