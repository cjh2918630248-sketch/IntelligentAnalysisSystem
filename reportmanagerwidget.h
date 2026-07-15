#ifndef REPORTMANAGERWIDGET_H
#define REPORTMANAGERWIDGET_H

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

class ReportManagerWidget : public QWidget
{
    Q_OBJECT
public:
    explicit ReportManagerWidget(QWidget* parent = nullptr);
    ~ReportManagerWidget() override = default;

private slots:
    void refreshTable();
    void onApprove();
    void onReject();
    void onViewDetail();
    void onDelete();

private:
    void setupUI();
    int  selectedReportId() const;    // 返回当前选中行的 report id，-1 表示未选
    void showDetailDialog(int reportId);
    void updateStatus(int reportId, const QString& status, const QString& comment = "");

    QTableWidget* table       = nullptr;
    QComboBox*    filterCombo = nullptr;
    QPushButton*  btnRefresh  = nullptr;
    QPushButton*  btnApprove  = nullptr;
    QPushButton*  btnReject   = nullptr;
    QPushButton*  btnView     = nullptr;
    QPushButton*  btnDelete   = nullptr;
    QLabel*       labelCount  = nullptr;
};

#endif // REPORTMANAGERWIDGET_H
