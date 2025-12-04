/**
 * @file BluetoothDriver.h
 * @brief 蓝牙驱动头文件（单一职责原则）
 * @details 只负责蓝牙模块的驱动功能
 */

#ifndef BLUETOOTHDRIVER_H
#define BLUETOOTHDRIVER_H

#include "../../include/IConnection.h"
#include <stdint.h>
#include <stdbool.h>

/**
 * @brief 蓝牙驱动配置结构
 */
typedef struct {
    uint32_t baudRate;        // 波特率
    uint8_t deviceAddress[6]; // MAC地址
    bool autoReconnect;       // 自动重连
} BluetoothConfig_t;

/**
 * @brief 创建蓝牙连接对象
 * @param config 配置参数
 * @return IConnection* 连接接口指针，失败返回NULL
 */
IConnection* BluetoothDriver_Create(const BluetoothConfig_t* config);

/**
 * @brief 销毁蓝牙连接对象
 * @param connection 连接接口指针
 */
void BluetoothDriver_Destroy(IConnection* connection);

#endif // BLUETOOTHDRIVER_H

