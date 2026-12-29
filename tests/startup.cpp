#include "mainwindow.h"

#include <QApplication>
#include <QFileInfo>
#include <QHelpEngineCore>
#include <QImage>
#include <QLabel>
#include <QPushButton>
#include <QSettings>
#include <QTemporaryDir>
#include <QTest>
#include <QTranslator>

class StartupTest : public QObject
{
    Q_OBJECT

    QTemporaryDir settings;

private slots:
    void initTestCase()
    {
        QVERIFY(settings.isValid());
        QCoreApplication::setOrganizationName("MosaicItTests");
        QSettings::setDefaultFormat(QSettings::IniFormat);
        QSettings::setPath(QSettings::IniFormat, QSettings::UserScope, settings.path());
        QCOMPARE(QApplication::platformName(), QString("windows"));
        const auto dir = QCoreApplication::applicationDirPath();
        QVERIFY(QFileInfo(dir + "/MosaicIt.exe").isFile());
        QVERIFY(QFileInfo(dir + "/starthelp.exe").isFile());
    }

    void mainWindow()
    {
        QTranslator german;
        MainWindow window;
        window.show();
        QVERIFY(QTest::qWaitForWindowExposed(&window));
        QCOMPARE(window.windowTitle(), QString("MosaicIt!"));
        QVERIFY(!window.windowIcon().pixmap(32, 32).isNull());
        const auto *logo = window.findChild<QLabel *>("logo_label");
        QVERIFY(logo && !logo->pixmap().isNull());
        const auto *create = window.findChild<QPushButton *>("createDatabaseBn");
        const auto *mosaic = window.findChild<QPushButton *>("newMosaicButton");
        auto *exit = window.findChild<QPushButton *>("exitButton");
        QVERIFY(create && mosaic && exit);
        QCOMPARE(create->text(), QString("Create Database"));
        QCOMPARE(mosaic->text(), QString("New Mosaic"));

        QVERIFY(german.load("mosaicit_de_DE", QCoreApplication::applicationDirPath()));
        QVERIFY(QCoreApplication::installTranslator(&german));
        QTRY_COMPARE(create->text(), QString("Datenbank erstellen"));
        QCOMPARE(mosaic->text(), QString("Neues Mosaik"));
        QCOMPARE(exit->text(), QString("Beenden"));
        QTest::mouseClick(exit, Qt::LeftButton);
        QVERIFY(!window.isVisible());
    }

    void manuals_data()
    {
        QTest::addColumn<QString>("name");
        QTest::addColumn<QString>("language");
        QTest::addColumn<QString>("folder");
        QTest::newRow("German") << QString("doc_de") << QString("de") << QString("ger");
        QTest::newRow("English") << QString("docengl") << QString("engl") << QString("engl");
    }

    void manuals()
    {
        QFETCH(QString, name);
        QFETCH(QString, language);
        QFETCH(QString, folder);
        const auto base = QCoreApplication::applicationDirPath() + "/help/" + name;
        QHelpEngineCore help(base + ".qhc");
        help.setReadOnly(true);
        QVERIFY2(help.setupData(), qPrintable(help.error()));
        const auto ns = "becaspari.mosaicit." + language + ".1.0";
        QVERIFY(help.registeredDocumentations().contains(ns));
        QCOMPARE(QFileInfo(help.documentationFileName(ns)), QFileInfo(base + ".qch"));
        const auto url = "qthelp://" + ns + "/doc/html/" + folder + "/";
        QVERIFY(!help.fileData(QUrl(url + "overview.html")).isEmpty());
        QVERIFY(!help.fileData(QUrl(url + "style.css")).isEmpty());
        QVERIFY(!QImage::fromData(help.fileData(QUrl(url + "pics/mosaicit_logo.jpg"))).isNull());
    }
};

QTEST_MAIN(StartupTest)
#include "startup.moc"
