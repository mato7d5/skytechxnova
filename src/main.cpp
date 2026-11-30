/***********************************************************************
This file is part of SkytechX Nova, a fork of SkytechX.

Original author (SkytechX):
  Copyright (C) 2013-2018 Pavel Mráz
  <http://www.skytechx.eu>, <https://github.com/PavelMr/skytechx>

Author of SkytechX Nova:
  Copyright (C) 2026 Martin Mančuška <martin@martin-in.space>
  and SkytechX Nova contributors

SkytechX Nova is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 3 of the License, or
(at your option) any later version.

SkytechX Nova is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with SkytechX Nova.  If not, see <https://www.gnu.org/licenses/>.

SPDX-License-Identifier: GPL-3.0-or-later
License text: COPYING (in the source tree),
              <https://www.gnu.org/licenses/gpl-3.0.html>
************************************************************************/

#include <QtGui>

#include <QtCore>
#include <QMediaDevices>
#include <QAudioDevice>

#include <omp.h>

#include "skcore.h"
#include "build.h"

#include "mainwindow.h"
#include "cloadingdlg.h"
#include "cstylesel.h"
#include "Usno2A.h"
#include "cconsole.h"
#include "clog.h"
#include "systemsettings.h"
#include "soundmanager.h"
#include "hipsrenderer.h"

static QString LOG_FILE;

int g_ocTreeDepth = 4;
bool g_developMode = false;
bool g_showFps = false;
bool g_log = false;

QApplication *g_pApp = NULL;


static bool getCommandParamValue(const QString command, const QString& param, const QString& separator, QString& value)
{
    if (!command.startsWith(param))
    {
        return false;
    }

    QStringList list = command.split(separator);

    if (list.count() != 2)
    {
        value = QString();
        return true;
    }

    value = list[1];

    return true;
}

static void messageHandler(QtMsgType type, const QMessageLogContext & /*context*/, const QString &msg)
{
    QString txt;
    switch (type)
    {
        case QtDebugMsg:
            txt = QString("Debug: %1").arg(msg);
            break;

        case QtInfoMsg:
            txt = QString("Info: %1").arg(msg);
            break;

        case QtWarningMsg:
            txt = QString("Warning: %1").arg(msg);
            break;

        case QtCriticalMsg:
            txt = QString("Critical: %1").arg(msg);
            break;

        case QtFatalMsg:
            txt = QString("Fatal: %1").arg(msg);
            abort();
    }

    QFile outFile(LOG_FILE);
    outFile.open(QIODevice::WriteOnly | QIODevice::Append);
    QTextStream ts(&outFile);
    ts << txt << Qt::endl;
    ts.flush();
}

static void copyPath(const QString &src, const QString &dst)
{
    QDir dir(src);
    if (!dir.exists())
    {
        return;
    }

    foreach (QString d, dir.entryList(QDir::Dirs | QDir::NoDotAndDotDot))
    {
        QString dst_path = dst + QDir::separator() + d;
        dir.mkpath(dst_path);
        copyPath(src + QDir::separator() + d, dst_path);
    }

    foreach (QString f, dir.entryList(QDir::Files))
    {
        QFile::copy(src + QDir::separator() + f, dst + QDir::separator() + f);
    }
}

static void copyAppData()
{
    // copy app data to current user folder (if not exists)
    copyPath("../appdata", QStandardPaths::writableLocation(QStandardPaths::AppLocalDataLocation));
}

// Organization/application names used by the original SkytechX (newest first)
static const char *const LEGACY_ORG_NAME = "PMR";
static const char *const LEGACY_APP_NAMES[] = { "SkytechX_beta", "SkytechX" };

static QString legacyDataLocation(const QString &appName)
{
    // AppLocalDataLocation = <GenericDataLocation>/<organization>/<application>
    return QStandardPaths::writableLocation(QStandardPaths::GenericDataLocation) +
           "/" + LEGACY_ORG_NAME + "/" + appName;
}

// On the first start of SkytechX Nova import user data (profiles, locations,
// drawings, catalogues, ...) and QSettings of the original SkytechX.
static void migrateLegacyUserData()
{
    const QString newDataDir = QStandardPaths::writableLocation(QStandardPaths::AppLocalDataLocation);

    if (QDir(newDataDir).exists())
    {
        return; // already initialized
    }

    for (const char *appName : LEGACY_APP_NAMES)
    {
        const QString oldDataDir = legacyDataLocation(appName);

        if (!QDir(oldDataDir).exists())
        {
            continue;
        }

        qDebug() << "importing user data from" << oldDataDir;

        QDir().mkpath(newDataDir);
        copyPath(oldDataDir, newDataDir);

        QSettings oldSettings(LEGACY_ORG_NAME, appName);
        QSettings newSettings;

        for (const QString &key : oldSettings.allKeys())
        {
            QVariant value = oldSettings.value(key);

            if (value.typeId() == QMetaType::QString)
            { // paths pointing into the old data folder
                QString str = value.toString();
                str.replace(oldDataDir, newDataDir, Qt::CaseInsensitive);
                value = str;
            }
            newSettings.setValue(key, value);
        }
        return;
    }
}

////////////////////////////////
int main(int argc, char *argv[])
////////////////////////////////
{
    // Enable run-time memory check for debug builds.
#if defined(DEBUG) | defined(_DEBUG)
    //_CrtSetDbgFlag( _CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF );
#endif

    QCoreApplication::addLibraryPath("plugins");  

    QCoreApplication::setOrganizationName("SkytechXNova");
    QCoreApplication::setApplicationName("SkytechXNova");
    QCoreApplication::setApplicationVersion(SK_VERSION);

    QApplication a(argc, argv);

    {
        // 16-32 px use a simplified drawing of the mark (see res/branding/)
        QIcon appIcon;
        for (int s : {16, 24, 32, 48, 64, 128, 256})
        {
            appIcon.addFile(QString(":/res/app_icon_%1.png").arg(s), QSize(s, s));
        }
        QApplication::setWindowIcon(appIcon);
    }

    migrateLegacyUserData();

    qDebug() << "writable dir" << QStandardPaths::writableLocation(QStandardPaths::AppLocalDataLocation);
    qDebug() << "current dir" << QDir::currentPath();

    LOG_FILE = QStandardPaths::writableLocation(QStandardPaths::AppLocalDataLocation) + "/log/log.txt";
    checkAndCreateFolder(QStandardPaths::writableLocation(QStandardPaths::AppLocalDataLocation) + "/log");   

    checkAndCreateFolder(QStandardPaths::writableLocation(QStandardPaths::AppLocalDataLocation) + "/vo_tables");

    checkAndCreateFolder(QStandardPaths::writableLocation(QStandardPaths::AppLocalDataLocation) + "/data/locations");
    checkAndCreateFolder(QStandardPaths::writableLocation(QStandardPaths::AppLocalDataLocation) + "/data/telescope");
    checkAndCreateFolder(QStandardPaths::writableLocation(QStandardPaths::AppLocalDataLocation) + "/data/timemarks");
    checkAndCreateFolder(QStandardPaths::writableLocation(QStandardPaths::AppLocalDataLocation) + "/data/tracking");
    checkAndCreateFolder(QStandardPaths::writableLocation(QStandardPaths::AppLocalDataLocation) + "/data/events");
    checkAndCreateFolder(QStandardPaths::writableLocation(QStandardPaths::AppLocalDataLocation) + "/data/drawing");
    checkAndCreateFolder(QStandardPaths::writableLocation(QStandardPaths::AppLocalDataLocation) + "/data/catalogue");
    checkAndCreateFolder(QStandardPaths::writableLocation(QStandardPaths::AppLocalDataLocation) + "/data/catalogue/comets");
    checkAndCreateFolder(QStandardPaths::writableLocation(QStandardPaths::AppLocalDataLocation) + "/data/catalogue/asteroids");
    checkAndCreateFolder(QStandardPaths::writableLocation(QStandardPaths::AppLocalDataLocation) + "/data/catalogue/showers");
    checkAndCreateFolder(QStandardPaths::writableLocation(QStandardPaths::AppLocalDataLocation) + "/data/catalogue/tle");
    checkAndCreateFolder(QStandardPaths::writableLocation(QStandardPaths::AppLocalDataLocation) + "/data/urls");
    checkAndCreateFolder(QStandardPaths::writableLocation(QStandardPaths::AppLocalDataLocation) + "/data/urls/default");
    checkAndCreateFolder(QStandardPaths::writableLocation(QStandardPaths::AppLocalDataLocation) + "/data/sun");
    checkAndCreateFolder(QStandardPaths::writableLocation(QStandardPaths::AppLocalDataLocation) + "/data/notes");
    checkAndCreateFolder(QStandardPaths::writableLocation(QStandardPaths::AppLocalDataLocation) + "/data/dssfits");
    checkAndCreateFolder(QStandardPaths::writableLocation(QStandardPaths::AppLocalDataLocation) + "/data/profiles");
    checkAndCreateFolder(QStandardPaths::writableLocation(QStandardPaths::AppLocalDataLocation) + "/data/db");
    checkAndCreateFolder(QStandardPaths::writableLocation(QStandardPaths::AppLocalDataLocation) + "/data/horizons");
    checkAndCreateFolder(QStandardPaths::writableLocation(QStandardPaths::AppLocalDataLocation) + "/data/gamepad");
    checkAndCreateFolder(QStandardPaths::writableLocation(QStandardPaths::AppLocalDataLocation) + "/data/dso");      

    copyAppData();  

    g_soundManager.init();

    g_systemSettings = new SystemSettings("../skytechxnova.cfg");
    g_systemSettings->readAll();

    QSettings settings;

    g_pApp = &a; 

    // parse cmd line
    for (int i = 1; i < argc; i++)
    {
        QString value;
        QString param = argv[i];

        if (getCommandParamValue(param, "-octreedepth=", "=", value))
        {
            g_ocTreeDepth = value.toInt();
        }
        else
        if (getCommandParamValue(param, "-numthreads=", "=", value))
        {
#ifdef _USE_OMP
            omp_set_num_threads(value.toInt());
#endif
        }
        else
        if (getCommandParamValue(param, "-develop_mode=", "=", value))
        {
            g_developMode = value.toInt();
        }
        else
        if (getCommandParamValue(param, "-show_fps", "=", value))
        {
            g_showFps = value.toInt();
        }
        else
        if (param.startsWith("-reset_profile"))
        {
            settings.remove("");
        }
        else
        if (param.startsWith("-log"))
        {
            g_log = true;
        }
    }  

    /*
    QSharedMemory sharedMemory("SkytechX Nova");
    if (!sharedMemory.create(1) && sharedMemory.error() == QSharedMemory::AlreadyExists)
    {
        msgBoxError(NULL, QObject::tr("SkytechX Nova already running!"));
        return 1;
    }
    */

    if (g_log)
    {
        QFile::remove(LOG_FILE);
        qInstallMessageHandler(messageHandler);
    } 

    QString languagePath = settings.value("language").toString();

    QTranslator translator;  

    if (!languagePath.isEmpty())
    {
        translator.load(languagePath);
        a.installTranslator(&translator);
    }
    else
    {
        QLocale loc;
        QSettings set;
        switch (loc.language())
        {
            case QLocale::Czech:
                languagePath = "../languages/cesky.qm";
                set.setValue("language", languagePath);
                break;

            case QLocale::Slovak:
                languagePath = "../languages/slovensky.qm";
                set.setValue("language", languagePath);
                break;
        }

        if (!languagePath.isEmpty())
        {
            if (translator.load(languagePath))
            {
                a.installTranslator(&translator);
            }
        }
    }  

    QLocale::setDefault(QLocale::c());

    qDebug() << "octreedepth =" << g_ocTreeDepth;
    qDebug() << "numthreads =" << omp_get_max_threads();
    qDebug() << "develop =" << g_developMode;
    qDebug() << "SSL support =" << QSslSocket::supportsSsl();
    qDebug() << "SSL ver =" << QSslSocket::sslLibraryVersionString();
    qDebug() << "SSL ver =" << QSslSocket::sslLibraryBuildVersionString();
    qDebug() << "Sound support =" << !QMediaDevices::audioOutputs().isEmpty();
    qDebug() << "User data folder" << QStandardPaths::writableLocation(QStandardPaths::AppLocalDataLocation);

    g_hipsRenderer = new HiPSRenderer();  

    CLoadingDlg *dlg = new CLoadingDlg;
    dlg->exec();
    delete dlg;

    loadQSSStyle();

    MainWindow w;  
    w.show();  

    int ret = 1;

    try
    {
        ret = a.exec();
    }

    catch (QException &exc)
    {
        msgBoxError(NULL, exc.what());
        qDebug() << "ERROR" << exc.what();
    }

    catch (...)
    {
        qDebug() << "ERROR2";
    }    

    return ret;
}
