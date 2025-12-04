/**
 * @file ConnectionManager.h
 * @brief 连接管理器（依赖倒置原则）
 * @details 依赖IConnection接口，不依赖具体实现
 */

#ifndef CONNECTIONMANAGER_H
#define CONNECTIONMANAGER_H

#include "../../include/IConnection.h"
#include <stdint.h>
#include <stdbool.h>

/**
 * @brief 连接模式枚举
 */
typedef enum {
    CONNECTION_MODE_BLUETOOTH = 0,
    CONNECTION_MODE_WIFI,
    CONNECTION_MODE_AUTO
} ConnectionMode_t;

/**
 * @brief 连接管理器结构
 */
typedef struct {
    IConnection* bluetoothConnection;  // 蓝牙连接（依赖抽象）
    IConnection* wifiConnection;        // Wi-Fi连接（依赖抽象）
    ConnectionMode_t currentMode;       // 当前连接模式
    bool autoSwitchEnabled;             // 自动切换启用
} ConnectionManager_t;

/**
 * @brief 初始化连接管理器
 * @param manager 管理器指针
 * @param bluetooth 蓝牙连接接口
 * @param wifi Wi-Fi连接接口
 * @return true 成功, false 失败
 */
bool ConnectionManager_Init(ConnectionManager_t* manager, 
                           IConnection* bluetooth, 
                           IConnection* wifi);

/**
 * @brief 设置连接模式
 * @param manager 管理器指针
 * @param mode 连接模式
 * @return true 成功, false 失败
 */
bool ConnectionManager_SetMode(ConnectionManager_t* manager, ConnectionMode_t mode);

/**
 * @brief 获取当前连接
 * @param manager 管理器指针
 * @return IConnection* 当前连接接口，失败返回NULL
 */
IConnection* ConnectionManager_GetCurrentConnection(ConnectionManager_t* manager);

/**
 * @brief 处理连接断开（自动切换）
 * @param manager 管理器指针
 */
void ConnectionManager_HandleDisconnect(ConnectionManager_t* manager);

/**
 * @brief 启用自动切换
 * @param manager 管理器指针
 * @param enable true 启用, false 禁用
 */
void ConnectionManager_EnableAutoSwitch(ConnectionManager_t* manager, bool enable);

#endif // CONNECTIONMANAGER_H

