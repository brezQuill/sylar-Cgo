# Sylar-Cgo

Sylar-Cgo 是一个轻量级的 C++11 协程运行时，提供了类似 Go 语言的并发原语。它将核心的协程和调度引擎从 [Sylar](https://github.com/zhongluqiang/sylar-from-scratch) 框架中分离出来，允许 C++ 开发者以同步逻辑编写高并发代码。

## 特性

- **类 Go 语法**: 使用 `sylar::cgo(func)` 启动协程，就像 Go 中的 `go func()` 一样简单。
- **M:N 调度**: 实现了一个 M:N 调度器，将数百万个有状态的协程（Fibers）复用到少量的 OS 线程池上运行。
- **非阻塞 IO**: 内置系统调用 Hook（通过 `dlsym`），支持 socket IO 和 sleep。像 `sleep` 或 `recv` 这样的同步调用会自动挂起协程，而不会阻塞底层线程。
- **高性能**: 优化的基于 `ucontext_t` 的上下文切换和基于 epoll 的事件循环。
- **最小依赖**: 裁剪至仅包含核心组件（Fiber, Scheduler, IOManager, Timer），易于集成。

## 快速开始

### 前置要求

- GCC 4.8+ (支持 C++11)
- CMake
- Linux 环境 (依赖 `ucontext` 和 `epoll`)

### 编译

```bash
mkdir build && cd build
cmake ..
make
```

### 使用示例

```cpp
#include "sylar/cgo.h"
#include "sylar/log.h"
#include <unistd.h> // for sleep

void task() {
    // 这里的 sleep 被 hook 了！
    // 它会挂起当前协程，让出 CPU 给线程池中的其他任务
    sleep(1); 
    printf("Task finished\n");
}

int main() {
    // 1. 初始化运行时 (启动线程池)
    sylar::CgoInit(2); // 使用 2 个后台线程

    // 2. 启动协程
    sylar::cgo(task);
    
    sylar::cgo([](){
        printf("Lambda task executing...\n");
    });

    // 3. 等待所有任务完成
    sylar::CgoWait();
    
    return 0;
}
```

## 架构

本项目包含分离出的核心模块：

- **Fiber**: 封装 `ucontext_t` 实现协作式用户态线程。
- **Scheduler**: 一个线程池，从队列中消费任务（协程/回调）。
- **IOManager**: 扩展了 Scheduler，处理 IO 事件（epoll）和定时器。
- **Hook**: 拦截 C 库系统调用，以集成到 IOManager 中。

## 许可证

本项目是 Sylar 服务器框架的重构子集。
