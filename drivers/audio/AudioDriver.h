/**
 * @file AudioDriver.h
 * @brief 音频驱动头文件（单一职责原则）
 * @details 只负责音频播放功能
 */

#ifndef AUDIODRIVER_H
#define AUDIODRIVER_H

#include "../../include/IMediaPlayer.h"
#include <stdint.h>
#include <stdbool.h>

/**
 * @brief 音频格式枚举
 */
typedef enum {
    AUDIO_FORMAT_MP3 = 0,
    AUDIO_FORMAT_WAV,
    AUDIO_FORMAT_AAC
} AudioFormat_t;

/**
 * @brief 音频EQ模式枚举
 */
typedef enum {
    EQ_NORMAL = 0,
    EQ_VOICE_ENHANCE,
    EQ_BASS_ENHANCE
} AudioEQMode_t;

/**
 * @brief 创建音频播放器对象
 * @return IMediaPlayer* 播放器接口指针，失败返回NULL
 */
IMediaPlayer* AudioDriver_Create(void);

/**
 * @brief 销毁音频播放器对象
 * @param player 播放器接口指针
 */
void AudioDriver_Destroy(IMediaPlayer* player);

/**
 * @brief 设置EQ模式
 * @param player 播放器接口指针
 * @param mode EQ模式
 * @return true 成功, false 失败
 */
bool AudioDriver_SetEQ(IMediaPlayer* player, AudioEQMode_t mode);

#endif // AUDIODRIVER_H

