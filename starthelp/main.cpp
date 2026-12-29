/***************************************************************************************************
*
* FILE:     main.cpp
*
* CREATED:  12-09-2010
*
* AUTHOR:   Benjamin Caspari (becaspari@googlemail.com)
*
* PURPOSE:  starts the assistant with the right collection file
*
* This program is licensed under the terms of the GPL Version 2
*
* Copyright 2010 by Benjamin Caspari
*
***************************************************************************************************/

#include <QtCore/QCoreApplication>
#include <QLibraryInfo>
#include <QLocale>
#include <QStandardPaths>
#include <QString>
#include <QFileInfo>
#include <QProcess>
#include <QDebug>

static bool hasManual(const QString &base)
{
    return QFileInfo(base + ".qhc").isFile() && QFileInfo(base + ".qch").isFile();
}

int main(int argc, char *argv[])
{
    QCoreApplication a(argc, argv);

    const QString appDir = a.applicationDirPath();
    const QString helpDir = appDir + "/help/";
    QString manual = helpDir + "docengl";
    if (QLocale::system().language() == QLocale::German && hasManual(helpDir + "doc_de")) {
        manual = helpDir + "doc_de";
    }
    if (!hasManual(manual)) {
        qCritical() << "No complete help collection found in" << helpDir;
        return 1;
    }

    const QString assistant = QStandardPaths::findExecutable(
        "assistant", {appDir, QLibraryInfo::path(QLibraryInfo::BinariesPath)});
    if (assistant.isEmpty()
        || !QProcess::startDetached(assistant, {"-collectionFile", manual + ".qhc"}, appDir)) {
        qCritical() << "Could not start Qt Assistant" << assistant;
        return 2;
    }
    return 0;
}
