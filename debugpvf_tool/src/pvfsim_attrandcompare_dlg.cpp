#include "./include/pvfsim_attrandcompare_dlg.h"
#include "ui_pvfsim_attrandcompare_dlg.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QTextEdit>
#include <QProgressDialog>
#include <QThread>
#include<QTime>

// Include chart headers only when QT_CHARTS_LIB is defined
#if defined(QT_CHARTS_LIB)
#include <QtCharts/QChartView>
#include <QtCharts/QPieSeries>
#include <QtCharts/QPieSlice>
#endif

pvfsim_attrandcompare_dlg::pvfsim_attrandcompare_dlg(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::pvfsim_attrandcompare_dlg)
{
    ui->setupUi(this);

    // 初始化随机数种子
    qsrand(QTime::currentTime().msec());

    // 初始化方案数据，固定为3个方案
    schemeDataList.resize(3);

#if defined(QT_CHARTS_LIB)
    // 初始化图表列表，固定为3个方案
    pieSeriesList.resize(3);
    pieCharts.resize(3);

    // 初始化为nullptr
    for (int i = 0; i < 3; ++i) {
        pieSeriesList[i] = nullptr;
        pieCharts[i] = nullptr;
    }
#endif

    setupUI();

#if defined(QT_CHARTS_LIB)
    setupCharts();
#else
    showNoChartsWarning();
#endif

    setupConnections();
}

pvfsim_attrandcompare_dlg::~pvfsim_attrandcompare_dlg()
{
#if defined(QT_CHARTS_LIB)
    // 安全地清理图表资源
    for (int i = 0; i < pieCharts.size(); ++i) {
        if (pieCharts[i]) {
            // 先从图表中移除系列
            if (i < pieSeriesList.size() && pieSeriesList[i]) {
                pieCharts[i]->removeSeries(pieSeriesList[i]);
            }
            delete pieCharts[i];
            pieCharts[i] = nullptr;
        }
    }

    // 然后删除系列
    for (auto series : pieSeriesList) {
        if (series) {
            delete series;
        }
    }

    pieSeriesList.clear();
    pieCharts.clear();
#endif
    delete ui;
}

void pvfsim_attrandcompare_dlg::setupUI()
{
    // Set window title and size
    setWindowTitle("PV Power Prediction Attribution Analysis and Comparison");
    resize(1600, 1200);

    // Set button styles
    QString buttonStyle = "QPushButton { padding: 8px; font-size: 12px; min-width: 80px; }";
    ui->selectFile1Button->setStyleSheet(buttonStyle);
    ui->selectFile2Button->setStyleSheet(buttonStyle);
    ui->selectFile3Button->setStyleSheet(buttonStyle);
    ui->analyzeButton->setStyleSheet(buttonStyle);
    ui->exportReportButton->setStyleSheet(buttonStyle);
    ui->clearAllButton->setStyleSheet(buttonStyle);

    // Set file path edit boxes to read-only
    ui->filePathEdit1->setReadOnly(true);
    ui->filePathEdit2->setReadOnly(true);
    ui->filePathEdit3->setReadOnly(true);

    // Set text edit box styles
    QString textEditStyle = "QTextEdit { background-color: #f8f9fa; border: 1px solid #dee2e6; padding: 5px; }";
    ui->schemeTypeText1->setStyleSheet(textEditStyle);
    ui->mainErrorText1->setStyleSheet(textEditStyle);
    ui->errorDistText1->setStyleSheet(textEditStyle);
    ui->optimizationText1->setStyleSheet(textEditStyle);

    ui->schemeTypeText2->setStyleSheet(textEditStyle);
    ui->mainErrorText2->setStyleSheet(textEditStyle);
    ui->errorDistText2->setStyleSheet(textEditStyle);
    ui->optimizationText2->setStyleSheet(textEditStyle);

    ui->schemeTypeText3->setStyleSheet(textEditStyle);
    ui->mainErrorText3->setStyleSheet(textEditStyle);
    ui->errorDistText3->setStyleSheet(textEditStyle);
    ui->optimizationText3->setStyleSheet(textEditStyle);
}

#if defined(QT_CHARTS_LIB)
void pvfsim_attrandcompare_dlg::setupCharts()
{
    // Create pie charts for three schemes
    createPieChart(0, ui->pieChartLayout1);
    createPieChart(1, ui->pieChartLayout2);
    createPieChart(2, ui->pieChartLayout3);
}

void pvfsim_attrandcompare_dlg::createPieChart(int schemeIndex, QLayout *layout)
{
    // 安全检查
        if (schemeIndex < 0 || schemeIndex >= 3) {
            return;
        }

        // 清除现有图表
        QLayoutItem *child;
        while ((child = layout->takeAt(0)) != nullptr) {
            delete child->widget();
            delete child;
        }

        // 创建饼图系列
        QPieSeries *series = new QPieSeries();
        series->setHoleSize(0.35);

        // 添加示例数据
        QMap<QString, double> sampleData;
        if (schemeIndex == 0) {
            sampleData["Cloud Impact"] = 35.0;
            sampleData["Temperature Deviation"] = 25.0;
            sampleData["Model Error"] = 20.0;
            sampleData["Data Quality"] = 15.0;
            sampleData["Other Factors"] = 5.0;
        } else if (schemeIndex == 1) {
            sampleData["Cloud Impact"] = 40.0;
            sampleData["Temperature Deviation"] = 20.0;
            sampleData["Model Error"] = 25.0;
            sampleData["Data Quality"] = 10.0;
            sampleData["Other Factors"] = 5.0;
        } else {
            sampleData["Cloud Impact"] = 30.0;
            sampleData["Temperature Deviation"] = 30.0;
            sampleData["Model Error"] = 15.0;
            sampleData["Data Quality"] = 20.0;
            sampleData["Other Factors"] = 5.0;
        }

        // 添加数据到饼图
        static QList<QColor> colors = {
            QColor("#FF6B6B"), QColor("#4ECDC4"), QColor("#45B7D1"),
            QColor("#96CEB4"), QColor("#FFEAA7")
        };

        int colorIndex = 0;
        for (auto it = sampleData.begin(); it != sampleData.end(); ++it) {
            QPieSlice *slice = series->append(it.key(), it.value());
            slice->setLabelVisible(true);
            slice->setLabel(QString("%1: %2%").arg(it.key()).arg(it.value()));
            slice->setColor(colors[colorIndex % colors.size()]);
            colorIndex++;
        }

        // 创建图表
        QChart *chart = new QChart();
        chart->addSeries(series);
        chart->setTitle(QString("Scheme %1 Error Attribution Analysis").arg(schemeIndex + 1));
        chart->setAnimationOptions(QChart::SeriesAnimations);
        chart->legend()->setVisible(true);
        chart->legend()->setAlignment(Qt::AlignBottom);

        // 创建图表视图
        QChartView *chartView = new QChartView(chart);
        chartView->setRenderHint(QPainter::Antialiasing);
        chartView->setMinimumSize(300, 250);

        layout->addWidget(chartView);

        // 保存引用 - 现在使用固定大小的QVector，索引是安全的
        pieSeriesList[schemeIndex] = series;
        pieCharts[schemeIndex] = chart;
}

void pvfsim_attrandcompare_dlg::updatePieChartData(int schemeIndex)
{
    if (schemeIndex < 0 || schemeIndex >= pieSeriesList.size() || !pieSeriesList[schemeIndex]) {
        return;
    }

    QPieSeries *series = pieSeriesList[schemeIndex];
    series->clear();

    const SchemeData &data = schemeDataList[schemeIndex];

    // Add factor contribution data
    static QList<QColor> colors = {
        QColor("#FF6B6B"), QColor("#4ECDC4"), QColor("#45B7D1"),
        QColor("#96CEB4"), QColor("#FFEAA7")
    };

    int colorIndex = 0;
    for (auto it = data.factorContributions.begin(); it != data.factorContributions.end(); ++it) {
        QPieSlice *slice = series->append(it.key(), it.value());
        slice->setLabelVisible(true);
        slice->setLabel(QString("%1\n%2%").arg(it.key()).arg(QString::number(it.value(), 'f', 1)));
        slice->setColor(colors[colorIndex % colors.size()]);
        colorIndex++;
    }
}
#else
void pvfsim_attrandcompare_dlg::showNoChartsWarning()
{
    // Show warning message when charts module is not available
    QString warningText = "Qt Charts module is not enabled\n\n"
                         "Please add to .pro file:\n"
                         "QT += charts\n\n"
                         "Or install Qt Charts module";

    QLabel *warningLabel1 = new QLabel(warningText);
    warningLabel1->setAlignment(Qt::AlignCenter);
    ui->pieChartLayout1->addWidget(warningLabel1);

    QLabel *warningLabel2 = new QLabel(warningText);
    warningLabel2->setAlignment(Qt::AlignCenter);
    ui->pieChartLayout2->addWidget(warningLabel2);

    QLabel *warningLabel3 = new QLabel(warningText);
    warningLabel3->setAlignment(Qt::AlignCenter);
    ui->pieChartLayout3->addWidget(warningLabel3);
}

void pvfsim_attrandcompare_dlg::setupCharts()
{
    // Empty implementation, do nothing when charts module is not available
}

void pvfsim_attrandcompare_dlg::createPieChart(int schemeIndex, QLayout *layout)
{
    // Empty implementation
}

void pvfsim_attrandcompare_dlg::updatePieChartData(int schemeIndex)
{
    // Empty implementation
}
#endif

void pvfsim_attrandcompare_dlg::setupConnections()
{
    connect(ui->selectFile1Button, &QPushButton::clicked,
            this, &pvfsim_attrandcompare_dlg::onSelectFile1Clicked);
    connect(ui->selectFile2Button, &QPushButton::clicked,
            this, &pvfsim_attrandcompare_dlg::onSelectFile2Clicked);
    connect(ui->selectFile3Button, &QPushButton::clicked,
            this, &pvfsim_attrandcompare_dlg::onSelectFile3Clicked);
    connect(ui->analyzeButton, &QPushButton::clicked,
            this, &pvfsim_attrandcompare_dlg::onAnalyzeButtonClicked);
    connect(ui->exportReportButton, &QPushButton::clicked,
            this, &pvfsim_attrandcompare_dlg::onExportReportButtonClicked);
    connect(ui->clearAllButton, &QPushButton::clicked,
            this, &pvfsim_attrandcompare_dlg::onClearAllButtonClicked);
}

// The rest of function implementations remain unchanged...
void pvfsim_attrandcompare_dlg::onSelectFile1Clicked()
{
    QString fileName = QFileDialog::getOpenFileName(this,
        "Select Scheme 1 Simulation Result File",
        "",
        "Data Files (*.csv *.txt *.dat);;All Files (*.*)");

    if (!fileName.isEmpty()) {
        ui->filePathEdit1->setText(fileName);
        updateSchemeInfo(0, fileName);
    }
}

void pvfsim_attrandcompare_dlg::onSelectFile2Clicked()
{
    QString fileName = QFileDialog::getOpenFileName(this,
        "Select Scheme 2 Simulation Result File",
        "",
        "Data Files (*.csv *.txt *.dat);;All Files (*.*)");

    if (!fileName.isEmpty()) {
        ui->filePathEdit2->setText(fileName);
        updateSchemeInfo(1, fileName);
    }
}

void pvfsim_attrandcompare_dlg::onSelectFile3Clicked()
{
    QString fileName = QFileDialog::getOpenFileName(this,
        "Select Scheme 3 Simulation Result File",
        "",
        "Data Files (*.csv *.txt *.dat);;All Files (*.*)");

    if (!fileName.isEmpty()) {
        ui->filePathEdit3->setText(fileName);
        updateSchemeInfo(2, fileName);
    }
}

void pvfsim_attrandcompare_dlg::updateSchemeInfo(int schemeIndex, const QString &filePath)
{
    // Generate analysis data based on file path
    generateAnalysisData(schemeIndex);

    // Update UI display
    switch (schemeIndex) {
    case 0:
        ui->schemeTypeText1->setPlainText(schemeDataList[0].schemeType);
        ui->mainErrorText1->setPlainText(schemeDataList[0].mainErrorSource);
        ui->errorDistText1->setPlainText(schemeDataList[0].errorDistribution);
        ui->optimizationText1->setPlainText(schemeDataList[0].optimizationSuggestions);
        break;
    case 1:
        ui->schemeTypeText2->setPlainText(schemeDataList[1].schemeType);
        ui->mainErrorText2->setPlainText(schemeDataList[1].mainErrorSource);
        ui->errorDistText2->setPlainText(schemeDataList[1].errorDistribution);
        ui->optimizationText2->setPlainText(schemeDataList[1].optimizationSuggestions);
        break;
    case 2:
        ui->schemeTypeText3->setPlainText(schemeDataList[2].schemeType);
        ui->mainErrorText3->setPlainText(schemeDataList[2].mainErrorSource);
        ui->errorDistText3->setPlainText(schemeDataList[2].errorDistribution);
        ui->optimizationText3->setPlainText(schemeDataList[2].optimizationSuggestions);
        break;
    }

    // Update pie chart data
    updatePieChartData(schemeIndex);
}

void pvfsim_attrandcompare_dlg::generateAnalysisData(int schemeIndex)
{
    // Simulate generating analysis data
    SchemeData &data = schemeDataList[schemeIndex];

    // Scheme types
    QStringList schemeTypes = {
        "Physical Model + LSTM Correction",
        "Deep Learning Hybrid Model",
        "Statistical Regression Optimization Model",
        "Multi-source Data Fusion Model"
    };

    // Main error sources
    QStringList errorSources = {
        "Inaccurate cloud mutation prediction",
        "Temperature sensor data deviation",
        "Insufficient model training data",
        "Delayed response to weather changes",
        "Equipment performance degradation"
    };

    // Error distribution descriptions
    QStringList errorDistributions = {
        "Mainly concentrated during midday peak hours",
        "Larger errors during morning and evening periods",
        "Relatively uniform distribution throughout the day",
        "Significantly affected by weather mutations"
    };

    // Optimization suggestions
    QStringList optimizations = {
        "Improve cloud prediction accuracy, optimize temperature compensation algorithm",
        "Expand training dataset, improve model structure",
        "Enhance data quality control, optimize feature engineering",
        "Introduce real-time correction mechanism, improve model parameters"
    };

    // Generate random data (in practice, this should be derived from file analysis)
    data.schemeType = schemeTypes[qrand() % schemeTypes.size()];
    data.mainErrorSource = errorSources[qrand() % errorSources.size()];
    data.errorDistribution = errorDistributions[qrand() % errorDistributions.size()];
    data.optimizationSuggestions = optimizations[qrand() % optimizations.size()];

    // Generate factor contribution data
    data.factorContributions.clear();
    data.factorContributions["Cloud Impact"] = 25 + (qrand() % 20);
    data.factorContributions["Temperature Deviation"] = 20 + (qrand() % 15);
    data.factorContributions["Model Error"] = 15 + (qrand() % 10);
    data.factorContributions["Data Quality"] = 10 + (qrand() % 10);
    data.factorContributions["Other Factors"] = 5 + (qrand() % 5);

    // Normalize to 100%
    double total = 0;
    for (auto value : data.factorContributions) {
        total += value;
    }
    for (auto &value : data.factorContributions) {
        value = (value / total) * 100;
    }
}

void pvfsim_attrandcompare_dlg::onAnalyzeButtonClicked()
{
    // Check if files are selected
    int selectedCount = 0;
    if (!ui->filePathEdit1->text().isEmpty()) selectedCount++;
    if (!ui->filePathEdit2->text().isEmpty()) selectedCount++;
    if (!ui->filePathEdit3->text().isEmpty()) selectedCount++;

    if (selectedCount == 0) {
        QMessageBox::warning(this, "Warning", "Please select at least one simulation result file for analysis");
        return;
    }

    // Perform analysis
    QProgressDialog progress("Performing attribution analysis...", "Cancel", 0, 100, this);
    progress.setWindowModality(Qt::WindowModal);

    for (int i = 0; i <= 100; i += 20) {
        progress.setValue(i);
        QThread::msleep(300);
        if (progress.wasCanceled()) {
            break;
        }
    }

    progress.setValue(100);

    // Update analysis results
    updateAnalysisResults();

    QMessageBox::information(this, "Completed", QString("Attribution analysis completed, analyzed %1 schemes").arg(selectedCount));
}

void pvfsim_attrandcompare_dlg::updateAnalysisResults()
{
    // More complex comparison analysis logic can be added here
    // Currently, individual scheme analysis results are updated when files are selected

    // Scheme comparison analysis can be added
    QString comparisonInfo = "Scheme comparison analysis completed\n";

    if (!ui->filePathEdit1->text().isEmpty()) {
        comparisonInfo += QString("Scheme 1: %1\n").arg(schemeDataList[0].schemeType);
    }
    if (!ui->filePathEdit2->text().isEmpty()) {
        comparisonInfo += QString("Scheme 2: %1\n").arg(schemeDataList[1].schemeType);
    }
    if (!ui->filePathEdit3->text().isEmpty()) {
        comparisonInfo += QString("Scheme 3: %1\n").arg(schemeDataList[2].schemeType);
    }

    // In practical applications, more detailed comparison analysis results can be added here
}

void pvfsim_attrandcompare_dlg::onExportReportButtonClicked()
{
    QString fileName = QFileDialog::getSaveFileName(this,
        "Export Comparison Analysis Report",
        "PV_Power_Prediction_Attribution_Comparison_Analysis_Report.pdf",
        "PDF Files (*.pdf);;Word Documents (*.docx);;HTML Files (*.html)");

    if (!fileName.isEmpty()) {
        // Simulate report generation process
        QProgressDialog progress("Generating analysis report...", "Cancel", 0, 100, this);
        progress.setWindowModality(Qt::WindowModal);

        for (int i = 0; i <= 100; i += 25) {
            progress.setValue(i);
            QThread::msleep(200);
            if (progress.wasCanceled()) {
                return;
            }
        }

        progress.setValue(100);

        // Generate report content (simplified version)
        QString reportContent = "PV Power Prediction Attribution Comparison Analysis Report\n";
        reportContent += "==============================================================\n\n";

        for (int i = 0; i < 3; i++) {
            if ((i == 0 && !ui->filePathEdit1->text().isEmpty()) ||
                (i == 1 && !ui->filePathEdit2->text().isEmpty()) ||
                (i == 2 && !ui->filePathEdit3->text().isEmpty())) {

                reportContent += QString("Scheme %1 Analysis Results:\n").arg(i + 1);
                reportContent += QString("  Scheme Type: %1\n").arg(schemeDataList[i].schemeType);
                reportContent += QString("  Main Error Source: %1\n").arg(schemeDataList[i].mainErrorSource);
                reportContent += QString("  Error Distribution: %1\n").arg(schemeDataList[i].errorDistribution);
                reportContent += QString("  Optimization Suggestions: %1\n\n").arg(schemeDataList[i].optimizationSuggestions);
            }
        }

        QMessageBox::information(this, "Success",
            QString("Analysis report exported to: %1\n\nReport Content:\n%2").arg(fileName).arg(reportContent));
    }
}

void pvfsim_attrandcompare_dlg::onClearAllButtonClicked()
{
    // Clear all file selections
    ui->filePathEdit1->clear();
    ui->filePathEdit2->clear();
    ui->filePathEdit3->clear();

    // Clear analysis results
    ui->schemeTypeText1->clear();
    ui->mainErrorText1->clear();
    ui->errorDistText1->clear();
    ui->optimizationText1->clear();

    ui->schemeTypeText2->clear();
    ui->mainErrorText2->clear();
    ui->errorDistText2->clear();
    ui->optimizationText2->clear();

    ui->schemeTypeText3->clear();
    ui->mainErrorText3->clear();
    ui->errorDistText3->clear();
    ui->optimizationText3->clear();

    // Reset pie chart data
    for (int i = 0; i < 3; i++) {
        generateAnalysisData(i);
        updatePieChartData(i);
    }

    QMessageBox::information(this, "Information", "All selections and results have been cleared");
}
