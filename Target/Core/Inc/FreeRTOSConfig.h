#ifndef FREERTOS_CONFIG_H
#define FREERTOS_CONFIG_H

/* -----------------------------------------------------------
 * Application specific definitions.
 * 这是一份适用于 STM32 的基础 FreeRTOS 配置文件模板
 * ---------------------------------------------------------- */

/* 1. 基础系统配置 */
#define configUSE_PREEMPTION                    1           // 1: 使用抢占式调度器; 0: 使用协程
#define configUSE_TIME_SLICING                  1           // 1: 开启时间片轮转
#define configUSE_PORT_OPTIMISED_TASK_SELECTION 1           // 1: 使用硬件计算下一个要运行的任务(针对Cortex-M)
#define configCPU_CLOCK_HZ                      ( 168000000 ) // [!!!重要!!!] 修改为你芯片的实际主频，例如 F1 是 72000000，F4可能是 168000000
#define configTICK_RATE_HZ                      ( 1000 )    // RTOS 系统节拍频率(Tick)，1000表示1ms一次中断
#define configMAX_PRIORITIES                    ( 5 )       // 可用的最大优先级数量 (0 到 configMAX_PRIORITIES-1)
#define configMINIMAL_STACK_SIZE                ( ( uint16_t ) 128 ) // 空闲任务的栈大小 (单位: 字/Word，即 128*4=512 字节)
#define configMAX_TASK_NAME_LEN                 ( 16 )      // 任务名称的最大长度

/* 2. 内存分配相关 */
#define configSUPPORT_DYNAMIC_ALLOCATION        1           // 1: 支持动态内存分配 (使用 heap_4.c 必须开启)
#define configTOTAL_HEAP_SIZE                   ( ( size_t ) ( 15 * 1024 ) ) // FreeRTOS 的总堆空间大小 (这里设为15KB，根据你单片机的SRAM修改)

/* 3. 钩子函数(Hook)相关 (为避免报错，初始建议全关) */
#define configUSE_IDLE_HOOK                     0           // 空闲任务钩子
#define configUSE_TICK_HOOK                     0           // 节拍中断钩子
#define configUSE_MALLOC_FAILED_HOOK            0           // 内存分配失败钩子
#define configCHECK_FOR_STACK_OVERFLOW          0           // 栈溢出检查

/* 4. 软件定时器相关 (不需要可关闭) */
#define configUSE_TIMERS                        1           // 1: 启用软件定时器
#define configTIMER_TASK_PRIORITY               ( 2 )       // 定时器服务任务的优先级
#define configTIMER_QUEUE_LENGTH                10          // 定时器命令队列的长度
#define configTIMER_TASK_STACK_DEPTH            ( configMINIMAL_STACK_SIZE * 2 )

/* 5. API 函数包含配置 (1: 编译该API; 0: 裁剪该API以节省空间) */
#define INCLUDE_vTaskPrioritySet                1
#define INCLUDE_uxTaskPriorityGet               1
#define INCLUDE_vTaskDelete                     1
#define INCLUDE_vTaskCleanUpResources           0
#define INCLUDE_vTaskSuspend                    1
#define INCLUDE_vTaskDelayUntil                 1
#define INCLUDE_vTaskDelay                      1


/* -----------------------------------------------------------
 * 中断优先级配置 (Cortex-M 架构专属且极其重要！)
 * ---------------------------------------------------------- */
#ifdef __NVIC_PRIO_BITS
  #define configPRIO_BITS         __NVIC_PRIO_BITS
#else
  #define configPRIO_BITS         4        // 大多数 STM32 都是 4 位优先级
#endif

/* 最低中断优先级 (通常是 15，即 0b1111) */
#define configLIBRARY_LOWEST_INTERRUPT_PRIORITY         15

/* FreeRTOS 可管理的最高中断优先级。
 * 优先级高于此值(即数字小于5)的中断，FreeRTOS 将无法屏蔽，也不允许在这些中断里调用 FreeRTOS API！ */
#define configLIBRARY_MAX_SYSCALL_INTERRUPT_PRIORITY    5

/* Cortex-M 核心内部使用的优先级数值 (需要左移位) */
#define configKERNEL_INTERRUPT_PRIORITY   ( configLIBRARY_LOWEST_INTERRUPT_PRIORITY << (8 - configPRIO_BITS) )
#define configMAX_SYSCALL_INTERRUPT_PRIORITY  ( configLIBRARY_MAX_SYSCALL_INTERRUPT_PRIORITY << (8 - configPRIO_BITS) )

#define configUSE_16_BIT_TICKS                  0

/* -----------------------------------------------------------
 * 中断向量映射 (避免与 stm32xxxx_it.c 冲突的核心)
 * ---------------------------------------------------------- */
#define vPortSVCHandler    SVC_Handler
#define xPortPendSVHandler PendSV_Handler
#define xPortSysTickHandler SysTick_Handler

#endif /* FREERTOS_CONFIG_H */

