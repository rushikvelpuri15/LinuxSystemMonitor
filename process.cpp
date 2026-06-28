#include <iostream>
#include <filesystem>
#include <fstream>
#include <cctype>

using namespace std;
namespace fs = filesystem;

int main()
{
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

    return 0;
}