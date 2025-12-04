/**
 * @file SystemConfig.h
 * @brief 系统配置文件
 */

#ifndef SYSTEMCONFIG_H
#define SYSTEMCONFIG_H

#include <stdint.h>
#include <stdbool.h>

/**
 * @brief 系统配置结构
 */
typedef struct {
    // 连接配置
    struct {
        bool bluetoothEnabled;
        bool wifiEnabled;
        bool autoSwitchEnabled;
        uint32_t reconnectTimeout;  // 重连超时时间（ms）
    } connection;
    
    // 媒体配置
    struct {
        uint8_t defaultVolume;      // 默认音量 (1-100)
        uint8_t maxVolume;          // 最大音量
        bool autoPlay;              // 自动播放
    } media;
    
    // 异常处理配置
    struct {
        uint32_t checkInterval;     // 检查间隔（ms）
        float temperatureHighThreshold;  // 高温阈值
        float temperatureLowThreshold;   // 低温阈值
        uint8_t lowBatteryThreshold;     // 低电量阈值（%）
    } exception;
    
    // 性能配置
    struct {
        uint32_t audioLatency;      // 音频延迟（ms）
        uint32_t videoLatency;      // 视频延迟（ms）
        uint32_t responseTimeout;   // 响应超时（ms）
    } performance;
} SystemConfig_t;

/**
 * @brief 获取系统配置
 * @return SystemConfig_t* 配置指针
 */
SystemConfig_t* SystemConfig_Get(void);

/**
 * @brief 加载系统配置
 * @return true 成功, false 失败
 */
bool SystemConfig_Load(void);

/**
 * @brief 保存系统配置
 * @return true 成功, false 失败
 */
bool SystemConfig_Save(void);

/**
 * @brief 初始化默认配置
 */
void SystemConfig_InitDefault(void);

#endif // SYSTEMCONFIG_H

