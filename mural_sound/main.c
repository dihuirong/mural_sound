/**
 * @file main.c
 * @brief 壁画音响主程序（遵循设计模式六大原则）
 * @details 
 * 1. 单一职责原则：每个模块只负责一个功能
 * 2. 开闭原则：对扩展开放，对修改关闭
 * 3. 里氏替换原则：子类可以替换父类
 * 4. 接口隔离原则：使用多个专门的接口
 * 5. 依赖倒置原则：依赖抽象而不是具体实现
 * 6. 迪米特法则：减少类之间的耦合
 */

#include "include/IConnection.h"
#include "include/IMediaPlayer.h"
#include "include/IController.h"
#include "include/IExceptionHandler.h"

#include "drivers/bluetooth/BluetoothDriver.h"
#include "drivers/wifi/WiFiDriver.h"
#include "drivers/audio/AudioDriver.h"
#include "drivers/video/VideoDriver.h"

#include "application/connection/ConnectionManager.h"
#include "application/media/MediaManager.h"
#include "application/control/ControlManager.h"
#include "application/exception/ExceptionManager.h"
#include "application/exception/TemperatureHandler.h"

#include "config/SystemConfig.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// 全局管理器
static ConnectionManager_t g_connectionManager;
static MediaManager_t g_mediaManager;
static ControlManager_t g_controlManager;
static ExceptionManager_t g_exceptionManager;

// 全局接口对象
static IConnection* g_bluetoothConnection = NULL;
static IConnection* g_wifiConnection = NULL;
static IMediaPlayer* g_audioPlayer = NULL;
static IMediaPlayer* g_videoPlayer = NULL;
static IExceptionHandler* g_temperatureHandler = NULL;

/**
 * @brief 系统初始化
 */
static bool System_Init(void) {
    SystemConfig_t* config = SystemConfig_Get();
    
    // 加载配置
    if (!SystemConfig_Load()) {
        printf("Failed to load system config, using default\n");
        SystemConfig_InitDefault();
    }
    
    // 初始化蓝牙连接
    BluetoothConfig_t btConfig = {
        .baudRate = 115200,
        .autoReconnect = true
    };
    g_bluetoothConnection = BluetoothDriver_Create(&btConfig);
    if (!g_bluetoothConnection || !g_bluetoothConnection->init()) {
        printf("Failed to initialize Bluetooth\n");
        return false;
    }
    
    // 初始化Wi-Fi连接
    WiFiConfig_t wifiConfig = {
        .baudRate = 115200,
        .autoReconnect = true
    };
    g_wifiConnection = WiFiDriver_Create(&wifiConfig);
    if (!g_wifiConnection || !g_wifiConnection->init()) {
        printf("Failed to initialize WiFi\n");
        return false;
    }
    
    // 初始化连接管理器（依赖倒置原则：依赖IConnection接口）
    if (!ConnectionManager_Init(&g_connectionManager, g_bluetoothConnection, g_wifiConnection)) {
        printf("Failed to initialize ConnectionManager\n");
        return false;
    }
    
    // 初始化音频播放器
    g_audioPlayer = AudioDriver_Create();
    if (!g_audioPlayer) {
        printf("Failed to create audio player\n");
        return false;
    }
    
    // 初始化视频播放器
    g_videoPlayer = VideoDriver_Create();
    if (!g_videoPlayer) {
        printf("Failed to create video player\n");
        return false;
    }
    
    // 初始化媒体管理器（依赖倒置原则：依赖IMediaPlayer接口）
    if (!MediaManager_Init(&g_mediaManager, g_audioPlayer, g_videoPlayer)) {
        printf("Failed to initialize MediaManager\n");
        return false;
    }
    
    // 初始化温度异常处理器（里氏替换原则：可以替换为其他实现）
    TemperatureHandlerConfig_t tempConfig = {
        .highThreshold = config->exception.temperatureHighThreshold,
        .lowThreshold = config->exception.temperatureLowThreshold,
        .currentTemperature = 25.0f
    };
    g_temperatureHandler = TemperatureHandler_Create(&tempConfig);
    if (!g_temperatureHandler) {
        printf("Failed to create temperature handler\n");
        return false;
    }
    
    // 初始化异常管理器（依赖倒置原则：依赖IExceptionHandler接口）
    if (!ExceptionManager_Init(&g_exceptionManager, 
                               g_temperatureHandler, 
                               config->exception.checkInterval)) {
        printf("Failed to initialize ExceptionManager\n");
        return false;
    }
    
    // 初始化控制管理器
    // TODO: 创建本地和远程控制器
    if (!ControlManager_Init(&g_controlManager, NULL, NULL)) {
        printf("Failed to initialize ControlManager\n");
        return false;
    }
    
    printf("System initialized successfully\n");
    return true;
}

/**
 * @brief 系统清理
 */
static void System_Deinit(void) {
    // 停止媒体播放
    MediaManager_Stop(&g_mediaManager);
    
    // 断开连接
    if (g_bluetoothConnection) {
        g_bluetoothConnection->disconnect();
        BluetoothDriver_Destroy(g_bluetoothConnection);
    }
    
    if (g_wifiConnection) {
        g_wifiConnection->disconnect();
        WiFiDriver_Destroy(g_wifiConnection);
    }
    
    // 销毁播放器
    if (g_audioPlayer) {
        AudioDriver_Destroy(g_audioPlayer);
    }
    
    if (g_videoPlayer) {
        VideoDriver_Destroy(g_videoPlayer);
    }
    
    // 销毁异常处理器
    if (g_temperatureHandler) {
        TemperatureHandler_Destroy(g_temperatureHandler);
    }
    
    // 保存配置
    SystemConfig_Save();
    
    printf("System deinitialized\n");
}

/**
 * @brief 主循环
 */
static void System_MainLoop(void) {
    SystemConfig_t* config = SystemConfig_Get();
    
    printf("Entering main loop...\n");
    
    while (1) {
        // 检查连接状态（自动切换）
        ConnectionManager_HandleDisconnect(&g_connectionManager);
        
        // 检查异常
        ExceptionManager_Check(&g_exceptionManager);
        
        // TODO: 处理控制命令
        // TODO: 处理媒体播放
        // TODO: 更新显示
        
        // 延时（实际应用中应使用定时器）
        // HAL_Delay(config->exception.checkInterval);
    }
}

/**
 * @brief 主函数
 */
int main(void) {
    printf("Mural Sound System Starting...\n");
    
    // 系统初始化
    if (!System_Init()) {
        printf("System initialization failed\n");
        return -1;
    }
    
    // 进入主循环
    System_MainLoop();
    
    // 系统清理（通常不会执行到这里）
    System_Deinit();
    
    return 0;
}

