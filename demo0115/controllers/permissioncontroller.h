#ifndef PERMISSIONCONTROLLER_H
#define PERMISSIONCONTROLLER_H

#include "common/constants.h"

/** @file permissioncontroller.h 根据当前用户角色启用/禁用功能 */

class PermissionController
{
public:
    /** 是否可访问设备管理（增删改设备） */
    static bool canManageDevices();
    /** 是否可修改温度阈值 */
    static bool canEditThreshold();
    /** 是否管理员 */
    static bool isAdmin();
};

#endif // PERMISSIONCONTROLLER_H
