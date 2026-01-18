#include "cgo.h"
#include "scheduler.h"
#include "iomanager.h"
#include "mutex.h"

#include "log.h"

namespace sylar {

static Scheduler* g_scheduler = nullptr;
static Mutex g_mutex;

void CgoInit(int threads) {
    Mutex::Lock lock(g_mutex);
    if (!g_scheduler) {
        printf("[CgoInit] Initializing scheduler with %d threads\n", threads);
        // Use IOManager to support timers and IO hooks (sleep, socket, etc.)
        g_scheduler = new IOManager(threads, false, "CgoRuntime");
        // IOManager constructor automatically calls start(), so we shouldn't call it again.
    } else {
        printf("[CgoInit] Scheduler already initialized\n");
    }
}

void cgo(std::function<void()> func) {
    if (!g_scheduler) {
        CgoInit(1);
    }
    g_scheduler->schedule(func);
}

void CgoWait() {
    if (g_scheduler) {
        g_scheduler->stop();
        delete g_scheduler;
        g_scheduler = nullptr;
    }
}

}
