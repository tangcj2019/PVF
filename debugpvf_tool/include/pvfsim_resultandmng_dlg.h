#ifndef PVFSIM_RESULTANDMNG_DLG_H
#define PVFSIM_RESULTANDMNG_DLG_H

#include <QDialog>
#include <QChartView>
#include <QChart>
#include <QLineSeries>
#include <QValueAxis>
#include <QTableWidget>
#include <QHeaderView>
#include <QFileDialog>
#include <QMessageBox>
#include <QSplitter>

QT_CHARTS_USE_NAMESPACE

namespace Ui {
class pvfsim_resultandmng_dlg;
}

class pvfsim_resultandmng_dlg : public QDialog
{
    Q_OBJECT

public:
    explicit pvfsim_resultandmng_dlg(QWidget *parent = nullptr);
    ~pvfsim_resultandmng_dlg();

private slots:
    void onOpenFileButtonClicked();
    void onParseFileButtonClicked();
    void onStartAnalysisButtonClicked();
    void onExportReportButtonClicked();
    void onErrorLayerComboBoxChanged(int index);
    void onAnalysisModelComboBoxChanged(int index);
    void onTaskTableItemClicked(QTableWidgetItem *item);
    void onStartTimeChanged(const QDateTime &datetime);
    void onEndTimeChanged(const QDateTime &datetime);

private:
    Ui::pvfsim_resultandmng_dlg *ui;
    void setupUI();
    void setupCharts();
    void setupConnections();
    void setupTaskTable();
    void loadSampleData();
    
    // Charts
    QChart *powerChart;
    QChart *errorChart;
    QChartView *powerChartView;
    QChartView *errorChartView;
    
    // Data series
    QLineSeries *powerSeries;
    QLineSeries *actualPowerSeries;
    QLineSeries *errorSeries;
    
    // Task data
    QList<QStringList> taskData;
};

#endif // PVFSIM_RESULTANDMNG_DLG_H