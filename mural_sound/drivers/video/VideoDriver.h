/**
 * @file VideoDriver.h
 * @brief 视频驱动头文件（单一职责原则）
 * @details 只负责视频播放功能
 */

#ifndef VIDEODRIVER_H
#define VIDEODRIVER_H

#include "../../include/IMediaPlayer.h"
#include <stdint.h>
#include <stdbool.h>

/**
 * @brief 视频格式枚举
 */
typedef enum {
    VIDEO_FORMAT_MP4 = 0,
    VIDEO_FORMAT_AVI
} VideoFormat_t;

/**
 * @brief 视频显示模式枚举
 */
typedef enum {
    VIDEO_MODE_FULLSCREEN = 0,
    VIDEO_MODE_WINDOWED
} VideoDisplayMode_t;

/**
 * @brief 创建视频播放器对象
 * @return IMediaPlayer* 播放器接口指针，失败返回NULL
 */
IMediaPlayer* VideoDriver_Create(void);

/**
 * @brief 销毁视频播放器对象
 * @param player 播放器接口指针
 */
void VideoDriver_Destroy(IMediaPlayer* player);

/**
 * @brief 设置显示模式
 * @param player 播放器接口指针
 * @param mode 显示模式
 * @return true 成功, false 失败
 */
bool VideoDriver_SetDisplayMode(IMediaPlayer* player, VideoDisplayMode_t mode);

/**
 * @brief 设置屏幕亮度
 * @param player 播放器接口指针
 * @param brightness 亮度值 (1-10)
 * @return true 成功, false 失败
 */
bool VideoDriver_SetBrightness(IMediaPlayer* player, uint8_t brightness);

#endif // VIDEODRIVER_H

