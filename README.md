# Lightweight Container Runtime with Kernel Monitor

---

## 1. Team Information

| Name | SRN |
|------|-----|
| Pavitra Jain | PES1UG24AM188 |
| Pranav Kalla | PES1UG24AM197 |

---

## 2. Project Summary

This project implements a lightweight Linux container runtime in C using namespaces and a kernel module.

The system demonstrates:
- Process isolation using Linux namespaces
- Running multiple containers
- CPU-bound and I/O-bound workload scheduling
- Memory stress testing
- Kernel-level monitoring using a Linux Kernel Module

The project consists of:

- `engine.c` — user-space runtime to launch containers
- `monitor.c` — kernel module for periodic monitoring
- Workloads:
  - `cpu_hog`
  - `io_pulse`
  - `memory_hog`

---

## 3. Environment Requirements

- Ubuntu 22.04 / 24.04 (VM recommended)
- Secure Boot disabled
- Not supported on WSL

Install dependencies:

```bash
sudo apt update
sudo apt install -y build-essential linux-headers-$(uname -r)
