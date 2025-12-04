/**
 * @file ExceptionManager.c
 * @brief 异常管理器实现（里氏替换原则）
 */

#include "ExceptionManager.h"
#include <string.h>

/**
 * @brief 初始化异常管理器
 */
bool ExceptionManager_Init(ExceptionManager_t* manager, 
                          IExceptionHandler* handler, 
                          uint32_t interval) {
    if (!manager || !handler) {
        return false;
    }
    
    memset(manager, 0, sizeof(ExceptionManager_t));
    manager->handler = handler;
    manager->checkInterval = interval;
    manager->lastCheckTime = 0;
    
    return handler->init();
}

/**
 * @brief 执行异常检测（周期性调用）
 */
void ExceptionManager_Check(ExceptionManager_t* manager) {
    if (!manager || !manager->handler) {
        return;
    }
    
    // TODO: 实现时间检查逻辑
    // uint32_t currentTime = GetSystemTime();
    // if (currentTime - manager->lastCheckTime >= manager->checkInterval) {
    //     manager->lastCheckTime = currentTime;
    //     if (manager->handler->detect()) {
    //         // 检测到异常，需要进一步处理
    //     }
    // }
    
    // 简化实现
    if (manager->handler->detect()) {
        // 检测到异常
    }
}

/**
 * @brief 处理异常
 */
bool ExceptionManager_Handle(ExceptionManager_t* manager, ExceptionType_t type) {
    if (!manager || !manager->handler) {
        return false;
    }
    
    return manager->handler->handle(type);
}

