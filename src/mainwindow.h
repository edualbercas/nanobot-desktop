#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QSystemTrayIcon>
#include <QMenu>
#include <QAction>
#include <QWebEngineView>
#include <QWebEngineProfile>
#include <QWebEngineNotification>
#include <QStackedWidget>
#include <QPushButton>
#include <QLabel>
#include <QVBoxLayout>
#include <memory>

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

protected:
    void closeEvent(QCloseEvent *event) override;

private slots:
    void handleLoadFinished(bool ok);
    void handleFeaturePermissionRequested(const QUrl &securityOrigin, QWebEnginePage::Feature feature);
    void trayIconActivated(QSystemTrayIcon::ActivationReason reason);
    void retryConnection();
    void configureConnection();
    void forceQuit();
    void openNanobot();
    void hideNanobot();
    void reloadPage();
    void showAbout();

private:
    void setupUi();
    void setupTray();
    QIcon createNanobotIcon();
    void saveWindowGeometry();

    QStackedWidget *m_stackedWidget;
    QWebEngineView *m_view;
    
    // Error Page widgets
    QWidget *m_errorWidget;
    QLabel *m_errorLabel;
    QPushButton *m_retryButton;

    // Tray
    QSystemTrayIcon *m_trayIcon;
    QMenu *m_trayMenu;
    QAction *m_openAction;
    QAction *m_hideAction;
    QAction *m_reloadAction;
    QAction *m_configAction;
    QAction *m_aboutAction;
    QAction *m_quitAction;

    bool m_reallyQuit;
};

#endif // MAINWINDOW_H
