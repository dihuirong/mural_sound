/**
 * @file MediaManager.c
 * @brief 媒体管理器实现（开闭原则）
 */

#include "MediaManager.h"
#include "../../utils/CommonUtils.h"
#include <string.h>

/**
 * @brief 根据文件扩展名判断媒体类型
 */
static MediaType_t GetMediaTypeFromPath(const char* filePath) {
    if (!filePath) {
        return MEDIA_TYPE_AUDIO;
    }
    
    const char* ext = strrchr(filePath, '.');
    if (!ext) {
        return MEDIA_TYPE_AUDIO;
    }
    
    // 音频格式
    if (CommonUtils_StringCaseCmp(ext, ".mp3") == 0 ||
        CommonUtils_StringCaseCmp(ext, ".wav") == 0 ||
        CommonUtils_StringCaseCmp(ext, ".aac") == 0) {
        return MEDIA_TYPE_AUDIO;
    }
    
    // 视频格式
    if (CommonUtils_StringCaseCmp(ext, ".mp4") == 0 ||
        CommonUtils_StringCaseCmp(ext, ".avi") == 0) {
        return MEDIA_TYPE_VIDEO;
    }
    
    return MEDIA_TYPE_AUDIO;
}

/**
 * @brief 初始化媒体管理器
 */
bool MediaManager_Init(MediaManager_t* manager, 
                      IMediaPlayer* audioPlayer, 
                      IMediaPlayer* videoPlayer) {
    if (!manager || !audioPlayer || !videoPlayer) {
        return false;
    }
    
    memset(manager, 0, sizeof(MediaManager_t));
    manager->audioPlayer = audioPlayer;
    manager->videoPlayer = videoPlayer;
    manager->currentPlayer = NULL;
    
    // 初始化播放器
    audioPlayer->init();
    videoPlayer->init();
    
    return true;
}

/**
 * @brief 加载媒体文件（自动识别类型）
 */
bool MediaManager_Load(MediaManager_t* manager, const char* filePath) {
    if (!manager || !filePath) {
        return false;
    }
    
    // 停止当前播放
    if (manager->currentPlayer) {
        manager->currentPlayer->stop();
    }
    
    // 根据文件类型选择播放器（开闭原则：可以扩展新的播放器类型）
    MediaType_t type = GetMediaTypeFromPath(filePath);
    IMediaPlayer* player = NULL;
    
    if (type == MEDIA_TYPE_AUDIO) {
        player = manager->audioPlayer;
    } else {
        player = manager->videoPlayer;
    }
    
    if (!player) {
        return false;
    }
    
    // 加载文件
    if (player->load(filePath)) {
        manager->currentPlayer = player;
        return true;
    }
    
    return false;
}

/**
 * @brief 播放
 */
bool MediaManager_Play(MediaManager_t* manager) {
    if (!manager || !manager->currentPlayer) {
        return false;
    }
    
    return manager->currentPlayer->play();
}

/**
 * @brief 暂停
 */
void MediaManager_Pause(MediaManager_t* manager) {
    if (manager && manager->currentPlayer) {
        manager->currentPlayer->pause();
    }
}

/**
 * @brief 停止
 */
void MediaManager_Stop(MediaManager_t* manager) {
    if (manager && manager->currentPlayer) {
        manager->currentPlayer->stop();
        manager->currentPlayer = NULL;
    }
}

/**
 * @brief 设置音量
 */
void MediaManager_SetVolume(MediaManager_t* manager, uint8_t volume) {
    if (!manager) {
        return;
    }
    
    // 同时设置两个播放器的音量
    if (manager->audioPlayer) {
        manager->audioPlayer->setVolume(volume);
    }
    if (manager->videoPlayer) {
        manager->videoPlayer->setVolume(volume);
    }
}

/**
 * @brief 获取当前播放器
 */
IMediaPlayer* MediaManager_GetCurrentPlayer(MediaManager_t* manager) {
    if (!manager) {
        return NULL;
    }
    
    return manager->currentPlayer;
}

