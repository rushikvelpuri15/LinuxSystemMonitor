#include <iostream>
#include <fstream>
#include <string>

int main()
{
    std::ifstream file("/proc/meminfo");

    std::string label;
    long value;
    std::string unit;

    long memTotal = 0;
    long memAvailable = 0;

    while (file >> label >> value >> unit)
    {
        if (label == "MemTotal:")
        {
            memTotal = value;
        }
        else if (label == "MemAvailable:")
        {
            memAvailable = value;
        }

        if (memTotal != 0 && memAvailable != 0)
        {
            break;
        }
    }

    long memUsed = memTotal - memAvailable;

    std::cout << "Total Memory: "
              << memTotal / 1024
              << " MB" << std::endl;

    std::cout << "Available Memory: "
              << memAvailable / 1024
              << " MB" << std::endl;

    std::cout << "Used Memory: "
              << memUsed / 1024
              << " MB" << std::endl;

    return 0;
