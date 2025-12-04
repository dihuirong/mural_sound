/**
 * @file IController.h
 * @brief 控制器接口定义（接口隔离原则）
 * @details 定义本地和远程控制接口
 */

#ifndef ICONTROLLER_H
#define ICONTROLLER_H

#include <stdint.h>
#include <stdbool.h>

/**
 * @brief 控制命令枚举
 */
typedef enum {
    CMD_PLAY_PAUSE = 0,
    CMD_STOP,
    CMD_NEXT,
    CMD_PREV,
    CMD_VOLUME_UP,
    CMD_VOLUME_DOWN,
    CMD_SET_VOLUME,
    CMD_MODE_SWITCH,
    CMD_NETWORK_CONFIG
} ControlCommand_t;

/**
 * @brief 控制器接口（接口隔离原则）
 */
typedef struct IController {
    /**
     * @brief 初始化控制器
     * @return true 成功, false 失败
     */
    bool (*init)(void);
    
    /**
     * @brief 执行控制命令
     * @param command 命令类型
     * @param param 命令参数（可选）
     * @return true 成功, false 失败
     */
    bool (*execute)(ControlCommand_t command, void* param);
    
    /**
     * @brief 注册命令回调
     * @param command 命令类型
     * @param callback 回调函数
     * @return true 成功, false 失败
     */
    bool (*registerCallback)(ControlCommand_t command, void (*callback)(void*));
    
    /**
     * @brief 销毁控制器对象
     */
    void (*destroy)(void);
} IController;

#endif // ICONTROLLER_H

