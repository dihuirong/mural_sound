/**
 * @file CommonUtils.h
 * @brief 通用工具函数
 */

#ifndef COMMONUTILS_H
#define COMMONUTILS_H

#include <stdint.h>
#include <stdbool.h>

/**
 * @brief 获取系统时间（毫秒）
 * @return 系统时间（ms）
 */
uint32_t CommonUtils_GetSystemTime(void);

/**
 * @brief 延时（毫秒）
 * @param ms 延时时间（ms）
 */
void CommonUtils_Delay(uint32_t ms);

/**
 * @brief 字符串比较（不区分大小写）
 * @param str1 字符串1
 * @param str2 字符串2
 * @return 0 相等, >0 str1>str2, <0 str1<str2
 */
int CommonUtils_StringCaseCmp(const char* str1, const char* str2);

#endif // COMMONUTILS_H

