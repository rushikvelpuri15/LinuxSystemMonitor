#include <iostream>
#include <fstream>
#include <string>
#include <thread>
#include <chrono>

using namespace std;

void readCPU(long &total, long &idleTime)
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

    file.close();
}

int main()
{
    long total1, idle1;
    long total2, idle2;

    readCPU(total1, idle1);

    this_thread::sleep_for(chrono::seconds(1));

    readCPU(total2, idle2);

    long totalDiff = total2 - total1;
    long idleDiff = idle2 - idle1;

    double cpuUsage =
        (double)(totalDiff - idleDiff) / totalDiff * 100;

    cout << "CPU Usage: " << cpuUsage << "%" << endl;

    return 0;
}