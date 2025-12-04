/**
 * @file TemperatureHandler.c
 * @brief 温度异常处理器实现（里氏替换原则）
 */

#include "TemperatureHandler.h"
#include <stdlib.h>
#include <string.h>

// 温度处理器私有数据结构
typedef struct {
    IExceptionHandler interface;
    TemperatureHandlerConfig_t config;
    bool initialized;
} TemperatureHandler_t;

// 前向声明
static bool Temperature_Init(void);
static bool Temperature_Detect(void);
static bool Temperature_Handle(ExceptionType_t type);
static bool Temperature_RegisterCallback(ExceptionType_t type, void (*callback)(ExceptionType_t));
static void Temperature_Destroy(void);

/**
 * @brief 创建温度异常处理器
 */
IExceptionHandler* TemperatureHandler_Create(const TemperatureHandlerConfig_t* config) {
    TemperatureHandler_t* handler = (TemperatureHandler_t*)malloc(sizeof(TemperatureHandler_t));
    if (!handler) {
        return NULL;
    }
    
    memset(handler, 0, sizeof(TemperatureHandler_t));
    
    // 初始化接口函数指针
    handler->interface.init = Temperature_Init;
    handler->interface.detect = Temperature_Detect;
    handler->interface.handle = Temperature_Handle;
    handler->interface.registerCallback = Temperature_RegisterCallback;
    handler->interface.destroy = Temperature_Destroy;
    
    // 复制配置
    if (config) {
        memcpy(&handler->config, config, sizeof(TemperatureHandlerConfig_t));
    } else {
        // 默认配置
        handler->config.highThreshold = 65.0f;
        handler->config.lowThreshold = 50.0f;
        handler->config.currentTemperature = 25.0f;
    }
    
    handler->initialized = false;
    
    return (IExceptionHandler*)handler;
}

/**
 * @brief 初始化温度处理器
 */
static bool Temperature_Init(void) {
    TemperatureHandler_t* handler = (TemperatureHandler_t*)((IExceptionHandler*)Temperature_Init - offsetof(TemperatureHandler_t, interface));
    handler->initialized = true;
    // TODO: 初始化温度传感器
    return true;
}

/**
 * @brief 检测异常
 */
static bool Temperature_Detect(void) {
    TemperatureHandler_t* handler = (TemperatureHandler_t*)((IExceptionHandler*)Temperature_Detect - offsetof(TemperatureHandler_t, interface));
    
    if (!handler->initialized) {
        return false;
    }
    
    // 检测高温
    if (handler->config.currentTemperature >= handler->config.highThreshold) {
        return true;
    }
    
    return false;
}

/**
 * @brief 处理异常
 */
static bool Temperature_Handle(ExceptionType_t type) {
    if (type != EXCEPTION_TEMPERATURE_HIGH) {
        return false;
    }
    
    TemperatureHandler_t* handler = (TemperatureHandler_t*)((IExceptionHandler*)Temperature_Handle - offsetof(TemperatureHandler_t, interface));
    
    // TODO: 实现温度异常处理
    // 1. 降低音量至50%
    // 2. 在屏幕显示"设备降温中"
    // 3. 启动风扇（如果有）
    
    return true;
}

/**
 * @brief 注册异常回调
 */
static bool Temperature_RegisterCallback(ExceptionType_t type, void (*callback)(ExceptionType_t)) {
    // TODO: 实现回调注册
    return true;
}

/**
 * @brief 销毁温度处理器
 */
static void Temperature_Destroy(void) {
    // 对象销毁逻辑
}

/**
 * @brief 销毁温度异常处理器（外部调用）
 */
void TemperatureHandler_Destroy(IExceptionHandler* handler) {
    if (handler) {
        handler->destroy();
        free(handler);
    }
}

/**
 * @brief 更新温度值
 */
void TemperatureHandler_UpdateTemperature(IExceptionHandler* handler, float temperature) {
    if (!handler) {
        return;
    }
    
    TemperatureHandler_t* tempHandler = (TemperatureHandler_t*)handler;
    tempHandler->config.currentTemperature = temperature;
}

