/**
 * @file ExceptionManager.h
 * @brief 异常管理器（里氏替换原则）
 * @details 可以替换不同的异常处理器实现
 */

#ifndef EXCEPTIONMANAGER_H
#define EXCEPTIONMANAGER_H

#include "../../include/IExceptionHandler.h"
#include <stdint.h>
#include <stdbool.h>

/**
 * @brief 异常管理器结构
 */
typedef struct {
    IExceptionHandler* handler;  // 异常处理器（依赖抽象）
    uint32_t checkInterval;     // 检查间隔（ms）
    uint32_t lastCheckTime;     // 上次检查时间
} ExceptionManager_t;

/**
 * @brief 初始化异常管理器
 * @param manager 管理器指针
 * @param handler 异常处理器接口
 * @param interval 检查间隔（ms）
 * @return true 成功, false 失败
 */
bool ExceptionManager_Init(ExceptionManager_t* manager, 
                          IExceptionHandler* handler, 
                          uint32_t interval);

/**
 * @brief 执行异常检测（周期性调用）
 * @param manager 管理器指针
 */
void ExceptionManager_Check(ExceptionManager_t* manager);

/**
 * @brief 处理异常
 * @param manager 管理器指针
 * @param type 异常类型
 * @return true 处理成功, false 处理失败
 */
bool ExceptionManager_Handle(ExceptionManager_t* manager, ExceptionType_t type);

#endif // EXCEPTIONMANAGER_H

