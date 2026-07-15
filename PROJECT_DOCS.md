# 航空复合材料智能固化处理系统 — 完整技术文档

> **版本**：基于源代码静态分析生成  
> **构建环境**：Qt 6.x + C++17 + qmake + MSVC 2022 (64-bit)  
> **数据库**：MySQL 8.x（通过 Windows ODBC 驱动连接）  
> **第三方库**：OpenXLSX（Excel 读写）

---

## 目录

1. [项目概述](#1-项目概述)
2. [目录结构](#2-目录结构)
3. [构建配置 (.pro)](#3-构建配置-pro)
4. [数据库初始化 (SQL)](#4-数据库初始化-sql)
5. [全局样式与程序入口 (main.cpp)](#5-全局样式与程序入口-maincpp)
6. [类：DatabaseManager](#6-类-databasemanager)
7. [类：LoginWidget](#7-类-loginwidget)
8. [类：EnterWidget](#8-类-enterwidget)
9. [类：LoadingWidget](#9-类-loadingwidget)
10. [类：CalXLSX](#10-类-calxlsx)
11. [类：MainWidget](#11-类-mainwidget)
12. [类：DocxWriter](#12-类-docxwriter)
13. [类：ReportWidget](#13-类-reportwidget)
14. [类：ReportManagerWidget](#14-类-reportmanagerwidget)
15. [头文件依赖关系图](#15-头文件依赖关系图)
16. [信号与槽连接汇总](#16-信号与槽连接汇总)
17. [配置文件说明](#17-配置文件说明)
18. [数据流与业务流程](#18-数据流与业务流程)
19. [已知问题与注意事项](#19-已知问题与注意事项)

---

## 1. 项目概述

本系统是一套面向**航空复合材料热压罐固化工艺**的桌面端质量分析与审核管理软件，采用 **Qt 6 Widgets** 框架开发，主要功能如下：

| 功能模块 | 说明 |
|---------|------|
| 用户认证 | 区分甲方（管理员/审核方）与乙方（提交方）两种角色，凭据存储在 MySQL 数据库 |
| Excel 数据导入 | 读取热压罐采集系统生成的 `.xlsx` 工艺曲线数据 |
| 数据可视化 | 绘制温度-时间曲线、压力-时间曲线、温度/压力合并曲线 |
| 工艺段分析 | 自动识别升温段、保温段、降温段，计算升/降温速率及压力极值 |
| 报表生成 | 乙方填写"热分布计划"表单，支持生成本地 `.docx` 文件或提交到数据库 |
| 报表审核 | 甲方查看乙方提交的报表，执行通过/驳回/删除操作 |
| 参数持久化 | 用户输入的工艺参数自动保存到 `ias_settings.ini`，下次打开同名文件时自动恢复 |

---

## 2. 目录结构

```
IntelligentAnalysisSystem-master/
├── main.cpp                   # 程序入口，全局 QSS 样式表
├── mainwidget.h / .cpp        # 主界面（核心 Widget）
├── mainwidget.ui              # Qt Designer UI 文件
├── CalXLSX.h / .cpp           # Excel 数据解析与工艺计算
├── databasemanager.h / .cpp   # MySQL ODBC 连接管理
├── loginwidget.h / .cpp       # 登录界面
├── enterwidget.h / .cpp       # 文件选择入口界面
├── loadingwidget.h / .cpp     # 加载进度对话框
├── reportwidget.h / .cpp      # 乙方报表填写与提交
├── reportmanagerwidget.h / .cpp # 甲方报表管理与审核
├── docxwriter.h / .cpp        # 纯 C++ 实现的 .docx 生成器
├── setup_database.sql         # MySQL 数据库初始化脚本
├── IntelligentAnalysisSystem.pro # qmake 项目文件
├── openxlsx/                  # OpenXLSX 第三方库
│   ├── include/OpenXLSX/      # 头文件
│   └── lib/                   # 预编译静态库 OpenXLSXd.lib
└── build/                     # qmake 构建输出目录（含 moc、ui 生成物）
```

---

## 3. 构建配置 (.pro)

**文件**：`IntelligentAnalysisSystem.pro`

```qmake
QT += core gui charts sql

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

INCLUDEPATH += ./openxlsx/include/OpenXLSX
LIBS        += $$PWD/openxlsx/lib/OpenXLSXd.lib
```

### Qt 模块说明

| Qt 模块 | 用途 |
|---------|------|
| `core` | Qt 基础（`QString`、`QSettings`、`QTimer` 等） |
| `gui` | 图形基础（`QImage`、`QPixmap`、`QPainter`） |
| `widgets` | 所有可视控件（`QWidget`、`QDialog`、`QTableWidget` 等） |
| `charts` | 折线图（`QChart`、`QLineSeries`、`QValueAxis`） |
| `sql` | MySQL ODBC 数据库访问（`QSqlDatabase`、`QSqlQuery`） |

### 编译选项

- `CONFIG += c++17`：启用 C++17 标准（lambda、结构化绑定、`if constexpr` 等）
- `INCLUDEPATH += ./openxlsx/include/OpenXLSX`：让编译器能找到 `<OpenXLSX.hpp>`
- `LIBS += $$PWD/openxlsx/lib/OpenXLSXd.lib`：链接 OpenXLSX Debug 静态库

---

## 4. 数据库初始化 (SQL)

**文件**：`setup_database.sql`

执行方式：

```bash
mysql -u root -p < setup_database.sql
```

### 数据库

```sql
CREATE DATABASE IF NOT EXISTS IntelligentSystem
    CHARACTER SET utf8mb4
    COLLATE utf8mb4_unicode_ci;
```

### 表：`party_a`（甲方账户）

| 字段 | 类型 | 说明 |
|------|------|------|
| `id` | `INT AUTO_INCREMENT PRIMARY KEY` | 主键 |
| `username` | `VARCHAR(50) UNIQUE NOT NULL` | 用户名（唯一） |
| `password` | `VARCHAR(255) NOT NULL` | 密码（明文，生产环境应改为哈希） |
| `created_at` | `DATETIME DEFAULT CURRENT_TIMESTAMP` | 创建时间 |

### 表：`party_b`（乙方账户）

| 字段 | 类型 | 说明 |
|------|------|------|
| `id` | `INT AUTO_INCREMENT PRIMARY KEY` | 主键 |
| `username` | `VARCHAR(50) UNIQUE NOT NULL` | 用户名（唯一） |
| `password` | `VARCHAR(255) NOT NULL` | 密码 |
| `created_at` | `DATETIME DEFAULT CURRENT_TIMESTAMP` | 创建时间 |

### 表：`reports`（乙方提交的报表）

| 字段 | 类型 | 说明 |
|------|------|------|
| `id` | `INT AUTO_INCREMENT PRIMARY KEY` | 主键 |
| `file_name` | `VARCHAR(255) NOT NULL` | 文件名（用户自填） |
| `approver` | `VARCHAR(100)` | 批准人姓名 |
| `reviewer` | `VARCHAR(100)` | 审核人姓名 |
| `checker` | `VARCHAR(100)` | 校对人姓名 |
| `author` | `VARCHAR(100)` | 编制人姓名 |
| `sec1_content` ~ `sec6_content` | `TEXT` | 六个正文板块的文本内容 |
| `sec5_image` | `LONGBLOB` | 第5板块图片（PNG 二进制） |
| `sec6_image` | `LONGBLOB` | 第6板块图片（PNG 二进制） |
| `status` | `ENUM('pending','approved','rejected')` | 审核状态，默认 `pending` |
| `review_comment` | `TEXT` | 驳回时的审核意见 |
| `submitted_by` | `VARCHAR(50)` | 提交者乙方用户名 |
| `submitted_at` | `DATETIME DEFAULT CURRENT_TIMESTAMP` | 提交时间 |
| `reviewed_at` | `DATETIME` | 审核时间 |
| `reviewed_by` | `VARCHAR(50)` | 审核人乙方用户名 |

### 默认账户

```sql
INSERT IGNORE INTO party_a (username, password) VALUES ('admin',     '123456');
INSERT IGNORE INTO party_b (username, password) VALUES ('company_b', '123456');
```

> ⚠️ 密码以明文存储，生产环境应使用 bcrypt 或 SHA-256 哈希。

---

## 5. 全局样式与程序入口 (main.cpp)

**文件**：`main.cpp`  
**引用头文件**：
- `"loginwidget.h"` — 登录界面类
- `<QApplication>` — Qt 应用程序对象

### 全局变量

#### `static const char* kAppStyleSheet`

全局 Qt 样式表（QSS），定义了整个应用程序的视觉风格（蓝灰主题 / Slate-Blue Design System）。

| QSS 选择器 | 说明 |
|-----------|------|
| `QWidget` | 全局字体（Microsoft YaHei UI）、背景色 `#F1F5F9`、文字色 `#1E293B` |
| `QPushButton` | 主色蓝 `#3B82F6`，hover 变深，disabled 变灰 |
| `QPushButton#btnQuit` | 红色 `#EF4444` |
| `QPushButton#btnSelect` | 绿色 `#10B981` |
| `QPushButton#btnSave, #btnClear` | 灰色 `#64748B` |
| `QPushButton#btnReport` | 紫色 `#7C3AED` |
| `QPushButton#hideChartBtn` | 石板灰 `#94A3B8` |
| `QPushButton#btnAdd*` | hover 时变绿 |
| `QPushButton#btnRemove*` | hover 时变红 |
| `QLineEdit` | 白底、圆角边框，focus 时蓝色边框 |
| `QTextEdit` | 白底、圆角边框 |
| `QTableWidget` | 交替行色、蓝色表头 |
| `QGroupBox` | 白底、圆角、蓝色标题 |
| `QProgressBar` | 渐变蓝紫色进度 |
| `QToolTip` | 深色背景工具提示 |
| `QScrollBar` | 纤细 8px 现代滚动条 |

### `main` 函数

```cpp
int main(int argc, char *argv[])
```

**参数**：
- `argc`：命令行参数数量
- `argv`：命令行参数字符串数组

**流程**：
1. 创建 `QApplication` 对象 `a`
2. 调用 `a.setStyleSheet(kAppStyleSheet)` 应用全局 QSS
3. 创建 `LoginWidget` 对象并调用 `show()` 显示登录界面
4. 进入 Qt 事件循环 `a.exec()`，阻塞直到应用退出

---

## 6. 类：DatabaseManager

**文件**：`databasemanager.h` / `databasemanager.cpp`

### 头文件引用

```cpp
#include <QString>
#include <QSqlDatabase>
#include <QSqlError>
#include <QSqlQuery>
```

| 头文件 | 说明 |
|--------|------|
| `<QString>` | Qt 字符串类 |
| `<QSqlDatabase>` | Qt SQL 数据库连接对象 |
| `<QSqlError>` | SQL 错误信息对象 |
| `<QSqlQuery>` | SQL 查询执行对象 |

### 类描述

`DatabaseManager` 是一个纯静态工具类（无实例化），负责通过 **Windows ODBC** 驱动与 MySQL 数据库建立连接，并提供甲方/乙方的身份认证接口。所有连接使用命名连接 `"ias_main"`。

### 静态常量

#### `static constexpr const char* kConnName = "ias_main"`

- Qt SQL 命名连接的名称标识符
- 所有 `QSqlDatabase::database(kConnName)` 调用都通过此键检索连接

### 静态方法

---

#### `static bool connect(...)`

```cpp
static bool connect(const QString& host       = "127.0.0.1",
                    int            port       = 3306,
                    const QString& dbName     = "intelligentsystem",
                    const QString& user       = "root",
                    const QString& password   = "1234",
                    const QString& odbcDriver = "MySQL ODBC 8.0 ANSI Driver");
```

**功能**：通过 ODBC 连接 MySQL 数据库。若已存在同名连接，先关闭并移除再重建。

**参数**：

| 参数 | 默认值 | 说明 |
|------|--------|------|
| `host` | `"127.0.0.1"` | MySQL 服务器地址 |
| `port` | `3306` | MySQL 端口 |
| `dbName` | `"intelligentsystem"` | 数据库名（注意大小写，Linux 区分大小写） |
| `user` | `"root"` | 数据库用户名 |
| `password` | `"1234"` | 数据库密码 |
| `odbcDriver` | `"MySQL ODBC 8.0 ANSI Driver"` | Windows ODBC 驱动名称 |

**返回值**：连接成功返回 `true`，失败返回 `false` 并输出 `qWarning`。

**ODBC 连接字符串格式**：
```
DRIVER={驱动名};SERVER=主机;PORT=端口;DATABASE=库名;UID=用户;PWD=密码;CHARSET=utf8mb4;OPTION=3;
```

---

#### `static void close()`

**功能**：关闭并从 Qt SQL 连接池中移除 `"ias_main"` 连接。

**注意**：必须先在作用域块内关闭数据库对象，再调用 `QSqlDatabase::removeDatabase()`，以避免 Qt 的"连接仍在使用中"警告。

---

#### `static bool isConnected()`

```cpp
static bool isConnected();
```

**功能**：检查 `"ias_main"` 连接是否有效且处于打开状态。

**返回值**：连接有效且已打开返回 `true`。

**实现**：
```cpp
QSqlDatabase db = QSqlDatabase::database(kConnName, false); // false = 不自动重连
return db.isValid() && db.isOpen();
```

---

#### `static QString lastError()`

**功能**：获取最近一次数据库操作的错误信息文本。

**返回值**：`QString` 错误描述，无错误时为空字符串。

---

#### `static bool authenticatePartyA(const QString& username, const QString& password)`

**功能**：验证甲方账户。查询 `party_a` 表，匹配用户名和密码。

**参数**：
- `username`：甲方用户名
- `password`：甲方密码（明文）

**返回值**：认证通过返回 `true`，否则返回 `false`。

**SQL**：
```sql
SELECT id FROM party_a WHERE username = :u AND password = :p LIMIT 1
```

---

#### `static bool authenticatePartyB(const QString& username, const QString& password)`

**功能**：验证乙方账户。查询 `party_b` 表，匹配用户名和密码。逻辑与 `authenticatePartyA` 相同。

**SQL**：
```sql
SELECT id FROM party_b WHERE username = :u AND password = :p LIMIT 1
```

---

#### `static QSqlDatabase database()`

**功能**：获取 `"ias_main"` 命名连接对象，供其他 Widget 直接构造 `QSqlQuery` 使用。

**返回值**：`QSqlDatabase` 连接对象。

---

## 7. 类：LoginWidget

**文件**：`loginwidget.h` / `loginwidget.cpp`  
**继承**：`QWidget`

### 头文件引用

```cpp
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
```

| 头文件 | 用途 |
|--------|------|
| `<QRadioButton>` | 甲方/乙方单选按钮 |
| `<QGroupBox>` | 账户类型分组框 |
| `<QDialog>` | 数据库设置弹窗基类 |
| `<QSpinBox>` | 端口号数字输入框（1-65535） |
| `<QComboBox>` | ODBC 驱动名下拉选择框 |
| `<QFormLayout>` | 表单布局（标签+输入框对） |
| `<QDialogButtonBox>` | OK/Cancel 标准按钮组 |
| `<QSettings>` | 读写 `db_config.ini` 配置文件 |

**前向声明**：
```cpp
class EnterWidget;   // 甲方登录后进入的文件选择界面
class ReportWidget;  // 乙方登录后进入的报表填写界面
```

### 类描述

`LoginWidget` 是程序启动后第一个显示的窗口，固定大小 `420×380`。它负责：
1. 显示甲方/乙方选择单选按钮
2. 用户名/密码输入框
3. 启动时自动尝试连接数据库，连接失败则禁用登录按钮
4. 提供"数据库设置"按钮打开 ODBC 配置对话框

### 私有成员变量（UI 控件）

| 变量名 | 类型 | 说明 |
|--------|------|------|
| `radioPartyA` | `QRadioButton*` | "甲方（管理员）"单选按钮，默认选中 |
| `radioPartyB` | `QRadioButton*` | "乙方（提交方）"单选按钮 |
| `editUsername` | `QLineEdit*` | 用户名输入框 |
| `editPassword` | `QLineEdit*` | 密码输入框（`EchoMode::Password`，显示为星号） |
| `btnLogin` | `QPushButton*` | "登录"按钮，高度 40px |
| `btnDbSettings` | `QPushButton*` | "数据库设置"按钮，灰色，90px 宽 |
| `labelStatus` | `QLabel*` | 数据库连接状态标签（绿色/红色动态样式） |
| `enterWidget` | `EnterWidget*` | 甲方登录成功后创建的文件选择界面（懒初始化） |
| `reportWidget` | `ReportWidget*` | 乙方登录成功后创建的报表界面（每次登录重建） |

### 构造函数

```cpp
explicit LoginWidget(QWidget* parent = nullptr);
```

**流程**：
1. 设置窗口标题"航空复合材料智能固化处理系统 - 用户登录"
2. 固定窗口大小 `420×380`
3. 调用 `setupUI()` 构建界面
4. 调用 `tryConnectDb()` 尝试连接数据库
   - 成功：绿色状态文字"✔ 数据库已连接"
   - 失败：红色状态文字"⚠ 数据库未连接"，并禁用 `btnLogin`

### 私有槽

---

#### `void onLoginClicked()`

**触发**：`btnLogin` 被点击，或 `editPassword` 按下回车键。

**流程**：
1. 读取用户名和密码，若为空弹出警告
2. 检查数据库连接，未连接则提示
3. 若选中 `radioPartyA`（甲方）：
   - 调用 `DatabaseManager::authenticatePartyA()` 验证
   - 认证通过：懒创建 `EnterWidget`，隐藏自身，显示 `EnterWidget`
   - `EnterWidget` 关闭时通过信号 `windowClosed` 回调显示登录界面
4. 若选中 `radioPartyB`（乙方）：
   - 调用 `DatabaseManager::authenticatePartyB()` 验证
   - 认证通过：重建（或替换）`ReportWidget`，设置 `WA_DeleteOnClose` 属性，调用 `setupPartyBMode(username)` 启用提交按钮
   - `ReportWidget` 销毁时（`QObject::destroyed` 信号）回调显示登录界面

---

#### `void onDbSettingsClicked()`

**触发**：`btnDbSettings` 被点击。

**功能**：弹出 ODBC 数据库配置对话框，包含：
- ODBC 驱动下拉框（可编辑，预置 4 种常用驱动名）
- 主机地址输入框
- 端口号 `QSpinBox`（范围 1~65535，默认 3306）
- 用户名/密码输入框

点击 OK 后：
1. 调用 `saveDbConfig()` 持久化配置到 `db_config.ini`
2. 调用 `tryConnectDb()` 重新连接
3. 成功/失败分别更新 `labelStatus` 并弹出提示

### 私有方法

---

#### `void setupUI()`

**功能**：用代码动态构建登录界面所有控件和布局，不依赖 `.ui` 文件。

---

#### `bool tryConnectDb()`

**功能**：从 `db_config.ini` 读取配置，调用 `DatabaseManager::connect()` 连接数据库。

**返回值**：连接成功返回 `true`。

**注意**：使用固定数据库名 `"IntelligentSystem"`（大写开头），而 `DatabaseManager::connect` 的默认值是 `"intelligentsystem"`（全小写），在 Linux 上会有大小写差异。

---

#### `void saveDbConfig(const QString& host, int port, const QString& user, const QString& pass, const QString& odbcDriver)`

**功能**：将数据库连接参数写入 `<程序目录>/db_config.ini`。

**INI 键**：`db/host`, `db/port`, `db/user`, `db/password`, `db/odbcDriver`

---

#### `void loadDbConfig(QString& host, int& port, QString& user, QString& pass, QString& odbcDriver)`

**功能**：从 `<程序目录>/db_config.ini` 读取数据库连接参数（引用参数输出）。

**默认值**：host=`127.0.0.1`, port=`3306`, user=`root`, pass=`""`, odbcDriver=`"MySQL ODBC 8.0 Unicode Driver"`

---

## 8. 类：EnterWidget

**文件**：`enterwidget.h` / `enterwidget.cpp`  
**继承**：`QWidget`

### 头文件引用

```cpp
#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QLabel>
#include <QLineEdit>
#include <QFile>
#include <QDir>
#include <QFileDialog>
#include <QString>
#include <QDebug>
#include <QMessageBox>
#include <QCloseEvent>
#include "mainwidget.h"
```

| 头文件 | 用途 |
|--------|------|
| `<QFile>` | 检测文件是否可读（用于权限验证） |
| `<QDir>` | 获取用户主目录（文件对话框默认路径） |
| `<QFileDialog>` | 系统文件选择对话框 |
| `<QCloseEvent>` | 拦截窗口关闭事件（重写 `closeEvent`） |
| `"mainwidget.h"` | 创建 `MainWidget` 实例 |

### 类描述

`EnterWidget` 是甲方登录后出现的文件选择界面（固定大小 `520×140`）。用户选择 `.xlsx` 文件后，自动打开 `MainWidget` 主界面并隐藏自身。关闭此窗口时发出 `windowClosed` 信号，通知 `LoginWidget` 重新显示。

### 公有成员变量

| 变量名 | 类型 | 说明 |
|--------|------|------|
| `fileName` | `QString` | 用户通过文件对话框选择的 `.xlsx` 文件完整路径 |

### 私有成员变量（UI 控件）

| 变量名 | 类型 | 说明 |
|--------|------|------|
| `pVLay` | `QVBoxLayout*` | 主垂直布局 |
| `pHLay` | `QHBoxLayout*` | 文件路径+按钮行水平布局 |
| `btnImport` | `QPushButton*` | "导入 Excel" 按钮（蓝色，110×32px） |
| `pPath` | `QLabel*` | "文件："标签 |
| `pEdit` | `QLineEdit*` | 显示文件路径的只读输入框 |

### 信号

#### `void windowClosed()`

**触发时机**：用户点击窗口右上角"×"关闭按钮时（`closeEvent` 中发出）。

**用途**：`LoginWidget` 连接此信号，关闭 `EnterWidget` 后重新显示登录界面。

### 公有方法

---

#### `QString getFileName()`

**功能**：获取当前已选择的 Excel 文件路径。

**返回值**：若 `fileName` 为空则返回 `"Not Found File!"`，否则返回完整路径。

### 受保护方法

---

#### `void closeEvent(QCloseEvent* event) override`

**功能**：重写关闭事件。发出 `windowClosed()` 信号，然后接受关闭（调用 `event->accept()`）。

### 私有槽

---

#### `void openFile()`

**功能**：弹出系统文件选择对话框，过滤 `*.xlsx` 文件。

**流程**：
1. 调用 `QFileDialog::getOpenFileName()` 获取文件路径
2. 若路径非空，更新 `pEdit` 显示
3. 尝试以只读方式打开文件检验权限
4. 权限正常则调用 `openMainWindow()`，否则弹出错误提示

---

### 私有方法

#### `void openMainWindow()`

**功能**：创建 `MainWidget` 实例（传入 `this` 作为 `EnterWidget*` 参数），显示主界面，隐藏自身。

---

## 9. 类：LoadingWidget

**文件**：`loadingwidget.h` / `loadingwidget.cpp`  
**继承**：`QWidget`

### 头文件引用

```cpp
#include <QWidget>
#include <QProgressBar>
#include <QLabel>
#include <QScreen>
#include <QApplication>
#include <QVBoxLayout>
```

| 头文件 | 用途 |
|--------|------|
| `<QProgressBar>` | 进度条控件 |
| `<QScreen>` | 获取屏幕可用区域（居中显示） |

### 类描述

`LoadingWidget` 是一个无边框加载对话框（`Qt::Dialog | Qt::WindowTitleHint | Qt::CustomizeWindowHint`），固定大小 `460×210`，启动时自动居中显示在屏幕上。包含飞机图标（✈）、标题文字、渐变进度条和百分比/状态文字。

### 私有成员变量

| 变量名 | 类型 | 说明 |
|--------|------|------|
| `m_bar` | `QProgressBar*` | 蓝紫渐变进度条，范围 0-100，高度 12px |
| `m_pctLbl` | `QLabel*` | 右对齐百分比文字（如 "42%"），蓝色加粗 |
| `m_stsLbl` | `QLabel*` | 左侧状态文字（如 "正在读取数据..."），灰色 |

### 公有方法

---

#### `void setProgress(int percent, const QString& status = "")`

**参数**：
- `percent`：进度值（0~100，自动 clamp）
- `status`：可选状态描述文字

**功能**：
1. 用 `qBound(0, percent, 100)` 约束范围
2. 更新 `m_bar` 的值
3. 更新 `m_pctLbl` 的文字（如 `"42%"`）
4. 若 `status` 非空则更新 `m_stsLbl`
5. 调用 `repaint()` 强制立即重绘（配合 `QApplication::processEvents()` 实现实时进度）

---

## 10. 类：CalXLSX

**文件**：`CalXLSX.h` / `CalXLSX.cpp`  
**继承**：`QWidget`  
**Q_OBJECT**：是（支持信号/槽）

### 头文件引用

```cpp
#include <QDebug>
#include <QLineEdit>
#include <QDateTime>
#include <QVector>
#include <QStringList>
#include <functional>
#include <OpenXLSX.hpp>
#include "mainwidget.h"

using namespace OpenXLSX;
using ProgressFn = std::function<void(int, const QString&)>;
```

| 头文件 | 用途 |
|--------|------|
| `<QDateTime>` | 解析 Excel 时间字符串 `"dd.MM.yyyy HH:mm:ss"` |
| `<QVector>` | 存储数值列数据（时间序列、温度序列等） |
| `<QStringList>` | 存储表头行字符串列表 |
| `<functional>` | `std::function` 类型别名 `ProgressFn` |
| `<OpenXLSX.hpp>` | OpenXLSX 库入口头文件，提供 `XLDocument`、`XLCellReference` 等 |
| `"mainwidget.h"` | 与 `MainWidget` 双向交互 |
| `using namespace OpenXLSX` | 避免 `OpenXLSX::XLDocument` 前缀 |

### 类型别名

```cpp
using ProgressFn = std::function<void(int, const QString&)>;
```

进度回调函数类型：第一个参数为百分比（0~100），第二个为状态描述字符串。

### 类描述

`CalXLSX` 是系统的**数据分析核心**，负责：
1. 通过 OpenXLSX 打开并读取 `.xlsx` 文件
2. 自动定位数据起始行（跳过标题/空行）
3. 解析时间列，计算相邻时间间隔
4. 按列名（如 `"TC 1"`、`"VL 3"`）提取数值序列
5. 识别保温段的起止行（连续 15 行温差 ≤ 0.3°C）
6. 计算升温段/降温段的温度速率（°C/min）
7. 统计保温/降温过程的压力最值

### 公有数据成员

| 变量名 | 类型 | 初始值 | 说明 |
|--------|------|--------|------|
| `mainWidgetPtr` | `MainWidget*` | `nullptr` | 关联的主界面指针（非拥有） |
| `endTemp` | `double` | `0.0` | Excel 最后一行的温度值（由 `listListData` 设置） |
| `standardPressure` | `double` | `0.0` | 升温前袋内压（第一行数据中 VL 列的值，由 `selectVPipe` 设置） |
| `holdTmpStartRow` | `int` | `-1` | 保温段起始行行号（Excel 行，从 1 起算，由 `listListData` 设置） |
| `holdTmpEndRow` | `int` | `-1` | 保温段结束行行号（由 `listListData` 设置） |
| `cellValue_risenRowIndex1` | `double` | `0.0` | 升温段第一个数据点的温度值（或降温段分析时的保温结束温度） |
| `risenMinRate` | `double` | `0.0` | 升温段最小速率（°C/min，由 `getRisenStartTmp` 计算） |
| `risenMinRate_timeInterval` | `double` | `0.0` | 计算 `risenMinRate` 时用到的时间间隔（分钟） |
| `risenMinRate_tmpDiff` | `double` | `0.0` | 计算 `risenMinRate` 时用到的温差（°C） |
| `risenMaxRate` | `double` | `0.0` | 升温段最大速率（°C/min，由 `getRisenEndTmp` 计算） |
| `risenMaxRate_timeInterval` | `double` | `0.0` | 计算 `risenMaxRate` 时用到的时间间隔 |
| `risenMaxRate_tmpDiff` | `double` | `0.0` | 计算 `risenMaxRate` 时用到的温差 |
| `reduceMinRate` | `double` | `0.0` | 降温段最小速率（由 `getReduceStartTmp` 计算） |
| `reduceMinRate_timeInterval` | `double` | `0.0` | 同上，时间间隔 |
| `reduceMinRate_tmpDiff` | `double` | `0.0` | 同上，温差 |
| `reduceMaxRate` | `double` | `0.0` | 降温段最大速率（由 `getReduceEndTmp` 计算） |
| `reduceMaxRate_timeInterval` | `double` | `0.0` | 同上，时间间隔 |
| `reduceMaxRate_tmpDiff` | `double` | `0.0` | 同上，温差 |

### 构造函数

#### `explicit CalXLSX(QWidget *parent = nullptr)`

默认构造，不打开文件，仅调用 `QWidget` 父类构造。

---

#### `explicit CalXLSX(const QString &fileName, QWidget *parent = nullptr)`

打开指定 Excel 文件，调用 `openXlsx(fileName)`，不执行数据分析。

---

#### `explicit CalXLSX(const QString &fileName, MainWidget* mainWidget, ProgressFn progressFn = nullptr, QWidget *parent = nullptr)`

**最完整的构造函数**，主界面使用此构造函数。

**参数**：
- `fileName`：Excel 文件完整路径
- `mainWidget`：关联的 `MainWidget` 指针
- `progressFn`：进度回调函数（可为 `nullptr`）

**执行顺序**（含进度汇报）：

| 进度 % | 操作 |
|--------|------|
| 2% | `openXlsx(fileName)` — 打开文件 |
| 8% | `countAllRows()` — 统计总行数 |
| — | 连接 `MainWidget::thermocoupleUpdated` 信号到 `onThermocoupleUpdated` 槽 |
| 13% | `removeUnnecessaryRows()` — 定位数据起始行 |
| 13% | `selectTemp()` — 打印起始行数据（调试用） |
| 18% | `getTimeInterval()` — 解析时间间隔 |
| 20% | 完成 |

### 析构函数

```cpp
~CalXLSX()
```

若 `doc.isOpen()` 则调用 `doc.close()` 关闭 Excel 文件。不 delete `mainWidgetPtr`（由 Qt 父子关系管理，避免双重释放）。

### 公有核心业务方法

---

#### `void listListData(MainWidget* mainWidget)`

**功能**：遍历指定热电偶通道（TC）列数据，自动识别**保温段**起止行。

**算法**：
1. 通过 `mainWidget->saveThermocoupleData()` 获取当前热电偶通道号
2. 在 `startRow` 行查找列名 `"TC <channelNum>"`
3. 记录最后一行的温度值为 `endTemp`
4. 从数据起始行遍历，计算相邻行的温差 `holdTmpDif = thisVal - prevVal`
5. 若 `|holdTmpDif| ≤ 0.3`，连续计数器 `consecutiveCount` 加一
6. 连续 ≥ 15 行且未找到起始点：设置 `holdTmpStartRow = row - 14`（标记保温段开始）
7. 找到保温段起始后，当经过 ≥ 150 行且温差 ≥ 3°C：设置 `holdTmpEndRow`（标记保温段结束）

**副作用**：更新 `endTemp`、`holdTmpStartRow`、`holdTmpEndRow`

---

#### `void selectVPipe(int VPipeNum)`

**功能**：在 Excel 中查找真空管道列（`"VL <VPipeNum>"`），读取第一行数据值作为 `standardPressure`（升温前袋内压）。

**参数**：`VPipeNum` — 真空管道编号（整数）

**副作用**：更新 `standardPressure`

---

#### `double getHoldTmpMinPressure(int VNum)`

**功能**：在保温段行范围 `[holdTmpStartRow, holdTmpEndRow]` 内，找到指定真空管道列（`"VL <VNum>"`）的**最小**压力值。

**前置条件**：`holdTmpStartRow != -1 && holdTmpEndRow != -1`（需先调用 `listListData`）

**返回值**：最小压力值，前置条件不满足时返回 `-1`

---

#### `double getHoldTmpMaxPressure(int VNum)`

**功能**：同 `getHoldTmpMinPressure`，但返回保温段内的**最大**压力值。

---

#### `double getReduceTmpMinPreesure(int VNum)`

> ⚠️ 注意：方法名拼写错误（`Preesure`），与头文件保持一致。

**功能**：在降温段行范围 `[holdTmpEndRow, rowCount]` 内，找到指定管道列的**最小**压力值（遇到 `0.0` 停止）。

---

#### `double getReduceTmpMaxPreesure(int VNum)`

**功能**：同上，返回降温段**最大**压力值。

---

#### `double calTmpRate(double startTmp, double endTmp)`

> ⚠️ 当前实现为存根，**恒返回 0**，两个参数被标记为 `/*...*/` 未使用。

```cpp
double CalXLSX::calTmpRate(double /*startTmp*/, double /*endTmp*/)
{
    return 0;
}
```

---

#### `qint64 getTimeInterval()`

**功能**：解析时间列（列头包含 `"Time"`），找到第一个有效时间行，然后查找相邻行之间的时间差，返回以**分钟**为单位的时间间隔。

**时间格式**：`"dd.MM.yyyy HH:mm:ss"`（如 `"15.03.2024 08:30:00"`）

**返回值**：时间间隔（分钟，`qint64`），找不到返回 `-1`

---

#### `int getDataStartRow() const`

**功能**：返回数据起始行行号（`startRow`）。

---

#### `int getDataRowCount() const`

**功能**：返回 Excel 总行数（`rowCount`）。

---

#### `int getDataColCount()`

**功能**：从 `startRow` 行开始，从第 1 列向右计数，遇到空单元格停止，返回列数（最多 500）。

---

#### `QStringList getHeaderRow()`

**功能**：读取 `startRow` 行（表头行）的所有非空单元格内容，返回列名字符串列表。

---

#### `QVector<QStringList> getAllTableData(int maxRows = 2000, std::function<void(int)> tableProgressFn = nullptr)`

**功能**：从数据区（`startRow + 2` 开始，跳过表头和单位行）读取所有行数据，返回二维字符串向量。

**参数**：
- `maxRows`：最多读取行数，默认 2000
- `tableProgressFn`：进度回调，参数为 0~100 的整数（按已读单元格/总单元格计算）

**数值格式化**：浮点数/整数格式化为 `'f'` 格式保留 4 位小数（如 `"123.4500"`）；字符串类型直接转换。

**终止条件**：遇到全空行停止（`rowEmpty == true`）

---

#### `QVector<double> getTimeSeriesSeconds()`

**功能**：读取时间列，将每个时间戳转换为相对于第一个有效时间点的秒数（第一个点为 0 秒）。

**返回值**：`QVector<double>`，单位：秒

---

#### `QVector<double> getColumnDataByName(const QString& colName)`

**功能**：按列名（如 `"TC 1"`、`"VL 3"`）查找对应列，从数据区读取所有数值。

**返回值**：`QVector<double>`，遇到非数值单元格停止

### 公有槽

---

#### `void onThermocoupleUpdated(int tcNum, const QString& channelNum)`

**触发**：连接到 `MainWidget::thermocoupleUpdated` 信号。

**当前实现**：仅打印 `qDebug` 调试信息。

---

#### `double getRisenStartTmp(MainWidget* mainWidget, double risenStartTempValue)`

**功能**：在升温段数据中，找到与 `risenStartTempValue` 最接近的温度值及其所在行。同时计算**升温段最小速率** `risenMinRate`：

```
risenMinRate = |risenStartTmp - cellValue_risenRowIndex1| / (timeInterval * |rowIndex - dataStartRow|)
```

单位：°C/min

**副作用**：更新 `risenMinRate`、`risenMinRate_tmpDiff`、`risenMinRate_timeInterval`、`cellValue_risenRowIndex1`

---

#### `double getRisenEndTmp(MainWidget* mainWidget, double risenEndTempValue)`

**功能**：在全部数据中找到与 `risenEndTempValue` 最接近的温度值。同时计算**升温段最大速率** `risenMaxRate`：

```
risenMaxRate = |risenEndTmp - cellValue_risenRowIndex1| / (timeInterval * |rowIndex - dataStartRow|)
```

**副作用**：更新 `risenMaxRate`、`risenMaxRate_tmpDiff`、`risenMaxRate_timeInterval`

---

#### `double getHoldStartTmp(MainWidget* mainWidget, double holdStartTempValue)`

**功能**：在保温段行范围 `[holdTmpStartRow, holdTmpEndRow]` 内，找到与 `holdStartTempValue` 最接近的温度值。

**前置条件**：保温段已确定（`holdTmpStartRow != -1`）

---

#### `double getHoldEndTmp(MainWidget* mainWidget, double holdEndTempValue)`

**功能**：同 `getHoldStartTmp`，在保温段范围内找最接近 `holdEndTempValue` 的温度。

---

#### `double getReduceStartTmp(MainWidget* mainWidget, double reduceStartTempValue)`

**功能**：在降温段（`holdTmpEndRow` 之后）找到最接近 `reduceStartTempValue` 的温度值，计算**降温段最小速率** `reduceMinRate`：

```
reduceMinRate = |reduceStartTmp - holdEndTemp| / (timeInterval * |rowIndex - holdTmpEndRow|)
```

---

#### `double getReduceEndTmp(MainWidget* mainWidget, double reduceEndTempValue)`

**功能**：在降温段找到最接近 `reduceEndTempValue` 的温度值，计算**降温段最大速率** `reduceMaxRate`。

---

#### `double getRisenMinRate()`

**功能**：返回 `risenMinRate` 的当前值（°C/min）。

---

#### `double getRisenMaxRate()`

**功能**：返回 `risenMaxRate` 的当前值（°C/min）。

---

#### `double getReduceMinRate()`

**功能**：返回 `reduceMinRate` 的当前值（°C/min）。

---

#### `double getReduceMaxRate()`

**功能**：返回 `reduceMaxRate` 的当前值（°C/min）。

### 私有方法

---

#### `void openXlsx(const QString& fileName)`

**功能**：调用 `doc.open(fileName.toStdString())` 打开 Excel 文件。`doc` 为 OpenXLSX 的 `XLDocument` 对象。

---

#### `void initThermocoupleData(MainWidget* mainWidget)`

**功能**：调试用方法，打印 `mainWidget->saveThermocoupleData()` 的返回值。实际逻辑已通过信号槽机制实现，此方法较少使用。

---

#### `int removeUnnecessaryRows()`

**功能**：从第 1 行开始向下扫描（最多到第 15 行），找到第一个非空单元格数量超过 15 的行，将其设为 `startRow`（数据起始行/表头行）。

**算法**：统计每行非空单元格数，`count > 15` 即认为是有效数据行。

**返回值**：`startRow`

---

#### `void selectTemp()`

**功能**：调试方法，用 `std::cout` 打印 `startRow` 行的所有单元格内容到标准输出。

---

#### `int countAllRows()`

**功能**：调用 `wks.rowCount()` 获取 Excel 工作表的总行数，保存到 `rowCount` 成员变量。

---

#### `int findColumnByName(const QString& colName)`

**功能**：在 `startRow` 行（表头行）从第 1 列到第 300 列逐列查找与 `colName` 相等的列，返回其列号（1-based）。

**终止条件**：遇到空列且列号 > 10 时提前终止搜索。

**返回值**：找到则返回列号（1-based），未找到返回 `-1`

### 私有成员变量

| 变量名 | 类型 | 说明 |
|--------|------|------|
| `doc` | `XLDocument` | OpenXLSX 文档对象（持有打开的 Excel 文件） |
| `startRow` | `int` | 数据起始行（表头行），初始值 `1`，由 `removeUnnecessaryRows` 更新 |
| `rowCount` | `int` | Excel 总行数，由 `countAllRows` 设置 |
| `m_progressFn` | `ProgressFn` | 构造阶段传入的进度回调，`nullptr` 表示无回调 |

#### `inline void reportProgress(int pct, const QString& msg)`

```cpp
inline void reportProgress(int pct, const QString& msg) {
    if (m_progressFn) m_progressFn(pct, msg);
}
```

**功能**：若 `m_progressFn` 非空则调用，否则忽略。用于在私有方法中便捷汇报进度。

---

## 11. 类：MainWidget

**文件**：`mainwidget.h` / `mainwidget.cpp` / `mainwidget.ui`  
**继承**：`QWidget`  
**Q_OBJECT**：是

### 头文件引用

```cpp
#include <QWidget>
#include <QApplication>
#include <QScrollArea>
#include <QGraphicsView>
#include <QGraphicsScene>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QTableWidget>
#include <QHeaderView>
#include <QSplitter>
#include <QMessageBox>
#include <QTimer>
#include <QSettings>
#include <QFileInfo>
#include "loadingwidget.h"
#include <QtCharts/QChartView>
#include <QtCharts/QLineSeries>
#include <QtCharts/QValueAxis>
#include <QtCharts/QChart>
#include <OpenXLSX.hpp>

class CalXLSX;
class EnterWidget;
class ReportManagerWidget;
using namespace OpenXLSX;
```

| 头文件 | 用途 |
|--------|------|
| `<QScrollArea>` | 图表区可滚动容器；工艺段参数滚动区 |
| `<QGraphicsView/Scene>` | 早期图形视图（当前由 QtCharts 替代） |
| `<QSplitter>` | 左右分割布局 |
| `<QTimer>` | 延迟 300ms 关闭加载窗口 |
| `<QSettings>` | 读写 `ias_settings.ini`（INI 格式） |
| `<QFileInfo>` | 从文件路径提取文件名（作为配置分组键） |
| `<QtCharts/QChartView>` | 图表视图（带抗锯齿渲染） |
| `<QtCharts/QLineSeries>` | 折线序列 |
| `<QtCharts/QValueAxis>` | 数值坐标轴 |
| `<OpenXLSX.hpp>` | Excel 读取（在头文件中 `using namespace OpenXLSX`） |

**前向声明**（避免循环包含）：
```cpp
class CalXLSX;
class EnterWidget;
class ReportManagerWidget;
```

### 类描述

`MainWidget` 是系统的**主界面**，是功能最复杂的类。初始大小 `1100×860`。它由 Qt Designer 生成的 `Ui::MainWidget` 描述布局骨架，运行时动态添加：图表滚动区、热电偶输入行、升温/保温/降温段参数组等。

### 构造函数

```cpp
MainWidget(EnterWidget* enterWidget, QWidget *parent = nullptr);
```

**参数**：`enterWidget` — 父 `EnterWidget`，用于"返回选择文件"功能

**初始化流程**：
1. 创建并显示 `LoadingWidget`（进度 1%）
2. 调用 `ui->setupUi(this)` 初始化 UI 骨架（进度 4%）
3. `initRightTop()` 创建图表区域（进度 6%）
4. `initXLSX(enterWidPtr)` 打开 Excel、填充数据表格（进度 6%→96%）
5. 设置时间间隔显示（`lineEdit_timeInterval`）
6. 调用 `QTimer::singleShot(300ms)` 延迟关闭加载窗口（进度 100%）

### 公有成员变量

| 变量名 | 类型 | 说明 |
|--------|------|------|
| `thermocoupleNum` | `QString` | 当前最后一个热电偶输入框的通道号文本 |
| `lineEdit_ThermocoupleNum` | `QLineEdit*` | 指向最近添加的热电偶通道号输入框 |
| `enterWidPtr` | `EnterWidget*` | 关联的文件选择界面指针（非拥有） |
| `VPipeNum` | `int` | 当前选择的真空管道编号，默认 0 |
| `risenStartTempLineEdit` | `QLineEdit*` | 升温段开始温度输入框（最后添加的那段） |
| `risenEndTempLineEdit` | `QLineEdit*` | 升温段结束温度输入框 |
| `holdStartStartTempLineEdit` | `QLineEdit*` | 保温段开始温度输入框（变量名含重复 `Start`，源码如此） |
| `holdStartEndTempLineEdit` | `QLineEdit*` | 保温段结束温度输入框 |
| `reduceStartStartTempLineEdit` | `QLineEdit*` | 降温段开始温度输入框 |
| `reduceStartEndTempLineEdit` | `QLineEdit*` | 降温段结束温度输入框 |
| `risenMinRateLineEdit` | `QLineEdit*` | 升温段最小速率输入框 |
| `risenMaxRateLineEdit` | `QLineEdit*` | 升温段最大速率输入框 |

### 信号

#### `void thermocoupleUpdated(int thermocoupleNum, const QString& channelNum)`

**发出时机**：热电偶通道号输入框（`lineEdit_thermocouple_<N>`）编辑完成（`editingFinished`）时，在 `saveThermocoupleData()` 中 `emit`。

**参数**：
- `thermocoupleNum`：热电偶序号（对象名中的数字后缀）
- `channelNum`：输入的通道号文本（如 `"1"`、`"12"`）

**接收方**：`CalXLSX::onThermocoupleUpdated`（在 `CalXLSX` 构造时连接）

### 公有方法

---

#### `int saveThermocoupleData()`

**功能**：作为 `editingFinished` 信号的槽，读取触发该信号的 `QLineEdit` 的文本，更新 `thermocoupleNum`，发出 `thermocoupleUpdated` 信号。

**实现注意**：通过 `qobject_cast<QLineEdit*>(sender())` 获取信号源，判断对象名是否匹配当前 `thermocoupleCount`。

**返回值**：通道号整数值，失败返回 `-1`

---

#### `int getThermocoupleNum()`

**功能**：将 `thermocoupleNum`（QString）转换为 `int` 并返回。

---

### 私有槽（UI 事件处理）

---

#### `void on_btnQuit_clicked()`

**功能**：调用 `QApplication::quit()` 退出程序。

---

#### `void on_btnSelect_clicked()`

**功能**：关闭 `MainWidget`，显示 `enterWidPtr`（返回文件选择界面）。

---

#### `void on_btnReport_clicked()`

**功能**：懒创建 `ReportManagerWidget`（甲方报表管理界面），调用 `show()`、`raise()`、`activateWindow()` 弹出窗口。

---

#### `void on_btnAddThermocouple_clicked()`

**功能**：动态添加一个热电偶输入行（`QHBoxLayout` 内包含序号标签 + 30px 宽输入框）。

**对象命名**：输入框名为 `"lineEdit_thermocouple_<N>"`（N 从 1 递增）

**信号连接**：
- `editingFinished` → `saveThermocoupleData()`（保存通道号，发出信号）
- `returnPressed` → lambda 调用 `calXLSXInstance->listListData(this)`（重新分析保温段）

---

#### `void on_btnRemoveThermocouple_clicked()`

**功能**：从 `thermocoupleWidgets` 列表末尾取出最后一个容器 Widget，从布局中移除并 `deleteLater()`，`thermocoupleCount--`。

---

#### `void on_lineEdit_VPipeNum_returnPressed()`

**功能**：读取真空管道号输入框文本，更新 `VPipeNum`，调用 `calXLSXInstance->selectVPipe(VPipeNum)`。

---

#### `void on_lineEdit_endTempMax_returnPressed()`

**功能**：若已添加热电偶且 `calXLSXInstance` 有效，调用 `compareEndTmp()` 比较结束温度。

---

#### `void on_lineEdit_StandardPressure_returnPressed()`

**功能**：若输入框非空且数据已加载，调用 `compareStandardPressure()` 比较升温前袋内压。

---

#### `void on_btnAddRisenTmp_clicked()`

**功能**：动态添加一个升温段参数组（包含开始温度、结束温度、最小速率、最大速率四个 `QLineEdit`）。

**布局**：垂直布局容器，内含段号标签和两行水平布局（每行 2 个输入框）。

**信号连接**（每个输入框）：
- 开始温度 `returnPressed` → `calXLSXInstance->getRisenStartTmp(this, value)`
- 结束温度 `returnPressed` → `calXLSXInstance->getRisenEndTmp(this, value)`
- 最小速率 `returnPressed` → 比较 `getRisenMinRate()` 与输入值，打印合格/不合格
- 最大速率 `returnPressed` → 比较 `getRisenMaxRate()` 与输入值，打印合格/不合格

---

#### `void on_btnRemoveRisenTmp_clicked()`

**功能**：移除最后一个升温段参数容器，`risenTmpCount--`。

---

#### `void on_btnAddHoldTmp_clicked()`

**功能**：动态添加一个保温段参数组（开始温度、结束温度、最小保温时间、最大保温时间）。

**信号连接**：
- 开始温度 → `calXLSXInstance->getHoldStartTmp(this, value)`
- 结束温度 → `calXLSXInstance->getHoldEndTmp(this, value)`

---

#### `void on_btnRemoveHoldTmp_clicked()`

**功能**：移除最后一个保温段参数容器，`holdTmpCount--`。

---

#### `void on_btnAddReduceTmp_clicked()`

**功能**：动态添加一个降温段参数组（开始温度、结束温度、最小速率、最大速率）。连接逻辑与升温段类似，调用 `getReduceStartTmp`/`getReduceEndTmp`/`getReduceMinRate`/`getReduceMaxRate`。

---

#### `void on_btnRemoveReduceTmp_clicked()`

**功能**：移除最后一个降温段参数容器，`reduceTmpCount--`。

---

#### `void on_lineEdit_holdTmpPressureMin_returnPressed()`

**功能**：读取保温压力下限输入值，与 `calXLSXInstance->getHoldTmpMinPressure(VPipeNum)` 比较，打印"合格/不合格"。

---

#### `void on_lineEdit_holdTmpPressureMax_returnPressed()`

**功能**：类似上一方法，比较保温压力上限。

---

#### `void on_lineEdit_reduceTmpPressureMin_returnPressed()`

**功能**：比较降温段压力下限。

---

#### `void on_lineEdit_reduceTmpPressureMax_returnPressed()`

**功能**：比较降温段压力上限。

---

#### `void on_btnSave_clicked()`

**功能**：将当前界面所有输入值保存到 `ias_settings.ini`。

**保存内容**：

| 分组（`m_settingsKey`，即 Excel 文件名） | 键名 | 说明 |
|---|---|---|
| `VPipeNum` | 真空管道号 |
| `StandardPressure` | 升温前袋内压标准值 |
| `lineEdit_2`, `lineEdit_5`, `lineEdit_6` | 其他固定输入框 |
| `endTempMax` | 结束温度最大值 |
| `lineEdit_timeInterval` | 时间间隔 |
| `holdTmpPressureMin/Max` | 保温压力范围 |
| `reduceTmpPressureMin/Max` | 降温压力范围 |
| `thermocoupleCount` | 热电偶数量 |
| `tc_1` ~ `tc_N` | 各热电偶通道号 |
| `risenTmpCount` | 升温段数量 |
| `risen_1_startTemp` 等 | 升温段各参数 |
| `holdTmpCount` | 保温段数量 |
| `hold_1_startTemp` 等 | 保温段各参数 |
| `reduceTmpCount` | 降温段数量 |
| `reduce_1_startTemp` 等 | 降温段各参数 |

---

#### `void on_btnClear_clicked()`

**功能**：弹出确认对话框，确认后删除 `ias_settings.ini` 中当前文件对应的配置分组，并调用 `resetToDefaults()` 清空界面。

### 私有方法

---

#### `void initXLSX(EnterWidget* enterWid)`

**功能**：
1. 从 `enterWid->getFileName()` 获取文件路径
2. 提取文件名作为 `m_settingsKey`
3. 创建进度 lambda（将 0~100 映射到整体进度 6~20%）
4. 用完整构造函数创建 `CalXLSX` 实例
5. 调用 `populateDataTable()` 填充数据表格
6. 调用 `loadSavedData()` 恢复历史配置

---

#### `void initRightTop()`

**功能**：创建图表区域（`QScrollArea` 包含 `QWidget` 包含 `QVBoxLayout`），插入到 `ui->verticalLayout_rightTop` 末尾，默认隐藏。连接显示/隐藏图表按钮和报表按钮。

---

#### `void populateDataTable()`

**功能**：
1. 读取表头行（`calXLSXInstance->getHeaderRow()`）
2. 读取所有数据（`getAllTableData`，带进度回调，映射到整体 22~90%）
3. 设置 `ui->tableWidget_data` 的列数、行数、表头
4. 批量填充单元格（临时禁用排序和更新加快速度）

---

#### `void showChart()`

**功能**：
1. 清除已有图表
2. 依次尝试创建 `buildTempChart()`、`buildPressureChart()`、`buildCombinedChart()`
3. 每创建成功一个，添加标题标签和图表视图到 `chartsLayout`
4. 显示 `graphicsScrollArea`

---

#### `void hideChart()`

**功能**：将 `graphicsScrollArea` 隐藏。

---

#### `void loadSavedData()`

**功能**：从 `ias_settings.ini` 的 `m_settingsKey` 分组读取历史配置，按顺序恢复固定输入框、动态热电偶行、升温段、保温段、降温段。

---

#### `void resetToDefaults()`

**功能**：调用所有 `Remove` 槽清空动态控件列表，清空所有固定输入框，重置 `VPipeNum = 0`，隐藏图表。

---

#### `static QString settingsFilePath()`

**功能**：返回 `<程序目录>/ias_settings.ini` 的完整路径。

---

#### `QChartView* buildTempChart()`

**功能**：为每个已输入通道号的热电偶绘制温度-时间折线图。

**降采样**：调用静态函数 `downsample(src, 500)` 将数据点降采样到最多 500 点（线性采样，均匀取点）。

**坐标轴**：X 轴"时间 (s)"，Y 轴"温度 (°C)"，各 10/8 刻度。

---

#### `QChartView* buildPressureChart()`

**功能**：绘制选定真空管道（`"VL <VPipeNum>"`）的压力-时间折线图。

**坐标轴**：X 轴"时间 (s)"，Y 轴"压力 (kPa)"。

---

#### `QChartView* buildCombinedChart()`

**功能**：在同一图表中同时绘制所有热电偶温度线（左 Y 轴，°C）和真空管道压力线（右 Y 轴，kPa）。

**压力线样式**：红色宽度 2px（`QPen(Qt::red)，width=2`）。

---

#### `int getThermocoupleNumToXlsx(const int& num)`

**功能**：调试方法，打印并返回传入的热电偶通道号。

---

#### `void compareEndTmp()`

**功能**：将 `calXLSXInstance->endTemp` 与 `lineEdit_endTempMax` 的值比较，打印"结束温度合格/不合格"。

---

#### `void compareStandardPressure()`

**功能**：将 `calXLSXInstance->standardPressure` 与 `lineEdit_StandardPressure` 的值比较，打印"升温前袋内压标准合格/不合格"。

### 私有成员变量

| 变量名 | 类型 | 说明 |
|--------|------|------|
| `ui` | `Ui::MainWidget*` | Qt Designer 生成的 UI 对象（管理所有 `.ui` 中定义的控件） |
| `graphicsScrollArea` | `QScrollArea*` | 图表区域的可滚动容器，默认隐藏 |
| `chartsContainer` | `QWidget*` | 图表容器 Widget |
| `chartsLayout` | `QVBoxLayout*` | 图表垂直布局（标签+图表交替排列） |
| `thermocoupleCount` | `int` | 已添加的热电偶行数量 |
| `risenTmpCount` | `int` | 已添加的升温段数量 |
| `holdTmpCount` | `int` | 已添加的保温段数量 |
| `reduceTmpCount` | `int` | 已添加的降温段数量 |
| `thermocoupleWidgets` | `QList<QWidget*>` | 所有热电偶输入行容器 Widget 列表 |
| `risenTmpWidgets` | `QList<QWidget*>` | 所有升温段参数容器列表 |
| `holdTmpWidgets` | `QList<QWidget*>` | 所有保温段参数容器列表 |
| `reduceTmpWidgets` | `QList<QWidget*>` | 所有降温段参数容器列表 |
| `calXLSXInstance` | `CalXLSX*` | Excel 数据分析实例（由 `initXLSX` 创建，MainWidget 拥有） |
| `reportManagerWidget` | `ReportManagerWidget*` | 甲方报表管理窗口（懒创建） |
| `loadingWidget` | `LoadingWidget*` | 加载进度窗口（初始化完成后销毁） |
| `m_settingsKey` | `QString` | 当前 Excel 文件名（含扩展名），作为 `QSettings` 分组键 |

### 静态辅助函数（文件作用域）

#### `static QVector<double> downsample(const QVector<double>& src, int maxPoints)`

**功能**：将数据向量降采样到最多 `maxPoints` 个点（均匀线性采样）。若原始数据点数 ≤ `maxPoints` 则直接返回原始数据。

**算法**：`step = (size-1) / (maxPoints-1)`，对 `i = 0..maxPoints-1` 取 `src[round(i * step)]`。

---

## 12. 类：DocxWriter

**文件**：`docxwriter.h` / `docxwriter.cpp`  
**继承**：无（普通 C++ 类）

### 头文件引用

```cpp
// docxwriter.h
#include <QString>
#include <QList>
#include <QImage>
#include <QByteArray>

// docxwriter.cpp
#include "docxwriter.h"
#include <QFile>
#include <QBuffer>
#include <QDebug>
```

| 头文件 | 用途 |
|--------|------|
| `<QImage>` | 图片数据（存储在 `Section.image` 中） |
| `<QByteArray>` | 存储 XML 内容和 ZIP 数据 |
| `<QFile>` | 写出最终 `.docx`（ZIP）文件 |
| `<QBuffer>` | 将 `QImage` 编码为 PNG 到内存缓冲区 |

### 类描述

`DocxWriter` 是一个**无任何第三方依赖**的 `.docx` 文档生成器，完全用纯 C++ 实现。其原理是：
- `.docx` 文件本质上是 **ZIP 压缩包**，内含若干 XML 文件（OOXML 格式）
- 本类使用 **ZIP STORE（不压缩）** 格式，避免实现 deflate 算法
- 自行实现了 **CRC32** 校验、**小端字节序**写入和 **ZIP 局部文件头/中央目录/End of Central Directory** 结构

### 嵌套结构体

#### `struct HeaderInfo`

```cpp
struct HeaderInfo {
    QString fileName;   // 文件名（报表标题）
    QString approver;   // 批准人
    QString reviewer;   // 审核人
    QString checker;    // 校对人
    QString author;     // 编制人
};
```

#### `struct Section`

```cpp
struct Section {
    QString title;          // 板块标题（如"范围"）
    QString content;        // 板块文本内容
    QImage  image;          // 板块图片（可为空）
    bool    hasImage = false; // 是否有图片
};
```

#### `struct ZipEntry`（私有）

```cpp
struct ZipEntry {
    QString    name;    // ZIP 条目路径（如 "word/document.xml"）
    QByteArray data;    // 文件内容
    quint32    crc32;   // CRC32 校验值
    quint32    offset;  // 该条目在 ZIP 文件中的偏移量
};
```

### 公有方法

---

#### `bool write(const QString& filePath, const HeaderInfo& header, const QList<Section>& sections)`

**功能**：主入口，将报表数据写出为 `.docx` 文件。

**流程**：
1. 统计含图片的板块数 `imageCount`
2. `zipOpen(filePath)` — 初始化 ZIP 状态
3. 依次添加 OOXML 文件：
   - `[Content_Types].xml` → `buildContentTypes(imageCount)`
   - `_rels/.rels` → `buildRels()`
   - `word/document.xml` → `buildDocument(header, sections, imageCount)`
   - `word/_rels/document.xml.rels` → `buildDocumentRels(imageCount)`
   - `word/styles.xml` → `buildStyles()`
   - `word/settings.xml` → `buildSettings()`
4. 将各板块图片编码为 PNG，添加为 `word/media/image<N>.png`
5. `zipClose()` — 写出最终文件

**返回值**：成功返回 `true`，文件创建失败返回 `false`

### 私有 OOXML 生成方法

---

#### `QByteArray buildContentTypes(int imageCount)`

**功能**：生成 `[Content_Types].xml`，声明各 XML 和图片文件的 MIME 类型。对每张图片添加一个 `<Override>` 条目。

---

#### `QByteArray buildRels()`

**功能**：生成 `_rels/.rels`，声明 `rId1` 指向 `word/document.xml`。

---

#### `QByteArray buildDocumentRels(int imageCount)`

**功能**：生成 `word/_rels/document.xml.rels`，包含：
- `rId1` → `styles.xml`
- `rId2` ~ `rId<N+1>` → `media/image<N>.png`（每张图片一条记录）

---

#### `QByteArray buildSettings()`

**功能**：生成最简 `word/settings.xml`，仅设置默认 Tab 为 720 twips（约 1.27cm）。

---

#### `QByteArray buildStyles()`

**功能**：生成最简 `word/styles.xml`，设置默认字体为"宋体"，字号 12pt（`w:sz val="24"`，半点单位），段后间距 `120`（约 6pt）。

---

#### `QByteArray buildDocument(const HeaderInfo& header, const QList<Section>& sections, int imageCount)`

**功能**：生成 `word/document.xml` 主文档内容。

**文档结构**：
1. 居中大标题"热分布计划"（字号 18pt，加粗）
2. 信息表格（2列：标签列 2000 dxa + 内容列 6000 dxa，全边框）：文件名、批准、审核、校对、编制
3. 各板块：标题（加粗，14pt）+ 内容文字（12pt）+ 可选图片（目标宽 14cm ≈ 5039370 EMU，等比缩放）
4. 页面设置：A4 竖向（`11906×16838` twips），四边距 1440（上下右）/ 1800（左）

**图片 EMU 计算**：`targetHeight = 5039370 × (image.height / image.width)`

### 私有 XML 辅助方法

---

#### `static QString xmlEscape(const QString& s)`

**功能**：转义 XML 特殊字符：`&` → `&amp;`，`<` → `&lt;`，`>` → `&gt;`，`"` → `&quot;`，`'` → `&apos;`。

---

#### `static QString wrapParagraph(const QString& text, bool bold = false, int fontSize = 24, const QString& align = "left")`

**功能**：将文本按 `\n` 分割，生成 OOXML 段落 XML（`<w:p>`）序列。

**参数**：
- `bold`：是否加粗（添加 `<w:b/>`）
- `fontSize`：半点单位（24 = 12pt，36 = 18pt）
- `align`：对齐方式（`"left"`/`"center"`/`"right"`）

---

#### `static QString wrapImage(int imageIdx, int widthEmu, int heightEmu)`

**功能**：生成嵌入式图片的 OOXML XML（`<w:drawing><wp:inline>...`）。

**rId 映射**：`rId = imageIdx + 2`（rId1 被 styles 占用）

### 私有 ZIP 实现方法

---

#### `bool zipOpen(const QString& path)`

**功能**：记录输出路径，清空 `zipEntries` 列表。

---

#### `bool zipAddFile(const QString& entryName, const QByteArray& data)`

**功能**：创建 `ZipEntry`，计算 CRC32，追加到 `zipEntries` 列表。

---

#### `bool zipClose()`

**功能**：将所有 ZIP 条目写出为标准 ZIP 文件结构：
1. 各条目 **Local File Header**（签名 `0x04034B50`）+ 文件数据
2. **中央目录**（Central Directory，签名 `0x02014B50`）
3. **End of Central Directory**（签名 `0x06054B50`）

---

#### `static quint32 calcCrc32(const QByteArray& data)`

**功能**：使用标准 CRC32 多项式（`0xEDB88320`）计算数据的 CRC32 校验值。首次调用时初始化查找表 `s_crcTable[256]`（懒初始化）。

---

#### `static void writeLE16(QByteArray& buf, quint16 v)` / `writeLE32(QByteArray& buf, quint32 v)`

**功能**：按 **小端字节序** 向字节数组追加 16/32 位整数（ZIP 格式要求）。

### 私有成员变量

| 变量名 | 类型 | 说明 |
|--------|------|------|
| `zipEntries` | `QList<ZipEntry>` | 待写入 ZIP 的文件条目列表 |
| `zipPath` | `QString` | 输出文件完整路径 |

### 文件作用域静态变量

| 变量名 | 类型 | 说明 |
|--------|------|------|
| `s_crcTable[256]` | `quint32[]` | CRC32 查找表（首次调用时初始化） |
| `s_crcInit` | `bool` | 查找表是否已初始化 |

---

## 13. 类：ReportWidget

**文件**：`reportwidget.h` / `reportwidget.cpp`  
**继承**：`QWidget`  
**Q_OBJECT**：是

### 头文件引用

```cpp
// reportwidget.h
#include <QWidget>
#include <QLineEdit>
#include <QTextEdit>
#include <QPushButton>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QGroupBox>
#include <QScrollArea>
#include <QPixmap>
#include <QImage>
#include <QFileDialog>
#include <QMessageBox>
#include <QSqlQuery>

// reportwidget.cpp 额外
#include "docxwriter.h"
#include "databasemanager.h"
#include <QCoreApplication>
#include <QDir>
#include <QDateTime>
#include <QRegularExpression>
#include <QSet>
#include <QBuffer>
#include <QSqlError>
```

| 头文件 | 用途 |
|--------|------|
| `<QTextEdit>` | 六个板块内容多行文本编辑器 |
| `<QGridLayout>` | 头部表单网格布局 |
| `<QPixmap>` | 图片缩略图预览 |
| `<QRegularExpression>` | 清理文件名中的非法字符 |
| `<QSet>` | 标识哪些板块需要图片（`{4, 5}`） |
| `<QBuffer>` | 内存缓冲区（图片序列化为 PNG） |
| `<QSqlError>` | 数据库错误信息 |

**前向声明**：`class DocxWriter;`

### 类描述

`ReportWidget` 是**乙方**填写热分布计划报表的界面（`Qt::Window`，`780×900`）。包含：
- 文档信息头部（文件名、批准人、审核人、校对人、编制人）
- 六个正文板块（前4个纯文字，后2个含图片插入）
- "生成报表（Word 文档）"按钮（始终可见）
- "提交报表到系统"按钮（乙方模式才可见）

### 嵌套结构体

#### `struct Section`（私有）

```cpp
struct Section {
    QString    title;           // 板块标题
    QTextEdit* textEdit = nullptr; // 文本输入框
    QLabel*    imgLabel = nullptr; // 图片预览标签（仅第4、5板块）
    QImage     image;           // 图片数据
    bool       hasImage = false; // 是否已插入图片
};
```

### 私有成员变量（UI 控件）

| 变量名 | 类型 | 说明 |
|--------|------|------|
| `editFileName` | `QLineEdit*` | 文件名输入框 |
| `editApprover` | `QLineEdit*` | 批准人输入框 |
| `editReviewer` | `QLineEdit*` | 审核人输入框 |
| `editChecker` | `QLineEdit*` | 校对人输入框 |
| `editAuthor` | `QLineEdit*` | 编制人输入框 |
| `sections` | `QVector<Section>` | 六个板块数据（含控件指针和图片） |
| `btnGenerate` | `QPushButton*` | 生成 Word 文档按钮（蓝色） |
| `btnSubmit` | `QPushButton*` | 提交到系统按钮（绿色，乙方才显示） |
| `m_submitter` | `QString` | 当前登录的乙方用户名 |

### 公有方法

---

#### `void setupPartyBMode(const QString& username)`

**功能**：进入乙方模式：记录 `m_submitter`，显示 `btnSubmit`，更新窗口标题为 `"提交报表 - <username>"`。

**调用时机**：`LoginWidget::onLoginClicked()` 乙方认证通过后调用。

### 私有槽

---

#### `void on_btnGenerate_clicked()`

**功能**：读取头部字段和六个板块内容，构造 `DocxWriter::HeaderInfo` 和 `QList<DocxWriter::Section>`，生成 `.docx` 文件。

**输出路径**：`<程序目录>/<安全文件名>_热分布计划_<时间戳>.docx`（时间戳格式：`yyyyMMdd_HHmmss`）

**非法字符替换**：使用正则 `[\\/:*?"<>|]` 将文件名中的非法字符替换为 `_`。

---

#### `void on_btnSubmit_clicked()`

**功能**：将报表数据插入数据库 `reports` 表（乙方专用）。

**图片序列化**：`QImage` → `QBuffer` → PNG `QByteArray`，以 BLOB 存储到数据库。

**SQL**：
```sql
INSERT INTO reports (file_name, approver, reviewer, checker, author,
  sec1_content ~ sec6_content, sec5_image, sec6_image, submitted_by)
VALUES (...)
```

---

#### `void insertImageForSection(int sectionIndex)`

**功能**：弹出文件对话框（过滤 PNG/JPG/BMP/GIF），加载图片到 `sections[sectionIndex].image`，更新缩略图预览标签。

**缩略图大小**：等比缩放到 `300×200` 的范围内（`Qt::KeepAspectRatio | Qt::SmoothTransformation`）。

### 私有方法

---

#### `void setupUI()`

**功能**：创建主布局：外层 `QScrollArea` → `QVBoxLayout`，依次调用 `setupHeaderArea` 和 `setupSectionArea`，最后添加按钮行。

---

#### `void setupHeaderArea(QVBoxLayout* mainLayout)`

**功能**：创建"文档信息"分组框（`QGroupBox`），内含 5 行表单布局：文件名、批准人、审核人、校对人、编制人。

---

#### `void setupSectionArea(QVBoxLayout* mainLayout)`

**功能**：创建六个板块分组框：
- 板块标题数组：范围 / 使用的文件 / 零件清单 / 工装信息 / 代表工装热电偶布置图 / 工装尺寸示意图
- 第 4、5 板块（索引 4、5）额外包含图片预览区和"插入图片"按钮

---

## 14. 类：ReportManagerWidget

**文件**：`reportmanagerwidget.h` / `reportmanagerwidget.cpp`  
**继承**：`QWidget`  
**Q_OBJECT**：是

### 头文件引用

```cpp
// reportmanagerwidget.h
#include <QWidget>
#include <QTableWidget>
#include <QPushButton>
#include <QLabel>
#include <QComboBox>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QDialog>
#include <QTextEdit>
#include <QFormLayout>
#include <QDialogButtonBox>
#include <QMessageBox>
#include <QSqlQuery>
#include <QSqlError>
#include <QDateTime>

// reportmanagerwidget.cpp 额外
#include <QInputDialog>
#include <QGroupBox>
#include <QScrollArea>
#include <QPixmap>
#include <QImage>
#include <QBuffer>
```

| 头文件 | 用途 |
|--------|------|
| `<QComboBox>` | 状态筛选下拉框（全部/待审核/已通过/已驳回） |
| `<QInputDialog>` | 驳回意见文本输入对话框 |
| `<QDateTime>` | 提交时间格式化显示 |

### 类描述

`ReportManagerWidget` 是**甲方**的报表管理界面（`Qt::Window`，`900×620`）。展示 `reports` 表中的数据，支持按状态筛选、查看详情、审核通过、审核驳回、删除。

### 私有成员变量

| 变量名 | 类型 | 说明 |
|--------|------|------|
| `table` | `QTableWidget*` | 报表列表，7列：ID/文件名/提交者/提交时间/状态/编制人/批准人 |
| `filterCombo` | `QComboBox*` | 状态筛选：全部(all)/待审核(pending)/已通过(approved)/已驳回(rejected) |
| `btnRefresh` | `QPushButton*` | 刷新按钮 |
| `btnApprove` | `QPushButton*` | 审核通过按钮（绿色） |
| `btnReject` | `QPushButton*` | 审核驳回按钮（橙色） |
| `btnView` | `QPushButton*` | 查看详情按钮 |
| `btnDelete` | `QPushButton*` | 删除按钮（红色） |
| `labelCount` | `QLabel*` | 显示"共 N 条记录" |

### 构造函数

```cpp
explicit ReportManagerWidget(QWidget* parent = nullptr);
```

**流程**：调用 `setupUI()`，然后调用 `refreshTable()` 立即加载数据。

### 私有槽

---

#### `void refreshTable()`

**功能**：根据 `filterCombo` 的当前数据值（`"all"`/`"pending"`/`"approved"`/`"rejected"`）构造 SQL，查询并填充 `table`。

**SQL**（全部）：
```sql
SELECT id, file_name, submitted_by, submitted_at, status, author, approver
FROM reports ORDER BY submitted_at DESC
```

**SQL**（过滤）：
```sql
... WHERE status = :s ORDER BY submitted_at DESC
```

**行着色**：
- `approved`：浅绿 `#F0FDF4`
- `rejected`：浅橙 `#FFF7ED`
- `pending`：白色 `#FFFFFF`

**状态显示文字**：`"⏳ 待审核"` / `"✔ 已通过"` / `"✖ 已驳回"`

---

#### `void onApprove()`

**功能**：获取选中行 ID，弹出确认对话框，确认后调用 `updateStatus(id, "approved")`。

---

#### `void onReject()`

**功能**：获取选中行 ID，弹出 `QInputDialog::getText` 要求输入驳回意见，调用 `updateStatus(id, "rejected", comment)`。

---

#### `void onViewDetail()`

**功能**：获取选中行 ID，调用 `showDetailDialog(id)`。

---

#### `void onDelete()`

**功能**：获取选中行 ID，弹出确认对话框，确认后执行 `DELETE FROM reports WHERE id = :id`，刷新表格。

### 私有方法

---

#### `void setupUI()`

**功能**：构建界面：标题标签 → 工具栏（筛选框+刷新+记录数） → 7列表格 → 操作按钮行。

---

#### `int selectedReportId() const`

**功能**：返回表格当前选中行第 0 列（ID 列）的整数值，未选中返回 `-1`。

---

#### `void showDetailDialog(int reportId)`

**功能**：查询 `reports` 表单行完整数据，弹出详情对话框，展示：
- 文档信息（文件名、编制、校对、审核、批准、提交者、提交时间、审核状态、驳回意见）
- 六个板块内容（只读 `QTextEdit`）
- 第 4、5 板块的图片预览（从 LONGBLOB 解码 PNG）

---

#### `void updateStatus(int reportId, const QString& status, const QString& comment = "")`

**功能**：执行更新 SQL：

```sql
UPDATE reports SET status = :s, review_comment = :c, reviewed_at = NOW() WHERE id = :id
```

更新成功后刷新表格，失败弹出错误提示。

---

## 15. 头文件依赖关系图

```
main.cpp
└── loginwidget.h
    ├── databasemanager.h          [Qt: QSqlDatabase, QSqlError, QSqlQuery]
    ├── enterwidget.h
    │   └── mainwidget.h
    │       ├── loadingwidget.h    [Qt: QProgressBar, QScreen]
    │       └── <OpenXLSX.hpp>     [第三方: OpenXLSX]
    └── reportwidget.h             [Qt: QTextEdit, QSqlQuery]
        └── (前向声明 DocxWriter)

mainwidget.cpp
├── mainwidget.h
├── ui_mainwidget.h               [Qt Designer 生成]
├── CalXLSX.h
│   ├── mainwidget.h              [循环依赖，通过 .cpp 分离解决]
│   └── <OpenXLSX.hpp>
├── enterwidget.h
└── reportmanagerwidget.h         [Qt: QTableWidget, QComboBox, QSqlQuery]

docxwriter.h                      [无其他自有头文件依赖]
```

**循环依赖说明**：`CalXLSX.h` 包含 `mainwidget.h`，而 `mainwidget.h` 又前向声明 `CalXLSX`。这通过以下方式解决：
- `mainwidget.h` 中使用 `class CalXLSX;`（前向声明）
- 实际包含在 `mainwidget.cpp` 中完成

---

## 16. 信号与槽连接汇总

| 信号发出方 | 信号 | 接收方 | 槽/Lambda |
|-----------|------|--------|----------|
| `MainWidget` | `thermocoupleUpdated(int, QString)` | `CalXLSX` | `onThermocoupleUpdated` |
| `EnterWidget` | `windowClosed()` | `LoginWidget` | lambda: 显示 LoginWidget |
| `ReportWidget` | `QObject::destroyed` | `LoginWidget` | lambda: 显示 LoginWidget |
| `btnLogin` | `clicked()` | `LoginWidget` | `onLoginClicked` |
| `editPassword` | `returnPressed()` | `LoginWidget` | `onLoginClicked` |
| `btnDbSettings` | `clicked()` | `LoginWidget` | `onDbSettingsClicked` |
| `btnImport` | `clicked()` | `EnterWidget` | `openFile` |
| `ui->showChartBtn` | `clicked()` | `MainWidget` | `showChart` |
| `ui->hideChartBtn` | `clicked()` | `MainWidget` | `hideChart` |
| `ui->btnReport` | `clicked()` | `MainWidget` | `on_btnReport_clicked` |
| 热电偶 `QLineEdit` | `editingFinished()` | `MainWidget` | `saveThermocoupleData` |
| 热电偶 `QLineEdit` | `returnPressed()` | lambda | `calXLSXInstance->listListData(this)` |
| 升温开始温度框 | `returnPressed()` | lambda | `calXLSXInstance->getRisenStartTmp(this, value)` |
| 升温结束温度框 | `returnPressed()` | lambda | `calXLSXInstance->getRisenEndTmp(this, value)` |
| 升温最小速率框 | `returnPressed()` | lambda | 比较 `getRisenMinRate()` |
| 升温最大速率框 | `returnPressed()` | lambda | 比较 `getRisenMaxRate()` |
| 保温开始温度框 | `returnPressed()` | lambda | `calXLSXInstance->getHoldStartTmp(this, value)` |
| 保温结束温度框 | `returnPressed()` | lambda | `calXLSXInstance->getHoldEndTmp(this, value)` |
| 降温开始温度框 | `returnPressed()` | lambda | `calXLSXInstance->getReduceStartTmp(this, value)` |
| 降温结束温度框 | `returnPressed()` | lambda | `calXLSXInstance->getReduceEndTmp(this, value)` |
| 降温最小速率框 | `returnPressed()` | lambda | 比较 `getReduceMinRate()` |
| 降温最大速率框 | `returnPressed()` | lambda | 比较 `getReduceMaxRate()` |
| `filterCombo` | `currentIndexChanged(int)` | `ReportManagerWidget` | `refreshTable` |
| `btnRefresh` | `clicked()` | `ReportManagerWidget` | `refreshTable` |
| `btnApprove` | `clicked()` | `ReportManagerWidget` | `onApprove` |
| `btnReject` | `clicked()` | `ReportManagerWidget` | `onReject` |
| `btnView` | `clicked()` | `ReportManagerWidget` | `onViewDetail` |
| `btnDelete` | `clicked()` | `ReportManagerWidget` | `onDelete` |
| `btnGenerate` | `clicked()` | `ReportWidget` | `on_btnGenerate_clicked` |
| `btnSubmit` | `clicked()` | `ReportWidget` | `on_btnSubmit_clicked` |
| 图片"插入图片"按钮 | `clicked()` | lambda | `insertImageForSection(capturedIdx)` |

---

## 17. 配置文件说明

### `db_config.ini`（数据库连接配置）

**路径**：`<程序目录>/db_config.ini`（`QCoreApplication::applicationDirPath()`）

**格式**：Qt INI 格式（`QSettings::IniFormat`）

```ini
[db]
host=127.0.0.1
port=3306
user=root
password=1234
odbcDriver=MySQL ODBC 8.1 ANSI Driver
```

**读写方**：`LoginWidget::saveDbConfig` / `loadDbConfig`

---

### `ias_settings.ini`（主界面工艺参数）

**路径**：`<程序目录>/ias_settings.ini`

**格式**：Qt INI 格式

**结构**：以 Excel 文件名（含扩展名）为分组，每个文件对应一组参数：

```ini
[my_data.xlsx]
VPipeNum=3
StandardPressure=95.5
endTempMax=180
lineEdit_timeInterval=10
holdTmpPressureMin=80
holdTmpPressureMax=120
reduceTmpPressureMin=70
reduceTmpPressureMax=110
thermocoupleCount=2
tc_1=1
tc_2=5
risenTmpCount=1
risen_1_startTemp=20
risen_1_endTemp=180
risen_1_minRate=1.5
risen_1_maxRate=3.0
holdTmpCount=1
hold_1_startTemp=175
hold_1_endTemp=185
hold_1_minTime=60
hold_1_maxTime=120
reduceTmpCount=1
reduce_1_startTemp=180
reduce_1_endTemp=20
reduce_1_minRate=1.0
reduce_1_maxRate=2.5
```

**读写方**：`MainWidget::on_btnSave_clicked` / `loadSavedData` / `on_btnClear_clicked`

---

## 18. 数据流与业务流程

### 甲方工作流

```
程序启动
  │
  ├─ main.cpp: 创建 QApplication，加载全局 QSS
  │
  └─ LoginWidget::show()
       │
       ├─ 自动 tryConnectDb() 读取 db_config.ini
       │
       └─ 甲方登录（radioPartyA + 用户名/密码）
            │
            └─ authenticatePartyA() 查询 party_a 表
                 │
                 └─ EnterWidget::show()
                      │
                      └─ 点击"导入 Excel"选择 .xlsx 文件
                           │
                           └─ MainWidget 构造
                                │
                                ├─ LoadingWidget 显示进度
                                │
                                ├─ CalXLSX 打开并分析 Excel
                                │    ├─ removeUnnecessaryRows() 定位表头行
                                │    ├─ getTimeInterval() 解析时间间隔
                                │    └─ getAllTableData() 读取全部数据
                                │
                                ├─ populateDataTable() 填充表格
                                │
                                ├─ loadSavedData() 恢复历史参数
                                │
                                └─ [主界面操作]
                                     ├─ 添加热电偶通道 → listListData() 识别保温段
                                     ├─ 输入工艺段参数 → 自动与 Excel 数据比较
                                     ├─ 显示图表 → buildTemp/Pressure/CombinedChart()
                                     ├─ 保存参数 → ias_settings.ini
                                     └─ 查看报表 → ReportManagerWidget
                                          ├─ 刷新/筛选报表列表
                                          ├─ 查看详情（含图片预览）
                                          ├─ 审核通过 → UPDATE status='approved'
                                          └─ 审核驳回 → UPDATE status='rejected', comment
```

### 乙方工作流

```
LoginWidget::show()
  │
  └─ 乙方登录（radioPartyB + 用户名/密码）
       │
       └─ authenticatePartyB() 查询 party_b 表
            │
            └─ ReportWidget::show()（setupPartyBMode 启用提交按钮）
                 │
                 ├─ 填写文档信息（文件名、人员）
                 │
                 ├─ 填写六个板块内容
                 │   └─ 第4、5板块可插入图片
                 │
                 ├─ "生成报表" → DocxWriter::write() → 本地 .docx 文件
                 │
                 └─ "提交报表" → INSERT INTO reports 表
```

---

## 19. 已知问题与注意事项

### 1. 密码明文存储

`party_a` 和 `party_b` 表的密码字段以**明文**存储，SQL 查询也用明文比较。生产环境应使用 SHA-256 + Salt 或 bcrypt 进行哈希存储。

### 2. 数据库名大小写

`DatabaseManager::connect` 默认参数使用 `"intelligentsystem"`（全小写），而 `LoginWidget::tryConnectDb` 传入 `"IntelligentSystem"`（首字母大写），`setup_database.sql` 创建的也是 `IntelligentSystem`。在 **Linux MySQL** 上（`lower_case_table_names=0`）可能导致连接失败，请确保统一。

### 3. `calTmpRate` 方法存根

`CalXLSX::calTmpRate(double, double)` 当前**恒返回 0**，两个参数未被使用。升/降温速率的实际计算是在 `getRisenStartTmp`、`getRisenEndTmp`、`getReduceStartTmp`、`getReduceEndTmp` 中手动完成的。

### 4. 方法名拼写错误

`CalXLSX` 中以下方法名存在拼写错误（`Preesure` 而非 `Pressure`），已在源码中固化，修改需同步更新 `.h` 和 `.cpp` 及所有调用点：

```cpp
double getReduceTmpMinPreesure(int VNum);  // 应为 Pressure
double getReduceTmpMaxPreesure(int VNum);  // 应为 Pressure
```

### 5. OpenXLSX Debug 库

项目链接的是 `OpenXLSXd.lib`（Debug 版），Release 构建需要对应的 `OpenXLSX.lib`。

### 6. 时间格式硬编码

Excel 时间格式硬编码为 `"dd.MM.yyyy HH:mm:ss"`（如 `"15.03.2024 08:30:00"`）。不同数据采集系统的时间格式可能不同，需确认 Excel 文件格式匹配。

### 7. `std::cout` 在 `selectTemp()` 中的使用

`CalXLSX::selectTemp()` 使用了 `std::cout` 而非 `qDebug()`，在 Windows 控制台不可见情况下无输出效果。

### 8. 进度反馈需配合 `processEvents`

`MainWidget` 使用宏 `LOADING_PROGRESS(pct, msg)` 更新加载窗口，并调用 `QApplication::processEvents()` 保持界面响应。这是同步长操作中常用的"伪异步"技巧，但可能导致在处理事件期间触发意外的用户操作（如关闭窗口）。

### 9. 保温段识别算法的前提假设

`listListData()` 识别保温段的条件：
- 连续 **15 行**温差 ≤ **0.3°C** → 认为进入保温段
- 保温结束条件：经过 ≥ **150 行** 且温差 ≥ **3°C**

这些阈值为硬编码值，实际数据的采样率、工艺波动可能需要调整。

---

*文档生成日期：2026-03-26*
