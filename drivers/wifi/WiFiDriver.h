/**
 * @file WiFiDriver.h
 * @brief Wi-Fi驱动头文件（单一职责原则）
 * @details 只负责Wi-Fi模块的驱动功能
 */

#ifndef WIFIDRIVER_H
#define WIFIDRIVER_H

#include "../../include/IConnection.h"
#include <stdint.h>
#include <stdbool.h>

/**
 * @brief Wi-Fi驱动配置结构
 */
typedef struct {
    uint32_t baudRate;    // 波特率
    char ssid[32];        // SSID
    char password[64];    // 密码
    bool autoReconnect;   // 自动重连
} WiFiConfig_t;

/**
 * @brief 创建Wi-Fi连接对象
 * @param config 配置参数
 * @return IConnection* 连接接口指针，失败返回NULL
 */
IConnection* WiFiDriver_Create(const WiFiConfig_t* config);

/**
 * @brief 销毁Wi-Fi连接对象
 * @param connection 连接接口指针
 */
void WiFiDriver_Destroy(IConnection* connection);

/**
 * @brief 一键配网
 * @param ssid SSID
 * @param password 密码
 * @return true 成功, false 失败
 */
bool WiFiDriver_QuickConfig(const char* ssid, const char* password);

#endif // WIFIDRIVER_H

