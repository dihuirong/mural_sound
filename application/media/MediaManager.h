/**
 * @file MediaManager.h
 * @brief 媒体管理器（开闭原则）
 * @details 对扩展开放，对修改关闭 - 可以添加新的播放器类型而不修改现有代码
 */

#ifndef MEDIAMANAGER_H
#define MEDIAMANAGER_H

#include "../../include/IMediaPlayer.h"
#include <stdint.h>
#include <stdbool.h>

/**
 * @brief 媒体管理器结构
 */
typedef struct {
    IMediaPlayer* audioPlayer;  // 音频播放器（依赖抽象）
    IMediaPlayer* videoPlayer;  // 视频播放器（依赖抽象）
    IMediaPlayer* currentPlayer; // 当前播放器
} MediaManager_t;

/**
 * @brief 初始化媒体管理器
 * @param manager 管理器指针
 * @param audioPlayer 音频播放器接口
 * @param videoPlayer 视频播放器接口
 * @return true 成功, false 失败
 */
bool MediaManager_Init(MediaManager_t* manager, 
                      IMediaPlayer* audioPlayer, 
                      IMediaPlayer* videoPlayer);

/**
 * @brief 加载媒体文件（自动识别类型）
 * @param manager 管理器指针
 * @param filePath 文件路径
 * @return true 成功, false 失败
 */
bool MediaManager_Load(MediaManager_t* manager, const char* filePath);

/**
 * @brief 播放
 * @param manager 管理器指针
 * @return true 成功, false 失败
 */
bool MediaManager_Play(MediaManager_t* manager);

/**
 * @brief 暂停
 * @param manager 管理器指针
 */
void MediaManager_Pause(MediaManager_t* manager);

/**
 * @brief 停止
 * @param manager 管理器指针
 */
void MediaManager_Stop(MediaManager_t* manager);

/**
 * @brief 设置音量
 * @param manager 管理器指针
 * @param volume 音量值 (1-100)
 */
void MediaManager_SetVolume(MediaManager_t* manager, uint8_t volume);

/**
 * @brief 获取当前播放器
 * @param manager 管理器指针
 * @return IMediaPlayer* 当前播放器接口
 */
IMediaPlayer* MediaManager_GetCurrentPlayer(MediaManager_t* manager);

#endif // MEDIAMANAGER_H

