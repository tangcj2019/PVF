#ifndef PVFSIM_ATTRANDCOMPARE_DLG_H
#define PVFSIM_ATTRANDCOMPARE_DLG_H

#include <QDialog>
#include <QFileDialog>
#include <QMessageBox>
#include <QSplitter>
#include <QProgressDialog>
#include <QThread>
#include <QMap>
#include <QVector>

#if defined(QT_CHARTS_LIB)
#include <QtCharts/QChartView>
#include <QtCharts/QChart>
#include <QtCharts/QPieSeries>
#include <QtCharts/QPieSlice>
QT_CHARTS_USE_NAMESPACE
#endif

namespace Ui {
class pvfsim_attrandcompare_dlg;
}

class pvfsim_attrandcompare_dlg : public QDialog
{
    Q_OBJECT

public:
    explicit pvfsim_attrandcompare_dlg(QWidget *parent = nullptr);
    ~pvfsim_attrandcompare_dlg();

private slots:
    void onSelectFile1Clicked();
    void onSelectFile2Clicked();
    void onSelectFile3Clicked();
    void onAnalyzeButtonClicked();
    void onExportReportButtonClicked();
    void onClearAllButtonClicked();
    void updateAnalysisResults();

private:
    Ui::pvfsim_attrandcompare_dlg *ui;
    void setupUI();
    void setupCharts();
    void setupConnections();
    void createPieChart(int schemeIndex, QLayout *layout);
    void updateSchemeInfo(int schemeIndex, const QString &filePath);
    void generateAnalysisData(int schemeIndex);
    void updatePieChartData(int schemeIndex);
    void showNoChartsWarning();  // 添加这个声明

    // 方案数据结构
    struct SchemeData {
        QString schemeType;
        QString mainErrorSource;
        QString errorDistribution;
        QString optimizationSuggestions;
        QMap<QString, double> factorContributions;

        SchemeData() : schemeType(""), mainErrorSource(""), errorDistribution(""), optimizationSuggestions("") {}
    };

    QVector<SchemeData> schemeDataList;

#if defined(QT_CHARTS_LIB)
    // 使用 QVector 替代 QList，并初始化为固定大小
    QVector<QPieSeries*> pieSeriesList;
    QVector<QChart*> pieCharts;
#endif
};

#endif // PVFSIM_ATTRANDCOMPARE_DLG_H
