#include "global.h"
#include "models/usermodel.h"
#include "models/realtimedatacache.h"
#include <QString>

UserModel *g_currentUser = nullptr;
QString g_currentUserPlainPassword;
RealtimeDataCache *g_realtimeCache = nullptr;
QString g_connectionMethodText = QStringLiteral("MQTT/HTTP 轮询");
