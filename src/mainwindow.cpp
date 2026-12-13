#include "mainwindow.h"
#include <QIcon>
#include <QPainter>
#include <QCloseEvent>
#include <QApplication>
#include <QStyle>
#include <QUrl>
#include <QDebug>
#include <QSettings>
#include <QDialog>
#include <QFormLayout>
#include <QLineEdit>
#include <QSpinBox>
#include <QDialogButtonBox>
#include <QMessageBox>
#include <QStandardPaths>
#include <QDir>
#include <QFontDatabase>
#include <QProcess>
#include <QHostAddress>
#include <QRegularExpression>
#include <QAbstractSocket>
#include <QWebEngineSettings>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , m_reallyQuit(false)
{
    setupUi();
    setupTray();

    // Restore window geometry from settings
    QSettings settings("NanobotDesktop", "NanobotDesktop");
    restoreGeometry(settings.value("window_geometry").toByteArray());
    if (settings.value("window_maximized", false).toBool()) {
        showMaximized();
    }

    // Start loading the target URL
    retryConnection();
}

MainWindow::~MainWindow() {
}

void MainWindow::setupUi() {
    setWindowTitle("Nanobot Desktop");
    setWindowIcon(createNanobotIcon());
    resize(1200, 800);

    m_stackedWidget = new QStackedWidget(this);
    setCentralWidget(m_stackedWidget);

    // Setup persistent profile for cookies and localStorage
    QString storagePath = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir().mkpath(storagePath);
    
    QWebEngineProfile *profile = new QWebEngineProfile("NanobotProfile", this);
    profile->setPersistentStoragePath(storagePath);
    profile->setCachePath(storagePath + "/cache");
    profile->setPersistentCookiesPolicy(QWebEngineProfile::ForcePersistentCookies);
    
    // Page 0: Web Engine View with persistent profile
    // In Qt6, we need to create the page with the profile before setting it on the view
    QWebEnginePage *page = new QWebEnginePage(profile, this);
    m_view = new QWebEngineView(this);
    m_view->setPage(page);
    m_stackedWidget->addWidget(m_view);

    // Enable hardware acceleration and performance settings
    QWebEngineSettings *settings = page->settings();
    settings->setAttribute(QWebEngineSettings::WebAttribute::WebGLEnabled, true);
    settings->setAttribute(QWebEngineSettings::WebAttribute::Accelerated2dCanvasEnabled, true);
    settings->setAttribute(QWebEngineSettings::WebAttribute::LocalStorageEnabled, true);
    settings->setAttribute(QWebEngineSettings::WebAttribute::JavascriptCanOpenWindows, true);
    settings->setAttribute(QWebEngineSettings::WebAttribute::PlaybackRequiresUserGesture, false);
    
    // Profile cache settings for better performance
    profile->setHttpCacheType(QWebEngineProfile::HttpCacheType::DiskHttpCache);
    profile->setHttpCacheMaximumSize(100 * 1024 * 1024); // 100MB cache

    // Page 1: Error / Connection page
    m_errorWidget = new QWidget(this);
    QVBoxLayout *layout = new QVBoxLayout(m_errorWidget);
    layout->setContentsMargins(40, 40, 40, 40);
    layout->setAlignment(Qt::AlignCenter);

    QLabel *iconLabel = new QLabel(this);
    // Draw a larger cat or warning icon
    QPixmap iconPixmap = createNanobotIcon().pixmap(128, 128);
    iconLabel->setPixmap(iconPixmap);
    iconLabel->setAlignment(Qt::AlignCenter);
    layout->addWidget(iconLabel);

    m_errorLabel = new QLabel(this);
    m_errorLabel->setAlignment(Qt::AlignCenter);
    m_errorLabel->setStyleSheet("font-size: 14px; color: #475569; margin-top: 20px; margin-bottom: 20px;");
    layout->addWidget(m_errorLabel);

    m_retryButton = new QPushButton("Retry Connection", this);
    m_retryButton->setFixedWidth(220);
    m_retryButton->setStyleSheet(
        "QPushButton {"
        "  background-color: #2563eb;"
        "  color: white;"
        "  border: none;"
        "  padding: 10px 20px;"
        "  border-radius: 6px;"
        "  font-weight: bold;"
        "  font-size: 14px;"
        "}"
        "QPushButton:hover {"
        "  background-color: #1d4ed8;"
        "}"
        "QPushButton:pressed {"
        "  background-color: #1e40af;"
        "}"
    );
    layout->addWidget(m_retryButton);

    m_stackedWidget->addWidget(m_errorWidget);

    // Signals from WebEngineView
    connect(m_view, &QWebEngineView::loadFinished, this, &MainWindow::handleLoadFinished);
    connect(m_view->page(), &QWebEnginePage::featurePermissionRequested,
            this, &MainWindow::handleFeaturePermissionRequested);

    // Notification Presenter Setup
    profile->setNotificationPresenter([](std::unique_ptr<QWebEngineNotification> notification) {
        // Show native desktop notification using notify-send (works on GTK desktops like XFCE)
        if (notification) {
            QString title = notification->title();
            QString message = notification->message();

            // Use QProcess to call notify-send for reliable desktop notifications
            QProcess::startDetached("notify-send", QStringList() << title << message);
        }
    });

    // Retry slot
    connect(m_retryButton, &QPushButton::clicked, this, &MainWindow::retryConnection);
}

void MainWindow::setupTray() {
    m_trayIcon = new QSystemTrayIcon(createNanobotIcon(), this);

    m_trayMenu = new QMenu(this);

    m_openAction = new QAction("Open Nanobot", this);
    connect(m_openAction, &QAction::triggered, this, &MainWindow::openNanobot);
    m_trayMenu->addAction(m_openAction);

    m_hideAction = new QAction("Hide Window", this);
    connect(m_hideAction, &QAction::triggered, this, &MainWindow::hideNanobot);
    m_trayMenu->addAction(m_hideAction);

    m_reloadAction = new QAction("Reload Page", this);
    connect(m_reloadAction, &QAction::triggered, this, &MainWindow::reloadPage);
    m_trayMenu->addAction(m_reloadAction);

    m_trayMenu->addSeparator();

    m_configAction = new QAction("Settings", this);
    connect(m_configAction, &QAction::triggered, this, &MainWindow::configureConnection);
    m_trayMenu->addAction(m_configAction);

    m_trayMenu->addSeparator();

    m_aboutAction = new QAction("About", this);
    connect(m_aboutAction, &QAction::triggered, this, &MainWindow::showAbout);
    m_trayMenu->addAction(m_aboutAction);

    m_trayMenu->addSeparator();

    m_quitAction = new QAction("Quit", this);
    connect(m_quitAction, &QAction::triggered, this, &MainWindow::forceQuit);
    m_trayMenu->addAction(m_quitAction);

    m_trayIcon->setContextMenu(m_trayMenu);

    connect(m_trayIcon, &QSystemTrayIcon::activated, this, &MainWindow::trayIconActivated);

    m_trayIcon->show();
}

void MainWindow::showAbout() {
    QMessageBox::about(this, "About Nanobot Desktop",
        "<h3>Nanobot Desktop</h3>"
        "<p>A native Linux desktop application for <b>Nanobot</b>.</p>"
        "<p>Built with C++ and Qt 6.</p>"
        "<p>Developed by <b>Eduardo Castillo</b><br>"
        "<a href=\"mailto:hellocodelinux@gmail.com\">hellocodelinux@gmail.com</a></p>"
        "<p><a href=\"https://github.com/HKUDS/nanobot\">Official Nanobot Project</a></p>"
    );
}

QIcon MainWindow::createNanobotIcon() {
    QPixmap pixmap(64, 64);
    pixmap.fill(Qt::transparent);
    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.setRenderHint(QPainter::TextAntialiasing);
    
    // Draw cat emoji
    QFont font("Noto Color Emoji", 48);
    if (!QFontDatabase::families().contains("Noto Color Emoji")) {
        font = QFont("Apple Color Emoji", 48);
    }
    if (!QFontDatabase::families().contains("Apple Color Emoji")) {
        font = QFont("Segoe UI Emoji", 48);
    }
    if (!QFontDatabase::families().contains("Segoe UI Emoji")) {
        font = QFont("Twemoji Mozilla", 48);
    }
    painter.setFont(font);
    painter.drawText(pixmap.rect(), Qt::AlignCenter, "🐱");
    
    return QIcon(pixmap);
}

void MainWindow::handleLoadFinished(bool ok) {
    if (ok) {
        m_stackedWidget->setCurrentIndex(0); // Show browser view
    } else {
        m_stackedWidget->setCurrentIndex(1); // Show error view
    }
}

void MainWindow::handleFeaturePermissionRequested(const QUrl &securityOrigin, QWebEnginePage::Feature feature) {
    if (feature == QWebEnginePage::Notifications) {
        m_view->page()->setFeaturePermission(securityOrigin, feature, QWebEnginePage::PermissionGrantedByUser);
    }
}

void MainWindow::trayIconActivated(QSystemTrayIcon::ActivationReason reason) {
    if (reason == QSystemTrayIcon::Trigger || reason == QSystemTrayIcon::DoubleClick) {
        if (isVisible()) {
            saveWindowGeometry();
            hide();
        } else {
            openNanobot();
        }
    }
}

void MainWindow::retryConnection() {
    QSettings settings("NanobotDesktop", "NanobotDesktop");
    QString ip = settings.value("server_ip", "127.0.0.1").toString();
    int port = settings.value("server_port", 8765).toInt();
    QString urlString = QString("http://%1:%2/#/new").arg(ip).arg(port);
    
    m_stackedWidget->setCurrentIndex(0);
    m_view->load(QUrl(urlString));
    
    // Update error message with current URL
    m_errorLabel->setText(
        QString("<h3>Could not connect to Nanobot</h3>"
                "<p>Please verify that the Nanobot service is running on your machine.</p>"
                "<p>Expected address: <b>%1</b></p>").arg(urlString)
    );
}

void MainWindow::openNanobot() {
    showNormal();
    activateWindow();
    raise();
}

void MainWindow::hideNanobot() {
    saveWindowGeometry();
    hide();
}

void MainWindow::reloadPage() {
    m_view->reload();
}

void MainWindow::saveWindowGeometry() {
    QSettings settings("NanobotDesktop", "NanobotDesktop");
    settings.setValue("window_geometry", saveGeometry());
    settings.setValue("window_maximized", isMaximized());
}

void MainWindow::configureConnection() {
    QSettings settings("NanobotDesktop", "NanobotDesktop");
    QString currentIp = settings.value("server_ip", "127.0.0.1").toString();
    int currentPort = settings.value("server_port", 8765).toInt();

    QDialog dialog(this);
    dialog.setWindowTitle("Nanobot Connection Settings");
    dialog.setWindowIcon(createNanobotIcon());
    dialog.setFixedSize(400, 180);

    QVBoxLayout *mainLayout = new QVBoxLayout(&dialog);
    mainLayout->setContentsMargins(20, 20, 20, 20);
    mainLayout->setSpacing(15);

    QFormLayout *formLayout = new QFormLayout();
    formLayout->setFieldGrowthPolicy(QFormLayout::AllNonFixedFieldsGrow);
    formLayout->setSpacing(15);

    QLineEdit *ipEdit = new QLineEdit(currentIp, &dialog);
    ipEdit->setPlaceholderText("127.0.0.1");
    formLayout->addRow("IP Address:", ipEdit);

    QSpinBox *portSpin = new QSpinBox(&dialog);
    portSpin->setRange(1, 65535);
    portSpin->setValue(currentPort);
    portSpin->setButtonSymbols(QSpinBox::UpDownArrows);
    formLayout->addRow("Port:", portSpin);

    mainLayout->addLayout(formLayout);
    mainLayout->addStretch();

    QDialogButtonBox *buttonBox = new QDialogButtonBox(
        QDialogButtonBox::Ok | QDialogButtonBox::Cancel, Qt::Horizontal, &dialog);
    mainLayout->addWidget(buttonBox);

    connect(buttonBox, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(buttonBox, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);

    if (dialog.exec() == QDialog::Accepted) {
        QString newIp = ipEdit->text().trimmed();
        int newPort = portSpin->value();

        // Validate IP address or hostname
        if (newIp.isEmpty()) {
            QMessageBox::warning(this, "Error", "IP address or hostname cannot be empty.");
            return;
        }

        // Check if it's a valid IP address
        QHostAddress addr(newIp);
        bool isValidIp = !addr.isNull() && addr.protocol() != QAbstractSocket::UnknownNetworkLayerProtocol;

        // Check if it's a valid hostname (RFC 1123)
        // Allow: localhost, alphanumeric with dots and hyphens, each label 1-63 chars, total max 253
        QRegularExpression hostnameRegex(
            "^(?!-)[A-Za-z0-9-]{1,63}(\\.[A-Za-z0-9-]{1,63})*\\.?$"
        );
        bool isValidHostname = hostnameRegex.match(newIp).hasMatch() && newIp.length() <= 253;

        if (!isValidIp && !isValidHostname) {
            QMessageBox::warning(this, "Error", 
                "Invalid IP address or hostname.\n"
                "Please enter a valid IPv4/IPv6 address or hostname (e.g., 192.168.1.100, myserver.local).");
            return;
        }

        settings.setValue("server_ip", newIp);
        settings.setValue("server_port", newPort);

        // Reload with new configuration
        retryConnection();
    }
}

void MainWindow::forceQuit() {
    m_reallyQuit = true;
    close();
    qApp->quit();
}

void MainWindow::closeEvent(QCloseEvent *event) {
    if (m_reallyQuit) {
        saveWindowGeometry();
        event->accept();
    } else {
        saveWindowGeometry();
        event->ignore();
        hide();
    }
}