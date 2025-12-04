/**
 * @file ConnectionManager.c
 * @brief 连接管理器实现（依赖倒置原则）
 */

#include "ConnectionManager.h"
#include <string.h>

/**
 * @brief 初始化连接管理器
 */
bool ConnectionManager_Init(ConnectionManager_t* manager, 
                           IConnection* bluetooth, 
                           IConnection* wifi) {
    if (!manager || !bluetooth || !wifi) {
        return false;
    }
    
    memset(manager, 0, sizeof(ConnectionManager_t));
    manager->bluetoothConnection = bluetooth;
    manager->wifiConnection = wifi;
    manager->currentMode = CONNECTION_MODE_AUTO;
    manager->autoSwitchEnabled = true;
    
    return true;
}

/**
 * @brief 设置连接模式
 */
bool ConnectionManager_SetMode(ConnectionManager_t* manager, ConnectionMode_t mode) {
    if (!manager) {
        return false;
    }
    
    // 断开当前连接
    IConnection* current = ConnectionManager_GetCurrentConnection(manager);
    if (current) {
        current->disconnect();
    }
    
    manager->currentMode = mode;
    
    // 连接新模式
    IConnection* newConnection = ConnectionManager_GetCurrentConnection(manager);
    if (newConnection) {
        return newConnection->init();
    }
    
    return false;
}

/**
 * @brief 获取当前连接
 */
IConnection* ConnectionManager_GetCurrentConnection(ConnectionManager_t* manager) {
    if (!manager) {
        return NULL;
    }
    
    switch (manager->currentMode) {
        case CONNECTION_MODE_BLUETOOTH:
            return manager->bluetoothConnection;
        case CONNECTION_MODE_WIFI:
            return manager->wifiConnection;
        case CONNECTION_MODE_AUTO:
            // 优先使用Wi-Fi，如果Wi-Fi未连接则使用蓝牙
            if (manager->wifiConnection && 
                manager->wifiConnection->getStatus() == CONNECTION_CONNECTED) {
                return manager->wifiConnection;
            }
            return manager->bluetoothConnection;
        default:
            return NULL;
    }
}

/**
 * @brief 处理连接断开（自动切换）
 */
void ConnectionManager_HandleDisconnect(ConnectionManager_t* manager) {
    if (!manager || !manager->autoSwitchEnabled) {
        return;
    }
    
    IConnection* current = ConnectionManager_GetCurrentConnection(manager);
    if (current && current->getStatus() == CONNECTION_DISCONNECTED) {
        // Wi-Fi断开，切换到蓝牙
        if (current == manager->wifiConnection) {
            manager->currentMode = CONNECTION_MODE_BLUETOOTH;
            if (manager->bluetoothConnection) {
                manager->bluetoothConnection->init();
            }
        }
        // 蓝牙断开，尝试切换到Wi-Fi
        else if (current == manager->bluetoothConnection) {
            if (manager->wifiConnection && 
                manager->wifiConnection->getStatus() != CONNECTION_CONNECTED) {
                manager->currentMode = CONNECTION_MODE_WIFI;
                manager->wifiConnection->init();
            }
        }
    }
}

/**
 * @brief 启用自动切换
 */
void ConnectionManager_EnableAutoSwitch(ConnectionManager_t* manager, bool enable) {
    if (manager) {
        manager->autoSwitchEnabled = enable;
    }
}

