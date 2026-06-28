#include <iostream>
#include <fstream>
#include <string>

using namespace std;

int main()
{
    ifstream file("/proc/stat");

    if (!file)
    {
        cout << "Cannot open /proc/stat" << endl;
        return 1;
    }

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

    cout << "User Time    : " << user << endl;
    cout << "System Time  : " << system << endl;
    cout << "Idle Time    : " << idle << endl;
    cout << "IO Wait Time : " << iowait << endl;
    cout << "SoftIRQ Time : " << softirq << endl;

    file.close();

    return 0;
}
