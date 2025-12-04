/**
 * @file IMediaPlayer.h
 * @brief 媒体播放器接口定义（接口隔离原则）
 * @details 将音频和视频播放功能分离为独立接口
 */

#ifndef IMEDIAPLAYER_H
#define IMEDIAPLAYER_H

#include <stdint.h>
#include <stdbool.h>

/**
 * @brief 播放状态枚举
 */
typedef enum {
    PLAYER_STOPPED = 0,
    PLAYER_PLAYING,
    PLAYER_PAUSED,
    PLAYER_ERROR
} PlayerStatus_t;

/**
 * @brief 媒体类型枚举
 */
typedef enum {
    MEDIA_TYPE_AUDIO = 0,
    MEDIA_TYPE_VIDEO
} MediaType_t;

/**
 * @brief 媒体播放器接口（接口隔离原则）
 */
typedef struct IMediaPlayer {
    /**
     * @brief 初始化播放器
     * @return true 成功, false 失败
     */
    bool (*init)(void);
    
    /**
     * @brief 加载媒体文件
     * @param filePath 文件路径
     * @return true 成功, false 失败
     */
    bool (*load)(const char* filePath);
    
    /**
     * @brief 播放
     * @return true 成功, false 失败
     */
    bool (*play)(void);
    
    /**
     * @brief 暂停
     */
    void (*pause)(void);
    
    /**
     * @brief 停止
     */
    void (*stop)(void);
    
    /**
     * @brief 设置音量
     * @param volume 音量值 (1-100)
     */
    void (*setVolume)(uint8_t volume);
    
    /**
     * @brief 获取音量
     * @return 音量值 (1-100)
     */
    uint8_t (*getVolume)(void);
    
    /**
     * @brief 获取播放状态
     * @return PlayerStatus_t 播放状态
     */
    PlayerStatus_t (*getStatus)(void);
    
    /**
     * @brief 获取媒体类型
     * @return MediaType_t 媒体类型
     */
    MediaType_t (*getMediaType)(void);
    
    /**
     * @brief 销毁播放器对象
     */
    void (*destroy)(void);
} IMediaPlayer;

#endif // IMEDIAPLAYER_H

