
---

## 📄 README – **Watchdog**
```markdown
# Watchdog Process Monitor

A lightweight system utility designed to monitor and automatically restart a target process if it crashes or becomes unresponsive. Ideal for embedded and real-time systems where uptime is critical.

## Features
- Continuous heartbeat monitoring between two processes.
- Automatic process revival in case of a crash.
- Configurable check intervals and restart limits.
- Uses minimal system resources.

## Technologies Used
- **C** – Low-level process control.
- **POSIX Signals** – Inter-process communication.
- **Scheduling** – Timed checks for heartbeat signals.
- **Fork & Exec** – Process management.

## How It Works
1. **Primary process** runs the target application.
2. **Secondary watchdog process** monitors heartbeat signals.
3. If the heartbeat stops, the watchdog kills and restarts the target.
