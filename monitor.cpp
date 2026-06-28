#include <iostream>
#include <fstream>
#include <string>
#include <thread>
#include <chrono>
#include <filesystem>
#include <cctype>

using namespace std;
namespace fs = filesystem;

// Function to calculate CPU usage
double getCPUUsage()
{
    long total1, idle1;
    long total2, idle2;

    auto readCPU = [](long &total, long &idleTime)
    {
        ifstream file("/proc/stat");

        string cpu;
        long user, nice, system, idle, iowait, irq, softirq;

        file >> cpu
             >> user
             >> nice
             >> system
             >> idle
             >> iowait
             >> irq
             >> softirq;

        total = user + nice + system + idle + iowait + irq + softirq;
        idleTime = idle + iowait;
    };

    readCPU(total1, idle1);

    this_thread::sleep_for(chrono::seconds(1));

    readCPU(total2, idle2);

    long totalDiff = total2 - total1;
    long idleDiff = idle2 - idle1;

    return (double)(totalDiff - idleDiff) / totalDiff * 100;
}

// Function to display memory usage
void displayMemory()
{
    ifstream file("/proc/meminfo");

    string key;
    long value;
    string unit;

    long memTotal = 0;
    long memAvailable = 0;

    while (file >> key >> value >> unit)
    {
        if (key == "MemTotal:")
            memTotal = value;

        if (key == "MemAvailable:")
            memAvailable = value;
    }

    long memUsed = memTotal - memAvailable;

    cout << "Memory Total : " << memTotal / 1024 << " MB" << endl;
    cout << "Memory Used  : " << memUsed / 1024 << " MB" << endl;
    cout << "Memory Free  : " << memAvailable / 1024 << " MB" << endl;
}

// Function to display running processes
void displayProcesses()
{
    cout << "\nRunning Processes\n";
    cout << "-----------------\n";

    for (const auto &entry : fs::directory_iterator("/proc"))
    {
        string name = entry.path().filename();

        bool isNumber = true;

        for (char c : name)
        {
            if (!isdigit(c))
            {
                isNumber = false;
                break;
            }
        }

        if (isNumber)
        {
            string file = "/proc/" + name + "/comm";

            ifstream procFile(file);

            string processName;

            if (procFile >> processName)
            {
                cout << "PID: "
                     << name
                     << "  Name: "
                     << processName
                     << endl;
            }
        }
    }
}

int main()
{
    while (true)
    {
        system("clear");

        cout << "===== Linux System Monitor =====" << endl;

        double cpu = getCPUUsage();

        cout << "CPU Usage    : " << cpu << "%" << endl;

        displayMemory();

        displayProcesses();

        this_thread::sleep_for(chrono::seconds(1));
    }

    return 0;
}