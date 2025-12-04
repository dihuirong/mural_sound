/**
 * @file ControlManager.c
 * @brief 控制管理器实现（单一职责原则）
 */

#include "ControlManager.h"
#include <string.h>

/**
 * @brief 初始化控制管理器
 */
bool ControlManager_Init(ControlManager_t* manager, 
                        IController* localController, 
                        IController* remoteController) {
    if (!manager) {
        return false;
    }
    
    memset(manager, 0, sizeof(ControlManager_t));
    manager->localController = localController;
    manager->remoteController = remoteController;
    
    // 初始化控制器
    if (localController) {
        localController->init();
    }
    if (remoteController) {
        remoteController->init();
    }
    
    return true;
}

/**
 * @brief 执行控制命令
 */
bool ControlManager_Execute(ControlManager_t* manager, 
                           ControlCommand_t command, 
                           void* param, 
                           bool isRemote) {
    if (!manager) {
        return false;
    }
    
    IController* controller = isRemote ? manager->remoteController : manager->localController;
    if (!controller) {
        return false;
    }
    
    return controller->execute(command, param);
}

