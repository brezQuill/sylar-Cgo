#include "sylar/cgo.h"
#include "sylar/log.h"
#include "sylar/fiber.h"
#include <unistd.h>

static sylar::Logger::ptr g_logger = SYLAR_LOG_ROOT();

void task1() {
    SYLAR_LOG_INFO(g_logger) << "Task 1 running in fiber " << sylar::Fiber::GetThis()->getId();
    sleep(1);
    SYLAR_LOG_INFO(g_logger) << "Task 1 finished";
}

void task2() {
    SYLAR_LOG_INFO(g_logger) << "Task 2 running in fiber " << sylar::Fiber::GetThis()->getId();
    sleep(1);
    SYLAR_LOG_INFO(g_logger) << "Task 2 finished";
}

int main() {
    // Optional: Initialize with specific thread count
    sylar::CgoInit(2);

    SYLAR_LOG_INFO(g_logger) << "Starting cgo tasks";

    // Start a couple of tasks
    sylar::cgo(task1);
    sylar::cgo(task2);
    
    sylar::cgo([](){
        SYLAR_LOG_INFO(g_logger) << "Lambda task running in fiber " << sylar::Fiber::GetThis()->getId();
    });

    SYLAR_LOG_INFO(g_logger) << "Main thread continuing...";
    
    // In a real Go program, the runtime handles waiting, but here we explicit wait.
    sylar::CgoWait();
    
    SYLAR_LOG_INFO(g_logger) << "All tasks finished";
    
    return 0;
}
