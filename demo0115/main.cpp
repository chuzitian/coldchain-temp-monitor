#include "mainwindow.h"
#include "widgets/loginwidget.h"
#include "database/databasemanager.h"
#include "common/global.h"
#include "models/realtimedatacache.h"
#include "models/usermodel.h"
#include <QApplication>
#include <QEventLoop>
#include <QFont>

int main(int argc, char *argv[])
{
#if QT_VERSION >= QT_VERSION_CHECK(5, 6, 0)
    QCoreApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
#endif
    QApplication a(argc, argv);
    if (!DatabaseManager::instance()->init()) {
        return 1;
    }
    g_realtimeCache = RealtimeDataCache::instance();

    a.setQuitOnLastWindowClosed(false);

    while (true) {
        LoginWidget login;
        if (login.exec() != QDialog::Accepted) {
            break;
        }
        UserModel user = login.loggedUser();
        g_currentUser = new UserModel(user);
        g_currentUserPlainPassword = login.enteredPassword();

        MainWindow w;
        QEventLoop loop;
        QObject::connect(&w, &MainWindow::logoutRequested, [&]() {
            delete g_currentUser;
            g_currentUser = nullptr;
            g_currentUserPlainPassword.clear();
            w.close();
        });
        QObject::connect(&w, &MainWindow::closed, &loop, &QEventLoop::quit);
        w.show();
        loop.exec();

        if (!g_currentUser) {
            g_currentUserPlainPassword.clear();
            continue;
        }
        delete g_currentUser;
        g_currentUser = nullptr;
        g_currentUserPlainPassword.clear();
        break;
    }

    return 0;
}
