/**
 * @file SystemConfig.c
 * @brief 系统配置实现
 */

#include "SystemConfig.h"
#include <string.h>

static SystemConfig_t g_systemConfig;
static bool g_configInitialized = false;

/**
 * @brief 获取系统配置
 */
SystemConfig_t* SystemConfig_Get(void) {
    if (!g_configInitialized) {
        SystemConfig_InitDefault();
        g_configInitialized = true;
    }
    return &g_systemConfig;
}

/**
 * @brief 加载系统配置
 */
bool SystemConfig_Load(void) {
    // TODO: 从Flash/EEPROM加载配置
    // 1. 读取配置数据
    // 2. 验证数据有效性
    // 3. 更新g_systemConfig
    
    // 临时实现：使用默认配置
    SystemConfig_InitDefault();
    return true;
}

/**
 * @brief 保存系统配置
 */
bool SystemConfig_Save(void) {
    // TODO: 保存配置到Flash/EEPROM
    // 1. 验证配置有效性
    // 2. 写入Flash/EEPROM
    // 3. 验证写入结果
    
    return true;
}

/**
 * @brief 初始化默认配置
 */
void SystemConfig_InitDefault(void) {
    memset(&g_systemConfig, 0, sizeof(SystemConfig_t));
    
    // 连接配置
    g_systemConfig.connection.bluetoothEnabled = true;
    g_systemConfig.connection.wifiEnabled = true;
    g_systemConfig.connection.autoSwitchEnabled = true;
    g_systemConfig.connection.reconnectTimeout = 5000;
    
    // 媒体配置
    g_systemConfig.media.defaultVolume = 50;
    g_systemConfig.media.maxVolume = 100;
    g_systemConfig.media.autoPlay = false;
    
    // 异常处理配置
    g_systemConfig.exception.checkInterval = 1000;
    g_systemConfig.exception.temperatureHighThreshold = 65.0f;
    g_systemConfig.exception.temperatureLowThreshold = 50.0f;
    g_systemConfig.exception.lowBatteryThreshold = 20;
    
    // 性能配置
    g_systemConfig.performance.audioLatency = 80;
    g_systemConfig.performance.videoLatency = 150;
    g_systemConfig.performance.responseTimeout = 100;
    
    g_configInitialized = true;
}

