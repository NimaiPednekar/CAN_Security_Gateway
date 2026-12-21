# FreeRTOS

## What is RTOS?
- Resource manager.
- Guarantees deadlines.

## Performance Metrics
- Deadline: Deriving the right results within a set time constraint.
- Reliability: Running in predictable way with a guaranteed response.

- A kernel is the core of the operating system with control over booting, thread scheduling, inter-thread communication and synchronization.

## Context Switching
- Suppose we have two threads.
- Now both threads will mostly have their infinite while loops.
- We will need both threads to execute, to enable this we use context switching.
- Thread 1 [executing] -> Save execution state of thread 1 -> restore execution state of thread 2 -> Switch to thread 2 -> \
save execution state of thread 2 -> restore execution state of thread 2 -> switch to thread 1.
- Happens so fast that it looks like tasks are running in parallel.

- A thread needs a stack. - just an array of memory.
- It also needs a program or task function.

## Data Types

- TickType_t: \
        Unsigned 16-bit type \
        Unsigned 32-bit type \
        Based on config settings

- BaseType_t: \
        Unsigned 16-bit type on 16-bit architecture \
        Unsigned 32-bit type on 32-bit architecture

## Software Timers

- Software Timers are used to schedule the execution of a function at a set time in the future, or periodically with a fixed frequency.
- The function executed by the software timer is called the software timer's callback function.
- They are implemented under the control of RTOS kernel.
- They do not require harware support and are not related to the hardware timers.

### Auto-Reload Timer 
- Once started, it will re-start itself each time it expires, resulting in periodic execution of its callback function.

### One-shot Timer 
- Once started, it will execute its callback function once only.
- It can be restarted manually, but will not restart itself.

### Period 
- The time between the software timer being started, and the software timer's callback function executing.

### Dormant State 
- Callback function does not execute.

### Running State
- Executes callback function.

![Diagram](images/timer_state_autoreload.png)
![Diagram](images/timer_state_oneshot.png)

## Event Groups

- Event groups allow a task to wait in the blocked state for a combination of one or more events to occur.
- Event groups unblock all the tasks that were waiting for the same event, or combination of events, when the event occurs.
- Used for synchronizing tasks and broadcasting event to multiple tasks.
- They reduce RAM usage by allowing us to replace multiple binary semaphores with a single event group.
- An event group is a set of event flags.
- An event flag is a boolean value (1 or 0) used to indicate whether an event as occured or not.
- An event flag is stored in a single bit and the state of all event flags can be stored in a single variable.
- Event flags are also called event bits.

## Task Notifications

- Notifications allow tasks to communicate with each other directly without going through communication objects such as queues, semaphores and event groups.
- Has two states:
    - Pending: When a task receives a notification, its notification state is set to pending.
    - Not Pending: When a task reads its notification value, its notification state is set to not-pending.
- Faster than using queues, semaphores and event groups to perform an equivalent operation.
- Requires significantly less RAM than using a queue, semaphore or an even group.
- Cannot be used to send event or data from an ISR - although can be used to send from an ISR to a task.
- Cannot be sent to multiple tasks.

## The Scheduler

- The scheduling algorithm is the software routine that decides which ready state task to transition into the running state.
- The FreeRTOS task scheduler will ensure tasks that share a priority are selected to enter the Running state in turn, this policy is referred to as Round Robin.
- The Round Robin scheduling algorithm in FreeRTOS does not guarantee time is shared equally between tasks of equal priority, only that Ready tasks of equal priority will enter the Running state in turn.

## CMSIS-RTOS

### RTOS APIs
- RTOS APIs define the programming interface (i.e. functions) that programmers use when interacting with RTOS.
- RTOS APIs expose all the RTOS functions.

### Generic RTOS APIs
- They are not tied to a specific RTOS.
- They are implemented as a wrapper layer above the RTOS APIs.

![Diagram](images/RTOS_Structure.png)

- There are 2 generic APIs that can be used with FreeRTOS
    - CMSIS-RTOS: Cortex Microcontroller Software Interface - RTOS \
        This is vendor independent API standard created by ARM

    - POSIX: Portable Operating System Interface \
        This API is mostly used in General Purpose Operating System like Linux.

- Pros 
    - Allows us to write code once and run on multiple MCUs, changing only the RTOS.
    - Allows middleware vendors to write code that interacts with a single API while at the same time supports multiple real-time operating systems.

- Cons 
    - Because of its general nature, unique portions of a particular RTOS may be left out.

- CMSIS-RTOS functions use structures as inputs.
- CMSIS-RTOS task creation functions stack size argument is in bytes while FreeRTOS takes words (4 bytes) as argument.

## FreeRTOS Heap Memory Management

### heap1.c 
- Implements basic pvPortMalloc()
- Does not implement pvPortFree()
- Always deterministic
- Cannot fragment memory \
![Diagram](images/heap1.png)

### heap2.c 
- For backward compatibility.
- Not recommended for new designs.

### heap3.c 
- Uses standard malloc() and free().
- Temporarily suspends the scheduler.

### heap4.c 
- Uses first fit algorithm to allocate RAM.
- Combines adjacent free blocks of memory into single larger block.
- Not deterministic.
- Faster. \
![Diagram](images/heap4.png)

### heap5.c 
- Allocates from multiple memory spaces.
- Used when RAM is not contiguous in memory map.
