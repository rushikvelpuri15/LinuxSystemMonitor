Linux System Monitor

📌 Overview
Linux System Monitor is a C++ based system monitoring tool that displays real-time CPU usage, memory usage, and running processes by reading data directly from the Linux `/proc` filesystem.

This project demonstrates core concepts of Linux system programming, file handling, and operating system internals.

---

🚀 Features

- 📊 Real-time CPU usage monitoring
- 🧠 Memory usage tracking (Total, Used, Free)
- ⚙️ Displays running processes (PID and process name)
- 🔄 Live updates every second (like `top`)
- 🐧 Uses Linux `/proc` filesystem for data extraction

---

🛠️ Technologies Used

- C++
- Linux (Ubuntu/WSL)
- System Programming
- `/proc` filesystem
- STL (filesystem, fstream, threading)

---

## 📂 Project Structure
LinuxSystemMonitor/
│
├── monitor.cpp # Main system monitor program
├── process.cpp # Process listing standalone program (optional)
├── cpuusage.cpp # CPU usage calculation test file (optional)
└── README.md
