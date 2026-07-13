#ifndef GLOBAL_H
#define GLOBAL_H

/** @file global.h 全局变量引用 */

class UserModel;
class RealtimeDataCache;
class QString;

/** 当前登录用户（登录成功后设置） */
extern UserModel *g_currentUser;

/** 当前登录用户在本次会话中输入的明文密码（仅在内存中保留） */
extern QString g_currentUserPlainPassword;

/** 实时数据缓存单例（设备状态、最后数据时间等） */
extern RealtimeDataCache *g_realtimeCache;

/** 当前连接方式显示文案（系统状态卡片） */
extern QString g_connectionMethodText;

#endif // GLOBAL_H
