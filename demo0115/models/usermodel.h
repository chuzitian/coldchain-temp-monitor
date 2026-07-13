#ifndef USERMODEL_H
#define USERMODEL_H

#include "common/constants.h"
#include <QString>

/** @file usermodel.h 用户数据模型（映射 database user 表） */

struct UserModel {
    int id = 0;
    QString username;           ///< 账号
    QString passwordHash;       ///< 密码密文
    UserRole role = UserRole::Normal;
    bool blacklisted = false;   ///< 是否拉黑
};

#endif // USERMODEL_H
