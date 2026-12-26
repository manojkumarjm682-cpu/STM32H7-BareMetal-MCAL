# Chapter 2: FreeRTOS Tasks

## Table of Contents

1. [What is a Task?](#1-what-is-a-task)
2. [Task Function](#2-task-function)
3. [Creating a Task](#3-creating-a-task)
4. [xTaskCreate() Parameters](#4-xtaskcreate-parameters)
5. [Task Function Parameter](#5-task-function-parameter)
6. [Task Priority](#6-task-priority)
7. [Task Stack](#7-task-stack)
8. [Task Handle](#8-task-handle)
9. [Task States](#9-task-states)
10. [Task Blocking](#10-task-blocking)
11. [vTaskDelay()](#11-vtaskdelay)
12. [vTaskDelayUntil()](#12-vtaskdelayuntil)
13. [Suspend and Resume](#13-suspend-and-resume)
14. [Task Deletion](#14-task-deletion)
15. [Task Lifecycle](#15-task-lifecycle)
16. [What FreeRTOS Maintains for a Task](#16-what-freertos-maintains-for-a-task)
17. [Complete Example](#17-complete-example)
18. [Common Mistakes](#18-common-mistakes)
19. [Key Points](#19-key-points)
20. [Interview Questions](#20-interview-questions)

---

# 1. What is a Task?

A **task** is a function whose execution is managed by FreeRTOS.

Example:

```c
void LED_Task(void *argument)
{
    while (1)
    {
        LED_Toggle();
    }
}
```

FreeRTOS decides when this task gets CPU time.

A task is not a separate CPU.

On a single-core MCU:

```text
CPU
 |
 +-- Task A
 +-- Task B
 +-- Task C
```

Only one task executes at a time.

The scheduler switches between tasks.

---

# 2. Task Function

A FreeRTOS task normally has this format:

```c
void MyTask(void *argument)
{
    while (1)
    {
        /* Task code */
    }
}
```

Important points:

- Return type is `void`
- Parameter is `void *`
- Usually contains `while(1)`
- FreeRTOS manages its execution

Example:

```c
void UART_Task(void *argument)
{
    while (1)
    {
        UART_Process();
    }
}
```

The function itself is not automatically a task.

It becomes a FreeRTOS task only after it is created using a FreeRTOS task creation API.

---

# 3. Creating a Task

FreeRTOS provides:

```c
xTaskCreate()
```

to create a task dynamically.

Basic syntax:

```c
xTaskCreate(
    TaskFunction,
    TaskName,
    StackSize,
    Parameter,
    Priority,
    TaskHandle
);
```

Example:

```c
xTaskCreate(
    UART_Task,
    "UART",
    512,
    NULL,
    2,
    NULL
);
```

After this call, FreeRTOS has a task object representing `UART_Task`.

---

# 4. xTaskCreate() Parameters

| Parameter | Meaning |
|---|---|
| `UART_Task` | Task function |
| `"UART"` | Task name |
| `512` | Stack depth |
| `NULL` | Parameter passed to task |
| `2` | Task priority |
| `NULL` | Task handle |

Let's understand each one.

---

## 4.1 Task Function

```c
UART_Task
```

This is the function that the task will execute.

Example:

```c
void UART_Task(void *argument)
{
    while (1)
    {
        UART_Process();
    }
}
```

So:

```text
UART_Task
    ↓
Function executed by the task
```

---

## 4.2 Task Name

```c
"UART"
```

This is only the **name of the task**.

It is not the function.

These are different:

```text
UART_Task → Function

"UART"    → Task name
```

You could also write:

```c
"UART_Task"
```

or:

```c
"My UART Task"
```

The task will still execute `UART_Task()`.

The name is mainly useful for identification and debugging.

---

# 5. Task Function Parameter

A task receives a parameter of type:

```c
void *
```

Example:

```c
void UART_Task(void *argument)
{
    /* Use argument */
}
```

When creating the task, we can pass data to it.

Example:

```c
int value = 10;

xTaskCreate(
    UART_Task,
    "UART",
    512,
    &value,
    2,
    NULL
);
```

Inside the task:

```c
void UART_Task(void *argument)
{
    int value = *(int *)argument;

    while (1)
    {
        /* Use value */
    }
}
```

The parameter allows the same task function to receive different data.

For example:

```text
Task 1 → Parameter A
Task 2 → Parameter B
```

Both can use the same task function.

---

# 6. Task Priority

Every task has a priority.

Example:

```text
CAN Task    → Priority 3
UART Task   → Priority 2
Logger Task → Priority 1
```

Higher priority normally gets scheduling preference.

```text
Priority 3 → CAN Task
Priority 2 → UART Task
Priority 1 → Logger Task
```

If multiple tasks are READY, the scheduler normally selects the highest-priority READY task.

Priority does not mean:

> "This task always runs."

It means:

> "When scheduling decisions are made, this task has a higher preference."

A high-priority task can also become BLOCKED.

Example:

```text
CAN Task → Priority 3 → BLOCKED
UART Task → Priority 2 → READY
```

Now UART can run.

---

# 7. Task Stack

Every task needs its own stack.

Conceptually:

```text
Task A
   ↓
Stack A

Task B
   ↓
Stack B
```

The stack is a region of RAM used by the task.

It can contain things such as:

- Local variables
- Function call information
- Saved CPU context
- Temporary data
- Compiler-generated stack usage

Example:

```c
void UART_Task(void *argument)
{
    int counter;
    char buffer[100];

    while (1)
    {
        UART_Process();
    }
}
```

`counter` and `buffer` may require stack space.

---

## 7.1 Stack Size in xTaskCreate()

Your example:

```c
xTaskCreate(
    UART_Task,
    "UART",
    512,
    NULL,
    2,
    NULL
);
```

The `512` represents the **stack depth in stack units**, not universally 512 bytes.

On a typical 32-bit Cortex-M FreeRTOS configuration:

```text
512 words × 4 bytes
       ↓
2048 bytes
       ↓
2 KB
```

The exact size depends on the FreeRTOS port/configuration.

---

## 7.2 Why Does a Task Need a Stack?

Consider:

```c
void UART_Task(void *argument)
{
    uint32_t counter;
    uint8_t buffer[128];

    UART_Process();
}
```

The task may need stack space for:

```text
Local variables
      +
Function calls
      +
Saved execution context
      +
Compiler-generated usage
```

Therefore, stack size cannot be calculated simply by adding local variables.

---

## 7.3 Stack Too Small

If the task requires more stack than allocated:

```text
Stack
+----------------+
| Used           |
| Used           |
| Used           |
| Used           |
+----------------+
| Stack Limit    |
+----------------+
        ↓
Stack Overflow
```

Possible results:

```text
HardFault
Corrupted memory
Unexpected behavior
System crash
Reset
```

---

## 7.4 Stack Too Large

If you allocate too much:

```text
UART Task → 8 KB
CAN Task  → 8 KB
SPI Task  → 8 KB
```

You waste RAM.

So:

```text
Too small → Stack overflow

Too large → RAM waste
```

The goal is to choose a reasonable size and measure actual usage.

---

## 7.5 Measuring Stack Usage

FreeRTOS provides:

```c
uxTaskGetStackHighWaterMark()
```

Example:

```c
UBaseType_t remaining;

remaining = uxTaskGetStackHighWaterMark(NULL);
```

It helps determine the minimum remaining stack space observed for a task.

This can be used to tune stack size.

---

# 8. Task Handle

A **task handle is a reference used to identify a particular task**.

Declare:

```c
TaskHandle_t UART_TaskHandle;
```

Create the task:

```c
xTaskCreate(
    UART_Task,
    "UART",
    512,
    NULL,
    2,
    &UART_TaskHandle
);
```

Conceptually:

```text
UART_TaskHandle
       |
       ↓
   UART Task
```

The handle is not:

```text
Task function
Task stack
TCB
```

It is a reference used by FreeRTOS APIs to identify the task.

---

## 8.1 Why Do We Need a Handle?

Suppose you want to suspend the UART task:

```c
vTaskSuspend(UART_TaskHandle);
```

Resume it:

```c
vTaskResume(UART_TaskHandle);
```

Delete it:

```c
vTaskDelete(UART_TaskHandle);
```

The handle tells FreeRTOS which task you mean.

---

## 8.2 Why NULL?

You may also write:

```c
xTaskCreate(
    UART_Task,
    "UART",
    512,
    NULL,
    2,
    NULL
);
```

This means:

> Create the task, but I don't need to store its handle.

The task is still created.

You simply don't keep a handle for later operations.

---

# 9. Task States

A task can move between different states.

The main states are:

```text
READY
RUNNING
BLOCKED
SUSPENDED
```

---

## 9.1 READY

The task is ready to execute.

```text
Task → READY
```

It can be selected by the scheduler.

---

## 9.2 RUNNING

The task is currently executing on the CPU.

```text
CPU
 ↓
Task → RUNNING
```

On a single-core MCU, only one task can be RUNNING at a time.

---

## 9.3 BLOCKED

The task is waiting for something.

Examples:

```text
Waiting for queue data
Waiting for semaphore
Waiting for notification
Waiting for timeout
```

A blocked task does not continuously consume CPU time.

---

## 9.4 SUSPENDED

The task has been explicitly suspended.

```text
Task
 ↓
SUSPENDED
```

It won't execute until it is resumed.

---

# 10. Task Blocking

Blocking is one of the most important RTOS concepts.

Example:

```text
UART Task
    ↓
Waiting for data
    ↓
BLOCKED
```

While UART is blocked:

```text
UART Task → BLOCKED
CAN Task  → READY
```

The CPU can execute the CAN task.

This is better than continuously polling:

```c
while (UART_Data_Not_Available)
{
    /* CPU keeps checking */
}
```

With RTOS blocking:

```text
Task waits
   ↓
CPU does other work
   ↓
Event occurs
   ↓
Task becomes READY
```

---

# 11. vTaskDelay()

A task can block itself for a period.

Example:

```c
vTaskDelay(pdMS_TO_TICKS(100));
```

Conceptually:

```text
Task running
     ↓
vTaskDelay()
     ↓
BLOCKED
     ↓
100 ms
     ↓
READY
```

During the delay, another task can use the CPU.

---

# 12. vTaskDelayUntil()

`vTaskDelayUntil()` is mainly useful for periodic tasks.

Example:

```c
void Sensor_Task(void *argument)
{
    TickType_t lastWakeTime;

    lastWakeTime = xTaskGetTickCount();

    while (1)
    {
        Read_Sensor();

        vTaskDelayUntil(
            &lastWakeTime,
            pdMS_TO_TICKS(10)
        );
    }
}
```

The task is intended to execute periodically:

```text
10 ms
   ↓
Run
   ↓
10 ms
   ↓
Run
   ↓
10 ms
   ↓
Run
```

This is generally better for periodic execution than simply doing:

```c
vTaskDelay(pdMS_TO_TICKS(10));
```

because `vTaskDelayUntil()` maintains a periodic reference point.

---

# 13. Suspend a Task

A task can be suspended using:

```c
vTaskSuspend(UART_TaskHandle);
```

The task enters:

```text
SUSPENDED
```

It will not execute until resumed.

---

# 14. Resume a Task

Resume a suspended task:

```c
vTaskResume(UART_TaskHandle);
```

The task becomes eligible to run again.

---

# 15. Delete a Task

A task can be deleted using:

```c
vTaskDelete(UART_TaskHandle);
```

The task is removed from the scheduler.

A task can also delete itself using:

```c
vTaskDelete(NULL);
```

Here:

```text
NULL
 ↓
Current task
```

---

# 16. Task Lifecycle

A simple task lifecycle looks like:

```text
             Create
               ↓
             READY
               ↓
            RUNNING
             /    \
            /      \
       BLOCKED     PREEMPTED
          ↓            ↓
        READY ←────────┘
```

A task can also be explicitly suspended:

```text
RUNNING / READY
      ↓
  SUSPENDED
      ↓
    RESUME
      ↓
    READY
```

---

# 17. What FreeRTOS Maintains for a Task

FreeRTOS internally needs information about each task.

Conceptually:

```text
Task
 |
 +-- Task Function
 +-- Task Priority
 +-- Task State
 +-- Task Stack
 +-- Stack Pointer
 +-- Task Name
 +-- Task Control Block
```

The **Task Control Block (TCB)** stores task-related information required by the kernel.

You normally don't directly modify the TCB.

FreeRTOS manages it internally.

---

# 18. Task Control Block

Conceptually:

```text
             TCB
              |
      +-------+-------+
      |       |       |
   Priority State   Stack
              |
          Stack Pointer
```

The TCB allows the scheduler to keep track of the task.

For example:

```text
Task A → TCB A
Task B → TCB B
Task C → TCB C
```

Each task has its own task-related kernel information.

---

# 19. Complete Example

```c
#include "FreeRTOS.h"
#include "task.h"

TaskHandle_t UART_TaskHandle;

void UART_Task(void *argument)
{
    while (1)
    {
        UART_Process();

        vTaskDelay(pdMS_TO_TICKS(10));
    }
}

void LED_Task(void *argument)
{
    while (1)
    {
        LED_Toggle();

        vTaskDelay(pdMS_TO_TICKS(500));
    }
}

int main(void)
{
    Hardware_Init();

    xTaskCreate(
        UART_Task,
        "UART",
        512,
        NULL,
        2,
        &UART_TaskHandle
    );

    xTaskCreate(
        LED_Task,
        "LED",
        256,
        NULL,
        1,
        NULL
    );

    vTaskStartScheduler();

    while (1)
    {
    }
}
```

Here:

```text
UART Task
    Priority = 2
    Stack    = 512 words
    Handle   = UART_TaskHandle

LED Task
    Priority = 1
    Stack    = 256 words
    Handle   = Not stored
```

---

# 20. What Happens When Scheduler Starts?

This call:

```c
vTaskStartScheduler();
```

starts the FreeRTOS scheduler.

Conceptually:

```text
main()
  |
  +-- Create UART Task
  |
  +-- Create LED Task
  |
  +-- Start Scheduler
          |
          ↓
      Scheduler
          |
     +----+----+
     |         |
   UART       LED
 Priority 2 Priority 1
```

The scheduler selects an appropriate READY task.

---

# 21. Important Difference: Function vs Task

Don't confuse these:

```c
UART_Task();
```

This is a normal function call.

Whereas:

```c
xTaskCreate(
    UART_Task,
    "UART",
    512,
    NULL,
    2,
    NULL
);
```

creates a FreeRTOS task using `UART_Task` as its task function.

---

# 22. Important Difference: Task Name vs Task Function

These are different:

```text
UART_Task
```

and:

```text
"UART"
```

```text
UART_Task → Function

"UART"    → Task name
```

The name does not determine what function executes.

---

# 23. Common Mistakes

### Mistake 1: Very large local arrays

```c
void Task(void *argument)
{
    uint8_t buffer[4096];
}
```

This can consume a large amount of task stack.

---

### Mistake 2: Very small stack

```c
xTaskCreate(
    Task,
    "Task",
    50,
    NULL,
    1,
    NULL
);
```

The task may overflow its stack.

---

### Mistake 3: Infinite CPU loop without blocking

```c
void Task(void *argument)
{
    while (1)
    {
        UART_Process();
    }
}
```

If the task doesn't block and has high priority, it may prevent lower-priority tasks from running.

---

### Mistake 4: Thinking tasks execute simultaneously

On a single-core MCU:

```text
Only one task executes at a time.
```

---

### Mistake 5: Thinking task handle is the task

```text
Task Handle → Reference to task
Task         → Actual managed execution context
```

---

# 24. Task Concepts to Remember

```text
Task
    ↓
Function managed by FreeRTOS

xTaskCreate()
    ↓
Creates the task

Task Name
    ↓
Identification/debugging

Task Parameter
    ↓
Passes data to the task

Priority
    ↓
Scheduling preference

Stack
    ↓
Private RAM used by the task

Task Handle
    ↓
Reference used to control/identify the task

TCB
    ↓
Kernel's task information

READY
    ↓
Can execute

RUNNING
    ↓
Currently executing

BLOCKED
    ↓
Waiting

SUSPENDED
    ↓
Explicitly stopped
```

---

# 25. Interview Questions

### Q1. What is a FreeRTOS task?

A task is an independently schedulable execution context managed by the FreeRTOS kernel.

### Q2. What is the purpose of `xTaskCreate()`?

It dynamically creates a FreeRTOS task.

### Q3. What is the third parameter of `xTaskCreate()`?

It specifies the task's stack depth in stack units.

### Q4. Why does every task need its own stack?

The task needs private stack space for local variables, function calls, saved context, and other execution data.

### Q5. What happens if the stack is too small?

Stack overflow can cause memory corruption and unpredictable system behavior.

### Q6. What is a task handle?

A task handle is a reference used to identify and operate on a specific task.

### Q7. What is the difference between `vTaskDelay()` and `vTaskDelayUntil()`?

`vTaskDelay()` delays relative to the current execution point, while `vTaskDelayUntil()` is designed to maintain a periodic execution schedule.

### Q8. What is a BLOCKED task?

A task that is waiting for an event, synchronization object, timeout, or other condition.

### Q9. Can two tasks execute simultaneously on a single-core MCU?

No. Only one task executes at a time.

### Q10. What is a TCB?

A Task Control Block is an internal FreeRTOS structure containing information needed to manage a task.

---

# 26. Final Summary

```text
Task
 ↓
Function managed by FreeRTOS

xTaskCreate()
 ↓
Creates task

Task
 ↓
Has its own stack
 ↓
Has priority
 ↓
Has state
 ↓
Can have a handle
 ↓
Scheduler manages it
```

The most important concepts from this chapter are:

```text
1. Task
2. xTaskCreate()
3. Task Function
4. Task Parameter
5. Priority
6. Stack
7. Task Handle
8. Task States
9. Blocking
10. vTaskDelay()
11. vTaskDelayUntil()
12. Suspend / Resume
13. Task Delete
14. TCB
```

## Next Chapter

# Chapter 3: Task Scheduling and Context Switching

We will learn:

- How the scheduler selects a task
- Preemptive scheduling
- Same-priority tasks
- Time slicing
- Context switching
- Task context
- CPU registers
- Stack Pointer
- PSP and MSP
- PendSV
- SysTick
- How FreeRTOS switches between tasks on Cortex-M