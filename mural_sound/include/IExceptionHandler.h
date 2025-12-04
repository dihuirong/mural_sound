/**
 * @file IExceptionHandler.h
 * @brief 异常处理接口定义（接口隔离原则）
 * @details 定义异常检测和处理接口
 */

#ifndef IEXCEPTIONHANDLER_H
#define IEXCEPTIONHANDLER_H

#include <stdint.h>
#include <stdbool.h>

/**
 * @brief 异常类型枚举
 */
typedef enum {
    EXCEPTION_TEMPERATURE_HIGH = 0,
    EXCEPTION_POWER_LOW,
    EXCEPTION_FILE_ERROR,
    EXCEPTION_MODULE_ERROR,
    EXCEPTION_MEMORY_ERROR
} ExceptionType_t;

/**
 * @brief 异常处理接口（接口隔离原则）
 */
typedef struct IExceptionHandler {
    /**
     * @brief 初始化异常处理器
     * @return true 成功, false 失败
     */
    bool (*init)(void);
    
    /**
     * @brief 检测异常
     * @return true 有异常, false 无异常
     */
    bool (*detect)(void);
    
    /**
     * @brief 处理异常
     * @param type 异常类型
     * @return true 处理成功, false 处理失败
     */
    bool (*handle)(ExceptionType_t type);
    
    /**
     * @brief 注册异常回调
     * @param type 异常类型
     * @param callback 回调函数
     * @return true 成功, false 失败
     */
    bool (*registerCallback)(ExceptionType_t type, void (*callback)(ExceptionType_t));
    
    /**
     * @brief 销毁异常处理器对象
     */
    void (*destroy)(void);
} IExceptionHandler;

#endif // IEXCEPTIONHANDLER_H

