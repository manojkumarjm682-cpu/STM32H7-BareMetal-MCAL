# Chapter 1: RTOS Fundamentals

## Table of Contents

1. [What is RTOS?](#1-what-is-rtos)
2. [Why RTOS?](#2-why-rtos)
3. [What is a Task?](#3-what-is-a-task)
4. [Task States](#4-task-states)
   - [RUNNING](#running)
   - [READY](#ready)
   - [BLOCKED](#blocked)
   - [SUSPENDED](#suspended)
5. [Scheduler](#5-scheduler)
6. [Preemption](#6-preemption)
7. [Blocking](#7-blocking)
8. [Context Switching](#8-context-switching)
9. [Time Slicing](#9-time-slicing)
10. [Real-Time](#10-real-time)
11. [Remember](#11-remember)
12. [Next](#next)

## 1. What is RTOS?

**RTOS = Real-Time Operating System**

An RTOS manages multiple tasks and decides **which task should use the CPU and when**.

Main goal:

> Execute tasks within their required timing.

---

## 2. Why RTOS?

Without RTOS:

```c
while (1)
{
    Task_A();
    Task_B();
    Task_C();
}
```

Execution:

```text
Task A → Task B → Task C → Task A → ...
```

If Task B takes too long, Task C must wait.

With RTOS:

```text
             Scheduler
                 |
       +---------+---------+
       |         |         |
     Task A    Task B    Task C
```

The scheduler manages the tasks.

---

## 3. What is a Task?

A **task** is an independently schedulable piece of code.

Examples:

```text
CAN Task
UART Task
Sensor Task
Diagnostic Task
```

On a single-core MCU:

> Only one task executes at a time.

---

## 4. Task States

```text
READY
RUNNING
BLOCKED
SUSPENDED
```

### RUNNING

Currently using the CPU.

### READY

Ready to run but waiting for CPU.

### BLOCKED

Waiting for something.

Examples:

```text
Waiting for queue
Waiting for semaphore
Waiting for timeout
```

### SUSPENDED

Explicitly stopped until resumed.

---

## 5. Scheduler

The scheduler decides which **READY** task should run.

Example:

```text
Task A → Priority 1
Task B → Priority 3
Task C → Priority 2
```

If all are ready:

```text
Task B runs
```

because it has the highest priority.

---

## 6. Preemption

A higher-priority READY task can interrupt a lower-priority running task.

```text
Task A running
     ↓
Task B becomes READY
     ↓
Task B has higher priority
     ↓
Task B runs
```

---

## 7. Blocking

A task can wait without continuously using the CPU.

```text
CAN Task
   ↓
Waiting for CAN data
   ↓
BLOCKED
```

Another READY task can use the CPU.

---

## 8. Context Switching

Changing from one task to another is called a **context switch**.

```text
Task A
  ↓
Save context
  ↓
Load Task B context
  ↓
Task B runs
```

---

## 9. Time Slicing

Two tasks with the same priority can share CPU time.

```text
Task A → Task B → Task A → Task B
```

This is called **time slicing**.

---

## 10. Real-Time

Real-time does not simply mean **fast**.

It means:

> Respond within the required time.

Example:

```text
CAN event
   ↓
Response required within 1 ms
```

If response takes 2 ms, the timing requirement is violated.

---

## 11. Remember

```text
Task        → Unit of execution
Scheduler   → Selects which task runs
Priority    → Task importance
READY       → Can run
RUNNING     → Currently running
BLOCKED     → Waiting
SUSPENDED   → Stopped
Preemption  → Higher priority task can take CPU
Context     → Task execution state
```

## Next

**Chapter 2 → FreeRTOS Task Creation**

- FreeRTOS architecture
- `xTaskCreate()`
- Task function
- Task priority
- `vTaskDelay()`
- `vTaskStartScheduler()`