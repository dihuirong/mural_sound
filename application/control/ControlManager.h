/**
 * @file ControlManager.h
 * @brief 控制管理器（单一职责原则）
 * @details 只负责控制命令的处理和分发
 */

#ifndef CONTROLMANAGER_H
#define CONTROLMANAGER_H

#include "../../include/IController.h"
#include <stdint.h>
#include <stdbool.h>

/**
 * @brief 控制管理器结构
 */
typedef struct {
    IController* localController;   // 本地控制器
    IController* remoteController;  // 远程控制器
} ControlManager_t;

/**
 * @brief 初始化控制管理器
 * @param manager 管理器指针
 * @param localController 本地控制器接口
 * @param remoteController 远程控制器接口
 * @return true 成功, false 失败
 */
bool ControlManager_Init(ControlManager_t* manager, 
                        IController* localController, 
                        IController* remoteController);

/**
 * @brief 执行控制命令
 * @param manager 管理器指针
 * @param command 命令类型
 * @param param 命令参数
 * @param isRemote 是否为远程命令
 * @return true 成功, false 失败
 */
bool ControlManager_Execute(ControlManager_t* manager, 
                           ControlCommand_t command, 
                           void* param, 
                           bool isRemote);

#endif // CONTROLMANAGER_H

