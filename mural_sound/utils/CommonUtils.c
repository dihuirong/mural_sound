/**
 * @file CommonUtils.c
 * @brief 通用工具函数实现
 */

#include "CommonUtils.h"
#include <string.h>
#include <ctype.h>

/**
 * @brief 获取系统时间（毫秒）
 */
uint32_t CommonUtils_GetSystemTime(void) {
    // TODO: 实现系统时间获取
    // return HAL_GetTick();
    return 0;
}

/**
 * @brief 延时（毫秒）
 */
void CommonUtils_Delay(uint32_t ms) {
    // TODO: 实现延时
    // HAL_Delay(ms);
}

/**
 * @brief 字符串比较（不区分大小写）
 */
int CommonUtils_StringCaseCmp(const char* str1, const char* str2) {
    if (!str1 || !str2) {
        return str1 ? 1 : (str2 ? -1 : 0);
    }
    
    while (*str1 && *str2) {
        int diff = tolower(*str1) - tolower(*str2);
        if (diff != 0) {
            return diff;
        }
        str1++;
        str2++;
    }
    
    return tolower(*str1) - tolower(*str2);
}

