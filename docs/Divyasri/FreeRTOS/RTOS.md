## 1. RTOS Basics

An RTOS  splits the program into separate tasks. Each task looks like it has the CPU to itself. Actually there is only one CPU core, and the kernel switches between tasks very fast.
 
When switching, the kernel saves the registers of the current task on its stack and restores those of the next task. This is called a context switch. On Cortex-M it is done in the PendSV interrupt.
 
The tick is a periodic interrupt from SysTick. At every tick the kernel updates the time, wakes tasks whose delay is over and checks if a switch is needed.

APIs used:
- void vTaskStartScheduler(void);
  - Used to start FreeRTOS after creating the tasks.
- TickType_t xTaskGetTickCount(void);
  - Used to know the time passed in ticks.
- pdMS_TO_TICKS(xTimeInMs)
  - Used to give time in milliseconds instead of ticks. xTimeInMs is the time in ms.

## 2. Scheduler

The scheduler is the part of the kernel that picks which task runs. The rule is simple: the highest priority task that is ready gets the CPU.

In preemptive mode , a running task is stopped immediately when a higher priority task becomes ready. This gives fast response and is the usual choice. In Non-preemptive mode , the running task continues until it completes it task.

Tasks of equal priority take turns(Round Robin).

The idle task craeted by the kernel at priority 0, so that there is always some task to run. It frees the memory of self-delated tasks. Its hook function can pu tto sleep to save power.

APIs used:
 
- taskYIELD()
  - Used to give the CPU to another ready task of the same priority.
- void vApplicationIdleHook(void);
  - Used to run your own small work in the idle task. .

## 3. Tasks
 
A task is a C function with its own stack and priority. It normally has an endless loop inside and does one job, like reading a sensor or driving a motor. A task never returns; if it has to end, it deletes itself.
 
The kernel keeps a Task Control Block (TCB) for each task, which stores its stack pointer, priority and name.

![task states](images/task_states.png)
 
Task states are:
 
- Running: using the CPU now. Only one task can be in this state.
- Ready: able to run, but a higher or equal priority task has the CPU.
- Blocked: waiting for time or an event. It uses no CPU time.
- Suspended: kept aside until another task resumes it.

A normal cycle is Ready, Running, Blocked, and then Ready again when the event comes.
Priority starts from 0, and a bigger number means higher priority. 


 APIs used:
 
- BaseType_t xTaskCreate(TaskFunction_t pxTaskCode, const char *pcName, uint16_t usStackDepth, void *pvParameters, UBaseType_t uxPriority, TaskHandle_t *pxCreatedTask);
  - Used to create a task. Parameters are the task function, name, stack in words, argument, priority and handle.
- void vTaskDelete(TaskHandle_t xTaskToDelete);
  - Used to delete a task which is no longer needed. Pass NULL to delete the current task.
- void vTaskSuspend(TaskHandle_t xTaskToSuspend);
  - Used to pause a task. Pass its handle, or NULL for the current task.
- void vTaskResume(TaskHandle_t xTaskToResume);
  - Used to run a suspended task again. Pass its handle.

 
## 4. Delays and Timing

A delay moves the task to the Blocked state, so other tasks get the CPU. 

vTaskDelayUntil is an absolute delay. 


 
APIs used:
 
- void vTaskDelay(const TickType_t xTicksToDelay);
  - Used for a simple delay. xTicksToDelay is the number of ticks.
- void vTaskDelayUntil(TickType_t *pxPreviousWakeTime, const TickType_t xTimeIncrement);
  - Used for a fixed period loop. Parameters are the last wake time and the period in ticks.

## 5. Queues
 
A queue is a buffer managed by the kernel to pass data between tasks, or from an interrupt to a task.

It works as FIFO: the first item sent is the first received. The data is copied into the queue, so the sender can reuse its variable after sending. For large data, a pointer is sent instead, and the data must stay valid until it is used.

If the queue is empty, the receiver blocks. If it is full, the sender blocks. The task wakes when data or space is available, or when the wait time ends.

APIs used:
 
- QueueHandle_t xQueueCreate(UBaseType_t uxQueueLength, UBaseType_t uxItemSize);
  - Used to create a queue. Parameters are the number of items and the size of each item in bytes.
- BaseType_t xQueueSend(QueueHandle_t xQueue, const void *pvItemToQueue, TickType_t xTicksToWait);
  - Used to send data from a task. Parameters are the queue, data address and wait time.
- BaseType_t xQueueReceive(QueueHandle_t xQueue, void *pvBuffer, TickType_t xTicksToWait);
  - Used to read data in a task. Parameters are the queue, buffer address and wait time.
- BaseType_t xQueueSendFromISR(QueueHandle_t xQueue, const void *pvItemToQueue, BaseType_t *pxHigherPriorityTaskWoken);
  - Used to send data from an interrupt. The last parameter tells if a task switch is needed.
- portYIELD_FROM_ISR(xHigherPriorityTaskWoken)
  - Used at the end of the interrupt to switch to the woken task.

## 6. Queue Sets

Normally a task can block on only one queue or semaphore. A queue set groups several of them, so one task can wait on all together.
When any member gets data, the select API returns that member's handle. The task compares the handle and then reads from that queue or takes that semaphore with zero wait time.
APIs used:
 
- QueueSetHandle_t xQueueCreateSet(const UBaseType_t uxEventQueueLength);
  - Used to create the set. The parameter is the total length of all members.
- BaseType_t xQueueAddToSet(QueueSetMemberHandle_t xQueueOrSemaphore, QueueSetHandle_t xQueueSet);
  - Used to add a queue or semaphore to the set. Parameters are the member and the set.
- QueueSetMemberHandle_t xQueueSelectFromSet(QueueSetHandle_t xQueueSet, const TickType_t xTicksToWait);
  - Used to wait and find which member is ready. Parameters are the set and wait time

## 7. Semaphores

A semaphore is a kernel counter used for signaling and synchronization. It carries no data. Give increases the count. Take decreases it, and if the count is 0 the task blocks until someone gives.
 
A binary semaphore is either 0 or 1 and starts at 0. Its main use is deferred interrupt processing: the interrupt only gives the semaphore and exits, and a waiting task does the long work. This keeps the interrupt short. If it is given twice before being taken, it still counts only once.
 
A counting semaphore remembers more than one give. For event counting, it starts at 0, and every event adds one, so no event is lost up to the maximum count. For resource counting, it starts at the number of free resources, such as 3 buffers. A task takes one to use a buffer and gives it back after.

APIs used:
 
- SemaphoreHandle_t xSemaphoreCreateBinary(void);
  - Used to create a binary semaphore. No parameters.
- SemaphoreHandle_t xSemaphoreCreateCounting(UBaseType_t uxMaxCount, UBaseType_t uxInitialCount);
  - Used to create a counting semaphore. Parameters are the maximum count and starting count.
- BaseType_t xSemaphoreTake(SemaphoreHandle_t xSemaphore, TickType_t xTicksToWait);
  - Used to wait for the signal. Parameters are the semaphore and wait time.
- BaseType_t xSemaphoreGive(SemaphoreHandle_t xSemaphore);
  - Used to give the signal from a task. The parameter is the semaphore.
- BaseType_t xSemaphoreGiveFromISR(SemaphoreHandle_t xSemaphore, BaseType_t *pxHigherPriorityTaskWoken);
  - Used to give the signal from an interrupt. Parameters are the semaphore and task switch flag.

## 8. Mutexes
 
A mutex  is a lock for a shared resource, such as I2C, UART or a global structure. Without it, one task can be preempted halfway and another task can disturb the same data.
 
The task takes the mutex, uses the resource and gives it back. Other tasks trying to take it block until it is free.
A mutex has ownership: only the task that took it can give it.

 ![Mutex](images/Mutex.png)

Priority inversion happens when a low priority task holds the lock, a high priority task waits for it, and a medium priority task preempts the low one. The high task is then delayed by the medium task. With priority inheritance, the low task temporarily gets the high priority, finishes, releases the lock and returns to its old priority.
 
APIs used:
 
- SemaphoreHandle_t xSemaphoreCreateMutex(void);
  - Used to create a mutex. No parameters.
- BaseType_t xSemaphoreTake(SemaphoreHandle_t xSemaphore, TickType_t xTicksToWait);
  - Used to lock the resource. Parameters are the mutex and wait time.
- BaseType_t xSemaphoreGive(SemaphoreHandle_t xSemaphore);
  - Used to unlock the resource. The parameter is the mutex.

## 9. Gatekeeper Tasks

A gatekeeper is the only task allowed to use a particular resource. Other tasks do not access the hardware, they send requests to the gatekeeper's queue.

 ![Gatekeeper](images/Gatekeeper.png)

 
Since only one task touches the hardware, data cannot get mixed and there is no priority inversion or deadlock from that resource. A sender only drops its message in the queue and continues its work.
 
The gatekeeper stays blocked while the queue is empty. When a message arrives, it wakes, completes the operation and then takes the next one.
 
APIs used:
 
- QueueHandle_t xQueueCreate(UBaseType_t uxQueueLength, UBaseType_t uxItemSize);
  - Used to create the request queue. Parameters are the length and item size.
- BaseType_t xQueueSend(QueueHandle_t xQueue, const void *pvItemToQueue, TickType_t xTicksToWait);
  - Used by other tasks to send requests. Parameters are the queue, data and wait time.
- BaseType_t xQueueReceive(QueueHandle_t xQueue, void *pvBuffer, TickType_t xTicksToWait);
  - Used by the gatekeeper to get the next request. Parameters are the queue, buffer and wait time.

## 10. Event Groups
 
An event group is a set of bit flags kept by the kernel. Each bit stands for one event, for example bit 0 for sensor ready and bit 1 for data received. Tasks or interrupts set the bits, and tasks wait for them.
 
A task can wait for any one bit (OR) or for all selected bits (AND). This is the main difference from a semaphore, which signals only one thing. Also, when a bit is set, all tasks waiting for it wake up together.
 
The waited bits can be cleared automatically on wake up, or left set for other use.

## 11. Software Timers
 
A software timer calls a function, named the callback, after a set time. It is managed by the kernel, so it needs no hardware timer and no separate task from your side.
 
A one-shot timer runs the callback once and stops. It is used for timeouts, such as switching off a backlight. An auto-reload timer restarts itself and is used for periodic jobs, such as blinking an LED

APIs used:
 
- TimerHandle_t xTimerCreate(const char *pcTimerName, const TickType_t xTimerPeriod, const UBaseType_t uxAutoReload, void *pvTimerID, TimerCallbackFunction_t pxCallbackFunction);
  - Used to create a timer. Parameters are the name, period, auto-reload (pdTRUE or pdFALSE), ID and callback.
- BaseType_t xTimerStart(TimerHandle_t xTimer, TickType_t xTicksToWait);
  - Used to start the timer. Parameters are the timer and wait time.
- BaseType_t xTimerStop(TimerHandle_t xTimer, TickType_t xTicksToWait);
  - Used to stop the timer. Parameters are the same as start.
- BaseType_t xTimerReset(TimerHandle_t xTimer, TickType_t xTicksToWait);
  - Used to restart the time period, for example in a timeout. Parameters are the same as start.
- BaseType_t xTimerChangePeriod(TimerHandle_t xTimer, TickType_t xNewPeriod, TickType_t xTicksToWait);
  - Used to change the period while running. It also starts a stopped timer. Parameters are the timer, new period and wait time.
- void vTimerCallback(TimerHandle_t xTimer);
  - Your own callback function, run when the timer expires. xTimer tells which timer expired. The name can be anything.
 
## 12. UART 
 
 
For transmit, tasks put messages in a queue. A gatekeeper task takes one message, starts sending and blocks on a semaphore. The transmit complete callback gives the semaphore, and the task then sends the next message. This prevents messages from mixing.
 
For receive, reception of one byte is started. When it arrives, the callback puts it in a queue and starts reception again. A task reads the bytes and builds the full message, for example until a newline.
 
This way the interrupt only moves data, and the processing is done in tasks.  

APIs used:
 
- HAL_StatusTypeDef HAL_UART_Transmit_IT(UART_HandleTypeDef *huart, const uint8_t *pData, uint16_t Size);
  - Used to send data using interrupt. Parameters are the UART, data and size.
- HAL_StatusTypeDef HAL_UART_Receive_IT(UART_HandleTypeDef *huart, uint8_t *pData, uint16_t Size);
  - Used to receive data using interrupt. Parameters are the UART, buffer and size.
- void HAL_UART_TxCpltCallback(UART_HandleTypeDef *huart);
  - Called when sending is complete. Give the semaphore here.
- void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart);
  - Called when data is received. Send it to the queue here.

## 13. Heap Memory Management

Every task, queue, semaphore, mutex, event group and timer needs RAM. FreeRTOS can get this memory in two ways.

In dynamic allocation, the kernel takes memory from the FreeRTOS heap when the object is created, using APIs like xTaskCreate. 
In static allocation, you give the memory yourself as arrays and structures, using APIs like xTaskCreateStatic. 

FreeRTOS does not normally use malloc directly. It has five heap files, and only one is added to the project:

- heap_1: only allocates, memory cannot be freed. For systems that never delete anything.
- heap_2: allows free, but does not join free blocks. It is an old method.
- heap_3: uses the normal malloc and free, made thread safe.
- heap_4: allows free and joins neighbouring free blocks, which reduces fragmentation.
- heap_5: like heap_4, but can use several separate RAM regions.


## 14. Task Notifications

Every task has a built-in 32-bit notification value. Another task or an interrupt can write to it directly and wake the task.

It can work like a binary semaphore, a counting semaphore, a set of event flags, or a one-item mailbox.
 Only one task can receive a notification, because the sender must name that task. It holds only one 32-bit value, not a list of items. The sender does not block waiting for the receiver.

Use it when there is exactly one receiver.

APIs used:

- BaseType_t xTaskNotifyGive(TaskHandle_t xTaskToNotify);
  - Used to signal a task from another task. The parameter is the receiving task.
- void vTaskNotifyGiveFromISR(TaskHandle_t xTaskToNotify, BaseType_t *pxHigherPriorityTaskWoken);
  - Used to signal a task from an interrupt. Parameters are the task and switch flag.
- uint32_t ulTaskNotifyTake(BaseType_t xClearCountOnExit, TickType_t xTicksToWait);
  - Used to wait for the signal. pdTRUE clears the count (binary), pdFALSE reduces it by one (counting). The second parameter is the wait time.
- BaseType_t xTaskNotify(TaskHandle_t xTaskToNotify, uint32_t ulValue, eNotifyAction eAction);
  - Used to send bits or a value. Parameters are the task, value and action, such as eSetBits or eSetValueWithOverwrite.
- BaseType_t xTaskNotifyWait(uint32_t ulBitsToClearOnEntry, uint32_t ulBitsToClearOnExit, uint32_t *pulNotificationValue, TickType_t xTicksToWait);
  - Used to receive the value. Parameters are bits to clear before and after, where to store the value, and wait time.


## 15. CMSIS-RTOS

CMSIS-RTOS  is a common ARM layer on top of FreeRTOS. STM32CubeMX generates code using it. The working is the same, only the API names are different. Stack size here is given in bytes.

Tasks:
 
- osThreadId_t osThreadNew(osThreadFunc_t func, void *argument, const osThreadAttr_t *attr);
  - Used to create a task. Parameters are the function, argument and settings like stack and priority.
- osStatus_t osThreadTerminate(osThreadId_t thread_id);
  - Used to delete a task. The parameter is the task ID.
 
Delays:
 
- osStatus_t osDelay(uint32_t ticks);
  - Used for a simple delay. The parameter is ticks.
- osStatus_t osDelayUntil(uint32_t ticks);
  - Used for fixed period work. The parameter is the tick value to wake up at.
 
Queues:
 
- osMessageQueueId_t osMessageQueueNew(uint32_t msg_count, uint32_t msg_size, const osMessageQueueAttr_t *attr);
  - Used to create a queue. Parameters are the length, item size and settings.
- osStatus_t osMessageQueuePut(osMessageQueueId_t mq_id, const void *msg_ptr, uint8_t msg_prio, uint32_t timeout);
  - Used to send data. Parameters are the queue, data, priority (not used by FreeRTOS) and wait time.
- osStatus_t osMessageQueueGet(osMessageQueueId_t mq_id, void *msg_ptr, uint8_t *msg_prio, uint32_t timeout);
  - Used to receive data. Parameters are the queue, buffer, priority (can be NULL) and wait time.
 
Semaphores:
 
- osSemaphoreId_t osSemaphoreNew(uint32_t max_count, uint32_t initial_count, const osSemaphoreAttr_t *attr);
  - Used to create a semaphore. Parameters are the maximum count, starting count and settings.
- osStatus_t osSemaphoreAcquire(osSemaphoreId_t semaphore_id, uint32_t timeout);
  - Used to wait for a semaphore. Parameters are the semaphore and wait time.
- osStatus_t osSemaphoreRelease(osSemaphoreId_t semaphore_id);
  - Used to give a semaphore. The parameter is the semaphore.
 
Mutexes:
 
- osMutexId_t osMutexNew(const osMutexAttr_t *attr);
  - Used to create a mutex. The parameter is settings or NULL.
- osStatus_t osMutexAcquire(osMutexId_t mutex_id, uint32_t timeout);
  - Used to lock. Parameters are the mutex and wait time.
- osStatus_t osMutexRelease(osMutexId_t mutex_id);
  - Used to unlock. The parameter is the mutex.
 
Event flags:
 
- osEventFlagsId_t osEventFlagsNew(const osEventFlagsAttr_t *attr);
  - Used to create event flags. The parameter is settings or NULL.
- uint32_t osEventFlagsSet(osEventFlagsId_t ef_id, uint32_t flags);
  - Used to set flags. Parameters are the ID and bits.
- uint32_t osEventFlagsWait(osEventFlagsId_t ef_id, uint32_t flags, uint32_t options, uint32_t timeout);
  - Used to wait for flags. Parameters are the ID, bits, osFlagsWaitAny or osFlagsWaitAll, and wait time.
 
Timers:
 
- osTimerId_t osTimerNew(osTimerFunc_t func, osTimerType_t type, void *argument, const osTimerAttr_t *attr);
  - Used to create a timer. Parameters are the callback, osTimerOnce or osTimerPeriodic, argument and settings.
- osStatus_t osTimerStart(osTimerId_t timer_id, uint32_t ticks);
  - Used to start a timer. Parameters are the ID and period in ticks.
- osStatus_t osTimerStop(osTimerId_t timer_id);
  - Used to stop a timer. The parameter is the ID.
 
