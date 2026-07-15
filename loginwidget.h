#ifndef LOGINWIDGET_H
#define LOGINWIDGET_H

#include <QWidget>
#include <QLineEdit>
#include <QPushButton>
#include <QLabel>
#include <QRadioButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>
#include <QDialog>
#include <QSpinBox>
#include <QComboBox>
#include <QFormLayout>
#include <QDialogButtonBox>
#include <QSettings>
#include <QApplication>
#include <QMessageBox>

class EnterWidget;
class ReportWidget;

class LoginWidget : public QWidget
{
    Q_OBJECT
public:
    explicit LoginWidget(QWidget* parent = nullptr);
    ~LoginWidget() override = default;

private slots:
    void onLoginClicked();
    void onDbSettingsClicked();

private:
    void setupUI();
    bool tryConnectDb();          // 使用当前配置尝试连接
    void saveDbConfig(const QString& host, int port,
                      const QString& user, const QString& pass,
                      const QString& connectionType,
                      const QString& odbcDriver);
    void loadDbConfig(QString& host, int& port,
                      QString& user, QString& pass,
                      QString& connectionType,
                      QString& odbcDriver);

    // UI 控件
    QRadioButton* radioPartyA   = nullptr;
    QRadioButton* radioPartyB   = nullptr;
    QLineEdit*    editUsername  = nullptr;
    QLineEdit*    editPassword  = nullptr;
    QPushButton*  btnLogin      = nullptr;
    QPushButton*  btnDbSettings = nullptr;
    QLabel*       labelStatus   = nullptr;

    // 子窗口（懒创建）
    EnterWidget*  enterWidget  = nullptr;
    ReportWidget* reportWidget = nullptr;
};

#endif // LOGINWIDGET_H
