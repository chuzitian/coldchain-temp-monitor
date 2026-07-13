#ifndef UTILS_H
#define UTILS_H

#include <QString>
#include <QByteArray>

/** @file utils.h 工具函数声明 */

/** CRC 校验（简单异或校验，与下位机约定一致） */
quint8 calcCrc(const QByteArray &data);

/** 校验帧 CRC，返回 true 表示通过 */
bool verifyCrc(const QByteArray &frame);

/** 时间戳转 QString（显示用） */
QString formatDateTime(const QString &isoTime);

/** 密码加密（简单哈希，存储前使用） */
QString hashPassword(const QString &plain);

/** 验证密码与密文是否匹配 */
bool verifyPassword(const QString &plain, const QString &hashed);

/** 构建设置阈值命令帧（下发下位机） */
QByteArray buildThresholdCommandFrame(const QString &deviceId, double tempHigh, double tempLow);

#endif // UTILS_H
