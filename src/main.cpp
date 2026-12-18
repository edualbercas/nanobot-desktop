#include <QApplication>
#include <QLocalServer>
#include <QLocalSocket>
#include <QMessageBox>
#include <QTimer>
#include <QCommandLineParser>
#include <QCoreApplication>
#include "mainwindow.h"

int main(int argc, char *argv[]) {
    // Enable hardware acceleration / OpenGL support BEFORE QApplication
    // NVIDIA GT 710 (Kepler) on X11/XFCE - Let Chromium auto-detect, just enable GPU features
    qputenv("__GLX_VENDOR_LIBRARY_NAME", "nvidia");
    qputenv("LIBGL_DRI3_DISABLE", "1");
    
    // Minimal flags - enable GPU acceleration, let Chromium choose backend
    qputenv("QTWEBENGINE_CHROMIUM_FLAGS",
        "--enable-gpu-rasterization "
        "--enable-zero-copy "
        "--enable-accelerated-2d-canvas "
        "--enable-accelerated-video-decode "
        "--ignore-gpu-blocklist "
        "--enable-features=CanvasOopRasterization "
        "--disable-features=UseSkiaRenderer "
        "--gpu-sandbox-failures-fatal=no");
    
    // Qt OpenGL attributes - just share contexts
    QCoreApplication::setAttribute(Qt::AA_ShareOpenGLContexts);
    
    // Force XCB platform (X11)
    qputenv("QT_QPA_PLATFORM", "xcb");

    // Set library path or any other specific configurations if needed
    QApplication app(argc, argv);

    // Application identification for proper settings/storage locations
    QApplication::setOrganizationName("AgentDesktop");
    QApplication::setApplicationName("AgentDesktop");

    // Parse command line arguments
    QCommandLineParser parser;
    parser.setApplicationDescription("Agent Desktop - A generic desktop client for AI agents");
    parser.addHelpOption();
    parser.addVersionOption();
    
    QCommandLineOption backgroundOption(
        QStringList() << "b" << "background",
        "Start application in background (don't show main window on startup)");
    parser.addOption(backgroundOption);
    
    parser.process(app);
    
    bool startInBackground = parser.isSet(backgroundOption);

    // Single instance check using QLocalServer
    const QString serverName = "AgentDesktop-SingleInstance";

    // Try to connect to existing instance
    QLocalSocket socket;
    socket.connectToServer(serverName);

    if (socket.waitForConnected(500)) {
        // Another instance is running - send a message to activate it
        socket.write("activate");
        socket.waitForBytesWritten();
        socket.disconnectFromServer();
        return 0;
    }

    // No existing instance - create the server
    QLocalServer server;
    // Remove any stale server from previous crash
    QLocalServer::removeServer(serverName);

    if (!server.listen(serverName)) {
        QMessageBox::critical(nullptr, "Error",
            "No se pudo crear el servidor de instancia única:\n" + server.errorString());
        return 1;
    }

    // Handle incoming connections from new instances
    QObject::connect(&server, &QLocalServer::newConnection, [&server, &app]() {
        QLocalSocket *clientSocket = server.nextPendingConnection();
        if (clientSocket) {
            // Read the activation message
            clientSocket->waitForReadyRead(100);
            clientSocket->readAll();
            clientSocket->disconnectFromServer();
            clientSocket->deleteLater();

            // Activate the main window (we'll need a way to access it)
            // The main window will be created after this, so we use a timer
            QTimer::singleShot(0, [&app]() {
                for (QWidget *widget : QApplication::topLevelWidgets()) {
                    if (widget->objectName() == "MainWindow" || widget->inherits("MainWindow")) {
                        widget->showNormal();
                        widget->activateWindow();
                        widget->raise();
                        break;
                    }
                }
            });
        }
    });

    // Prevent the application from exiting when the window is closed/hidden
    QApplication::setQuitOnLastWindowClosed(false);

    MainWindow window;
    window.setObjectName("MainWindow");
    
    // Show window only if not starting in background mode
    if (!startInBackground) {
        window.show();
    }

    return app.exec();
}
