#include "pvfsim_configandexe_dlg.h"
#include "ui_pvfsim_configandexe_dlg.h"
#include <QFormLayout>
#include <QLabel>
#include <QSpinBox>
#include <QDoubleSpinBox>
#include <QComboBox>
#include <QCheckBox>
#include <QLineEdit>
#include <QDateTimeEdit>
#include <QPushButton>
#include <QJsonDocument>
#include <QDateTime>
#include<QMessageBox>

void pvfsim_configandexe_dlg::loadScenarioParameters(const QString& templateId)
{
    if (!m_dbManager || !m_dbManager->isConnected()) {
        appendWarningLog("数据库未连接，无法加载场景参数");
        return;
    }
    m_currentParams.clear();
    clearDynamicParamWidgets();

    QString sql = QString(R"(
            SELECT param_id, param_name, param_label, param_type, unit,
                   min_value, max_value, default_value, options,
                   is_required, display_order, group_name, help_text
            FROM scenario_parameters
            WHERE template_id = '%1'
            ORDER BY display_order, param_id
        )").arg(templateId);

    m_dbManager->setQuery();
   if (m_dbManager->m_query.exec(sql))
   {
        while (m_dbManager->m_query.next())
        {
            ScenarioParameter param;
            param.paramId = m_dbManager->m_query.value("param_id").toString();
            param.paramName = m_dbManager->m_query.value("param_name").toString();
            param.paramLabel = m_dbManager->m_query.value("param_label").toString();
            param.paramType = m_dbManager->m_query.value("param_type").toString();
            param.unit = m_dbManager->m_query.value("unit").toString();
            param.minValue = m_dbManager->m_query.value("min_value").toDouble();
            param.maxValue = m_dbManager->m_query.value("max_value").toDouble();
            param.defaultValue = m_dbManager->m_query.value("default_value").toString();
            param.options = m_dbManager->m_query.value("options").toString();
            param.isRequired = m_dbManager->m_query.value("is_required").toBool();
            param.displayOrder = m_dbManager->m_query.value("display_order").toInt();
            param.groupName = m_dbManager->m_query.value("group_name").toString();
            param.helpText = m_dbManager->m_query.value("help_text").toString();

            if (param.paramType == "int")
            {
                param.currentValue = param.defaultValue.toInt();
            } else if (param.paramType == "float") {
                param.currentValue = param.defaultValue.toDouble();
            } else if (param.paramType == "boolean") {
                param.currentValue = (param.defaultValue.toLower() == "true");
            } else {
                param.currentValue = param.defaultValue;
            }

            m_currentParams.append(param);
        }
      appendDebugLog(QString("已加载 %1 个场景参数").arg(m_currentParams.size()));
      createDynamicParamWidgets();
      loadSavedScenarioParams(templateId);
   }
   else
   {
       appendErrorLog("加载场景参数失败: " + m_dbManager->m_query.lastError().text());
       appendErrorLog("SQL: " + sql);

   }
}

void pvfsim_configandexe_dlg::loadSavedScenarioParams(const QString& templateId)
{
    if (!m_dbManager || !m_dbManager->isConnected()) {
        return;
    }

    QString sql = QString(R"(
        SELECT scenario_params
        FROM simulation_runs
        WHERE template_id = '%1'
        ORDER BY created_at DESC
        LIMIT 1
    )").arg(templateId);

    m_dbManager->setQuery();
    if (m_dbManager->m_query.exec(sql) && m_dbManager->m_query.next()) {
        QByteArray paramsData = m_dbManager->m_query.value("scenario_params").toByteArray();
        QJsonObject params = QJsonDocument::fromJson(paramsData).object();

        applyParamsToWidgets(params);
        appendInfoLog("已加载上次保存的场景参数");
    }
}

void pvfsim_configandexe_dlg::onPowerConfigClicked()
{
    static bool isPowerParamsVisible = false;
    isPowerParamsVisible = !isPowerParamsVisible;

    if (isPowerParamsVisible) {
        m_btnPowerConfig->setText("⬆️ 隐藏功率预测参数");

        if (m_powerPredictionParams.isEmpty() && !m_currentTemplateId.isEmpty()) {
            loadPowerPredictionParameters(m_currentTemplateId);
        }
    } else {
        m_btnPowerConfig->setText("🔧 功率预测参数配置");
    }

    showPowerPredictionParams(isPowerParamsVisible);
}

void pvfsim_configandexe_dlg::showPowerPredictionParams(bool show)
{
    if (show) {
        m_scenarioParamsBackup = collectCurrentParams();
        clearDynamicParamWidgets();
        createPowerParamWidgets();
        appendInfoLog("已切换到功率预测参数配置");
    } else {
        clearDynamicParamWidgets();
        createDynamicParamWidgets();
        applyParamsToWidgets(m_scenarioParamsBackup);
        appendInfoLog("已切换回场景参数配置");
    }
}

void pvfsim_configandexe_dlg::loadPowerPredictionParameters(const QString& templateId)
{
    if (!m_dbManager || !m_dbManager->isConnected()) {
        return;
    }

    m_powerPredictionParams.clear();

    QString sql = QString(R"(
        SELECT * FROM calc_paras
        WHERE template_id = '%1'
        ORDER BY used_at DESC
        LIMIT 1
    )").arg(templateId);

    m_dbManager->setQuery();
    if (m_dbManager->m_query.exec(sql) && m_dbManager->m_query.next()) {
        QMap<QString, QString> paramMapping = {
            {"cal_ill_m_φ", "地理纬度"},
            {"cal_ill_m_pvmoduleβ", "光伏组件倾角"},
            {"cal_ill_m_pvmoduleγ", "光伏组件方位角"},
            {"cal_ill_m_h", "太阳高度角"},
            {"cal_ill_m_γ", "太阳方位角"},
            {"cal_ill_m_θz", "天顶角"},
            {"cal_ill_m_Θ", "入射角"},
            {"cal_ill_m_δ", "太阳赤纬"},
            {"cal_ill_m_ω", "时角"},
            {"cal_ill_m_dayyear", "年积日"},
            {"cal_ill_m_ai", "大气透明度系数"},
            {"cal_ill_m_bif", "双面系数"},
            {"cal_ill_m_Hi", "水平面总辐照度"},
            {"cal_ill_m_a", "参数a"},
            {"cal_ill_m_b", "参数b"},
            {"cal_ill_m_c", "参数c"},
            {"cal_ill_m_fn_1", "函数参数1"},
            {"cal_ill_m_fn_2", "函数参数2"},
            {"cal_ill_m_fn_3", "函数参数3"},
            {"cal_ill_type", "光照计算类型"},
            {"cal_power_DEFAULT_INI_m_count", "默认初始模块数量"},
            {"cal_power_DEFAULT_AGING_LOSS", "默认老化损耗"},
            {"cal_power_DEFAULT_MISMATCH_LOSS", "默认失配损耗"},
            {"cal_power_DEFAULT_DUST_LOSS", "默认灰尘损耗"},
            {"cal_power_DEFAULT_LINE_LOSS", "默认线路损耗"},
            {"cal_power_DEFAULT_STATION_LOSS", "默认电站损耗"},
            {"cal_power_DEFAULT_INI_f_n1", "默认初始参数n1"},
            {"cal_power_DEFAULT_INI_f_n2", "默认初始参数n2"},
            {"cal_power_DEFAULT_INI_f_n3", "默认初始参数n3"},
            {"cal_power_DEFAULT_INI_f_A", "默认初始参数A"},
            {"cal_power_DEFAULT_INI_f_Ta", "默认初始参数Ta"},
            {"cal_power_DEFAULT_INI_f_Tw", "默认初始参数Tw"}
        };

        for (auto it = paramMapping.begin(); it != paramMapping.end(); ++it) {
            QString paramName = it.key();
            QString paramLabel = it.value();
            QString paramValue = m_dbManager->m_query.value(paramName).toString();

            if (!paramValue.isEmpty()) {
                PowerPredictionParameter param;
                param.paramId = paramName;
                param.paramName = paramName;
                param.paramLabel = paramLabel;
                param.paramType = "string";
                param.defaultValue = paramValue;
                param.currentValue = paramValue;

                if (paramName.contains("LOSS")) {
                    param.unit = "%";
                } else if (paramName.contains("COUNT")) {
                    param.unit = "个";
                } else if (paramName.contains("ANGLE") || paramName.contains("φ") ||
                          paramName.contains("β") || paramName.contains("γ") ||
                          paramName.contains("θ") || paramName.contains("Θ") ||
                          paramName.contains("δ") || paramName.contains("ω")) {
                    param.unit = "°";
                }

                m_powerPredictionParams.append(param);
            }
        }

        appendInfoLog(QString("已加载 %1 个功率预测参数").arg(m_powerPredictionParams.size()));
    } else {
        appendWarningLog("未找到功率预测参数，使用默认值");
        createDefaultPowerPredictionParams();
    }
}

void pvfsim_configandexe_dlg::createDefaultPowerPredictionParams()
{
    m_powerPredictionParams.clear();

    QList<PowerPredictionParameter> defaultIlluminationParams = {
        {"cal_ill_m_φ", "cal_ill_m_φ", "地理纬度", "float", "°", "30.0", "地理纬度，影响太阳高度角计算", "30.0"},
        {"cal_ill_m_pvmoduleβ", "cal_ill_m_pvmoduleβ", "光伏组件倾角", "float", "°", "25.0", "光伏组件安装倾角", "25.0"},
        {"cal_ill_m_pvmoduleγ", "cal_ill_m_pvmoduleγ", "光伏组件方位角", "float", "°", "0.0", "光伏组件朝向（0为正南）", "0.0"},
        {"cal_ill_type", "cal_ill_type", "光照计算类型", "string", "", "direct_diffuse", "光照计算模型类型", "direct_diffuse"},
        {"cal_ill_m_ai", "cal_ill_m_ai", "大气透明度系数", "float", "", "0.7", "大气透明度，影响直射辐射", "0.7"},
        {"cal_ill_m_bif", "cal_ill_m_bif", "双面系数", "float", "", "1.1", "双面组件背面增益系数", "1.1"},
        {"cal_ill_m_Hi", "cal_ill_m_Hi", "水平面总辐照度", "float", "W/m²", "1000.0", "水平面总辐射强度", "1000.0"}
    };

    QList<PowerPredictionParameter> defaultPowerParams = {
        {"cal_power_DEFAULT_INI_m_count", "cal_power_DEFAULT_INI_m_count", "默认初始模块数量", "int", "个", "10000", "光伏组件总数", "10000"},
        {"cal_power_DEFAULT_AGING_LOSS", "cal_power_DEFAULT_AGING_LOSS", "默认老化损耗", "float", "%", "1.5", "年化老化损耗率", "1.5"},
        {"cal_power_DEFAULT_MISMATCH_LOSS", "cal_power_DEFAULT_MISMATCH_LOSS", "默认失配损耗", "float", "%", "2.0", "组件间失配损耗", "2.0"},
        {"cal_power_DEFAULT_DUST_LOSS", "cal_power_DEFAULT_DUST_LOSS", "默认灰尘损耗", "float", "%", "3.0", "灰尘覆盖导致的损耗", "3.0"},
        {"cal_power_DEFAULT_LINE_LOSS", "cal_power_DEFAULT_LINE_LOSS", "默认线路损耗", "float", "%", "1.5", "线路传输损耗", "1.5"},
        {"cal_power_DEFAULT_STATION_LOSS", "cal_power_DEFAULT_STATION_LOSS", "默认电站损耗", "float", "%", "2.0", "电站综合损耗", "2.0"},
        {"cal_power_DEFAULT_INI_f_n1", "cal_power_DEFAULT_INI_f_n1", "默认初始参数n1", "float", "", "1.0", "模型参数n1", "1.0"},
        {"cal_power_DEFAULT_INI_f_n2", "cal_power_DEFAULT_INI_f_n2", "默认初始参数n2", "float", "", "2.0", "模型参数n2", "2.0"},
        {"cal_power_DEFAULT_INI_f_n3", "cal_power_DEFAULT_INI_f_n3", "默认初始参数n3", "float", "", "3.0", "模型参数n3", "3.0"},
        {"cal_power_DEFAULT_INI_f_A", "cal_power_DEFAULT_INI_f_A", "默认初始参数A", "float", "", "5.67", "模型参数A", "5.67"},
        {"cal_power_DEFAULT_INI_f_Ta", "cal_power_DEFAULT_INI_f_Ta", "默认初始参数Ta", "float", "°C", "25.0", "环境温度", "25.0"},
        {"cal_power_DEFAULT_INI_f_Tw", "cal_power_DEFAULT_INI_f_Tw", "默认初始参数Tw", "float", "°C", "30.0", "组件工作温度", "30.0"}
    };

    for (const auto& param : defaultIlluminationParams) {
        m_powerPredictionParams.append(param);
    }

    for (const auto& param : defaultPowerParams) {
        m_powerPredictionParams.append(param);
    }

    appendInfoLog(QString("已创建 %1 个默认功率预测参数").arg(m_powerPredictionParams.size()));
}

void pvfsim_configandexe_dlg::createPowerParamWidgets()
{
    clearPowerParamWidgets();

    QFormLayout* formLayout = qobject_cast<QFormLayout*>(ui->widgetParamsContainer->layout());
    if (!formLayout) {
        return;
    }

    QLabel* titleLabel = new QLabel("<h3 style='color: #9b59b6;'>📊 功率预测参数配置</h3>");
    titleLabel->setAlignment(Qt::AlignCenter);
    formLayout->addRow(titleLabel);

    QLabel* illuminationGroup = new QLabel("<b>☀️ 光照计算参数</b>");
    illuminationGroup->setStyleSheet("color: #3498db; font-size: 12px; margin-top: 10px;");
    formLayout->addRow(illuminationGroup);

    for (const PowerPredictionParameter& param : m_powerPredictionParams) {
        if (param.paramName.startsWith("cal_ill_")) {
            QWidget* widget = createPowerParamWidget(param);
            if (widget) {
                QLabel* label = new QLabel(param.paramLabel + ":");
                label->setStyleSheet("font-weight: bold; color: #2c3e50;");
                formLayout->addRow(label, widget);
                m_powerParamWidgets[param.paramName] = widget;
            }
        }
    }

    QLabel* powerGroup = new QLabel("<b>⚡ 功率计算参数</b>");
    powerGroup->setStyleSheet("color: #e74c3c; font-size: 12px; margin-top: 10px;");
    formLayout->addRow(powerGroup);

    for (const PowerPredictionParameter& param : m_powerPredictionParams) {
        if (param.paramName.startsWith("cal_power_")) {
            QWidget* widget = createPowerParamWidget(param);
            if (widget) {
                QLabel* label = new QLabel(param.paramLabel + ":");
                label->setStyleSheet("font-weight: bold; color: #2c3e50;");
                formLayout->addRow(label, widget);
                m_powerParamWidgets[param.paramName] = widget;
            }
        }
    }

    QPushButton* btnSavePowerParams = new QPushButton("💾 保存功率预测参数");
    btnSavePowerParams->setStyleSheet(
        "QPushButton {"
        "    background-color: #9b59b6;"
        "    color: white;"
        "    border: none;"
        "    padding: 8px 16px;"
        "    border-radius: 4px;"
        "    font-weight: bold;"
        "    margin-top: 20px;"
        "}"
        "QPushButton:hover {"
        "    background-color: #8e44ad;"
        "}"
    );

    connect(btnSavePowerParams, &QPushButton::clicked, this, [this]() {
        savePowerPredictionParams();
    });

    formLayout->addRow(btnSavePowerParams);
}

QWidget* pvfsim_configandexe_dlg::createPowerParamWidget(const PowerPredictionParameter& param)
{
    QLineEdit* lineEdit = new QLineEdit();
    lineEdit->setText(param.currentValue.toString());
    lineEdit->setMinimumHeight(30);
    if (!param.unit.isEmpty()) {
        lineEdit->setPlaceholderText("单位: " + param.unit);
    }
    if (!param.helpText.isEmpty()) {
        lineEdit->setToolTip(param.helpText);
    }
    return lineEdit;
}

void pvfsim_configandexe_dlg::clearPowerParamWidgets()
{
    m_powerParamWidgets.clear();
    m_powerParamLabels.clear();
}

void pvfsim_configandexe_dlg::savePowerPredictionParams()
{
    if (!m_dbManager || !m_dbManager->isConnected()) {
        QMessageBox::warning(this, "警告", "数据库未连接");
        return;
    }

    QJsonObject params;
    for (auto it = m_powerParamWidgets.begin(); it != m_powerParamWidgets.end(); ++it) {
        QLineEdit* lineEdit = qobject_cast<QLineEdit*>(it.value());
        if (lineEdit) {
            params[it.key()] = lineEdit->text();
        }
    }

    QString runId = generateRunId();

        // 确保所有必需字段都有值
        QStringList allFields = {
            "cal_ill_m_φ", "cal_ill_m_pvmoduleβ", "cal_ill_m_pvmoduleγ",
            "cal_ill_m_h", "cal_ill_m_γ", "cal_ill_m_θz", "cal_ill_m_Θ",
            "cal_ill_m_δ", "cal_ill_m_ω", "cal_ill_m_dayyear", "cal_ill_m_ai",
            "cal_ill_m_bif", "cal_ill_m_Hi", "cal_ill_m_a", "cal_ill_m_b",
            "cal_ill_m_c", "cal_ill_m_fn_1", "cal_ill_m_fn_2", "cal_ill_m_fn_3",
            "cal_ill_type",
            "cal_power_DEFAULT_INI_m_count", "cal_power_DEFAULT_AGING_LOSS",
            "cal_power_DEFAULT_MISMATCH_LOSS", "cal_power_DEFAULT_DUST_LOSS",
            "cal_power_DEFAULT_LINE_LOSS", "cal_power_DEFAULT_STATION_LOSS",
            "cal_power_DEFAULT_INI_f_n1", "cal_power_DEFAULT_INI_f_n2",
            "cal_power_DEFAULT_INI_f_n3", "cal_power_DEFAULT_INI_f_A",
            "cal_power_DEFAULT_INI_f_Ta", "cal_power_DEFAULT_INI_f_Tw"
        };

        for (const QString& field : allFields) {
            if (!params.contains(field)) {
                params[field] = "";
            }
        }

        // 构建SQL
        QStringList fields, values, updates;

        // 固定字段
        fields << "run_id" << "template_id";
        values << QString("'%1'").arg(runId) << QString("'%2'").arg(m_currentTemplateId);
        updates << "template_id = VALUES(template_id)";

        // 参数字段
        for (auto it = params.begin(); it != params.end(); ++it) {
            QString value = it.value().toString().replace("'", "''");
            fields << it.key();
            values << QString("'%1'").arg(value);
            updates << QString("%1 = VALUES(%1)").arg(it.key());
        }

        // 时间字段
        fields << "curtime";
        values << "NOW()";
        updates << "used_at = CURRENT_TIMESTAMP";

        QString sql = QString("INSERT INTO cal_paras (%1) VALUES (%2) ON DUPLICATE KEY UPDATE %3")
                         .arg(fields.join(", "))
                         .arg(values.join(", "))
                         .arg(updates.join(", "));

        // 执行
        m_dbManager->setQuery();
        if (m_dbManager->m_query.exec(sql))
        {
            appendInfoLog("功率预测参数保存成功");
            if (m_currentRunId.isEmpty()) m_currentRunId = runId;
            QMessageBox::information(this, "成功", "参数保存成功！");
        } else
        {
            QString error = m_dbManager->m_query.lastError().text();
            appendErrorLog("保存失败: " + error);
            QMessageBox::critical(this, "错误", "保存失败: " + error);
        }

}

QString pvfsim_configandexe_dlg::getPowerParamsFields()
{
    QStringList fields;
    for (const auto& param : m_powerPredictionParams) {
        fields.append(param.paramName);
    }
    return fields.join(", ");
}

QString pvfsim_configandexe_dlg::getPowerParamsValues(const QJsonObject& params)
{
    QStringList values;
    for (const auto& param : m_powerPredictionParams) {
        QString value = params.value(param.paramName).toString();
        values.append("'" + value.replace("'", "''") + "'");
    }
    return values.join(", ");
}

QString pvfsim_configandexe_dlg::getPowerParamsUpdate(const QJsonObject& params)
{
    QStringList updates;
    for (const auto& param : m_powerPredictionParams) {
        QString value = params.value(param.paramName).toString();
        updates.append(QString("%1 = '%2'").arg(param.paramName).arg(value.replace("'", "''")));
    }
    return updates.join(", ");
}

void pvfsim_configandexe_dlg::updateScenarioDescription(const ScenarioTemplate& scenario)
{
    QString descText = QString("%1\n用途：%2\n⏱ 典型时长：%3 分钟 | 难度等级：%4/5")
        .arg(scenario.description)
        .arg(scenario.useCase.isEmpty() ? "通用" : scenario.useCase)
        .arg(scenario.typicalDuration)
        .arg(scenario.difficultyLevel);
    ui->labelScenarioDesc->setText(descText);
}

void pvfsim_configandexe_dlg::clearDynamicParamWidgets()
{
    QFormLayout* formLayout = qobject_cast<QFormLayout*>(ui->widgetParamsContainer->layout());
    if (formLayout) {
        while (formLayout->rowCount() > 0) {
            formLayout->removeRow(0);
        }
    }
    m_paramWidgets.clear();
    m_paramLabels.clear();
}

void pvfsim_configandexe_dlg::createDynamicParamWidgets()
{
    clearDynamicParamWidgets();
    QFormLayout* formLayout = qobject_cast<QFormLayout*>(ui->widgetParamsContainer->layout());
    if (!formLayout) {
        appendErrorLog("参数容器布局不存在");
        return;
    }
    QString currentGroup;
    for (const ScenarioParameter& param : m_currentParams) {
        if (!param.groupName.isEmpty() && param.groupName != currentGroup) {
            currentGroup = param.groupName;
            QLabel* groupLabel = new QLabel(QString("<b>【%1】</b>").arg(currentGroup));
            groupLabel->setStyleSheet("color: #3498db; font-size: 12px; margin-top: 10px;");
            formLayout->addRow(groupLabel);
        }
        QString labelText = param.paramLabel;
        if (!param.unit.isEmpty()) {
            labelText += QString(" (%1)").arg(param.unit);
        }
        if (param.isRequired) {
            labelText += " <span style='color:red;'>*</span>";
        }
        QLabel* label = new QLabel(labelText);
        label->setTextFormat(Qt::RichText);
        if (!param.helpText.isEmpty()) {
            label->setToolTip(param.helpText);
        }
        QWidget* widget = createParamWidget(param);
        if (widget) {
            formLayout->addRow(label, widget);
            m_paramWidgets[param.paramName] = widget;
            m_paramLabels[param.paramName] = label;
        }
    }
    if (m_currentParams.isEmpty()) {
        QLabel* noParamsLabel = new QLabel("该场景暂无配置参数");
        noParamsLabel->setStyleSheet("color: #7f8c8d; font-style: italic; padding: 20px;");
        noParamsLabel->setAlignment(Qt::AlignCenter);
        formLayout->addRow(noParamsLabel);
    }
}

QWidget* pvfsim_configandexe_dlg::createParamWidget(const ScenarioParameter& param)
{
    QWidget* widget = nullptr;
    if (param.paramType == "int") {
        QSpinBox* spinBox = new QSpinBox();
        spinBox->setMinimum(static_cast<int>(param.minValue));
        spinBox->setMaximum(static_cast<int>(param.maxValue));
        spinBox->setValue(param.defaultValue.toInt());
        spinBox->setMinimumHeight(30);
        if (!param.helpText.isEmpty()) {
            spinBox->setToolTip(param.helpText);
        }
        widget = spinBox;
    } else if (param.paramType == "float") {
        QDoubleSpinBox* spinBox = new QDoubleSpinBox();
        spinBox->setMinimum(param.minValue);
        spinBox->setMaximum(param.maxValue);
        spinBox->setValue(param.defaultValue.toDouble());
        spinBox->setDecimals(2);
        spinBox->setMinimumHeight(30);
        if (!param.helpText.isEmpty()) {
            spinBox->setToolTip(param.helpText);
        }
        widget = spinBox;
    } else if (param.paramType == "string") {
        if (!param.options.isEmpty()) {
            QComboBox* comboBox = new QComboBox();
            QStringList options = param.options.split(',');
            for (const QString& opt : options) {
                comboBox->addItem(opt.trimmed());
            }
            comboBox->setCurrentText(param.defaultValue);
            comboBox->setMinimumHeight(30);
            if (!param.helpText.isEmpty()) {
                comboBox->setToolTip(param.helpText);
            }
            widget = comboBox;
        } else {
            QLineEdit* lineEdit = new QLineEdit();
            lineEdit->setText(param.defaultValue);
            lineEdit->setMinimumHeight(30);
            if (!param.helpText.isEmpty()) {
                lineEdit->setToolTip(param.helpText);
            }
            widget = lineEdit;
        }
    } else if (param.paramType == "boolean") {
        QCheckBox* checkBox = new QCheckBox();
        checkBox->setChecked(param.defaultValue.toLower() == "true");
        if (!param.helpText.isEmpty()) {
            checkBox->setToolTip(param.helpText);
        }
        widget = checkBox;
    } else if (param.paramType == "datetime") {
        QDateTimeEdit* dateTimeEdit = new QDateTimeEdit();
        dateTimeEdit->setCalendarPopup(true);
        dateTimeEdit->setDisplayFormat("yyyy-MM-dd HH:mm");
     //   dateTimeEdit->setDateTime(QDateTime::fromString(param.defaultValue, "yyyy-MM-dd HH:mm:ss"));
        QDateTime currentTime = QDateTime::currentDateTime();
        dateTimeEdit->setDateTime(currentTime);
        dateTimeEdit->setMinimumHeight(30);
        if (!param.helpText.isEmpty()) {
            dateTimeEdit->setToolTip(param.helpText);
        }
        widget = dateTimeEdit;
    }
    return widget;
}

QVariant pvfsim_configandexe_dlg::getParamWidgetValue(const QString& paramName)
{
    if (!m_paramWidgets.contains(paramName)) {
        return QVariant();
    }
    QWidget* widget = m_paramWidgets[paramName];
    if (QSpinBox* spinBox = qobject_cast<QSpinBox*>(widget)) {
        return spinBox->value();
    } else if (QDoubleSpinBox* doubleSpinBox = qobject_cast<QDoubleSpinBox*>(widget)) {
        return doubleSpinBox->value();
    } else if (QComboBox* comboBox = qobject_cast<QComboBox*>(widget)) {
        return comboBox->currentText();
    } else if (QLineEdit* lineEdit = qobject_cast<QLineEdit*>(widget)) {
        return lineEdit->text();
    } else if (QCheckBox* checkBox = qobject_cast<QCheckBox*>(widget)) {
        return checkBox->isChecked();
    } else if (QDateTimeEdit* dateTimeEdit = qobject_cast<QDateTimeEdit*>(widget)) {
        return dateTimeEdit->dateTime();
    }
    return QVariant();
}

void pvfsim_configandexe_dlg::setParamWidgetValue(const QString& paramName, const QVariant& value)
{
    if (!m_paramWidgets.contains(paramName)) {
        return;
    }
    QWidget* widget = m_paramWidgets[paramName];
    if (QSpinBox* spinBox = qobject_cast<QSpinBox*>(widget)) {
        spinBox->setValue(value.toInt());
    } else if (QDoubleSpinBox* doubleSpinBox = qobject_cast<QDoubleSpinBox*>(widget)) {
        doubleSpinBox->setValue(value.toDouble());
    } else if (QComboBox* comboBox = qobject_cast<QComboBox*>(widget)) {
        comboBox->setCurrentText(value.toString());
    } else if (QLineEdit* lineEdit = qobject_cast<QLineEdit*>(widget)) {
        lineEdit->setText(value.toString());
    } else if (QCheckBox* checkBox = qobject_cast<QCheckBox*>(widget)) {
        checkBox->setChecked(value.toBool());
    } else if (QDateTimeEdit* dateTimeEdit = qobject_cast<QDateTimeEdit*>(widget)) {
        dateTimeEdit->setDateTime(value.toDateTime());
    }
}

QJsonObject pvfsim_configandexe_dlg::collectCurrentParams()
{
    QJsonObject params;
    for (const ScenarioParameter& param : m_currentParams) {
        QVariant value = getParamWidgetValue(param.paramName);
        if (value.isValid()) {
            params[param.paramName] = QJsonValue::fromVariant(value);
        }
    }
    if (!m_powerParamWidgets.isEmpty()) {
        for (auto it = m_powerParamWidgets.begin(); it != m_powerParamWidgets.end(); ++it) {
            QLineEdit* lineEdit = qobject_cast<QLineEdit*>(it.value());
            if (lineEdit) {
                params[it.key()] = lineEdit->text();
            }
        }
    }
    return params;
}

void pvfsim_configandexe_dlg::applyParamsToWidgets(const QJsonObject& params)
{
    for (auto it = params.begin(); it != params.end(); ++it) {
        setParamWidgetValue(it.key(), it.value().toVariant());
    }
}

