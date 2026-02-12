#!/usr/bin/env python3
"""
===========================================================
RISC-V Trace Exporter → Chrome Trace Viewer JSON
===========================================================

Input UART log format:

    [TRACE] timestamp,event_id,task_id,payload

Event IDs:
    16  = Task Switch (payload = next task ID)
    32  = User Event Marker

Output:
    trace.json (Chrome Trace Format)

Open with:
    chrome://tracing
===========================================================
"""

import json
import os

# ------------------------------------------------------------
# CONFIG
# ------------------------------------------------------------

TASK_SWITCH_EVENT = 16
USER_EVENT        = 32

INPUT_LOG = "build/uart.log"
OUTPUT_JSON = "trace.json"

# ------------------------------------------------------------
# Parse UART Trace Log
# ------------------------------------------------------------

events = []

print("[*] Reading:", INPUT_LOG)

with open(INPUT_LOG, "r") as f:
    for line in f:
        if "[TRACE]" not in line:
            continue

        try:
            data = line.strip().split(" ")[1]
            ts, eid, tid, payload = map(int, data.split(","))

            events.append((ts, eid, tid, payload))

        except:
            continue

print("[+] Parsed events:", len(events))

# ------------------------------------------------------------
# Convert to Chrome Trace Format
# ------------------------------------------------------------

trace_events = []

current_task = None
start_ts = None

for ts, eid, tid, payload in events:

    # ----------------------------
    # Task Switch Slice Events
    # ----------------------------
    if eid == TASK_SWITCH_EVENT:

        # Close previous running task
        if current_task is not None:
            duration = ts - start_ts

            trace_events.append({
                "name": f"Task {current_task}",
                "cat": "RTOS",
                "ph": "X",          # Complete event (slice)
                "ts": start_ts,
                "dur": duration,
                "pid": 1,
                "tid": current_task
            })

        # Start new task slice
        current_task = payload
        start_ts = ts

    # ----------------------------
    # Instant Marker Events
    # ----------------------------
    elif eid == USER_EVENT:
        trace_events.append({
            "name": "UserEvent",
            "cat": "APP",
            "ph": "i",          # Instant event
            "ts": ts,
            "pid": 1,
            "tid": tid,
            "s": "t",           # Scope: thread
            "args": {
                "payload": hex(payload)
            }
        })

# ------------------------------------------------------------
# Write JSON Output
# ------------------------------------------------------------

chrome_trace = {
    "displayTimeUnit": "ns",
    "traceEvents": trace_events
}

with open(OUTPUT_JSON, "w") as out:
    json.dump(chrome_trace, out)

print("[+] Exported:", OUTPUT_JSON)
print("[+] Open in Chrome: chrome://tracing")
