#include "pvfsim_configandexe_dlg.h"
#include "ui_pvfsim_configandexe_dlg.h"
#include <QFile>
#include <QDir>
#include <QFileInfo>
#include <QJsonDocument>
#include <QDateTime>
#include<QMessageBox>
#include<QtMath>

void pvfsim_configandexe_dlg::ensurePowerDataTable()
{
    if (!m_dbManager || !m_dbManager->isConnected()) {
        return;
    }
    QString createSql = R"(
        CREATE TABLE IF NOT EXISTS power_data (
            data_id VARCHAR(50) PRIMARY KEY,
            run_id VARCHAR(50) NOT NULL,
            timestamp DATETIME NOT NULL,
            theoretical_power FLOAT,
            actual_power FLOAT,
            predicted_power FLOAT,
            created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
            FOREIGN KEY (run_id) REFERENCES simulation_runs(run_id)
        )
    )";
    m_dbManager->setQuery();
    if (!m_dbManager->m_query.exec(createSql)) {
        appendErrorLog("创建功率数据表失败: " + m_dbManager->m_query.lastError().text());
    } else {
        appendDebugLog("功率数据表检查完成");
    }
}

void pvfsim_configandexe_dlg::refreshPowerChartFromDatabase()
{
    if (!m_dbManager || !m_dbManager->isConnected()) {
        return;
    }
   // clearCharts();
    QString sql = QString(R"(
        SELECT timestamp, theoretical_power, actual_power, predicted_power
        FROM power_data
        WHERE run_id = '%1'
        ORDER BY timestamp DESC
        LIMIT 100
    )").arg(m_currentRunId);
    m_dbManager->setQuery();
    if (m_dbManager->m_query.exec(sql)) {
        QVector<QPointF> theoreticalPoints, actualPoints, predictedPoints;
        while (m_dbManager->m_query.next()) {
            QDateTime timestamp = m_dbManager->m_query.value("timestamp").toDateTime();
            double theoretical = m_dbManager->m_query.value("theoretical_power").toDouble();
            double actual = m_dbManager->m_query.value("actual_power").toDouble();
            double predicted = m_dbManager->m_query.value("predicted_power").toDouble();
            theoreticalPoints.prepend(QPointF(timestamp.toMSecsSinceEpoch(), theoretical));
            actualPoints.prepend(QPointF(timestamp.toMSecsSinceEpoch(), actual));
            predictedPoints.prepend(QPointF(timestamp.toMSecsSinceEpoch(), predicted));
        }
        m_theoreticalPowerSeries->replace(theoreticalPoints);
        m_actualPowerSeries->replace(actualPoints);
        m_predictedPowerSeries->replace(predictedPoints);
        if (!theoreticalPoints.isEmpty()) {
            m_timeAxis->setRange(QDateTime::fromMSecsSinceEpoch(theoreticalPoints.first().x()), QDateTime::fromMSecsSinceEpoch(theoreticalPoints.last().x()));
            double maxPower = 0;
            for (const auto& point : theoreticalPoints) { maxPower = qMax(maxPower, point.y()); }
            for (const auto& point : actualPoints) { maxPower = qMax(maxPower, point.y()); }
            m_powerAxis->setRange(0, maxPower * 1.1);
        }
    } else {
        appendErrorLog("刷新功率图表失败: " + m_dbManager->m_query.lastError().text());
    }
}

void pvfsim_configandexe_dlg::saveConfigToFile(const QString& filePath)
{
    QJsonObject config;
    config["templateId"] = m_currentTemplateId;
    config["stationId"] = m_currentStationId;
    config["startTime"] = ui->dateTimeStart->dateTime().toString(Qt::ISODate);
    config["endTime"] = ui->dateTimeEnd->dateTime().toString(Qt::ISODate);
    config["timeStep"] = ui->spinTimeStep->value();
    config["speedFactor"] = ui->spinSpeedFactor->value();
    config["allParams"] = collectCurrentParams();
    QDir().mkpath(QFileInfo(filePath).absolutePath());
    QFile file(filePath);
    if (file.open(QIODevice::WriteOnly)) {
        QJsonDocument doc(config);
        file.write(doc.toJson(QJsonDocument::Indented));
        file.close();
    }
}

void pvfsim_configandexe_dlg::loadConfigFromFile(const QString& filePath)
{
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly)) {
        appendErrorLog(QString("无法打开配置文件: %1").arg(filePath));
        return;
    }
    QJsonDocument doc = QJsonDocument::fromJson(file.readAll());
    file.close();
    if (!doc.isObject()) {
        appendErrorLog("配置文件格式错误");
        return;
    }
    QJsonObject config = doc.object();
    QString templateId = config["templateId"].toString();
    int index = ui->comboScenario->findData(templateId);
    if (index >= 0) { ui->comboScenario->setCurrentIndex(index); }
    ui->dateTimeStart->setDateTime(QDateTime::fromString(config["startTime"].toString(), Qt::ISODate));
    ui->dateTimeEnd->setDateTime(QDateTime::fromString(config["endTime"].toString(), Qt::ISODate));
    ui->spinTimeStep->setValue(config["timeStep"].toInt());
    ui->spinSpeedFactor->setValue(config["speedFactor"].toInt());
    QJsonObject params = config["allParams"].toObject();
    applyParamsToWidgets(params);
}

QString pvfsim_configandexe_dlg::getDefaultConfigPath()
{
    QString appPath = QDir::currentPath();
    return QDir::toNativeSeparators(appPath + "/config/pvfsim_configandexe_dlg.config");
}

void pvfsim_configandexe_dlg::writePowerToDatabase(const QDateTime& timestamp, double currentPower)
{
    if (!m_dbManager || !m_dbManager->isConnected()) {
        return;
    }
    QString dataId = QString("PWR_%1_%2").arg(m_currentRunId).arg(timestamp.toString("yyyyMMddHHmmss"));
    int hour = timestamp.time().hour();
    double theoreticalPower = 0.0;
    double predictedPower = 0.0;
    if (hour >= 6 && hour <= 18) {
        double solarFactor = qSin((hour - 6) / 12.0 * 3.14159);
        theoreticalPower = 50.0 + 30.0 * solarFactor;
        predictedPower = theoreticalPower * 0.95;
    }
    QString sql = QString(R"(
        INSERT INTO power_data
        (data_id, run_id, timestamp, theoretical_power, actual_power, predicted_power)
        VALUES ('%1', '%2', '%3', %4, %5, %6)
    )").arg(dataId)
      .arg(m_currentRunId)
      .arg(timestamp.toString("yyyy-MM-dd HH:mm:ss"))
      .arg(theoreticalPower)
      .arg(currentPower)
      .arg(predictedPower);
    m_dbManager->setQuery();
    if (!m_dbManager->m_query.exec(sql)) {
        appendErrorLog("写入功率数据失败: " + m_dbManager->m_query.lastError().text());
    }
}

void pvfsim_configandexe_dlg::refreshEventTableFromDatabase()
{
    displayEventImpactTable(m_currentRunId);
}
void  pvfsim_configandexe_dlg::displayEventImpactTable(const QString& runId)
{


    // 1. 查询事件影响数据
  /*  QString querySql = QString(
        "SELECT "
        "    el.log_id, "
        "    el.actual_trigger_time, "
        "    ei.event_name, "
        "    et.type_name, "
        "    et.category, "
        "    el.pre_event_power, "
        "    el.post_event_power, "
        "    el.power_impact, "
        "    el.energy_loss, "
        "    el.impact_metrics, "
        "    ei.status, "
        "    el.error_message "
        "FROM event_logs el "
        "LEFT JOIN event_instances ei ON el.instance_id = ei.instance_id "
        "LEFT JOIN event_types et ON ei.type_id = et.type_id "
        "LEFT JOIN simulation_runs sr ON ei.run_id = sr.run_id "
        "WHERE ei.run_id = '%1' "
        "ORDER BY el.actual_trigger_time DESC, el.log_time DESC"
    ).arg(runId);

    // 2. 创建表格模型
    QSqlQueryModel *model = new QSqlQueryModel();
    model->setQuery(querySql);

    // 4. 设置表头显示名称
    model->setHeaderData(0, Qt::Horizontal, tr("日志ID"));
    model->setHeaderData(1, Qt::Horizontal, tr("触发时间"));
    model->setHeaderData(2, Qt::Horizontal, tr("事件名称"));
    model->setHeaderData(3, Qt::Horizontal, tr("事件类型"));
    model->setHeaderData(4, Qt::Horizontal, tr("事件分类"));
    model->setHeaderData(5, Qt::Horizontal, tr("事件前功率(MW)"));
    model->setHeaderData(6, Qt::Horizontal, tr("事件后功率(MW)"));
    model->setHeaderData(7, Qt::Horizontal, tr("功率影响(MW)"));
    model->setHeaderData(8, Qt::Horizontal, tr("电量损失(kWh)"));
    model->setHeaderData(9, Qt::Horizontal, tr("其他指标"));
    model->setHeaderData(10, Qt::Horizontal, tr("状态"));
    model->setHeaderData(11, Qt::Horizontal, tr("错误信息"));

    // 5. 创建表格视图
    QTableView *tableView = new QTableView();
    tableView->setModel(model);

    // 设置表格属性
    tableView->setAlternatingRowColors(true);
    tableView->setSelectionBehavior(QAbstractItemView::SelectRows);
    tableView->setSortingEnabled(true);

    // 调整列宽
    tableView->horizontalHeader()->setStretchLastSection(true);
    tableView->resizeColumnsToContents();

    // 6. 添加到QTabWidget
    QString tabName = QString("事件影响分析 - 运行%1").arg(runId);
    int tabIndex = ui->tabResults->addTab(tableView, tabName);
    ui->tabResults->setCurrentIndex(tabIndex);*/
}

void pvfsim_configandexe_dlg::onSaveSimulationRecordClicked()
{
    if (m_currentRunId.isEmpty()) {
        QMessageBox::information(this, "提示", "请先完成一次仿真运行");
        return;
    }
    if (m_isSimulationRunning) {
        QMessageBox::information(this, "提示", "请先停止仿真运行");
        return;
    }
    QString recordId = QString("REC_%1_%2").arg(m_currentRunId)
                     .arg(QDateTime::currentDateTime().toString("yyyyMMddHHmmss"));
    if (saveSimulationRecord(recordId)) {
        appendInfoLog(QString("仿真记录已保存: %1").arg(recordId));
        QMessageBox::information(this, "成功", "仿真记录保存成功！");
    } else {
        appendErrorLog("保存仿真记录失败");
        QMessageBox::critical(this, "错误", "保存仿真记录失败");
    }
}

bool pvfsim_configandexe_dlg::saveSimulationRecord(const QString& recordId)
{
    if (!m_dbManager || !m_dbManager->isConnected()) {
        return false;
    }
    QString createTableSql = R"(
        CREATE TABLE IF NOT EXISTS simulation_records (
            record_id VARCHAR(50) PRIMARY KEY,
            run_id VARCHAR(50) NOT NULL,
            record_name VARCHAR(200),
            template_id VARCHAR(50),
            scenario_params JSON,
            saved_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
            notes TEXT,
            FOREIGN KEY (run_id) REFERENCES simulation_runs(run_id)
        )
    )";
    m_dbManager->setQuery();
    if (!m_dbManager->m_query.exec(createTableSql)) {
        appendErrorLog("创建记录表失败: " + m_dbManager->m_query.lastError().text());
        return false;
    }
    QString sql = QString(R"(
        INSERT INTO simulation_records
        (record_id, run_id, record_name, template_id, scenario_params, notes)
        VALUES ('%1', '%2', '%3', '%4', '%5', '%6')
    )").arg(recordId)
      .arg(m_currentRunId)
      .arg(QString("仿真记录_%1").arg(QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm")))
      .arg(m_currentTemplateId)
      .arg(QString(QJsonDocument(m_currentRun.scenarioParams).toJson()).replace("'", "''"))
      .arg("用户保存的仿真配置");
    m_dbManager->setQuery();
    bool success = m_dbManager->m_query.exec(sql);
    if (!success) {
        appendErrorLog("保存仿真记录SQL失败: " + m_dbManager->m_query.lastError().text());
    }
    return success;
}

