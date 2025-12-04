/**
 * @file BaseDriver.h
 * @brief 驱动基类定义（依赖倒置原则）
 * @details 所有驱动继承此基类，实现多态
 */

#ifndef BASEDRIVER_H
#define BASEDRIVER_H

#include <stdint.h>
#include <stdbool.h>

/**
 * @brief 驱动状态枚举
 */
typedef enum {
    DRIVER_UNINITIALIZED = 0,
    DRIVER_INITIALIZED,
    DRIVER_READY,
    DRIVER_ERROR
} DriverStatus_t;

/**
 * @brief 驱动基类（依赖倒置原则）
 * @details 高层模块依赖此抽象接口，而不是具体实现
 */
typedef struct BaseDriver {
    DriverStatus_t status;
    
    /**
     * @brief 初始化驱动
     * @return true 成功, false 失败
     */
    bool (*init)(struct BaseDriver* self);
    
    /**
     * @brief 去初始化驱动
     */
    void (*deinit)(struct BaseDriver* self);
    
    /**
     * @brief 获取驱动状态
     * @return DriverStatus_t 驱动状态
     */
    DriverStatus_t (*getStatus)(struct BaseDriver* self);
    
    /**
     * @brief 重置驱动
     * @return true 成功, false 失败
     */
    bool (*reset)(struct BaseDriver* self);
} BaseDriver;

/**
 * @brief 初始化驱动基类
 * @param driver 驱动对象指针
 */
void BaseDriver_Init(BaseDriver* driver);

#endif // BASEDRIVER_H

