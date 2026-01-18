#ifndef __SYLAR_CGO_H__
#define __SYLAR_CGO_H__

#include <functional>

namespace sylar {

/**
 * @brief Simple coroutine starter similar to GoLang's go
 * @param func The function to execute
 */
void cgo(std::function<void()> func);

/**
 * @brief Initialize the global scheduler.
 * @param threads Number of background threads in the pool
 */
void CgoInit(int threads = 1);

/**
 * @brief Wait for the global scheduler to finish all tasks.
 * should be called at the end of main.
 */
void CgoWait();

}

#endif
