**Keywords:** C++, Linux, CLI, system monitor, /proc, terminal, systems programming

# sysmon

A small CLI system monitor for Linux, written in C++.

It reads live data from `/proc` and `/etc` and displays it in the terminal:
CPU info, memory usage, uptime, load average, and OS release.

Built as a learning project to practice C++ file I/O, string parsing,
STL containers, and terminal rendering.

## Features

- **CPU** — model, core count (from `/proc/cpuinfo`)
- **Memory** — total / used / free (from `/proc/meminfo`)
- **Uptime** — system uptime (from `/proc/uptime`)
- **Load average** — 1/5/15 min load (from `/proc/loadavg`)
- **OS info** — distro name and version (from `/etc/os-release`)
- **Live** — refreshes every second in the terminal

## Build

```bash
g++ main.cpp cpu.cpp memory.cpp uptime.cpp loadavg.cpp osrelease.cpp -o SystemMonitoring

or just do : *.cpp -o systemmonitoring

## Screenshot

![sysmon running](docs/result.png)
