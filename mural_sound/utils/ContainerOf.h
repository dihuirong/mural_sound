/**
 * @file ContainerOf.h
 * @brief 容器宏定义（用于从成员指针获取容器指针）
 */

#ifndef CONTAINEROF_H
#define CONTAINEROF_H

#include <stddef.h>

/**
 * @brief 从成员指针获取容器指针
 * @param ptr 成员指针
 * @param type 容器类型
 * @param member 成员名称
 */
#define CONTAINER_OF(ptr, type, member) \
    ((type *)((char *)(ptr) - offsetof(type, member)))

#endif // CONTAINEROF_H

