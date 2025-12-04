/**
 * @file TemperatureHandler.h
 * @brief 温度异常处理器（里氏替换原则）
 * @details 可以替换IExceptionHandler的任何实现
 */

#ifndef TEMPERATUREHANDLER_H
#define TEMPERATUREHANDLER_H

#include "../../include/IExceptionHandler.h"
#include <stdint.h>
#include <stdbool.h>

/**
 * @brief 温度异常处理器配置
 */
typedef struct {
    float highThreshold;      // 高温阈值（℃）
    float lowThreshold;       // 低温阈值（℃）
    float currentTemperature; // 当前温度
} TemperatureHandlerConfig_t;

/**
 * @brief 创建温度异常处理器
 * @param config 配置参数
 * @return IExceptionHandler* 异常处理器接口，失败返回NULL
 */
IExceptionHandler* TemperatureHandler_Create(const TemperatureHandlerConfig_t* config);

/**
 * @brief 销毁温度异常处理器
 * @param handler 异常处理器接口
 */
void TemperatureHandler_Destroy(IExceptionHandler* handler);

/**
 * @brief 更新温度值
 * @param handler 异常处理器接口
 * @param temperature 温度值
 */
void TemperatureHandler_UpdateTemperature(IExceptionHandler* handler, float temperature);

#endif // TEMPERATUREHANDLER_H

