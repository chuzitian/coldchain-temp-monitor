#include "permissioncontroller.h"
#include "common/global.h"
#include "models/usermodel.h"

bool PermissionController::canManageDevices()
{
    return g_currentUser && g_currentUser->role == UserRole::Admin;
}

bool PermissionController::canEditThreshold()
{
    return g_currentUser && g_currentUser->role == UserRole::Admin;
}

bool PermissionController::isAdmin()
{
    return g_currentUser && g_currentUser->role == UserRole::Admin;
}
