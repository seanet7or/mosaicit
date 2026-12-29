#include <QApplication>
#include <QBuffer>
#include <QColor>
#include <QElapsedTimer>
#include <QFile>
#include <QImage>
#include <QPaintEvent>
#include <QPainter>
#include <QPixmap>
#include <QSysInfo>
#include <QTimer>
#include <QWidget>
#include <QWindow>
#include <windows.h>
#include <iostream>

#include "ui_smoke_window.h"

#if !defined(_M_X64) || defined(_M_ARM64EC) || !defined(_WIN64)
#error This test requires a native Windows x64 build.
#endif
static_assert(sizeof(void *) == 8);
static_assert(QT_VERSION_MAJOR == 6 && QT_VERSION_MINOR == 12);

class SmokeWindow final : public QWidget
{
    Q_OBJECT
public:
    SmokeWindow() { ui.setupUi(this); }
    Ui::SmokeWindow ui;
    int paints = 0;

protected:
    void paintEvent(QPaintEvent *event) override
    {
        QWidget::paintEvent(event);
        if (isVisible() && !event->rect().isEmpty())
            ++paints;
    }
};

static bool nearColor(const QColor &a, const QColor &b)
{
    return qAbs(a.red() - b.red()) <= 12 && qAbs(a.green() - b.green()) <= 12
           && qAbs(a.blue() - b.blue()) <= 12;
}

static bool jpegTest(SmokeWindow &window)
{
    const QColor left(30, 95, 190), right(241, 161, 41);
    QImage input(320, 96, QImage::Format_RGB32);
    input.fill(left);
    QPainter painter(&input);
    painter.fillRect(160, 0, 160, 96, right);
    painter.end();

    QBuffer buffer;
    QImage output;
    if (!buffer.open(QIODevice::ReadWrite) || !input.save(&buffer, "JPEG", 95)
        || !buffer.data().startsWith("\xff\xd8") || !buffer.seek(0)
        || !output.load(&buffer, "JPEG") || output.size() != input.size()
        || !nearColor(output.pixelColor(80, 48), left)
        || !nearColor(output.pixelColor(240, 48), right))
        return false;

    window.ui.preview->setPixmap(QPixmap::fromImage(output));
    std::cout << "JPEG QBuffer OK bytes=" << buffer.size()
              << " size=320x96 color_samples=2" << std::endl;
    return true;
}

static bool visibleOnWindows(SmokeWindow &window)
{
    if (!window.isVisible() || !window.windowHandle() || !window.windowHandle()->isExposed()
        || window.paints == 0 || !window.ui.preview->isVisible())
        return false;

    const HWND hwnd = reinterpret_cast<HWND>(window.winId());
    USEROBJECTFLAGS flags{};
    RECT rect{};
    return GetUserObjectInformationW(GetProcessWindowStation(), UOI_FLAGS, &flags,
                                     sizeof(flags), nullptr)
           && (flags.dwFlags & WSF_VISIBLE) && IsWindowVisible(hwnd) && !IsIconic(hwnd)
           && GetWindowRect(hwnd, &rect) && MonitorFromRect(&rect, MONITOR_DEFAULTTONULL);
}

static int fail(const char *reason)
{
    std::cout << "FAIL " << reason << std::endl;
    return 1;
}

int main(int argc, char **argv)
{
    std::cout << "Qt headers=" << QT_VERSION_STR << " runtime=" << qVersion()
              << " MSVC=" << _MSC_FULL_VER << " toolset=v143 bits=" << sizeof(void *) * 8
              << " Qt_arch=" << QSysInfo::buildCpuArchitecture().toStdString()
              << " host_arch=" << QSysInfo::currentCpuArchitecture().toStdString() << std::endl;
    if (!QString::fromLatin1(qVersion()).startsWith(QStringLiteral("6.12."))
        || QSysInfo::buildCpuArchitecture() != QStringLiteral("x86_64")
        || QSysInfo::currentCpuArchitecture() != QStringLiteral("x86_64"))
        return fail("expected Qt 6.12.x and x86_64");

    QApplication app(argc, argv);
    std::cout << "QPA=" << app.platformName().toStdString() << std::endl;
    if (app.platformName() != QStringLiteral("windows"))
        return fail("requires the Windows QPA plugin");

    SmokeWindow window;
    QFile resource(QStringLiteral(":/phase31/form.ui"));
    if (QByteArray(window.metaObject()->className()) != "SmokeWindow"
        || window.windowTitle() != QStringLiteral("MosaicIt! | Qt 6.12")
        || !resource.open(QIODevice::ReadOnly)
        || !resource.readAll().contains("<class>SmokeWindow</class>"))
        return fail("MOC, UI or resource");
    std::cout << "AUTOMOC AUTOUIC AUTORCC OK" << std::endl;
    if (!jpegTest(window))
        return fail("JPEG round trip");

    bool passed = false;
    QElapsedTimer visible;
    QTimer poll;
    QObject::connect(&poll, &QTimer::timeout, &app, [&] {
        if (!visibleOnWindows(window)) {
            visible.invalidate();
        } else if (!visible.isValid()) {
            visible.start();
        } else if (visible.elapsed() >= 1200) {
            std::cout << "Windows visible=1 exposed=1 on_monitor=1 paints=" << window.paints
                      << " visible_ms=" << visible.elapsed() << std::endl;
            passed = true;
            app.quit();
        }
    });
    QTimer::singleShot(10000, &app, [&] { app.exit(2); });
    poll.start(50);
    window.show();
    const int result = app.exec();
    if (!passed || result != 0)
        return fail(result == 2 ? "visibility timeout" : "window closed early");
    std::cout << "PASS phase31_smoke" << std::endl;
    return 0;
}

#include "main.moc"
