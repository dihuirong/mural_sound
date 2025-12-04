/**
 * @file IConnection.h
 * @brief 连接接口定义（接口隔离原则）
 * @details 将蓝牙和Wi-Fi连接功能分离为独立接口
 */

#ifndef ICONNECTION_H
#define ICONNECTION_H

#include <stdint.h>
#include <stdbool.h>

/**
 * @brief 连接状态枚举
 */
typedef enum {
    CONNECTION_DISCONNECTED = 0,
    CONNECTION_CONNECTING,
    CONNECTION_CONNECTED,
    CONNECTION_ERROR
} ConnectionStatus_t;

/**
 * @brief 连接接口（接口隔离原则）
 * @details 只包含连接相关的核心方法，不包含其他无关功能
 */
typedef struct IConnection {
    /**
     * @brief 初始化连接
     * @return true 成功, false 失败
     */
    bool (*init)(void);
    
    /**
     * @brief 连接设备
     * @param address 设备地址（蓝牙MAC地址或Wi-Fi SSID）
     * @param password 密码（Wi-Fi需要，蓝牙可为NULL）
     * @return true 成功, false 失败
     */
    bool (*connect)(const char* address, const char* password);
    
    /**
     * @brief 断开连接
     */
    void (*disconnect)(void);
    
    /**
     * @brief 获取连接状态
     * @return ConnectionStatus_t 连接状态
     */
    ConnectionStatus_t (*getStatus)(void);
    
    /**
     * @brief 发送数据
     * @param data 数据指针
     * @param length 数据长度
     * @return 实际发送的字节数
     */
    int32_t (*send)(const uint8_t* data, uint32_t length);
    
    /**
     * @brief 接收数据
     * @param buffer 接收缓冲区
     * @param maxLength 最大接收长度
     * @return 实际接收的字节数
     */
    int32_t (*receive)(uint8_t* buffer, uint32_t maxLength);
    
    /**
     * @brief 启用自动重连
     * @param enable true 启用, false 禁用
     */
    void (*enableAutoReconnect)(bool enable);
    
    /**
     * @brief 销毁连接对象
     */
    void (*destroy)(void);
} IConnection;

#endif // ICONNECTION_H

