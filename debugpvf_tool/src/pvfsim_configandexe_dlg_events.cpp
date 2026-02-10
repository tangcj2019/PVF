#include "pvfsim_configandexe_dlg.h"
#include "ui_pvfsim_configandexe_dlg.h"
#include <QLabel>
#include <QSpinBox>
#include <QDoubleSpinBox>
#include <QComboBox>
#include <QCheckBox>
#include <QLineEdit>
#include <QDateTimeEdit>
#include <QTableWidgetItem>
#include <QMessageBox>
#include <QFile>
#include <QFileDialog>
#include <QDir>
#include <QJsonDocument>
#include <QTimer>
#include<quuid.h>

void pvfsim_configandexe_dlg::onEventCategoryChanged(int index)
{
    if (index <= 0) {
        m_currentEventCategoryId = "";
        populateEventSubCategoryComboBox("");
        clearDynamicEventParamWidgets();
        ui->labelEventDesc->setText("📝 事件说明：\n请从上方下拉列表选择注入的事件类型\n\n💡 事件描述将在此处显示");
        return;
    }

    QString selectedCategoryId = ui->comboEventCategory->itemData(index).toString();
    QString selectedCategoryName = ui->comboEventCategory->itemText(index);
    m_currentEventCategoryId = selectedCategoryId;
    populateEventSubCategoryComboBox(selectedCategoryId);
    clearDynamicEventParamWidgets();
    QString desc = QString("📝 事件说明：\n已选择事件大类：%1\n请继续选择事件子类和具体事件\n\n💡 事件描述将在选择具体事件后显示").arg(selectedCategoryName);
    ui->labelEventDesc->setText(desc);
    appendDebugLog(QString("事件大类已选择: %1 [%2]").arg(selectedCategoryName).arg(selectedCategoryId));
}

void pvfsim_configandexe_dlg::onEventSubCategoryChanged(int index)
{
    if (index <= 0) {
        m_currentEventSubCategoryId = "";
        populateEventTypeComboBox("");
        clearDynamicEventParamWidgets();
        return;
    }
    m_currentEventSubCategoryId = ui->comboEventSubCategory->itemData(index).toString();
    populateEventTypeComboBox(m_currentEventSubCategoryId);
    clearDynamicEventParamWidgets();
}

void pvfsim_configandexe_dlg::onEventTypeChanged(int index)
{
    if (index <= 0) {
        m_currentEventTypeId = "";
        clearDynamicEventParamWidgets();
        return;
    }
    m_currentEventTypeId = ui->comboEventType->itemData(index).toString();
    updateEventDescription(m_currentEventTypeId);
    createDynamicEventParamWidgets(m_currentEventTypeId);
}

void pvfsim_configandexe_dlg::clearDynamicEventParamWidgets()
{
    QLayout* layout = ui->formLayoutEventParams->layout();
    if (layout) {
        QLayoutItem* item;
        while ((item = layout->takeAt(0)) != nullptr) {
            if (item->widget()) {
                item->widget()->deleteLater();
            }
            delete item;
        }
    }
    m_eventParamWidgets.clear();
    m_eventParamLabels.clear();
}

void pvfsim_configandexe_dlg::createDynamicEventParamWidgets(const QString& typeId)
{
    clearDynamicEventParamWidgets();
    if (!m_eventParameters.contains(typeId) || m_eventParameters[typeId].isEmpty()) {
        QLabel* noParamsLabel = new QLabel("该事件类型没有参数配置");
        noParamsLabel->setStyleSheet("color: #7f8c8d; font-style: italic;");
        ui->formLayoutEventParams->addRow("", noParamsLabel);
        m_eventParamWidgets["no_params"] = noParamsLabel;
        return;
    }
    QList<EventParameter> params = m_eventParameters[typeId];
    std::sort(params.begin(), params.end(), [](const EventParameter& a, const EventParameter& b) { return a.displayOrder < b.displayOrder; });
    for (const auto& param : params) {
        QWidget* widget = createEventParamWidget(param);
        if (widget) {
            QLabel* label = new QLabel(param.paramLabel + ":");
            label->setStyleSheet("font-weight: bold; color: #2c3e50;");
            ui->formLayoutEventParams->addRow(label, widget);
            m_eventParamWidgets[param.paramName] = widget;
            m_eventParamLabels[param.paramName] = label;
        }
    }
}

QWidget* pvfsim_configandexe_dlg::createEventParamWidget(const EventParameter& param)
{
    QWidget* widget = nullptr;
    if (param.paramType == "int" || param.paramType == "float") {
        bool isInt = (param.paramType == "int");
        if (isInt) {
            QSpinBox* spinBox = new QSpinBox();
            spinBox->setMinimum(static_cast<int>(param.minValue));
            spinBox->setMaximum(static_cast<int>(param.maxValue));
            if (!param.defaultValue.isEmpty()) {
                spinBox->setValue(param.defaultValue.toInt());
            }
            if (!param.unit.isEmpty()) {
                spinBox->setSuffix(" " + param.unit);
            }
            spinBox->setStyleSheet("QSpinBox { padding: 5px; border: 1px solid #bdc3c7; border-radius: 3px; background-color: white; font-size: 11px; }");
            widget = spinBox;
        } else {
            QDoubleSpinBox* spinBox = new QDoubleSpinBox();
            spinBox->setMinimum(param.minValue);
            spinBox->setMaximum(param.maxValue);
            spinBox->setDecimals(2);
            if (!param.defaultValue.isEmpty()) {
                spinBox->setValue(param.defaultValue.toDouble());
            }
            if (!param.unit.isEmpty()) {
                spinBox->setSuffix(" " + param.unit);
            }
            spinBox->setStyleSheet("QDoubleSpinBox { padding: 5px; border: 1px solid #bdc3c7; border-radius: 3px; background-color: white; font-size: 11px; }");
            widget = spinBox;
        }
    }
    else if (param.paramType == "string" || param.paramType == "boolean") {
        if (!param.options.isEmpty()) {
            QComboBox* comboBox = new QComboBox();
            QStringList options = param.options.split(',');
            for (const QString& option : options) { comboBox->addItem(option.trimmed()); }
            if (!param.defaultValue.isEmpty()) { int idx = comboBox->findText(param.defaultValue); if (idx >= 0) comboBox->setCurrentIndex(idx); }
            comboBox->setStyleSheet("QComboBox { padding: 5px; border: 1px solid #bdc3c7; border-radius: 3px; background-color: white; font-size: 11px; }");
            widget = comboBox;
        } else if (param.paramType == "boolean") {
            QCheckBox* checkBox = new QCheckBox();
            checkBox->setChecked(param.defaultValue == "true" || param.defaultValue == "1");
            widget = checkBox;
        } else {
            QLineEdit* lineEdit = new QLineEdit();
            lineEdit->setText(param.defaultValue);
            lineEdit->setStyleSheet("QLineEdit { padding: 5px; border: 1px solid #bdc3c7; border-radius: 3px; background-color: white; font-size: 11px; }");
            widget = lineEdit;
        }
    }
    else if (param.paramType == "datetime") {
        QDateTimeEdit* dateTimeEdit = new QDateTimeEdit();
        dateTimeEdit->setCalendarPopup(true);
        dateTimeEdit->setDisplayFormat("yyyy-MM-dd HH:mm");
        widget = dateTimeEdit;
    }
    if (widget) {
        widget->setObjectName("event_param_" + param.paramName);
        widget->setProperty("paramName", param.paramName);
        widget->setProperty("paramType", param.paramType);
    }
    return widget;
}

QVariant pvfsim_configandexe_dlg::getEventParamWidgetValue(const QString& paramName)
{
    if (!m_eventParamWidgets.contains(paramName)) { return QVariant(); }
    QWidget* widget = m_eventParamWidgets[paramName];
    QString paramType = widget->property("paramType").toString();
    if (paramType == "int") { QSpinBox* w = qobject_cast<QSpinBox*>(widget); if (w) return w->value(); }
    else if (paramType == "float") { QDoubleSpinBox* w = qobject_cast<QDoubleSpinBox*>(widget); if (w) return w->value(); }
    else if (paramType == "string") { QComboBox* c = qobject_cast<QComboBox*>(widget); if (c) return c->currentText(); QLineEdit* l = qobject_cast<QLineEdit*>(widget); if (l) return l->text(); }
    else if (paramType == "boolean") { QCheckBox* b = qobject_cast<QCheckBox*>(widget); if (b) return b->isChecked(); QComboBox* c = qobject_cast<QComboBox*>(widget); if (c) return c->currentText(); }
    return QVariant();
}

QJsonObject pvfsim_configandexe_dlg::collectCurrentEventParams()
{
    QJsonObject params;
    for (auto it = m_eventParamWidgets.begin(); it != m_eventParamWidgets.end(); ++it) {
        QString paramName = it.key();
        QVariant value = getEventParamWidgetValue(paramName);
        if (value.isValid()) {
            if (value.type() == QVariant::Int || value.type() == QVariant::Double) { params[paramName] = value.toDouble(); }
            else if (value.type() == QVariant::Bool) { params[paramName] = value.toBool(); }
            else { params[paramName] = value.toString(); }
        }
    }
    return params;
}

void pvfsim_configandexe_dlg::addEventToConfiguration()
{
    if (m_currentEventTypeId.isEmpty()) { QMessageBox::warning(this, "警告", "请先选择具体事件类型"); return; }
    if (!m_eventTypes.contains(m_currentEventTypeId)) { QMessageBox::warning(this, "警告", "事件类型不存在"); return; }
    const EventType& eventType = m_eventTypes[m_currentEventTypeId];
    QDateTime triggerTime = ui->dateTimeEventStart->dateTime();
    int duration = ui->spinEventDuration->value();
    QString unit = ui->comboDurationUnit->currentText();
    if (unit == "分钟") { duration *= 60; } else if (unit == "小时") { duration *= 3600; }
    QJsonObject params = collectCurrentEventParams();
    EventInstance event;
    event.instanceId = QUuid::createUuid().toString();
    event.runId = m_currentRunId;
    event.typeId = m_currentEventTypeId;
    event.eventName = eventType.typeName;
    event.triggerTime = triggerTime;
    event.duration = duration;
    event.priority = 1;
    event.parameters = params;
    event.status = "待触发";
    m_configuredEvents.append(event);
    refreshEventConfigurationTable();
    appendInfoLog(QString("已添加事件: %1, 触发时间: %2").arg(eventType.typeName).arg(triggerTime.toString("yyyy-MM-dd HH:mm")));
    ui->comboEventType->setCurrentIndex(0);
    clearDynamicEventParamWidgets();
}

void pvfsim_configandexe_dlg::removeSelectedEvent()
{
    if (m_configuredEvents.isEmpty()) { QMessageBox::information(this, "提示", "没有配置任何事件"); return; }
    EventInstance removedEvent = m_configuredEvents.takeLast();
    appendInfoLog(QString("已移除事件: %1").arg(removedEvent.eventName));
    refreshEventConfigurationTable();
}

void pvfsim_configandexe_dlg::clearAllEvents()
{
    if (m_configuredEvents.isEmpty()) { QMessageBox::information(this, "提示", "没有配置任何事件"); return; }
    int count = m_configuredEvents.size();
    QMessageBox::StandardButton reply = QMessageBox::question(this, "确认清空", QString("确定要清空所有 %1 个配置的事件吗？").arg(count), QMessageBox::Yes | QMessageBox::No);
    if (reply == QMessageBox::Yes) { m_configuredEvents.clear(); refreshEventConfigurationTable(); appendInfoLog(QString("已清空所有 %1 个配置的事件").arg(count)); }
}

void pvfsim_configandexe_dlg::refreshEventConfigurationTable()
{
    ui->tableConfiguredEvents->setRowCount(0);
    for (int i = 0; i < m_configuredEvents.size(); ++i) {
        const EventInstance& event = m_configuredEvents[i];
        int row = ui->tableConfiguredEvents->rowCount();
        ui->tableConfiguredEvents->insertRow(row);
        QTableWidgetItem* nameItem = new QTableWidgetItem(event.eventName);
        nameItem->setData(Qt::UserRole, event.instanceId);
        ui->tableConfiguredEvents->setItem(row, 0, nameItem);
        ui->tableConfiguredEvents->setItem(row, 1, new QTableWidgetItem(event.triggerTime.toString("yyyy-MM-dd HH:mm:ss")));
        QString durationStr;
        if (event.duration < 60) { durationStr = QString("%1秒").arg(event.duration); }
        else if (event.duration < 3600) { durationStr = QString("%1分钟").arg(event.duration / 60); }
        else { durationStr = QString("%1小时%2分钟").arg(event.duration / 3600).arg((event.duration % 3600) / 60); }
        ui->tableConfiguredEvents->setItem(row, 2, new QTableWidgetItem(durationStr));
        ui->tableConfiguredEvents->setItem(row, 3, new QTableWidgetItem(event.typeId));
        QTableWidgetItem* statusItem = new QTableWidgetItem(event.status);
        if (event.status == "pending") { statusItem->setForeground(QColor("#3498db")); statusItem->setBackground(QColor("#ebf5fb")); }
        else if (event.status == "active") { statusItem->setForeground(QColor("#e74c3c")); statusItem->setBackground(QColor("#fdedec")); }
        else { statusItem->setForeground(QColor("#27ae60")); statusItem->setBackground(QColor("#eafaf1")); }
        ui->tableConfiguredEvents->setItem(row, 4, statusItem);
    }
    ui->tableConfiguredEvents->resizeColumnsToContents();
}

void pvfsim_configandexe_dlg::onEventAddClicked()
{
    if (ui->comboEventType->currentIndex() <= 0) { QMessageBox::warning(this, "警告", "请先选择具体事件类型"); ui->comboEventType->setFocus(); return; }
    QString typeId = ui->comboEventType->currentData().toString();
    QString eventName = ui->comboEventType->currentText();
    QDateTime triggerTime = ui->dateTimeEventStart->dateTime();
    int duration = ui->spinEventDuration->value();
    QString unit = ui->comboDurationUnit->currentText();
    if (unit == "分钟") { duration *= 60; } else if (unit == "小时") { duration *= 3600; }
    if (duration <= 0) { QMessageBox::warning(this, "警告", "持续时间必须大于0"); ui->spinEventDuration->setFocus(); return; }
    QJsonObject parameters = collectCurrentEventParams();
    QString instanceId = QString("INST_%1_%2").arg(QDateTime::currentDateTime().toString("yyyyMMdd_HHmmss")).arg(QUuid::createUuid().toString().mid(1, 8));
    EventInstance event;
    event.instanceId = instanceId;
    event.runId = m_currentRunId;
    event.typeId = typeId;
    event.eventName = eventName;
    event.triggerTime = triggerTime;
    event.duration = duration;
    event.priority = 5;
    event.parameters = parameters;
    event.status = "pending";
    m_configuredEvents.append(event);
    refreshEventConfigurationTable();
    appendInfoLog(QString("✅ 已添加事件: %1 [%2]").arg(eventName).arg(triggerTime.toString("yyyy-MM-dd HH:mm")));
    onEventRemoveClicked();
}

void pvfsim_configandexe_dlg::onEventRemoveClicked()
{
    ui->comboEventType->setCurrentIndex(0);
    clearDynamicEventParamWidgets();
    ui->dateTimeEventStart->setDateTime(QDateTime::currentDateTime().addSecs(3600));
    ui->spinEventDuration->setValue(60);
    ui->comboDurationUnit->setCurrentIndex(0);
    ui->labelEventDesc->setText("📝 事件说明：\n请从上方下拉列表选择注入的事件类型\n\n💡 事件描述将在此处显示");
}

void pvfsim_configandexe_dlg::onEventLoadConfigClicked()
{
    QString filePath = QFileDialog::getOpenFileName(this, "加载事件配置", QDir::currentPath(), "事件配置文件 (*.json)");
    if (!filePath.isEmpty()) { loadEventConfigurationFromFile(filePath); }
}

void pvfsim_configandexe_dlg::onEventSaveConfigClicked()
{
    QString filePath = QFileDialog::getSaveFileName(this, "保存事件配置", QDir::currentPath(), "事件配置文件 (*.json)");
    if (!filePath.isEmpty()) { saveEventConfigurationToFile(filePath); }
}

void pvfsim_configandexe_dlg::onEventClearAllClicked()
{
    clearAllEvents();
}

void pvfsim_configandexe_dlg::onEventApplyClicked()
{
    if (m_configuredEvents.isEmpty()) { QMessageBox::information(this, "提示", "没有配置任何事件"); return; }
    int result = QMessageBox::question(this, "确认应用", QString("确定要将 %1 个事件应用到仿真运行吗？").arg(m_configuredEvents.size()), QMessageBox::Yes | QMessageBox::No);
    if (result != QMessageBox::Yes) { return; }
    if (!saveEventsToDatabase()) { QMessageBox::critical(this, "错误", "保存事件到数据库失败"); return; }
    ui->btnEventApply->setEnabled(false);
    ui->btnEventApply->setText("✅ 已应用");
    appendInfoLog(QString("✅ 已成功应用 %1 个事件到数据库").arg(m_configuredEvents.size()));
    QTimer::singleShot(2000, this, [this]() { ui->btnEventApply->setEnabled(true); ui->btnEventApply->setText("✅ 应用事件"); });
}

bool pvfsim_configandexe_dlg::saveEventsToDatabase()
{
    if (!m_dbManager || !m_dbManager->isConnected()) { appendErrorLog("数据库未连接"); return false; }
    m_currentRunId = generateRunId();
    int successCount = 0;
    for (const EventInstance& event : m_configuredEvents) {
        QString paramsJson = QString(QJsonDocument(event.parameters).toJson());
        QString sql = QString(R"(
            INSERT INTO event_instances
            (instance_id, run_id, type_id, event_name,
             trigger_time, duration, priority, parameters, status)
            VALUES
            ('%1', '%2', '%3', '%4',
             '%5', %6, %7, '%8', '%9')
        )").arg(event.instanceId)
          .arg(m_currentRunId)
          .arg(event.typeId)
          .arg(event.eventName)
          .arg(event.triggerTime.toString("yyyy-MM-dd HH:mm:ss"))
          .arg(event.duration)
          .arg(event.priority)
          .arg(paramsJson.replace("'", "''"))
          .arg(event.status);
        appendErrorLog("saveEventsToDatabase insert sql="+sql);
        m_dbManager->setQuery();
        if (m_dbManager->m_query.exec(sql)) { successCount++; }
        else { appendErrorLog(QString("保存事件失败[%1]: %2").arg(event.eventName).arg(m_dbManager->m_query.lastError().text())); }
    }
    return successCount > 0;
}

void pvfsim_configandexe_dlg::saveEventConfigurationToFile(const QString& filePath)
{
    QJsonArray eventsArray;
    for (const auto& event : m_configuredEvents) {
        QJsonObject eventObj;
        eventObj["instanceId"] = event.instanceId;
        eventObj["typeId"] = event.typeId;
        eventObj["eventName"] = event.eventName;
        eventObj["triggerTime"] = event.triggerTime.toString(Qt::ISODate);
        eventObj["duration"] = event.duration;
        eventObj["priority"] = event.priority;
        eventObj["parameters"] = event.parameters;
        eventObj["status"] = event.status;
        eventsArray.append(eventObj);
    }
    QJsonDocument doc(eventsArray);
    QFile file(filePath);
    if (file.open(QIODevice::WriteOnly)) {
        file.write(doc.toJson(QJsonDocument::Indented));
        file.close();
        appendInfoLog(QString("事件配置已保存到: %1").arg(filePath));
    } else {
        appendErrorLog(QString("保存事件配置失败: %1").arg(file.errorString()));
    }
}

void pvfsim_configandexe_dlg::loadEventConfigurationFromFile(const QString& filePath)
{
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly)) { appendErrorLog(QString("打开事件配置文件失败: %1").arg(file.errorString())); return; }
    QJsonDocument doc = QJsonDocument::fromJson(file.readAll());
    file.close();
    if (!doc.isArray()) { appendErrorLog("事件配置文件格式错误"); return; }
    QJsonArray eventsArray = doc.array();
    m_configuredEvents.clear();
    for (const QJsonValue& value : eventsArray) {
        QJsonObject eventObj = value.toObject();
        EventInstance event;
        event.instanceId = eventObj["instanceId"].toString();
        event.typeId = eventObj["typeId"].toString();
        event.eventName = eventObj["eventName"].toString();
        event.triggerTime = QDateTime::fromString(eventObj["triggerTime"].toString(), Qt::ISODate);
        event.duration = eventObj["duration"].toInt();
        event.priority = eventObj["priority"].toInt();
        event.parameters = eventObj["parameters"].toObject();
        event.status = eventObj["status"].toString();
        if (m_eventTypes.contains(event.typeId)) { m_configuredEvents.append(event); }
    }
    refreshEventConfigurationTable();
    appendInfoLog(QString("已从文件加载 %1 个事件配置").arg(m_configuredEvents.size()));
}

