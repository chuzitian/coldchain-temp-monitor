#include "databasemanager.h"
#include <QSqlQuery>
#include <QSqlRecord>
#include <QSqlError>
#include <QCryptographicHash>
#include <QCoreApplication>
#include <QDir>
#include <QDebug>

DatabaseManager *DatabaseManager::instance()
{
    static DatabaseManager s_instance;
    return &s_instance;
}

bool DatabaseManager::init()
{
    // 为了便于调试和用 Navicat 查看，暂时将数据库放在程序所在目录
    QString appDir = QCoreApplication::applicationDirPath();
    QDir().mkpath(appDir);
    QString dbPath = appDir + "/coldchain.db";
    m_db = QSqlDatabase::addDatabase("QSQLITE");
    m_db.setDatabaseName(dbPath);
    if (!m_db.open()) {
        qWarning() << "Database open failed:" << m_db.lastError().text();
        return false;
    }
    QSqlQuery q(m_db);
    q.exec("CREATE TABLE IF NOT EXISTS device ("
           "id INTEGER PRIMARY KEY AUTOINCREMENT, "
           "device_code TEXT UNIQUE NOT NULL, "
           "threshold REAL DEFAULT 30.0)");
    q.exec("SELECT name FROM pragma_table_info('device') WHERE name='name'");
    if (q.next()) {
        q.exec("CREATE TABLE device_new (id INTEGER PRIMARY KEY AUTOINCREMENT, device_code TEXT UNIQUE NOT NULL, threshold REAL DEFAULT 30.0, threshold_low REAL DEFAULT -10.0)");
        q.exec("INSERT INTO device_new SELECT id, device_code, threshold, -10.0 FROM device");
        q.exec("DROP TABLE device");
        q.exec("ALTER TABLE device_new RENAME TO device");
    }
    q.exec("SELECT name FROM pragma_table_info('device') WHERE name='threshold_low'");
    if (!q.next()) {
        q.exec("ALTER TABLE device ADD COLUMN threshold_low REAL DEFAULT -10.0");
        q.exec("UPDATE device SET threshold_low=-10.0 WHERE threshold_low IS NULL");
    }
    q.exec("CREATE TABLE IF NOT EXISTS temperature ("
           "id INTEGER PRIMARY KEY AUTOINCREMENT, "
           "device_id TEXT NOT NULL, "
           "time TEXT NOT NULL, "
           "temperature REAL, "
           "alarm_flag INTEGER DEFAULT 0)");
    q.exec("CREATE TABLE IF NOT EXISTS user ("
           "id INTEGER PRIMARY KEY AUTOINCREMENT, "
           "username TEXT UNIQUE NOT NULL, "
           "password TEXT NOT NULL, "
           "role INTEGER DEFAULT 0, "
           "blacklisted INTEGER DEFAULT 0)");
    // 兼容旧库：补齐 blacklisted 字段
    q.exec("SELECT name FROM pragma_table_info('user') WHERE name='blacklisted'");
    if (!q.next()) {
        q.exec("ALTER TABLE user ADD COLUMN blacklisted INTEGER DEFAULT 0");
        q.exec("UPDATE user SET blacklisted=0 WHERE blacklisted IS NULL");
    }
    q.exec("CREATE TABLE IF NOT EXISTS alarm ("
           "id INTEGER PRIMARY KEY AUTOINCREMENT, "
           "device_id TEXT NOT NULL, "
           "type INTEGER NOT NULL, "
           "time TEXT NOT NULL, "
           "message TEXT)");
    // 兼容旧库：补齐 message 字段
    q.exec("SELECT name FROM pragma_table_info('alarm') WHERE name='message'");
    if (!q.next()) {
        q.exec("ALTER TABLE alarm ADD COLUMN message TEXT");
    }
    if (q.lastError().isValid()) {
        qWarning() << "Create table error:" << q.lastError().text();
        return false;
    }
    QSqlQuery check(m_db);
    check.exec("SELECT COUNT(*) FROM user");
    if (check.next() && check.value(0).toInt() == 0) {
        QString pwdHash = QString::fromUtf8(QCryptographicHash::hash(QString("123456").toUtf8(), QCryptographicHash::Sha256).toHex());
        check.exec("INSERT INTO user (username, password, role) VALUES ('admin', '" + pwdHash + "', 1)");
        check.exec("INSERT INTO user (username, password, role) VALUES ('user', '" + pwdHash + "', 0)");
    }
    return true;
}

bool DatabaseManager::addDevice(const DeviceModel &device)
{
    QSqlQuery q(m_db);
    q.prepare("INSERT INTO device (device_code, threshold, threshold_low) VALUES (?, ?, ?)");
    q.addBindValue(device.deviceCode);
    q.addBindValue(device.thresholdHigh);
    q.addBindValue(device.thresholdLow);
    return q.exec();
}

bool DatabaseManager::updateDevice(const DeviceModel &device)
{
    QSqlQuery q(m_db);
    if (device.id != 0) {
        q.prepare("UPDATE device SET device_code=?, threshold=?, threshold_low=? WHERE id=?");
        q.addBindValue(device.deviceCode);
        q.addBindValue(device.thresholdHigh);
        q.addBindValue(device.thresholdLow);
        q.addBindValue(device.id);
    } else {
        // 兜底：若 id 未带回，按 device_code 更新阈值
        q.prepare("UPDATE device SET threshold=?, threshold_low=? WHERE device_code=?");
        q.addBindValue(device.thresholdHigh);
        q.addBindValue(device.thresholdLow);
        q.addBindValue(device.deviceCode);
    }
    const bool ok = q.exec();
    if (!ok) {
        qWarning() << "updateDevice failed:" << q.lastError().text()
                   << "id=" << device.id << "code=" << device.deviceCode;
    }
    return ok;
}

bool DatabaseManager::deleteDevice(int id)
{
    QSqlQuery q(m_db);
    q.prepare("DELETE FROM device WHERE id=?");
    q.addBindValue(id);
    return q.exec();
}

DeviceModel DatabaseManager::getDeviceById(int id)
{
    DeviceModel m;
    QSqlQuery q(m_db);
    q.prepare("SELECT id, device_code, threshold, threshold_low FROM device WHERE id=?");
    q.addBindValue(id);
    if (!q.exec() || !q.next()) return m;
    m.id = q.value(0).toInt();
    m.deviceCode = q.value(1).toString();
    m.thresholdHigh = q.value(2).toDouble();
    m.thresholdLow = q.record().count() > 3 ? q.value(3).toDouble() : -10.0;
    return m;
}

DeviceModel DatabaseManager::getDeviceByCode(const QString &code)
{
    DeviceModel m;
    QSqlQuery q(m_db);
    q.prepare("SELECT id, device_code, threshold, threshold_low FROM device WHERE device_code=?");
    q.addBindValue(code);
    if (!q.exec() || !q.next()) return m;
    m.id = q.value(0).toInt();
    m.deviceCode = q.value(1).toString();
    m.thresholdHigh = q.value(2).toDouble();
    m.thresholdLow = q.record().count() > 3 ? q.value(3).toDouble() : -10.0;
    return m;
}

QList<DeviceModel> DatabaseManager::getAllDevices()
{
    QList<DeviceModel> list;
    QSqlQuery q(m_db);
    q.exec("SELECT id, device_code, threshold, threshold_low FROM device ORDER BY id");
    while (q.next()) {
        DeviceModel m;
        m.id = q.value(0).toInt();
        m.deviceCode = q.value(1).toString();
        m.thresholdHigh = q.value(2).toDouble();
        m.thresholdLow = q.record().count() > 3 ? q.value(3).toDouble() : -10.0;
        list.append(m);
    }
    return list;
}

bool DatabaseManager::insertTemperature(const QString &deviceId, const QString &time, double temperature, int alarmFlag)
{
    QSqlQuery q(m_db);
    q.prepare("INSERT INTO temperature (device_id, time, temperature, alarm_flag) VALUES (?, ?, ?, ?)");
    q.addBindValue(deviceId);
    q.addBindValue(time);
    q.addBindValue(temperature);
    q.addBindValue(alarmFlag);
    return q.exec();
}

QList<TemperatureModel> DatabaseManager::queryTemperatures(const QString &deviceId, const QString &startTime, const QString &endTime)
{
    QList<TemperatureModel> list;
    QSqlQuery q(m_db);
    // 使用 replace(T, ' ') 兼容旧数据的 ISODate 格式，并在排序时也使用它，防止乱序导致计算超标时长为负
    q.prepare("SELECT id, device_id, time, temperature, alarm_flag FROM temperature "
              "WHERE device_id=? AND replace(time, 'T', ' ') >= ? AND replace(time, 'T', ' ') <= ? ORDER BY replace(time, 'T', ' ')");
    q.addBindValue(deviceId);
    q.addBindValue(startTime);
    q.addBindValue(endTime);
    if (!q.exec()) return list;
    while (q.next()) {
        TemperatureModel m;
        m.id = q.value(0).toInt();
        m.deviceId = q.value(1).toString();
        m.time = q.value(2).toString();
        m.temperature = q.value(3).toDouble();
        m.alarmFlag = q.value(4).toInt();
        list.append(m);
    }
    return list;
}

bool DatabaseManager::queryTemperatureStats(const QString &deviceId, const QString &startTime, const QString &endTime,
                                            double thresholdHigh, double thresholdLow, double *avgTemp, double *maxTemp, double *minTemp, int *overCount)
{
    QSqlQuery q(m_db);
    q.prepare("SELECT AVG(temperature), MAX(temperature), MIN(temperature) FROM temperature "
              "WHERE device_id=? AND replace(time, 'T', ' ') >= ? AND replace(time, 'T', ' ') <= ?");
    q.addBindValue(deviceId);
    q.addBindValue(startTime);
    q.addBindValue(endTime);
    if (!q.exec() || !q.next()) return false;
    *avgTemp = q.value(0).toDouble();
    *maxTemp = q.value(1).toDouble();
    *minTemp = q.value(2).toDouble();
    q.prepare("SELECT COUNT(*) FROM temperature WHERE device_id=? AND replace(time, 'T', ' ') >= ? AND replace(time, 'T', ' ') <= ? AND (temperature > ? OR temperature < ?)");
    q.addBindValue(deviceId);
    q.addBindValue(startTime);
    q.addBindValue(endTime);
    q.addBindValue(thresholdHigh);
    q.addBindValue(thresholdLow);
    if (!q.exec() || !q.next()) return false;
    *overCount = q.value(0).toInt();
    return true;
}

UserModel DatabaseManager::getUserByUsername(const QString &username)
{
    UserModel m;
    QSqlQuery q(m_db);
    q.prepare("SELECT id, username, password, role, blacklisted FROM user WHERE username=?");
    q.addBindValue(username);
    if (!q.exec() || !q.next()) return m;
    m.id = q.value(0).toInt();
    m.username = q.value(1).toString();
    m.passwordHash = q.value(2).toString();
    m.role = static_cast<UserRole>(q.value(3).toInt());
    m.blacklisted = (q.record().count() > 4 ? q.value(4).toInt() != 0 : false);
    return m;
}

QList<UserModel> DatabaseManager::getAllUsers()
{
    QList<UserModel> list;
    QSqlQuery q(m_db);
    q.exec("SELECT id, username, password, role, blacklisted FROM user ORDER BY id");
    while (q.next()) {
        UserModel m;
        m.id = q.value(0).toInt();
        m.username = q.value(1).toString();
        m.passwordHash = q.value(2).toString();
        m.role = static_cast<UserRole>(q.value(3).toInt());
        m.blacklisted = (q.value(4).toInt() != 0);
        list.append(m);
    }
    return list;
}

bool DatabaseManager::addUser(const QString &username, const QString &passwordHash, UserRole role)
{
    if (getUserByUsername(username).id != 0) return false;
    QSqlQuery q(m_db);
    q.prepare("INSERT INTO user (username, password, role, blacklisted) VALUES (?, ?, ?, 0)");
    q.addBindValue(username);
    q.addBindValue(passwordHash);
    q.addBindValue(static_cast<int>(role));
    return q.exec();
}

bool DatabaseManager::deleteUser(int id)
{
    QSqlQuery q(m_db);
    q.prepare("DELETE FROM user WHERE id=?");
    q.addBindValue(id);
    return q.exec();
}

bool DatabaseManager::setUserBlacklisted(int id, bool blacklisted)
{
    QSqlQuery q(m_db);
    q.prepare("UPDATE user SET blacklisted=? WHERE id=?");
    q.addBindValue(blacklisted ? 1 : 0);
    q.addBindValue(id);
    return q.exec();
}

bool DatabaseManager::insertAlarm(const QString &deviceId, AlarmType type, const QString &time, const QString &message)
{
    QSqlQuery q(m_db);
    q.prepare("INSERT INTO alarm (device_id, type, time, message) VALUES (?, ?, ?, ?)");
    q.addBindValue(deviceId);
    q.addBindValue(static_cast<int>(type));
    q.addBindValue(time);
    q.addBindValue(message);
    return q.exec();
}

QList<DatabaseManager::AlarmRecord> DatabaseManager::queryAlarms(const QString &deviceId, const QString &startTime, const QString &endTime)
{
    QList<AlarmRecord> list;
    QSqlQuery q(m_db);
    QString sql = "SELECT device_id, type, time, message FROM alarm WHERE 1=1";
    if (!deviceId.isEmpty()) sql += " AND device_id=?";
    if (!startTime.isEmpty()) sql += " AND replace(time, 'T', ' ') >= ?";
    if (!endTime.isEmpty()) sql += " AND replace(time, 'T', ' ') <= ?";
    sql += " ORDER BY replace(time, 'T', ' ') DESC";
    q.prepare(sql);
    if (!deviceId.isEmpty()) q.addBindValue(deviceId);
    if (!startTime.isEmpty()) q.addBindValue(startTime);
    if (!endTime.isEmpty()) q.addBindValue(endTime);
    if (!q.exec()) return list;
    while (q.next()) {
        AlarmRecord r;
        r.deviceId = q.value(0).toString();
        r.type = q.value(1).toInt();
        r.time = q.value(2).toString();
        r.message = q.value(3).toString();
        list.append(r);
    }
    return list;
}
