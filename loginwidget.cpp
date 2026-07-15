#include "loginwidget.h"
#include "databasemanager.h"
#include "enterwidget.h"
#include "reportwidget.h"

#include <QCoreApplication>

// ─────────────────────────────────────────────────────────────────────────────
LoginWidget::LoginWidget(QWidget* parent)
    : QWidget(parent)
{
    setWindowTitle("航空复合材料智能固化处理系统 - 用户登录");
    setFixedSize(420, 380);
    setupUI();

    // 启动时尝试连接数据库
    if (!tryConnectDb()) {
        labelStatus->setText("⚠ 数据库未连接，请点击「数据库设置」配置连接");
        labelStatus->setStyleSheet("color:#EF4444; font-size:11px;");
        btnLogin->setEnabled(false);
    } else {
        QString connectionType;
        QString host; int port; QString user, pass, odbcDriver;
        loadDbConfig(host, port, user, pass, connectionType, odbcDriver);
        const QString connLabel = connectionType == "QMYSQL" ? "QMYSQL" : "ODBC";
        labelStatus->setText("✔ 数据库已连接（" + connLabel + "）");
        labelStatus->setStyleSheet("color:#10B981; font-size:11px;");
    }
}

// ─────────────────────────────────────────────────────────────────────────────
void LoginWidget::setupUI()
{
    QVBoxLayout* root = new QVBoxLayout(this);
    root->setContentsMargins(40, 32, 40, 24);
    root->setSpacing(16);

    // 标题
    QLabel* title = new QLabel("航空复合材料智能固化处理系统");
    title->setAlignment(Qt::AlignCenter);
    title->setStyleSheet("font-size:15px; font-weight:bold; color:#1E293B;");
    root->addWidget(title);

    QLabel* subtitle = new QLabel("用 户 登 录");
    subtitle->setAlignment(Qt::AlignCenter);
    subtitle->setStyleSheet("font-size:13px; color:#64748B; letter-spacing:4px;");
    root->addWidget(subtitle);

    // 账户类型选择
    QGroupBox* typeBox = new QGroupBox("账户类型");
    typeBox->setStyleSheet("QGroupBox { font-weight:bold; margin-top:10px; }"
                           "QGroupBox::title { subcontrol-origin:margin; top:-4px; }");
    QHBoxLayout* typeLayout = new QHBoxLayout(typeBox);
    radioPartyA = new QRadioButton("甲方（管理员）");
    radioPartyB = new QRadioButton("乙方（提交方）");
    radioPartyA->setChecked(true);
    typeLayout->addWidget(radioPartyA);
    typeLayout->addWidget(radioPartyB);
    root->addWidget(typeBox);

    // 用户名
    QFormLayout* form = new QFormLayout();
    form->setSpacing(10);
    editUsername = new QLineEdit();
    editUsername->setPlaceholderText("请输入用户名");
    editUsername->setFixedHeight(34);
    form->addRow("用户名：", editUsername);

    // 密码
    editPassword = new QLineEdit();
    editPassword->setPlaceholderText("请输入密码");
    editPassword->setEchoMode(QLineEdit::Password);
    editPassword->setFixedHeight(34);
    form->addRow("密  码：", editPassword);
    root->addLayout(form);

    // 登录按钮
    btnLogin = new QPushButton("登  录");
    btnLogin->setFixedHeight(40);
    btnLogin->setStyleSheet(
        "QPushButton { background:#2563EB; color:white; font-size:14px;"
        "  border-radius:6px; font-weight:bold; }"
        "QPushButton:hover  { background:#1D4ED8; }"
        "QPushButton:pressed{ background:#1E40AF; }"
        "QPushButton:disabled{ background:#94A3B8; }");
    connect(btnLogin, &QPushButton::clicked, this, &LoginWidget::onLoginClicked);
    connect(editPassword, &QLineEdit::returnPressed, this, &LoginWidget::onLoginClicked);
    root->addWidget(btnLogin);

    // 状态 + 数据库设置
    QHBoxLayout* bottomRow = new QHBoxLayout();
    labelStatus = new QLabel();
    labelStatus->setWordWrap(true);
    bottomRow->addWidget(labelStatus, 1);

    btnDbSettings = new QPushButton("数据库设置");
    btnDbSettings->setFixedWidth(90);
    btnDbSettings->setFixedHeight(26);
    btnDbSettings->setStyleSheet(
        "QPushButton { background:#64748B; color:white; border-radius:4px;"
        "  font-size:11px; padding:2px 8px; }"
        "QPushButton:hover { background:#475569; }");
    connect(btnDbSettings, &QPushButton::clicked, this, &LoginWidget::onDbSettingsClicked);
    bottomRow->addWidget(btnDbSettings);
    root->addLayout(bottomRow);
}

// ─────────────────────────────────────────────────────────────────────────────
// 登录逻辑
// ─────────────────────────────────────────────────────────────────────────────
void LoginWidget::onLoginClicked()
{
    QString username = editUsername->text().trimmed();
    QString password = editPassword->text();

    if (username.isEmpty() || password.isEmpty()) {
        QMessageBox::warning(this, "提示", "用户名和密码不能为空");
        return;
    }

    if (!DatabaseManager::isConnected()) {
        QMessageBox::warning(this, "错误", "数据库未连接，请先配置数据库连接。");
        return;
    }

    if (radioPartyA->isChecked()) {
        // 甲方登录
        if (!DatabaseManager::authenticatePartyA(username, password)) {
            QMessageBox::warning(this, "登录失败", "用户名或密码错误（甲方账户）");
            editPassword->clear();
            editPassword->setFocus();
            return;
        }
        // 成功：进入 EnterWidget
        if (!enterWidget) {
            enterWidget = new EnterWidget(nullptr);
            // EnterWidget 被用户关闭时回到登录界面
            connect(enterWidget, &EnterWidget::windowClosed, this, [this](){
                show();
                raise();
                activateWindow();
            });
        }
        hide();
        enterWidget->show();
        enterWidget->raise();
        enterWidget->activateWindow();

    } else {
        // 乙方登录
        if (!DatabaseManager::authenticatePartyB(username, password)) {
            QMessageBox::warning(this, "登录失败", "用户名或密码错误（乙方账户）");
            editPassword->clear();
            editPassword->setFocus();
            return;
        }
        // 成功：进入 ReportWidget（提交报表界面）
        // 每次登录创建新实例，关闭时自动销毁并回到登录页
        if (reportWidget) {
            reportWidget->close();
            reportWidget->deleteLater();
            reportWidget = nullptr;
        }
        reportWidget = new ReportWidget(nullptr);
        reportWidget->setAttribute(Qt::WA_DeleteOnClose);
        connect(reportWidget, &QObject::destroyed, this, [this](){
            reportWidget = nullptr;
            show();
            raise();
            activateWindow();
        });
        reportWidget->setupPartyBMode(username);
        hide();
        reportWidget->show();
        reportWidget->raise();
        reportWidget->activateWindow();
    }
}

// ─────────────────────────────────────────────────────────────────────────────
// 数据库设置对话框
// ─────────────────────────────────────────────────────────────────────────────
void LoginWidget::onDbSettingsClicked()
{
    QDialog dlg(this);
    dlg.setWindowTitle("数据库连接设置");
    dlg.setFixedSize(420, 320);

    QString host; int port; QString user, pass, connectionType, odbcDriver;
    loadDbConfig(host, port, user, pass, connectionType, odbcDriver);

    QFormLayout* form = new QFormLayout();
    form->setSpacing(10);
    form->setLabelAlignment(Qt::AlignRight);

    QComboBox* eConnType = new QComboBox(&dlg);
    eConnType->addItem("QMYSQL（原生驱动）", "QMYSQL");
    eConnType->addItem("ODBC", "ODBC");
    int connIdx = eConnType->findData(connectionType);
    eConnType->setCurrentIndex(connIdx >= 0 ? connIdx : 0);

    // ODBC 驱动下拉框（可编辑，允许输入自定义名称）
    QComboBox* eDriver = new QComboBox(&dlg);
    eDriver->setEditable(true);
    eDriver->addItems({
        "MySQL ODBC 8.1 ANSI Driver",
        "MySQL ODBC 8.0 ANSI Driver",
        "MySQL ODBC 5.3 Unicode Driver",
        "MySQL ODBC 5.3 ANSI Driver"
    });
    int idx = eDriver->findText(odbcDriver);
    if (idx >= 0)
        eDriver->setCurrentIndex(idx);
    else
        eDriver->setCurrentText(odbcDriver);

    QLineEdit* eHost = new QLineEdit(host, &dlg);
    QSpinBox*  ePort = new QSpinBox(&dlg);
    ePort->setRange(1, 65535);
    ePort->setValue(port);
    QLineEdit* eUser = new QLineEdit(user, &dlg);
    QLineEdit* ePass = new QLineEdit(pass, &dlg);
    ePass->setEchoMode(QLineEdit::Password);

    form->addRow("连接方式：",  eConnType);
    form->addRow("ODBC 驱动：", eDriver);
    form->addRow("主机地址：",  eHost);
    form->addRow("端    口：",  ePort);
    form->addRow("用 户 名：",  eUser);
    form->addRow("密    码：",  ePass);

    QLabel* hint = new QLabel(&dlg);
    hint->setWordWrap(true);

    auto updateConnTypeUi = [=]() {
        const bool isOdbc = eConnType->currentData().toString() == "ODBC";
        eDriver->setVisible(isOdbc);
        if (QLabel* label = qobject_cast<QLabel*>(form->labelForField(eDriver)))
            label->setVisible(isOdbc);

        if (isOdbc) {
            hint->setText(
                "<i style='color:#64748B;font-size:11px;'>"
                "驱动名称需与 Windows「ODBC 数据源管理器」中安装的驱动一致。<br>"
                "若未安装请先下载 MySQL Connector/ODBC。</i>");
        } else {
            hint->setText(
                "<i style='color:#64748B;font-size:11px;'>"
                "QMYSQL 需 Qt 的 qsqlmysql 插件及 libmysql.dll。<br>"
                "部署时请将其放在程序目录或系统 PATH 中。</i>");
        }
    };
    connect(eConnType, QOverload<int>::of(&QComboBox::currentIndexChanged),
            &dlg, updateConnTypeUi);
    updateConnTypeUi();

    QDialogButtonBox* box = new QDialogButtonBox(
        QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &dlg);
    connect(box, &QDialogButtonBox::accepted, &dlg, &QDialog::accept);
    connect(box, &QDialogButtonBox::rejected, &dlg, &QDialog::reject);

    QVBoxLayout* vl = new QVBoxLayout(&dlg);
    vl->setSpacing(8);
    vl->addLayout(form);
    vl->addWidget(hint);
    vl->addWidget(box);

    if (dlg.exec() != QDialog::Accepted) return;

    const QString selectedConnType = eConnType->currentData().toString();
    saveDbConfig(eHost->text().trimmed(), ePort->value(),
                 eUser->text().trimmed(), ePass->text(),
                 selectedConnType, eDriver->currentText().trimmed());

    if (tryConnectDb()) {
        const QString connLabel = selectedConnType == "QMYSQL" ? "QMYSQL" : "ODBC";
        labelStatus->setText("✔ 数据库已连接（" + connLabel + "）");
        labelStatus->setStyleSheet("color:#10B981; font-size:11px;");
        btnLogin->setEnabled(true);
        QMessageBox::information(this, "成功",
                                 connLabel + " 数据库连接成功！");
    } else {
        const QString connLabel = selectedConnType == "QMYSQL" ? "QMYSQL" : "ODBC";
        labelStatus->setText("✖ 连接失败：" + DatabaseManager::lastError());
        labelStatus->setStyleSheet("color:#EF4444; font-size:11px;");
        btnLogin->setEnabled(false);

        QString troubleshoot;
        if (selectedConnType == "QMYSQL") {
            troubleshoot =
                "排查建议：\n"
                "1. 确认 Qt 已包含 qsqlmysql 驱动插件\n"
                "2. 确认 libmysql.dll 可被程序找到\n"
                "3. 确认 MySQL 服务正在运行\n"
                "4. 确认用户名/密码/主机/端口正确";
        } else {
            troubleshoot =
                "排查建议：\n"
                "1. 确认已安装 MySQL Connector/ODBC\n"
                "2. 驱动名称需与安装的版本完全匹配\n"
                "3. 确认 MySQL 服务正在运行\n"
                "4. 确认用户名/密码/主机/端口正确";
        }

        QMessageBox::critical(this, "连接失败",
            "无法通过 " + connLabel + " 连接到数据库：\n\n"
            + DatabaseManager::lastError()
            + "\n\n" + troubleshoot);
    }
}

// ─────────────────────────────────────────────────────────────────────────────
// 持久化配置
// ─────────────────────────────────────────────────────────────────────────────
bool LoginWidget::tryConnectDb()
{
    QString host; int port; QString user, pass, connectionType, odbcDriver;
    loadDbConfig(host, port, user, pass, connectionType, odbcDriver);

    if (connectionType == "QMYSQL") {
        return DatabaseManager::connect(host, port, "IntelligentSystem",
                                        user, pass);
    }
    return DatabaseManager::connect(host, port, "IntelligentSystem",
                                    user, pass, odbcDriver);
}

void LoginWidget::saveDbConfig(const QString& host, int port,
                                const QString& user, const QString& pass,
                                const QString& connectionType,
                                const QString& odbcDriver)
{
    QSettings s(QCoreApplication::applicationDirPath() + "/db_config.ini",
                QSettings::IniFormat);
    s.setValue("db/host",           host);
    s.setValue("db/port",           port);
    s.setValue("db/user",           user);
    s.setValue("db/password",       pass);
    s.setValue("db/connectionType", connectionType);
    s.setValue("db/odbcDriver",     odbcDriver);
    s.sync();
}

void LoginWidget::loadDbConfig(QString& host, int& port,
                                QString& user, QString& pass,
                                QString& connectionType,
                                QString& odbcDriver)
{
    QSettings s(QCoreApplication::applicationDirPath() + "/db_config.ini",
                QSettings::IniFormat);
    host           = s.value("db/host",           "127.0.0.1").toString();
    port           = s.value("db/port",           3306).toInt();
    user           = s.value("db/user",           "root").toString();
    pass           = s.value("db/password",       "").toString();
    connectionType = s.value("db/connectionType", "ODBC").toString();
    odbcDriver     = s.value("db/odbcDriver",   "MySQL ODBC 8.0 Unicode Driver").toString();
}
