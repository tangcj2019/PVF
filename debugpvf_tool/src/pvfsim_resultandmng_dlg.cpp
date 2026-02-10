#include "./include/pvfsim_resultandmng_dlg.h"
#include "ui_pvfsim_resultandmng_dlg.h"
#include<QTextStream>
#include<QProgressDialog>
#include <QtMath>
#include<QThread>

pvfsim_resultandmng_dlg::pvfsim_resultandmng_dlg(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::pvfsim_resultandmng_dlg)
{
    ui->setupUi(this);
    setupUI();
    setupCharts();
    setupConnections();
    setupTaskTable();
    loadSampleData();
}

pvfsim_resultandmng_dlg::~pvfsim_resultandmng_dlg()
{
    delete ui;
}

void pvfsim_resultandmng_dlg::setupUI()
{
    // Set window title and size
    setWindowTitle("PV Power Prediction Results View and Management");
    resize(1400, 900);

    // Initialize combo box options
    ui->errorLayerComboBox->addItems({"All Error Layers", "Physical Model Error", "LSTM Model Error", "Fitting Correction Error"});
    ui->analysisModelComboBox->addItems({"Standard Analysis Model", "Advanced Analysis Model", "Deep Learning Analysis", "Statistical Regression Analysis"});

    // Set time controls
    QDateTime currentTime = QDateTime::currentDateTime();
    ui->startTimeEdit->setDateTime(currentTime.addDays(-7));
    ui->endTimeEdit->setDateTime(currentTime);

    // Set button styles
    QString buttonStyle = "QPushButton { padding: 10px; font-size: 12px; min-width: 100px; }";
    ui->openFileButton->setStyleSheet(buttonStyle);
    ui->parseFileButton->setStyleSheet(buttonStyle);
    ui->startAnalysisButton->setStyleSheet(buttonStyle);
    ui->exportReportButton->setStyleSheet(buttonStyle);

    // Set file path input as read-only
    ui->filePathEdit->setReadOnly(true);

    // Set table styles
    ui->taskTableWidget->setAlternatingRowColors(true);
    ui->taskTableWidget->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->taskTableWidget->setSelectionMode(QAbstractItemView::SingleSelection);
}

void pvfsim_resultandmng_dlg::setupCharts()
{
    // Power curve chart
    powerChart = new QChart();
    powerSeries = new QLineSeries();
    powerSeries->setName("Predicted Power");
    powerSeries->setColor(Qt::blue);

    actualPowerSeries = new QLineSeries();
    actualPowerSeries->setName("Actual Power");
    actualPowerSeries->setColor(Qt::red);

    // Add sample data
    for (int i = 0; i < 24; ++i) {
        double predicted = qSin(i * 0.3) * 100 + 200 + (qrand() % 20 - 10);
        double actual = qSin(i * 0.3) * 100 + 200 + (qrand() % 30 - 15);
        powerSeries->append(i, predicted);
        actualPowerSeries->append(i, actual);
    }

    powerChart->addSeries(powerSeries);
    powerChart->addSeries(actualPowerSeries);
    powerChart->setTitle("Power Prediction Curve Comparison");
    powerChart->createDefaultAxes();
    powerChart->axisX()->setTitleText("Time (Hours)");
    powerChart->axisY()->setTitleText("Power (kW)");
    powerChart->legend()->setVisible(true);
    powerChart->legend()->setAlignment(Qt::AlignBottom);

    powerChartView = new QChartView(powerChart);
    powerChartView->setRenderHint(QPainter::Antialiasing);
    ui->powerChartLayout->addWidget(powerChartView);

    // Error analysis chart
    errorChart = new QChart();
    errorSeries = new QLineSeries();
    errorSeries->setName("Prediction Error");
    errorSeries->setColor(Qt::darkRed);

    // Add sample data
    for (int i = 0; i < 24; ++i) {
        double error = (qrand() % 40 - 20) * 0.1;
        errorSeries->append(i, error);
    }

    errorChart->addSeries(errorSeries);
    errorChart->setTitle("Prediction Error Analysis");
    errorChart->createDefaultAxes();
    errorChart->axisX()->setTitleText("Time (Hours)");
    errorChart->axisY()->setTitleText("Error (%)");
    errorChart->legend()->setVisible(true);
    errorChart->legend()->setAlignment(Qt::AlignBottom);

    errorChartView = new QChartView(errorChart);
    errorChartView->setRenderHint(QPainter::Antialiasing);
    ui->errorChartLayout->addWidget(errorChartView);
}

void pvfsim_resultandmng_dlg::setupConnections()
{
    connect(ui->openFileButton, &QPushButton::clicked,
            this, &pvfsim_resultandmng_dlg::onOpenFileButtonClicked);
    connect(ui->parseFileButton, &QPushButton::clicked,
            this, &pvfsim_resultandmng_dlg::onParseFileButtonClicked);
    connect(ui->startAnalysisButton, &QPushButton::clicked,
            this, &pvfsim_resultandmng_dlg::onStartAnalysisButtonClicked);
    connect(ui->exportReportButton, &QPushButton::clicked,
            this, &pvfsim_resultandmng_dlg::onExportReportButtonClicked);
    connect(ui->errorLayerComboBox, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &pvfsim_resultandmng_dlg::onErrorLayerComboBoxChanged);
    connect(ui->analysisModelComboBox, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &pvfsim_resultandmng_dlg::onAnalysisModelComboBoxChanged);
    connect(ui->taskTableWidget, &QTableWidget::itemClicked,
            this, &pvfsim_resultandmng_dlg::onTaskTableItemClicked);
    connect(ui->startTimeEdit, &QDateTimeEdit::dateTimeChanged,
            this, &pvfsim_resultandmng_dlg::onStartTimeChanged);
    connect(ui->endTimeEdit, &QDateTimeEdit::dateTimeChanged,
            this, &pvfsim_resultandmng_dlg::onEndTimeChanged);
}

void pvfsim_resultandmng_dlg::setupTaskTable()
{
    // Set table column count and headers
    QStringList headers;
    headers << "Task ID" << "Task Name" << "Simulation Time" << "Site" << "RMSE" << "MAE" << "Status" << "File Path";
    ui->taskTableWidget->setColumnCount(headers.size());
    ui->taskTableWidget->setHorizontalHeaderLabels(headers);

    // Set column widths
    ui->taskTableWidget->horizontalHeader()->setSectionResizeMode(QHeaderView::Interactive);
    ui->taskTableWidget->setColumnWidth(0, 80);   // Task ID
    ui->taskTableWidget->setColumnWidth(1, 150);  // Task Name
    ui->taskTableWidget->setColumnWidth(2, 150);  // Simulation Time
    ui->taskTableWidget->setColumnWidth(3, 100);  // Site
    ui->taskTableWidget->setColumnWidth(4, 80);   // RMSE
    ui->taskTableWidget->setColumnWidth(5, 80);   // MAE
    ui->taskTableWidget->setColumnWidth(6, 80);   // Status
    ui->taskTableWidget->setColumnWidth(7, 200);  // File Path
}

void pvfsim_resultandmng_dlg::loadSampleData()
{
    // Add sample task data
    taskData.clear();

    QStringList task1;
    task1 << "T001" << "Sunny Day Prediction Simulation" << "2024-01-15 09:00:00" << "Site A" << "3.45" << "2.78" << "Completed" << "/data/sim001.csv";
    taskData.append(task1);

    QStringList task2;
    task2 << "T002" << "Cloudy Day Prediction Simulation" << "2024-01-15 14:30:00" << "Site B" << "4.12" << "3.25" << "Completed" << "/data/sim002.csv";
    taskData.append(task2);

    QStringList task3;
    task3 << "T003" << "Rainy Day Prediction Simulation" << "2024-01-16 10:15:00" << "Site C" << "5.67" << "4.32" << "Completed" << "/data/sim003.csv";
    taskData.append(task3);

    QStringList task4;
    task4 << "T004" << "Seasonal Prediction Simulation" << "2024-01-17 08:45:00" << "Site A" << "2.89" << "2.15" << "Completed" << "/data/sim004.csv";
    taskData.append(task4);

    // Update table
    ui->taskTableWidget->setRowCount(taskData.size());
    for (int row = 0; row < taskData.size(); ++row) {
        const QStringList &task = taskData[row];
        for (int col = 0; col < task.size(); ++col) {
            QTableWidgetItem *item = new QTableWidgetItem(task[col]);
            ui->taskTableWidget->setItem(row, col, item);
        }
    }
}

void pvfsim_resultandmng_dlg::onOpenFileButtonClicked()
{
    QString fileName = QFileDialog::getOpenFileName(this,
        "Select Simulation Result File",
        "",
        "Data Files (*.csv *.txt *.dat);;All Files (*.*)");

    if (!fileName.isEmpty()) {
        ui->filePathEdit->setText(fileName);

        // Preview file content
        QFile file(fileName);
        if (file.open(QIODevice::ReadOnly | QIODevice::Text)) {
            QTextStream in(&file);
            QString content = in.read(1000); // Only read first 1000 characters for preview
            ui->filePreviewTextEdit->setPlainText(content);
            file.close();
        }
    }
}

void pvfsim_resultandmng_dlg::onParseFileButtonClicked()
{
    QString filePath = ui->filePathEdit->text();
    if (filePath.isEmpty()) {
        QMessageBox::warning(this, "Warning", "Please select a data file first");
        return;
    }

    if (!QFile::exists(filePath)) {
        QMessageBox::critical(this, "Error", "File does not exist: " + filePath);
        return;
    }

    // Simulate file parsing process
    ui->filePreviewTextEdit->append("\n=== Starting File Parsing ===");

    // Update metric displays
    ui->rmseValueLabel->setText("3.45");
    ui->maeValueLabel->setText("2.78");
    ui->mbeValueLabel->setText("0.12");
    ui->r2ValueLabel->setText("0.956");

    QMessageBox::information(this, "Success", "File parsing completed");
}

void pvfsim_resultandmng_dlg::onStartAnalysisButtonClicked()
{
    QString filePath = ui->filePathEdit->text();
    if (filePath.isEmpty()) {
        QMessageBox::warning(this, "Warning", "Please select a data file first");
        return;
    }

    QString errorLayer = ui->errorLayerComboBox->currentText();
    QString analysisModel = ui->analysisModelComboBox->currentText();
    QDateTime startTime = ui->startTimeEdit->dateTime();
    QDateTime endTime = ui->endTimeEdit->dateTime();

    // Display analysis information
    QString analysisInfo = QString("Starting Attribution Analysis:\n"
                                  "File: %1\n"
                                  "Error Layer: %2\n"
                                  "Analysis Model: %3\n"
                                  "Time Range: %4 - %5")
                          .arg(filePath)
                          .arg(errorLayer)
                          .arg(analysisModel)
                          .arg(startTime.toString("yyyy-MM-dd hh:mm:ss"))
                          .arg(endTime.toString("yyyy-MM-dd hh:mm:ss"));

    ui->filePreviewTextEdit->append("\n" + analysisInfo);

    // Simulate analysis process
    QProgressDialog progress("Performing Attribution Analysis...", "Cancel", 0, 100, this);
    progress.setWindowModality(Qt::WindowModal);

    for (int i = 0; i <= 100; i += 10) {
        progress.setValue(i);
        QThread::msleep(200);
        if (progress.wasCanceled())
            break;
    }
    progress.setValue(100);

    QMessageBox::information(this, "Completed", "Attribution analysis completed");
}

void pvfsim_resultandmng_dlg::onExportReportButtonClicked()
{
    QString fileName = QFileDialog::getSaveFileName(this,
        "Export Analysis Report",
        "PV Power Prediction Analysis Report.pdf",
        "PDF Files (*.pdf);;Word Documents (*.docx);;Text Files (*.txt)");

    if (!fileName.isEmpty()) {
        // Simulate report export process
        ui->filePreviewTextEdit->append(QString("\nExporting report to: %1").arg(fileName));

        // Generate report content
        QString reportContent = QString(
            "PV Power Prediction Analysis Report\n"
            "===================================\n"
            "Generation Time: %1\n"
            "Analysis Model: %2\n"
            "Error Metrics:\n"
            "  - RMSE: %3\n"
            "  - MAE: %4\n"
            "  - MBE: %5\n"
            "  - R²: %6\n"
            "Analysis Conclusion: The prediction model performs well, with errors within acceptable range.")
            .arg(QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss"))
            .arg(ui->analysisModelComboBox->currentText())
            .arg(ui->rmseValueLabel->text())
            .arg(ui->maeValueLabel->text())
            .arg(ui->mbeValueLabel->text())
            .arg(ui->r2ValueLabel->text());

        ui->filePreviewTextEdit->append(reportContent);
        QMessageBox::information(this, "Success", "Report export completed: " + fileName);
    }
}

void pvfsim_resultandmng_dlg::onErrorLayerComboBoxChanged(int index)
{
    QString errorLayer = ui->errorLayerComboBox->currentText();
    ui->filePreviewTextEdit->append(QString("Switched to error layer: %1").arg(errorLayer));
}

void pvfsim_resultandmng_dlg::onAnalysisModelComboBoxChanged(int index)
{
    QString analysisModel = ui->analysisModelComboBox->currentText();
    ui->filePreviewTextEdit->append(QString("Switched to analysis model: %1").arg(analysisModel));
}

void pvfsim_resultandmng_dlg::onTaskTableItemClicked(QTableWidgetItem *item)
{
    int row = item->row();
    if (row >= 0 && row < taskData.size()) {
        const QStringList &task = taskData[row];

        // Display selected task information
        QString taskInfo = QString("Selected Task:\n"
                                  "ID: %1\n"
                                  "Name: %2\n"
                                  "Time: %3\n"
                                  "Site: %4\n"
                                  "RMSE: %5, MAE: %6")
                          .arg(task[0])
                          .arg(task[1])
                          .arg(task[2])
                          .arg(task[3])
                          .arg(task[4])
                          .arg(task[5]);

        ui->filePreviewTextEdit->setPlainText(taskInfo);

        // Update file path
        ui->filePathEdit->setText(task[7]);

        // Update metric displays
        ui->rmseValueLabel->setText(task[4]);
        ui->maeValueLabel->setText(task[5]);
    }
}

void pvfsim_resultandmng_dlg::onStartTimeChanged(const QDateTime &datetime)
{
    QDateTime endTime = ui->endTimeEdit->dateTime();
    if (datetime > endTime) {
        ui->endTimeEdit->setDateTime(datetime.addDays(1));
    }
}

void pvfsim_resultandmng_dlg::onEndTimeChanged(const QDateTime &datetime)
{
    QDateTime startTime = ui->startTimeEdit->dateTime();
    if (datetime < startTime) {
        ui->startTimeEdit->setDateTime(datetime.addDays(-1));
    }
}
