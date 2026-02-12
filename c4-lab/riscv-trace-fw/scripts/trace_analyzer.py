#!/usr/bin/env python3
"""
===========================================================
RISC-V Trace Analyzer (UART → CSV → Gantt Timeline)
===========================================================

Reads UART trace output:

    [TRACE] timestamp,event_id,task_id,payload

Exports:
    trace.csv

Visualizes:
    Task Execution Timeline (Gantt Chart)
===========================================================
"""

import csv
import matplotlib.pyplot as plt

# ------------------------------------------------------------
# CONFIG
# ------------------------------------------------------------

INPUT_LOG = "build/uart.log"   # Path to UART log file
OUTPUT_CSV = "trace.csv"

TASK_SWITCH_EVENT = 16         # 0x10 Task Switch Event ID

# ------------------------------------------------------------
# STEP 1: Parse UART Log
# ------------------------------------------------------------

events = []

print("[*] Reading log:", INPUT_LOG)

with open(INPUT_LOG, "r") as f:
    for line in f:
        if "[TRACE]" in line:
            try:
                # Remove prefix
                data = line.strip().split(" ")[1]

                # Split CSV fields
                ts, eid, tid, payload = map(int, data.split(","))

                events.append((ts, eid, tid, payload))

            except Exception as e:
                print("Skipping malformed line:", line)

print("[+] Parsed events:", len(events))

# ------------------------------------------------------------
# STEP 2: Export to CSV
# ------------------------------------------------------------

print("[*] Writing CSV:", OUTPUT_CSV)

with open(OUTPUT_CSV, "w", newline="") as out:
    writer = csv.writer(out)
    writer.writerow(["Timestamp", "EventID", "TaskID", "Payload"])
    writer.writerows(events)

print("[+] CSV Export Complete")

# ------------------------------------------------------------
# STEP 3: Build Task Timeline (Gantt)
# ------------------------------------------------------------

timeline = []
current_task = None
start_time = None

for ts, eid, tid, payload in events:

    # Task switch detected
    if eid == TASK_SWITCH_EVENT:

        # Close previous execution slice
        if current_task is not None:
            timeline.append((current_task, start_time, ts))

        # Start new slice
        current_task = payload
        start_time = ts

print("[+] Timeline slices:", len(timeline))

# ------------------------------------------------------------
# STEP 4: Plot Gantt Chart
# ------------------------------------------------------------

plt.figure()

for task, start, end in timeline:
    plt.barh(task, end - start, left=start)

plt.xlabel("Cycle Timestamp (mcycle)")
plt.ylabel("Task ID")
plt.title("RTOS Task Execution Timeline (Gantt Chart)")

plt.savefig("timeline.png")
print("Saved timeline.png")