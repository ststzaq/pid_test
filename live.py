#!/usr/bin/env python
# -*- coding: utf-8 -*-
import re
import subprocess
import matplotlib.pyplot as plt
import signal
import sys
from time import perf_counter_ns   

EXE_NAME = "newtest.exe"
START_TIME_NS = None              

def ns2ms(ns): return ns / 1e6    

def main():
    global START_TIME_NS
    plt.ion()
    fig, ax = plt.subplots(figsize=(8, 4))
    line_obj, = ax.plot([], [], lw=1.5)
    ax.set_ylim(-9000, 9000)
    ax.set_xlabel("Time (ms)")
    ax.set_ylabel("Height (mm)")
    ax.set_title("PID Real-time Curve (0 ms start)")

    t_data, h_data = [], []       

    signal.signal(signal.SIGINT, lambda *args: sys.exit(0))

    proc = subprocess.Popen([EXE_NAME], stdout=subprocess.PIPE,
                            text=True, bufsize=1)
    for line in proc.stdout:
        m = re.search(r"@DATA@(\d+)\s+(-?\d+)", line)
        if not m:
            continue

        abs_tick, h = map(int, m.groups())
        now_ns = perf_counter_ns()
        if START_TIME_NS is None:           # 第一帧归零
            START_TIME_NS = now_ns

        rel_ms = ns2ms(now_ns - START_TIME_NS)   # 相对时间
        t_data.append(rel_ms)
        h_data.append(h)

        line_obj.set_data(t_data, h_data)
        ax.relim()
        ax.autoscale_view()
        plt.pause(0.001)     # 比 flush_events 轻量

    proc.wait()
    plt.ioff()
    plt.show()

if __name__ == "__main__":
    main()