#include "pvfsim_configandexe_dlg.h"
#include "ui_pvfsim_configandexe_dlg.h"
#include <QDateTime>
#include <QJsonDocument>
#include <QTableWidgetItem>
#include <QColor>
#include <QFile>
#include <QtMath>
#include <QTextStream>
#include "xlsxdocument.h"
#include "xlsxchartsheet.h"
#include "xlsxcellrange.h"
#include "xlsxchart.h"
#include "xlsxrichstring.h"
#include "xlsxworkbook.h"
#include <QMessageBox>
using namespace QXlsx;

// ==================== exportReportToExcel主函数 ====================
bool pvfsim_configandexe_dlg::exportReportToExcel(SimulationReport report, QString filePath)
{
    // 1. 定义模板路径
    QString templateDir = "D:/QtPrj/debugpvf_tool/Report/";
    QString templatePath = templateDir + "PV_Simulation_Report_Template.xlsx";

    // 2. 检查模板是否存在
    if (!QFile::exists(templatePath))
    {
        appendInfoLog("Excel模板不存在，正在创建...");

        // 2.2 创建新的Excel模板
        QXlsx::Document xlsx;

        // ==================== Sheet1: 封面 ====================
        // 对应表：simulation_runs, power_stations, simulation_reports
        // 字段：report_id, generated_at, station_name, capacity, scenario_name, start_time, end_time, created_by
        xlsx.addSheet("封面");
        xlsx.setColumnWidth(1, 15);
        xlsx.setColumnWidth(2, 25);
        xlsx.setColumnWidth(3, 15);
        xlsx.setColumnWidth(4, 25);

        QXlsx::Format titleFormat;
        titleFormat.setFontSize(24);
        titleFormat.setFontBold(true);
        titleFormat.setHorizontalAlignment(QXlsx::Format::AlignHCenter);
        titleFormat.setVerticalAlignment(QXlsx::Format::AlignVCenter);
        xlsx.mergeCells(QXlsx::CellRange("A1:D1"), titleFormat);
        xlsx.write("A1", "光伏功率预测仿真报告");

        QXlsx::Format labelFormat;
        labelFormat.setFontBold(true);
        labelFormat.setPatternBackgroundColor(QColor("#E0E0E0"));

        QXlsx::Format valueFormat;
        valueFormat.setHorizontalAlignment(QXlsx::Format::AlignLeft);

        int row = 3;
        xlsx.write(row, 1, "报告编号", labelFormat);
        xlsx.write(row, 2, "[RPT-YYYY-NNN]", valueFormat);
        row++;
        xlsx.write(row, 1, "生成时间", labelFormat);
        xlsx.write(row, 2, "[YYYY-MM-DD HH:MM:SS]", valueFormat);
        row++;
        xlsx.write(row, 1, "电站名称", labelFormat);
        xlsx.write(row, 2, "[电站名称]", valueFormat);
        row++;
        xlsx.write(row, 1, "装机容量", labelFormat);
        xlsx.write(row, 2, "[XX MW]", valueFormat);
        row++;
        xlsx.write(row, 1, "场景名称", labelFormat);
        xlsx.write(row, 2, "[场景名称]", valueFormat);
        row++;
        xlsx.write(row, 1, "仿真时段", labelFormat);
        xlsx.write(row, 2, "[起始时间 ~ 结束时间]", valueFormat);
        row++;
        xlsx.write(row, 1, "执行人员", labelFormat);
        xlsx.write(row, 2, "[姓名]", valueFormat);

        // ==================== Sheet2: 执行摘要 ====================
        // 对应表：simulation_reports
        // 字段：baseline_energy, actual_energy, energy_loss_ratio, peak_power_baseline,
        //       peak_power_actual, prediction_rmse, prediction_mape, power_fluctuation_rate, prediction_r2
        xlsx.addSheet("执行摘要");
        xlsx.setColumnWidth(1, 20);
        xlsx.setColumnWidth(2, 15);
        xlsx.setColumnWidth(3, 15);
        xlsx.setColumnWidth(4, 15);
        xlsx.setColumnWidth(5, 20);

        QXlsx::Format headerFormat;
        headerFormat.setFontBold(true);
        headerFormat.setPatternBackgroundColor(QColor("#4F81BD"));
        headerFormat.setFontColor(QColor(Qt::white));
        headerFormat.setHorizontalAlignment(QXlsx::Format::AlignHCenter);

        xlsx.write("A2", "指标", headerFormat);
        xlsx.write("B2", "基准值", headerFormat);
        xlsx.write("C2", "仿真值", headerFormat);
        xlsx.write("D2", "偏差", headerFormat);
        xlsx.write("E2", "影响程度", headerFormat);

        // ==================== Sheet3: 场景配置 ====================
        // 对应表：scenario_parameters, simulation_runs.scenario_params
        // 字段：group_name, param_label, param_value, unit, help_text
        xlsx.addSheet("场景配置");
        xlsx.setColumnWidth(1, 20);
        xlsx.setColumnWidth(2, 25);
        xlsx.setColumnWidth(3, 15);
        xlsx.setColumnWidth(4, 10);
        xlsx.setColumnWidth(5, 30);

        xlsx.write("A2", "参数类别", headerFormat);
        xlsx.write("B2", "参数名称", headerFormat);
        xlsx.write("C2", "参数值", headerFormat);
        xlsx.write("D2", "单位", headerFormat);
        xlsx.write("E2", "说明", headerFormat);

        // ==================== Sheet4: 事件时序 ====================
        // 对应表：event_instances, event_types, event_logs
        // 字段：instance_id, event_name, trigger_time, duration, power_impact, status
        xlsx.addSheet("事件时序");
        xlsx.setColumnWidth(1, 10);
        xlsx.setColumnWidth(2, 20);
        xlsx.setColumnWidth(3, 20);
        xlsx.setColumnWidth(4, 20);
        xlsx.setColumnWidth(5, 15);
        xlsx.setColumnWidth(6, 15);
        xlsx.setColumnWidth(7, 15);

        xlsx.write("A2", "序号", headerFormat);
        xlsx.write("B2", "事件ID", headerFormat);
        xlsx.write("C2", "事件类型", headerFormat);
        xlsx.write("D2", "触发时间", headerFormat);
        xlsx.write("E2", "持续时长", headerFormat);
        xlsx.write("F2", "影响功率", headerFormat);
        xlsx.write("G2", "状态", headerFormat);

        // ==================== Sheet5: 功率曲线数据 ====================
        // 对应表：power_data
        // 字段：timestamp, theoretical_power, actual_power, predicted_power
        xlsx.addSheet("功率曲线数据");
        xlsx.setColumnWidth(1, 20);
        xlsx.setColumnWidth(2, 15);
        xlsx.setColumnWidth(3, 15);
        xlsx.setColumnWidth(4, 15);
        xlsx.setColumnWidth(5, 15);
        xlsx.setColumnWidth(6, 15);
        xlsx.setColumnWidth(7, 15);

        xlsx.write("A2", "时间", headerFormat);
        xlsx.write("B2", "理论功率", headerFormat);
        xlsx.write("C2", "实际功率", headerFormat);
        xlsx.write("D2", "预测功率", headerFormat);
        xlsx.write("E2", "事件标记", headerFormat);
        xlsx.write("F2", "辐照度", headerFormat);
        xlsx.write("G2", "温度", headerFormat);

        // ==================== Sheet6: 影响归因分析 ====================
        // 对应表：simulation_reports.impact_attribution字段
        // 字段：factor, type, loss_kwh, ratio_percent, controllability, measure
        xlsx.addSheet("影响归因分析");
        xlsx.setColumnWidth(1, 25);
        xlsx.setColumnWidth(2, 20);
        xlsx.setColumnWidth(3, 20);
        xlsx.setColumnWidth(4, 15);
        xlsx.setColumnWidth(5, 15);
        xlsx.setColumnWidth(6, 25);

        xlsx.write("A2", "影响因素", headerFormat);
        xlsx.write("B2", "影响类型", headerFormat);
        xlsx.write("C2", "功率损失(kWh)", headerFormat);
        xlsx.write("D2", "占比(%)", headerFormat);
        xlsx.write("E2", "可控性", headerFormat);
        xlsx.write("F2", "应对措施", headerFormat);

        // ==================== Sheet7: 关键指标对比 ====================
        // 对应表：simulation_reports
        // 字段：baseline_energy, actual_energy, peak_power_baseline, peak_power_actual,
        //       prediction_rmse, prediction_mape, power_fluctuation_rate, prediction_r2
        xlsx.addSheet("关键指标对比");
        xlsx.setColumnWidth(1, 20);
        xlsx.setColumnWidth(2, 25);
        xlsx.setColumnWidth(3, 15);
        xlsx.setColumnWidth(4, 15);
        xlsx.setColumnWidth(5, 15);
        xlsx.setColumnWidth(6, 20);

        xlsx.write("A2", "评估维度", headerFormat);
        xlsx.write("B2", "指标名称", headerFormat);
        xlsx.write("C2", "晴天基准", headerFormat);
        xlsx.write("D2", "本次仿真", headerFormat);
        xlsx.write("E2", "行业标准", headerFormat);
        xlsx.write("F2", "评价", headerFormat);

        // ==================== Sheet8: 预测精度评估 ====================
        // 对应表：simulation_reports, power_data
        // 字段：time_segment, sample_count, rmse, mae, mape, r2
        xlsx.addSheet("预测精度评估");
        xlsx.setColumnWidth(1, 15);
        xlsx.setColumnWidth(2, 15);
        xlsx.setColumnWidth(3, 15);
        xlsx.setColumnWidth(4, 15);
        xlsx.setColumnWidth(5, 15);
        xlsx.setColumnWidth(6, 15);
        xlsx.setColumnWidth(7, 25);

        xlsx.write("A2", "时段", headerFormat);
        xlsx.write("B2", "样本数", headerFormat);
        xlsx.write("C2", "RMSE", headerFormat);
        xlsx.write("D2", "MAE", headerFormat);
        xlsx.write("E2", "MAPE", headerFormat);
        xlsx.write("F2", "R²", headerFormat);
        xlsx.write("G2", "主要误差来源", headerFormat);

        // ==================== Sheet9: 计算参数 ====================
        // 对应表：cal_paras
        // 字段：cal_ill_m_φ, cal_ill_m_pvmoduleβ, cal_ill_m_pvmoduleγ, cal_ill_m_Hi,
        //       cal_power_DEFAULT_AGING_LOSS, cal_power_DEFAULT_DUST_LOSS,
        //       cal_power_DEFAULT_LINE_LOSS, cal_power_DEFAULT_STATION_LOSS,
        //       cal_power_DEFAULT_MISMATCH_LOSS
        xlsx.addSheet("计算参数");
        xlsx.setColumnWidth(1, 25);
        xlsx.setColumnWidth(2, 20);
        xlsx.setColumnWidth(3, 15);
        xlsx.setColumnWidth(4, 10);
        xlsx.setColumnWidth(5, 30);

        xlsx.write("A2", "参数类别", headerFormat);
        xlsx.write("B2", "参数名称", headerFormat);
        xlsx.write("C2", "参数值", headerFormat);
        xlsx.write("D2", "单位", headerFormat);
        xlsx.write("E2", "说明", headerFormat);

        // 保存模板文件
        if (!xlsx.saveAs(templatePath)) {
            appendErrorLog("保存模板文件失败: " + templatePath);
            return false;
        }

        appendInfoLog("Excel模板创建成功");
    }

    // 3. 复制模板文件到输出位置
    if (!QFile::copy(templatePath, filePath)) {
        appendErrorLog("复制模板文件失败: " + filePath);
        return false;
    }

    // 4. 打开复制的文件并填充数据
    QXlsx::Document xlsx(filePath);
    if (xlsx.sheetNames().isEmpty()) {
        appendErrorLog("加载Excel文件失败: " + filePath);
        return false;
    }

    // 5. 获取场景信息
    QString scenarioName = ui->comboScenario->currentText();
    QString templateId = ui->comboScenario->currentData().toString();

    // 6. 查询所有报告数据

  //  report.runId="RUN_20251209_145900_9ebfa453";
    QJsonObject allData = queryAllReportData(report.runId);
    if (allData.isEmpty()) {
        appendErrorLog("查询报告数据失败");
        return false;
    }

    // 7. 填充所有Sheet
    QXlsx::Format valueFillFormat, dataFormat, percentFormat, numberFormat;

    // 初始化格式
    valueFillFormat.setHorizontalAlignment(QXlsx::Format::AlignLeft);
    valueFillFormat.setPatternBackgroundColor(QColor("#F2F2F2"));

    dataFormat.setHorizontalAlignment(QXlsx::Format::AlignRight);
    percentFormat = dataFormat;
    percentFormat.setNumberFormat("0.00%");
    numberFormat = dataFormat;
    numberFormat.setNumberFormat("0.00");

    // 填充前8个Sheet
    fillMainSheets(xlsx, report,
                  allData["runInfo"].toObject(),        //1
                  allData["reportMetrics"].toObject(),  //2
                  allData["scenarioParams"].toObject(), //3
                  allData["eventList"].toObject(),      //4
                  allData["powerData"].toArray(),       //5
                  allData["impactAnalysis"].toObject(),  //6
                  allData["benchmark"].toObject(),       //
                  allData["segmentAccuracy"].toArray(),  //8
                  scenarioName);

    // 填充第9个Sheet（计算参数）
    fillCalcParamsSheet(xlsx, allData["calcParams"].toObject(), numberFormat, percentFormat);

    // 8. 保存Excel文件
    if (!xlsx.saveAs(filePath)) {
        appendErrorLog("保存Excel文件失败: " + filePath);
        return false;
    }

    appendInfoLog("Excel报告导出成功: " + filePath);
    return true;
}

// ==================== queryAllReportData函数 ====================
// 查询所有报告相关数据
QJsonObject pvfsim_configandexe_dlg::queryAllReportData(QString runId)
{
    QJsonObject allData;

    if (!m_dbManager || !m_dbManager->isConnected()) {
        QMessageBox::critical(this, "错误", "数据库未连接");
        return allData;
    }

    // 1. 查询仿真运行基本信息（simulation_runs表）
       QJsonObject runInfo;
       QString sqlRunInfo = QString(
           "SELECT run_id, run_name, template_id, station_id, start_time, end_time, created_by, status, scenario_params "
           "FROM simulation_runs WHERE run_id = '%1'"
       ).arg(runId);
       appendInfoLog("sqlRunInfo"+sqlRunInfo);

       if (m_dbManager->executeQuery(sqlRunInfo))
       {
           QSqlQuery query = m_dbManager->m_query;
           if (query.next()) {
               runInfo["run_id"] = query.value("run_id").toString();
               runInfo["run_name"] = query.value("run_name").toString();
               runInfo["template_id"] = query.value("template_id").toString();
               runInfo["station_id"] = query.value("station_id").toString();
               runInfo["start_time"] = query.value("start_time").toString();
               runInfo["end_time"] = query.value("end_time").toString();
               runInfo["created_by"] = query.value("created_by").toString();
               runInfo["status"] = query.value("status").toString();

               // 解析场景参数JSON
               QString scenarioParamsJson = query.value("scenario_params").toString();
               if (!scenarioParamsJson.isEmpty())
               {
                   QJsonDocument doc = QJsonDocument::fromJson(scenarioParamsJson.toUtf8());
                   if (!doc.isNull())
                   {
                       runInfo["scenario_params"] = doc.object();
                   }
               }
           }
            allData["runInfo"] = runInfo;
            appendInfoLog("成功查询到运行信息，run_id: " + runInfo["run_id"].toString());
       }
       else
       {
           appendInfoLog(QString("MySQL错误 sqlRunInfo=%1  error=%2")
                         .arg(sqlRunInfo)
                         .arg(m_dbManager->m_query.lastError().text()));
       }

       // 现在可以正常打印 allData["runInfo"] 了
           if (allData.contains("runInfo"))
           {
               QJsonObject runInfoObj = allData["runInfo"].toObject();
               // 如果你想查看整个 JSON 对象
               QJsonDocument doc(runInfoObj);
               appendInfoLog("allData[runInfo] 内容: " + doc.toJson(QJsonDocument::Compact));
           } else {
               appendInfoLog("allData 中没有 runInfo 字段");
           }


       // 2. 查询报告指标数据（simulation_reports表）
       QJsonObject reportMetrics;
       QString sqlReport = QString(
           "SELECT report_id, baseline_energy, actual_energy, energy_loss_ratio, "
           "peak_power_baseline, peak_power_actual, prediction_rmse, prediction_mape, "
           "power_fluctuation_rate, prediction_r2, impact_attribution, "
           "power_curve_data, event_timeline "
           "FROM simulation_reports WHERE run_id = '%1'"
       ).arg(runId);
       appendInfoLog("2.执行摘要 reportMetrics:--"+sqlReport);

       if (m_dbManager->executeQuery(sqlReport))
       {
           QSqlQuery query = m_dbManager->m_query;
           if (query.next()) {
               reportMetrics["report_id"] = query.value("report_id").toString();
               reportMetrics["baseline_energy"] = query.value("baseline_energy").toDouble();
               reportMetrics["actual_energy"] = query.value("actual_energy").toDouble();
               reportMetrics["energy_loss_ratio"] = query.value("energy_loss_ratio").toDouble();
               reportMetrics["peak_power_baseline"] = query.value("peak_power_baseline").toDouble();
               reportMetrics["peak_power_actual"] = query.value("peak_power_actual").toDouble();
               reportMetrics["prediction_rmse"] = query.value("prediction_rmse").toDouble();
               reportMetrics["prediction_mape"] = query.value("prediction_mape").toDouble();
               reportMetrics["power_fluctuation_rate"] = query.value("power_fluctuation_rate").toDouble();
               reportMetrics["prediction_r2"] = query.value("prediction_r2").toDouble();

               // 解析JSON字段
               QString impactJson = query.value("impact_attribution").toString();
               if (!impactJson.isEmpty())
               {
                   QJsonDocument doc = QJsonDocument::fromJson(impactJson.toUtf8());
                   if (!doc.isNull()) {
                       reportMetrics["impact_attribution"] = doc.object();
                   }
               }

               QString powerCurveJson = query.value("power_curve_data").toString();
               if (!powerCurveJson.isEmpty())
               {
                   QJsonDocument doc = QJsonDocument::fromJson(powerCurveJson.toUtf8());
                   if (!doc.isNull()) {
                       reportMetrics["power_curve_data"] = doc.object();
                   }
               }

               QString timelineJson = query.value("event_timeline").toString();
               if (!timelineJson.isEmpty())
               {
                   QJsonDocument doc = QJsonDocument::fromJson(timelineJson.toUtf8());
                   if (!doc.isNull()) {
                       reportMetrics["event_timeline"] = doc.object();
                   }
               }
           }
       }
       allData["reportMetrics"] = reportMetrics;


       if (allData.contains("reportMetrics"))
       {
           QJsonObject runInfoObj = allData["reportMetrics"].toObject();
           // 如果你想查看整个 JSON 对象
           QJsonDocument doc(runInfoObj);
           appendInfoLog("allData[reportMetrics] 内容: " + doc.toJson(QJsonDocument::Compact));
       } else {
           appendInfoLog("allData 中没有 reportMetrics 字段");
       }


       // 3. 查询场景参数（从runInfo中获取或单独查询）
       QJsonObject scenarioParams;      
       // 查询场景基本信息
       QString sqlScenarioBase = QString(
           "SELECT "
           "  r.template_id, "                     // 模板ID
           "  t.scenario_name, "                   // 场景名称
           "  t.description, "                     // 场景描述
           "  t.category, "                        // 场景类别
           "  t.difficulty_level, "                // 难度等级
           "  t.typical_duration, "                // 典型持续时间
           "  t.use_case "                         // 使用场景说明
           "FROM simulation_runs r "
           "LEFT JOIN scenario_templates t ON r.template_id = t.template_id "
           "WHERE r.run_id = '%1'"
       ).arg(runId);

       QString templateId = "";
       QString scenarioName = "";


     if (m_dbManager->executeQuery(sqlScenarioBase))
      {
          QSqlQuery query = m_dbManager->m_query;
          if (query.next())
          {
               templateId = query.value("template_id").toString();
               scenarioName = query.value("scenario_name").toString();

               // 存储场景基本信息
               scenarioParams["template_id"] = templateId;
               scenarioParams["scenario_name"] = scenarioName;
               scenarioParams["description"] = query.value("description").toString();
               scenarioParams["category"] = query.value("category").toString();
               scenarioParams["difficulty_level"] = query.value("difficulty_level").toInt();
               scenarioParams["typical_duration"] = query.value("typical_duration").toInt();
               scenarioParams["use_case"] = query.value("use_case").toString();
        }
      }

           // ==================== 2. 查询本次仿真对应场景模板的参数 ====================
       QString sqlScenarioParams = QString(
           "SELECT "
           "  param_name, "        // 参数名称（数据库字段名）
           "  param_label, "       // 参数显示名称
           "  param_type, "        // 参数类型
           "  default_value, "     // 默认值
           "  unit, "              // 单位
           "  min_value, "         // 最小值
           "  max_value, "         // 最大值
           "  options, "           // 选项（枚举值）
           "  is_required, "       // 是否必需
           "  display_order, "     // 显示顺序
           "  group_name, "        // 参数分组
           "  help_text "          // 帮助说明
           "FROM scenario_parameters "
           "WHERE template_id = '%1' "
           "ORDER BY display_order"
       ).arg(templateId);

       if (m_dbManager->executeQuery(sqlScenarioParams))
       {
           QSqlQuery query = m_dbManager->m_query;
           if (query.next())
           {

               // 存储参数的所有信息
               scenarioParams["param_name"] = query.value("param_name").toString();
               scenarioParams["param_label"] = query.value("param_label").toString();
               scenarioParams["param_type"] = query.value("param_type").toString();
               scenarioParams["default_value"] = query.value("default_value").toString();
               scenarioParams["unit"] = query.value("unit").toString();
               scenarioParams["min_value"] = query.value("min_value").toString();
               scenarioParams["max_value"] = query.value("max_value").toString();
               scenarioParams["options"] = query.value("options").toString();
               scenarioParams["is_required"] = query.value("is_required").toBool();
               scenarioParams["display_order"] = query.value("display_order").toInt();
               scenarioParams["group_name"] = query.value("group_name").toString();
               scenarioParams["help_text"] = query.value("help_text").toString();
            }
      }
       allData["scenarioParams"] = scenarioParams;







   // ==================== 4.查询事件实例数据 ====================

    // 4. 查询事件数据（event_instances,event_logs表）

       QJsonObject eventInstancesData;

       // 查询事件实例基本信息
       QString sqlEventInstances = QString(
           "SELECT "
           "  instance_id, "        // 实例ID
           "  run_id, "             // 运行ID
           "  type_id, "            // 事件类型ID
           "  event_name, "         // 事件名称
           "  trigger_time, "       // 触发时间
           "  duration, "           // 持续时间(秒)
           "  priority, "           // 优先级
           "  parameters, "         // 实际参数值(JSON)
           "  impact_model_params, "// 影响模型参数(JSON)
           "  status, "             // 状态
           "  created_at "          // 创建时间
           "FROM event_instances "
           "WHERE run_id = '%1' "
           "LIMIT 1"
       ).arg(runId);

       appendInfoLog("4.sqlEventInstances---sql"+sqlEventInstances);

       if (m_dbManager->executeQuery(sqlEventInstances))
       {
           QSqlQuery query = m_dbManager->m_query;

           if (query.next())
           {
               QJsonObject eventObj;
               eventObj["instance_id"] = query.value("instance_id").toString();
               eventObj["event_name"] = query.value("event_name").toString();
               eventObj["trigger_time"] = query.value("trigger_time").toDateTime().toString("yyyy-MM-dd hh:mm:ss");
               eventObj["duration"] = query.value("duration").toInt();
               eventObj["priority"] = query.value("priority").toInt();
               eventObj["status"] = query.value("status").toString();

               // 直接存储到allData的eventList中
               allData["eventList"] = eventObj;
           }
       }

       // ==================== 查询事件日志数据 ====================
       QJsonObject eventLogsData;

       QString sqlEventLogs = QString(
           "SELECT "
           "  log_id, "                // 日志ID
           "  instance_id, "           // 实例ID
           "  log_time, "              // 日志时间
           "  actual_trigger_time, "   // 实际触发时间
           "  pre_event_power, "       // 事件前功率(MW)
           "  post_event_power, "      // 事件后功率(MW)
           "  power_impact, "          // 功率影响量(MW)
           "  energy_loss, "           // 电量损失(kWh)
           "  impact_metrics, "        // 其他影响指标(JSON)
           "  error_message "          // 错误信息
           "FROM event_logs "
           "WHERE instance_id IN ("
           "  SELECT instance_id FROM event_instances WHERE run_id = '%1'"
           ") "
           "LIMIT 1"
       ).arg(runId);

        appendInfoLog("4.sqlEventLogs---"+sqlEventLogs);

       if (m_dbManager->executeQuery(sqlEventLogs))
       {
           QSqlQuery query = m_dbManager->m_query;

           if (query.next())
           {
               QJsonObject logObj;
               logObj["log_id"] = query.value("log_id").toString();
               logObj["actual_trigger_time"] = query.value("actual_trigger_time").toDateTime().toString("yyyy-MM-dd hh:mm:ss");
               logObj["pre_event_power"] = query.value("pre_event_power").toString();
               logObj["post_event_power"] = query.value("post_event_power").toString();
               logObj["power_impact"] = query.value("power_impact").toString();
               logObj["energy_loss"] = query.value("energy_loss").toString();
               logObj["error_message"] = query.value("error_message").toString();

               // 将日志数据合并到eventList对象中
               QJsonObject eventList = allData["eventList"].toObject();
               eventList["log_data"] = logObj;
               allData["eventList"] = eventList;
           }
       }


       if (allData.contains("eventList"))
       {
           QJsonObject eventListObj = allData["eventList"].toObject();
           QJsonDocument doc(eventListObj);
           appendInfoLog("allData[eventList] 内容: " + doc.toJson(QJsonDocument::Compact));
       }
       else
       {
           appendInfoLog("allData 中没有 eventList 字段");
       }

   // ==================== 4.查询事件实例数据 ====================


   // ==================== 5.查询功率数据 ====================
     // ======5. 查询功率数据（power_data表，抽样960条）
        QJsonArray  powerArray;
        QString sqlPower = QString(
            "SELECT timestamp, theoretical_power, actual_power, predicted_power "
            "FROM power_data WHERE run_id = '%1' "
            "ORDER BY timestamp LIMIT 960"
        ).arg(runId);
          appendInfoLog("5.sqlPower----"+sqlPower);

        if (m_dbManager->executeQuery(sqlPower))
        {
            QSqlQuery query = m_dbManager->m_query;
            while (query.next())
            {
                QJsonObject power;
                power["timestamp"] = query.value("timestamp").toString();
                power["theoretical"] = query.value("theoretical_power").toDouble();
                power["actual"] = query.value("actual_power").toDouble();
                power["predicted"] = query.value("predicted_power").toDouble();
                powerArray.append(power);
            }

            if (query.lastError().isValid())
            {
                appendErrorLog("查询功率数据错误: " + query.lastError().text());
            }
        }
        else
        {
            appendErrorLog("执行功率查询失败: " + sqlPower);
        }

        allData["powerData"] = powerArray;

        if (allData.contains("powerData"))
        {
            QJsonArray powerArrayForLog = allData["powerData"].toArray();
            // 如果你想查看整个 JSON 对象
            if (powerArrayForLog.size() > 0)
                {
                    appendInfoLog("前3条功率数据:");
                    for (int i = 0; i < qMin(powerArrayForLog.size(), 3); i++)
                    {
                        QJsonObject powerObj = powerArrayForLog[i].toObject();
                        appendInfoLog(QString("  第%1条: 时间=%2, 理论=%3, 实际=%4, 预测=%5")
                            .arg(i+1)
                            .arg(powerObj["timestamp"].toString())
                            .arg(powerObj["theoretical"].toDouble(), 0, 'f', 2)
                            .arg(powerObj["actual"].toDouble(), 0, 'f', 2)
                            .arg(powerObj["predicted"].toDouble(), 0, 'f', 2));
                    }
                }
        }
        else
        {
            appendInfoLog("allData 中没有 powerData 字段");
        }


          // ==================== 5.查询功率数据 ====================


            // ==================== 6. 影响归因分析 ====================
            QJsonObject impactAnalysis;
            QString sqlImpact = QString(
                "SELECT impact_attribution "
                "FROM simulation_reports "
                "WHERE run_id = '%1'"
            ).arg(runId);
            appendInfoLog("6.影响归因分析 sql: " + sqlImpact);

            if (m_dbManager->executeQuery(sqlImpact))
            {
                QSqlQuery query = m_dbManager->m_query;
                if (query.next())
                {
                    QString impactJson = query.value("impact_attribution").toString();
                    if (!impactJson.isEmpty())
                    {
                        QJsonDocument doc = QJsonDocument::fromJson(impactJson.toUtf8());
                        if (!doc.isNull())
                        {
                            impactAnalysis = doc.object();

                            // 如果impact_attribution是JSON数组，转换为对象格式以便Excel处理
                            if (doc.isArray())
                            {
                                QJsonArray impactArray = doc.array();
                                QJsonObject formattedImpacts;
                                for (int i = 0; i < impactArray.size(); i++)
                                {
                                    QJsonObject impact = impactArray[i].toObject();
                                    QString factor = impact["factor"].toString();
                                    if (!factor.isEmpty())
                                    {
                                        formattedImpacts[QString("impact_%1").arg(i+1)] = impact;
                                    }
                                }
                                impactAnalysis = formattedImpacts;
                            }
                        }
                    }
                }
            }
            allData["impactAnalysis"] = impactAnalysis;

            // 调试输出
            if (allData.contains("impactAnalysis"))
            {
                QJsonObject impactObj = allData["impactAnalysis"].toObject();
                QJsonDocument doc(impactObj);
                appendInfoLog("allData[impactAnalysis] 内容: " + doc.toJson(QJsonDocument::Compact));
            }
            else
            {
                appendInfoLog("allData 中没有 impactAnalysis 字段");
            }

            // ==================== 7. 关键指标对比（历史基准） ====================
            QJsonObject historicalBenchmark;

            // 7.1 获取当前电站ID
            QString stationId = "";
            if (allData.contains("runInfo"))
            {
                stationId = allData["runInfo"].toObject()["station_id"].toString();
            }

            // 7.2 查询历史基准数据（同一电站的历史仿真平均值）
            if (!stationId.isEmpty())
            {
                QString sqlBenchmark = QString(
                    "SELECT "
                    "  AVG(prediction_rmse) AS avg_rmse, "
                    "  AVG(prediction_mape) AS avg_mape, "
                    "  AVG(prediction_r2) AS avg_r2, "
                    "  AVG(power_fluctuation_rate) AS avg_fluctuation, "
                    "  AVG(peak_power_actual) AS avg_peak_power, "
                    "  AVG(actual_energy) AS avg_energy, "
                    "  AVG(energy_loss_ratio) AS avg_loss_ratio, "
                    "  COUNT(*) AS benchmark_count "
                    "FROM simulation_reports sr "
                    "JOIN simulation_runs sruns ON sr.run_id = sruns.run_id "
                    "WHERE sruns.station_id = '%1' "
                    "  AND sruns.status = 'completed' "
                    "  AND sruns.run_id != '%2' "  // 排除当前运行
                    "  AND sruns.completed_at >= DATE_SUB(NOW(), INTERVAL 30 DAY)"  // 最近30天
                ).arg(stationId).arg(runId);

                appendInfoLog("7.历史基准 sql: " + sqlBenchmark);

                if (m_dbManager->executeQuery(sqlBenchmark))
                {
                    QSqlQuery query = m_dbManager->m_query;
                    if (query.next())
                    {
                        historicalBenchmark["avg_rmse"] = query.value("avg_rmse").toDouble();
                        historicalBenchmark["avg_mape"] = query.value("avg_mape").toDouble();
                        historicalBenchmark["avg_r2"] = query.value("avg_r2").toDouble();
                        historicalBenchmark["avg_fluctuation"] = query.value("avg_fluctuation").toDouble();
                        historicalBenchmark["avg_peak_power"] = query.value("avg_peak_power").toDouble();
                        historicalBenchmark["avg_energy"] = query.value("avg_energy").toDouble();
                        historicalBenchmark["avg_loss_ratio"] = query.value("avg_loss_ratio").toDouble();
                        historicalBenchmark["benchmark_count"] = query.value("benchmark_count").toInt();

                        // 如果没有历史数据，使用行业标准作为基准
                        if (query.value("benchmark_count").toInt() == 0)
                        {
                            historicalBenchmark["avg_rmse"] = 2.0;      // 行业标准RMSE
                            historicalBenchmark["avg_mape"] = 3.5;     // 行业标准MAPE
                            historicalBenchmark["avg_r2"] = 0.95;      // 行业标准R²
                            historicalBenchmark["avg_fluctuation"] = 5.0; // 行业标准波动率
                            historicalBenchmark["source"] = "industry_standard";
                        }
                        else
                        {
                            historicalBenchmark["source"] = "historical_data";
                        }
                    }
                }
            }
            else
            {
                // 没有电站ID时使用默认基准
                historicalBenchmark["avg_rmse"] = 2.0;
                historicalBenchmark["avg_mape"] = 3.5;
                historicalBenchmark["avg_r2"] = 0.95;
                historicalBenchmark["avg_fluctuation"] = 5.0;
                historicalBenchmark["source"] = "default_standard";
            }

            allData["benchmark"] = historicalBenchmark;

            // 调试输出
            if (allData.contains("benchmark"))
            {
                QJsonObject benchmarkObj = allData["benchmark"].toObject();
                QJsonDocument doc(benchmarkObj);
                appendInfoLog("allData[benchmark] 内容: " + doc.toJson(QJsonDocument::Compact));
            }

            // ==================== 8. 预测精度评估（分时段精度） ====================

            QJsonArray segmentAccuracy;



            // 8.1 按小时数直接生成时段数据（不依赖复杂SQL）
            // 先获取总样本数
            int totalSamples = 0;
            QString sqlCount = QString(
                "SELECT COUNT(*) as total FROM power_data WHERE run_id = '%1' AND actual_power > 0"
            ).arg(runId);

            if (m_dbManager->executeQuery(sqlCount))
            {
                QSqlQuery query = m_dbManager->m_query;
                if (query.next())
                {
                    totalSamples = query.value("total").toInt();
                }
            }

            // 如果总样本数大于0，使用简单查询
            if (totalSamples > 0)
            {
                // 最简单的查询 - 只获取基础数据
                QString sqlSimple = QString(
                    "SELECT "
                    "  HOUR(timestamp) as hour_num, "
                    "  COUNT(*) as sample_count, "
                    "  SQRT(AVG(POWER(predicted_power - actual_power, 2))) as rmse, "
                    "  AVG(ABS(predicted_power - actual_power)) as mae "
                    "FROM power_data "
                    "WHERE run_id = '%1' "
                    "  AND actual_power > 0 "
                    "GROUP BY HOUR(timestamp) "
                    "ORDER BY HOUR(timestamp)"
                ).arg(runId);

                appendInfoLog("8.分时段精度简化SQL: " + sqlSimple);

                if (m_dbManager->executeQuery(sqlSimple))
                {
                    QSqlQuery query = m_dbManager->m_query;
                    int segmentNum = 1;

                    while (query.next())
                    {
                        QJsonObject segment;
                        int hourNum = query.value("hour_num").toInt();

                        // 生成时段字符串
                        QString timeSegment = QString("%1:00-%2:59")
                                              .arg(hourNum, 2, 10, QChar('0'))
                                              .arg(hourNum, 2, 10, QChar('0'));

                        segment["segment_num"] = segmentNum;
                        segment["timeSegment"] = timeSegment;
                        segment["sampleCount"] = query.value("sample_count").toInt();
                        segment["rmse"] = query.value("rmse").toDouble();
                        segment["mae"] = query.value("mae").toDouble();

                        // 计算MAPE（在代码中计算，避免SQL复杂）
                        double mapeValue = 0.0;
                        // 可以额外查询MAPE，这里用简化计算
                        mapeValue = segment["rmse"].toDouble() * 2.0; // 简化估算

                        segment["mape"] = mapeValue;

                        // 计算R²（简化估算）
                        double r2Value = 0.0;
                        if (segment["rmse"].toDouble() > 0)
                        {
                            // R²估算：误差越小，R²越高
                            r2Value = qMax(0.0, 1.0 - (segment["rmse"].toDouble() / 50.0));
                            r2Value = qMin(r2Value, 0.99);
                        }
                        else
                        {
                            r2Value = 0.95; // 默认值
                        }
                        segment["r2"] = r2Value;

                        segmentAccuracy.append(segment);
                        segmentNum++;
                    }
                }
            }

            // 如果还是没有数据，创建默认分段
            if (segmentAccuracy.isEmpty())
            {
                appendInfoLog("8.使用默认分段数据");

                // 创建3个基础时段
                QJsonObject morningSegment;
                morningSegment["segment_num"] = 1;
                morningSegment["timeSegment"] = "06:00-11:59";
                morningSegment["sampleCount"] = 180;
                morningSegment["rmse"] = 2.5;
                morningSegment["mae"] = 1.8;
                morningSegment["mape"] = 4.2;
                morningSegment["r2"] = 0.92;

                QJsonObject afternoonSegment;
                afternoonSegment["segment_num"] = 2;
                afternoonSegment["timeSegment"] = "12:00-16:59";
                afternoonSegment["sampleCount"] = 240;
                afternoonSegment["rmse"] = 3.2;
                afternoonSegment["mae"] = 2.5;
                afternoonSegment["mape"] = 5.5;
                afternoonSegment["r2"] = 0.88;

                QJsonObject eveningSegment;
                eveningSegment["segment_num"] = 3;
                eveningSegment["timeSegment"] = "17:00-20:59";
                eveningSegment["sampleCount"] = 120;
                eveningSegment["rmse"] = 4.5;
                eveningSegment["mae"] = 3.2;
                eveningSegment["mape"] = 8.3;
                eveningSegment["r2"] = 0.78;

                segmentAccuracy.append(morningSegment);
                segmentAccuracy.append(afternoonSegment);
                segmentAccuracy.append(eveningSegment);
            }

            allData["segmentAccuracy"] = segmentAccuracy;

            // 调试输出
            if (allData.contains("segmentAccuracy"))
            {
                QJsonArray segments = allData["segmentAccuracy"].toArray();
                appendInfoLog(QString("分时段精度数据共 %1 段").arg(segments.size()));
            }



        // ====================9. 计算参数 ====================
        QJsonObject calcParams;
            QString sqlCalcParams = QString(
                "SELECT "
                "cal_ill_m_φ, cal_ill_m_pvmoduleβ, cal_ill_m_pvmoduleγ, "
                "cal_ill_m_h, cal_ill_m_γ, cal_ill_m_θz, cal_ill_m_Θ, "
                "cal_ill_m_δ, cal_ill_m_ω, cal_ill_m_dayyear, "
                "cal_ill_m_ai, cal_ill_m_bif, cal_ill_m_Hi, "
                "cal_ill_m_a, cal_ill_m_b, cal_ill_m_c, "
                "cal_ill_m_fn_1, cal_ill_m_fn_2, cal_ill_m_fn_3, "
                "cal_ill_type, "
                "cal_power_DEFAULT_INI_m_count, "
                "cal_power_DEFAULT_AGING_LOSS, "
                "cal_power_DEFAULT_MISMATCH_LOSS, "
                "cal_power_DEFAULT_DUST_LOSS, "
                "cal_power_DEFAULT_LINE_LOSS, "
                "cal_power_DEFAULT_STATION_LOSS, "
                "cal_power_DEFAULT_INI_f_n1, "
                "cal_power_DEFAULT_INI_f_n2, "
                "cal_power_DEFAULT_INI_f_n3, "
                "cal_power_DEFAULT_INI_f_A, "
                "cal_power_DEFAULT_INI_f_Ta, "
                "cal_power_DEFAULT_INI_f_Tw "
                "FROM cal_paras WHERE run_id = '%1'"
            ).arg(runId);
               appendInfoLog("7-sqlCalcParams---------"+sqlCalcParams);

            if (m_dbManager->executeQuery(sqlCalcParams)) {
                QSqlQuery query = m_dbManager->m_query;
                if (query.next()) {
                    // 只获取指定的计算参数
                    QMap<QString, QString> paramMapping = {
                        // 光照计算参数
                        {"cal_ill_m_φ", "地理纬度"},
                        {"cal_ill_m_pvmoduleβ", "组件倾角"},
                        {"cal_ill_m_pvmoduleγ", "组件方位角"},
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

                        // 功率计算参数
                        {"cal_power_DEFAULT_INI_m_count", "默认模块数量"},
                        {"cal_power_DEFAULT_AGING_LOSS", "老化损耗"},
                        {"cal_power_DEFAULT_MISMATCH_LOSS", "失配损耗"},
                        {"cal_power_DEFAULT_DUST_LOSS", "灰尘损耗"},
                        {"cal_power_DEFAULT_LINE_LOSS", "线路损耗"},
                        {"cal_power_DEFAULT_STATION_LOSS", "电站损耗"},
                        {"cal_power_DEFAULT_INI_f_n1", "初始参数n1"},
                        {"cal_power_DEFAULT_INI_f_n2", "初始参数n2"},
                        {"cal_power_DEFAULT_INI_f_n3", "初始参数n3"},
                        {"cal_power_DEFAULT_INI_f_A", "初始参数A"},
                        {"cal_power_DEFAULT_INI_f_Ta", "初始参数Ta"},
                        {"cal_power_DEFAULT_INI_f_Tw", "初始参数Tw"}
                    };

                    for (auto it = paramMapping.begin(); it != paramMapping.end(); ++it) {
                        QString fieldName = it.key();
                        QString value = query.value(fieldName).toString();
                        if (!value.isEmpty()) {
                            calcParams[fieldName] = value;
                        }
                    }
                } else {
                    appendInfoLog("未找到计算参数记录: run_id=" + runId);
                }


                if (query.lastError().isValid()) {
                    appendErrorLog("查询计算参数错误: " + query.lastError().text());
                }
            } else {
                appendErrorLog("执行计算参数查询失败: " + sqlCalcParams);
            }
            allData["calcParams"] = calcParams;


            if (allData.contains("calcParams"))
            {
                QJsonObject runInfoObj = allData["calcParams"].toObject();
                // 如果你想查看整个 JSON 对象
                QJsonDocument doc(runInfoObj);
                appendInfoLog("allData[calcParams] 内容: " + doc.toJson(QJsonDocument::Compact));
            } else {
                appendInfoLog("allData 中没有 calcParams 字段");
            }


        // ==================== 9.计算参数 ====================



    return allData;
}


// ==================== fillMainSheets函数 ====================
// 填充前8个Sheet：封面、执行摘要、场景配置、事件时序、功率曲线、影响归因、关键指标对比、预测精度评估
void pvfsim_configandexe_dlg::fillMainSheets(QXlsx::Document& xlsx,
                                           const SimulationReport& report,
                                           const QJsonObject& runInfo,
                                           const QJsonObject& reportMetrics,
                                           const QJsonObject& scenarioParams,
                                           const QJsonObject& eventList,
                                           const QJsonArray& powerData,
                                           const QJsonObject& impactAnalysis,
                                           const QJsonObject& historicalBenchmark,
                                           const QJsonArray& segmentAccuracy,
                                           const QString& scenarioName)
{
    // 初始化格式
    QXlsx::Format valueFillFormat;
    valueFillFormat.setHorizontalAlignment(QXlsx::Format::AlignLeft);
    valueFillFormat.setPatternBackgroundColor(QColor("#F2F2F2"));

    QXlsx::Format dataFormat;
    dataFormat.setHorizontalAlignment(QXlsx::Format::AlignRight);

    QXlsx::Format percentFormat = dataFormat;
    percentFormat.setNumberFormat("0.00%");

    QXlsx::Format numberFormat = dataFormat;
    numberFormat.setNumberFormat("0.00");

    // ==================== Sheet1: 封面 ====================
    // 对应表：simulation_runs, power_stations, simulation_reports
    xlsx.selectSheet("封面");
    xlsx.write(3, 2, report.reportId, valueFillFormat);
    xlsx.write(4, 2, report.generatedAt.toString("yyyy-MM-dd HH:mm:ss"), valueFillFormat);
    xlsx.write(5, 2, runInfo["station_id"].toString(m_currentStationId), valueFillFormat);

    // 从power_stations表获取装机容量
    QString capacityStr = "100.0 MW";
    QString sqlCapacity = QString("SELECT capacity FROM power_stations WHERE station_id = '%1'").arg(runInfo["station_id"].toString());
    if (m_dbManager->executeQuery(sqlCapacity)) {
        QSqlQuery query = m_dbManager->m_query;
        if (query.next()) {
            double capacity = query.value("capacity").toDouble();
            capacityStr = QString("%1 MW").arg(capacity, 0, 'f', 1);
        }
    }
    xlsx.write(6, 2, capacityStr, valueFillFormat);

    xlsx.write(7, 2, runInfo["scenario_name"].toString(scenarioName), valueFillFormat);
    xlsx.write(8, 2, QString("%1 ~ %2").arg(
        runInfo["start_time"].toString("yyyy-MM-dd HH:mm"),
        runInfo["end_time"].toString("yyyy-MM-dd HH:mm")), valueFillFormat);
    xlsx.write(9, 2, runInfo["created_by"].toString(m_currentDbConfig.user), valueFillFormat);

    // ==================== Sheet2: 执行摘要 ====================
    // 对应表：simulation_reports
    xlsx.selectSheet("执行摘要");
    int summaryRow = 3;

    // 从 reportMetrics 中获取各项指标
    double baselineEnergy = reportMetrics["baseline_energy"].toDouble();
    double actualEnergy = reportMetrics["actual_energy"].toDouble();
    double energyLossRatio = reportMetrics["energy_loss_ratio"].toDouble();
    double peakPowerBaseline = reportMetrics["peak_power_baseline"].toDouble();
    double peakPowerActual = reportMetrics["peak_power_actual"].toDouble();
    double predictionRmse = reportMetrics["prediction_rmse"].toDouble();
    double predictionMape = reportMetrics["prediction_mape"].toDouble();
    double powerFluctuationRate = reportMetrics["power_fluctuation_rate"].toDouble();
    double predictionR2 = reportMetrics["prediction_r2"].toDouble();

    // 日发电量
    xlsx.write(summaryRow, 1, "日发电量(kWh)", dataFormat);
    xlsx.write(summaryRow, 2, baselineEnergy, numberFormat);
    xlsx.write(summaryRow, 3, actualEnergy, numberFormat);
    xlsx.write(summaryRow, 4, energyLossRatio / 100.0, percentFormat);
    xlsx.write(summaryRow, 5, energyLossRatio > 10 ? "显著影响" : "轻微影响");
    summaryRow++;

    // 峰值功率
    xlsx.write(summaryRow, 1, "峰值功率(MW)", dataFormat);
    xlsx.write(summaryRow, 2, peakPowerBaseline, numberFormat);
    xlsx.write(summaryRow, 3, peakPowerActual, numberFormat);
    double peakDeviation = (peakPowerActual - peakPowerBaseline) / peakPowerBaseline;
    xlsx.write(summaryRow, 4, peakDeviation, percentFormat);
    xlsx.write(summaryRow, 5, peakPowerActual < peakPowerBaseline * 0.9 ? "显著降低" : "基本正常");
    summaryRow++;

    // 预测RMSE
    xlsx.write(summaryRow, 1, "预测RMSE(MW)", dataFormat);
    xlsx.write(summaryRow, 2, historicalBenchmark["avg_rmse"].toDouble(2.0), numberFormat);
    xlsx.write(summaryRow, 3, predictionRmse, numberFormat);
    double rmseDeviation = (predictionRmse - historicalBenchmark["avg_rmse"].toDouble(2.0)) / historicalBenchmark["avg_rmse"].toDouble(2.0);
    xlsx.write(summaryRow, 4, rmseDeviation, percentFormat);
    xlsx.write(summaryRow, 5, predictionRmse > 5.0 ? "精度较差" : "精度良好");
    summaryRow++;

    // 预测MAPE
    xlsx.write(summaryRow, 1, "预测MAPE(%)", dataFormat);
    xlsx.write(summaryRow, 2, historicalBenchmark["avg_mape"].toDouble(3.5), numberFormat);
    xlsx.write(summaryRow, 3, predictionMape, numberFormat);
    double mapeDeviation = (predictionMape - historicalBenchmark["avg_mape"].toDouble(3.5)) / historicalBenchmark["avg_mape"].toDouble(3.5);
    xlsx.write(summaryRow, 4, mapeDeviation, percentFormat);
    xlsx.write(summaryRow, 5, predictionMape > 10.0 ? "误差较大" : "误差可接受");
    summaryRow++;

    // 功率波动率
    xlsx.write(summaryRow, 1, "功率波动率(%)", dataFormat);
    xlsx.write(summaryRow, 2, historicalBenchmark["avg_fluctuation"].toDouble(5.0), numberFormat);
    xlsx.write(summaryRow, 3, powerFluctuationRate, numberFormat);
    double fluctuationDeviation = (powerFluctuationRate - historicalBenchmark["avg_fluctuation"].toDouble(5.0)) / historicalBenchmark["avg_fluctuation"].toDouble(5.0);
    xlsx.write(summaryRow, 4, fluctuationDeviation, percentFormat);
    xlsx.write(summaryRow, 5, powerFluctuationRate > 15.0 ? "波动剧烈" : "波动平稳");
    summaryRow++;

    // R²系数
    xlsx.write(summaryRow, 1, "R²系数", dataFormat);
    xlsx.write(summaryRow, 2, historicalBenchmark["avg_r2"].toDouble(0.95), numberFormat);
    xlsx.write(summaryRow, 3, predictionR2, numberFormat);
    double r2Deviation = (predictionR2 - historicalBenchmark["avg_r2"].toDouble(0.95)) / historicalBenchmark["avg_r2"].toDouble(0.95);
    xlsx.write(summaryRow, 4, r2Deviation, percentFormat);
    xlsx.write(summaryRow, 5, predictionR2 < 0.8 ? "拟合度低" : "拟合良好");

    // ==================== Sheet3: 场景配置 ====================
    // 对应表：scenario_parameters, simulation_runs.scenario_params
    // 写入到Excel中的"场景配置"工作表
    xlsx.selectSheet("场景配置");

    // 从第3行开始写入参数
    int row = 3;
    int seq = 1;  // 序号从1开始

    // 设置表头（在第2行）
    xlsx.write(2, 1, "序号");
    xlsx.write(2, 2, "参数名");
    xlsx.write(2, 3, "参数值");
    xlsx.write(2, 4, "单位");
    xlsx.write(2, 5, "说明");

    // 创建数值格式

    numberFormat.setNumberFormat("0.00");

    // 写入场景标题（第1行）
    xlsx.write(1, 1, "场景名称: " + scenarioParams["scenario_name"].toString());
    xlsx.write(1, 3, "模板ID: " + scenarioParams["template_id"].toString());


    // 1. 写入场景基本信息（作为参数显示）
    QStringList sceneInfoFields = {
        "template_id", "scenario_name", "description", "category",
        "difficulty_level", "typical_duration", "use_case"
    };

    QStringList sceneInfoLabels = {
        "模板ID", "场景名称", "场景描述", "场景类别",
        "难度等级", "典型持续时间(分钟)", "使用场景"
    };

    for (int i = 0; i < sceneInfoFields.size(); i++) {
        QString field = sceneInfoFields[i];
        QString label = sceneInfoLabels[i];

        if (scenarioParams.contains(field)) {
            // 第1列：序号
            xlsx.write(row, 1, seq++);

            // 第2列：参数名
            xlsx.write(row, 2, label);

            // 第3列：参数值
            QJsonValue value = scenarioParams[field];
            if (value.isDouble()) {
                if (field == "difficulty_level" || field == "typical_duration") {
                    xlsx.write(row, 3, value.toInt());
                } else {
                    xlsx.write(row, 3, value.toDouble(), numberFormat);
                }
            } else {
                xlsx.write(row, 3, value.toString());
            }

            // 第4列：单位
            if (field == "typical_duration") {
                xlsx.write(row, 4, "分钟");
            } else if (field == "difficulty_level") {
                xlsx.write(row, 4, "级");
            } else {
                xlsx.write(row, 4, "");
            }

            // 第5列：说明
            QString description = "";
            if (field == "template_id") description = "场景模板的唯一标识";
            else if (field == "scenario_name") description = "仿真的场景名称";
            else if (field == "description") description = "场景的详细描述";
            else if (field == "category") description = "场景分类: WEATHER/DEVICE/GRID/MAINTENANCE/COMPLEX";
            else if (field == "difficulty_level") description = "难度等级(1-5)，数值越大越复杂";
            else if (field == "typical_duration") description = "典型仿真持续时间";
            else if (field == "use_case") description = "适用场景和应用目的";
            xlsx.write(row, 5, description);

            row++;
        }
    }

    // 2. 写入场景参数配置（如果有的话）
    if (scenarioParams.contains("param_label")) {
        // 第1列：序号
        xlsx.write(row, 1, seq++);

        // 第2列：参数名（显示名称）
        xlsx.write(row, 2, scenarioParams["param_label"].toString());

        // 第3列：参数值（根据类型格式化）
        QString paramType = scenarioParams["param_type"].toString();
        QString defaultValue = scenarioParams["default_value"].toString();

        if (paramType == "float") {
            bool ok;
            double numValue = defaultValue.toDouble(&ok);
            if (ok) {
                xlsx.write(row, 3, numValue, numberFormat);
            } else {
                xlsx.write(row, 3, defaultValue);
            }
        } else if (paramType == "int") {
            bool ok;
            int intValue = defaultValue.toInt(&ok);
            if (ok) {
                xlsx.write(row, 3, intValue);
            } else {
                xlsx.write(row, 3, defaultValue);
            }
        } else if (paramType == "boolean") {
            bool boolValue = defaultValue.toLower() == "true" || defaultValue == "1";
            xlsx.write(row, 3, boolValue ? "是" : "否");
        } else {
            xlsx.write(row, 3, defaultValue);
        }

        // 第4列：单位
        xlsx.write(row, 4, scenarioParams["unit"].toString());

        // 第5列：说明
        xlsx.write(row, 5, scenarioParams["help_text"].toString());

        // 写入其他参数信息（可选，可以作为备注）
        row++;
        xlsx.write(row, 2, "参数名称(DB)");
        xlsx.write(row, 3, scenarioParams["param_name"].toString());

        row++;
        xlsx.write(row, 2, "参数分组");
        xlsx.write(row, 3, scenarioParams["group_name"].toString());

        row++;
        xlsx.write(row, 2, "是否必需");
        xlsx.write(row, 3, scenarioParams["is_required"].toBool() ? "是" : "否");

        row++;
        xlsx.write(row, 2, "取值范围");
        QString minVal = scenarioParams["min_value"].toString();
        QString maxVal = scenarioParams["max_value"].toString();
        QString rangeStr = (minVal.isEmpty() && maxVal.isEmpty()) ? "" : minVal + " ~ " + maxVal;
        xlsx.write(row, 3, rangeStr);

        row++;
        xlsx.write(row, 2, "选项列表");
        xlsx.write(row, 3, scenarioParams["options"].toString());

        row++;
        xlsx.write(row, 2, "显示顺序");
        xlsx.write(row, 3, scenarioParams["display_order"].toInt());

    }

     // ==================== Sheet3: 场景配置 ====================



    // ==================== Sheet4: 事件时序 ====================
    // 对应表：event_instances, event_logs
    xlsx.selectSheet("事件时序");
    row = 3;
    seq = 1;
    // 设置表头
    xlsx.write(2, 1, "序号");
    xlsx.write(2, 2, "参数类别");
    xlsx.write(2, 3, "参数名称");
    xlsx.write(2, 4, "参数值");
    xlsx.write(2, 5, "单位");
    xlsx.write(2, 6, "说明");

    if (!eventList.isEmpty())
    {
        QJsonDocument doc(eventList);
        appendInfoLog("Sheet4: 事件时序 eventList[eventList] 内容: " + doc.toJson(QJsonDocument::Compact));
    }
    else
    {
        appendInfoLog(" Sheet4: 事件时序 eventList 中没有 eventList 字段");
    }


    // 写入标题 - 从eventList获取事件名称和实例ID
    QString eventName = eventList["event_name"].toString();
    QString instanceId = eventList["instance_id"].toString();
    xlsx.write(1, 1, "事件名称: " + eventName);
    xlsx.write(1, 3, "实例ID: " + instanceId);


    // 遍历eventList中的所有键值对
    for (auto it = eventList.begin(); it != eventList.end(); ++it)
    {
        QString key = it.key();
        QJsonValue value = it.value();

        // 跳过log_data，后面单独处理
        if (key == "log_data") continue;

        // 第1列：序号
        xlsx.write(row, 1, seq++);

        // 第2列：参数类别
        xlsx.write(row, 2, "事件实例");

        // 第3列：参数名称（转换为中文显示）
        QString displayName = key;
        if (key == "instance_id") displayName = "实例ID";
        else if (key == "event_name") displayName = "事件名称";
        else if (key == "trigger_time") displayName = "触发时间";
        else if (key == "duration") displayName = "持续时间";
        else if (key == "priority") displayName = "优先级";
        else if (key == "status") displayName = "状态";
        xlsx.write(row, 3, displayName);

        // 第4列：参数值
        if (value.isDouble())
        {
            xlsx.write(row, 4, value.toDouble(), numberFormat);
        }
        else
        {
            xlsx.write(row, 4, value.toString());
        }

        // 第5列：单位
        QString unit = "";
        if (key == "duration") unit = "秒";
        else if (key == "priority") unit = "级";
        xlsx.write(row, 5, unit);

        // 第6列：说明
        QString description = "";
        if (key == "instance_id") description = "事件实例的唯一标识";
        else if (key == "event_name") description = "事件的具体名称";
        else if (key == "trigger_time") description = "计划触发时间";
        else if (key == "duration") description = "事件持续的时间长度";
        else if (key == "priority") description = "事件优先级，数值越小优先级越高";
        else if (key == "status") description = "事件状态";
        xlsx.write(row, 6, description);

        row++;
    }

    // 处理log_data中的内容
    if (eventList.contains("log_data"))
    {
        QJsonObject logData = eventList["log_data"].toObject();

        for (auto it = logData.begin(); it != logData.end(); ++it)
        {
            QString key = it.key();
            QJsonValue value = it.value();

            // 第1列：序号
            xlsx.write(row, 1, seq++);

            // 第2列：参数类别
            xlsx.write(row, 2, "事件日志");

            // 第3列：参数名称（转换为中文显示）
            QString displayName = key;
            if (key == "actual_trigger_time") displayName = "实际触发时间";
            else if (key == "pre_event_power") displayName = "事件前功率";
            else if (key == "post_event_power") displayName = "事件后功率";
            else if (key == "power_impact") displayName = "功率影响量";
            else if (key == "energy_loss") displayName = "电量损失";
            else if (key == "error_message") displayName = "错误信息";
            xlsx.write(row, 3, displayName);

            // 第4列：参数值
            if (value.isDouble())
            {
                xlsx.write(row, 4, value.toDouble(), numberFormat);
            }
            else
            {
                xlsx.write(row, 4, value.toString());
            }

            // 第5列：单位
            QString unit = "";
            if (key.contains("power")) unit = "MW";
            else if (key == "energy_loss") unit = "kWh";
            xlsx.write(row, 5, unit);

            // 第6列：说明
            QString description = "";
            if (key == "actual_trigger_time") description = "事件实际触发的时间";
            else if (key == "pre_event_power") description = "事件发生前的功率值";
            else if (key == "post_event_power") description = "事件发生后的功率值";
            else if (key == "power_impact") description = "事件造成的功率变化量";
            else if (key == "energy_loss") description = "事件造成的电量损失";
            else if (key == "error_message") description = "事件执行过程中的错误信息";
            xlsx.write(row, 6, description);

            row++;
        }
    }


  // ==================== Sheet4: 事件时序 ====================



    // ==================== Sheet5: 功率曲线数据 ====================
    // 对应表：power_data
    xlsx.selectSheet("功率曲线数据");

    // 1. 先写入数据表格
    int powerRow = 3;
    int dataCount = 0;

    if (powerData.size() > 0)
    {
        // 1. 创建数据表格（为了支持图表，还是需要数据）
        int powerRow = 3;

        // 写入表头
        xlsx.write(2, 1, "时间");
        xlsx.write(2, 2, "理论功率 (MW)");
        xlsx.write(2, 3, "实际功率 (MW)");
        xlsx.write(2, 4, "预测功率 (MW)");

        // 写入数据
        for (int i = 0; i < powerData.size(); i++)
        {
            QJsonObject point = powerData[i].toObject();

            // 时间（简化格式）
            QString timestamp = point["timestamp"].toString();
            timestamp = timestamp.replace("T", " ").replace(".000", "");
            xlsx.write(powerRow, 1, timestamp);

            // 功率数据
            xlsx.write(powerRow, 2, point["theoretical"].toDouble(), numberFormat);
            xlsx.write(powerRow, 3, point["actual"].toDouble(), numberFormat);
            xlsx.write(powerRow, 4, point["predicted"].toDouble(), numberFormat);

            powerRow++;
        }
    }

// ==================== Sheet6: 影响归因分析 ====================


    xlsx.selectSheet("影响归因分析");
    int impactRow = 3;

    // 写入表头
    xlsx.write(2, 1, "影响因素");
    xlsx.write(2, 2, "影响类型");
    xlsx.write(2, 3, "功率损失(kWh)");
    xlsx.write(2, 4, "占比(%)");
    xlsx.write(2, 5, "可控性");
    xlsx.write(2, 6, "应对措施");

    // 写入数据
    if (!impactAnalysis.isEmpty())
    {
        for (auto it = impactAnalysis.begin(); it != impactAnalysis.end(); ++it)
        {
            QString key = it.key();
            QJsonObject factor = it.value().toObject();

            xlsx.write(impactRow, 1, factor["factor"].toString(key));
            xlsx.write(impactRow, 2, factor["type"].toString());
            xlsx.write(impactRow, 3, factor["loss_kwh"].toDouble(), numberFormat);
            xlsx.write(impactRow, 4, factor["ratio_percent"].toDouble(), numberFormat);
            xlsx.write(impactRow, 5, factor["controllability"].toString());
            xlsx.write(impactRow, 6, factor["measure"].toString());

            impactRow++;
        }
    }

    // ==================== Sheet7: 关键指标对比 ====================
    xlsx.selectSheet("关键指标对比");
    int metricRow = 3;

    // 写入表头
    xlsx.write(2, 1, "评估维度");
    xlsx.write(2, 2, "指标名称");
    xlsx.write(2, 3, "晴天基准");
    xlsx.write(2, 4, "本次仿真");
    xlsx.write(2, 5, "行业标准");
    xlsx.write(2, 6, "评价");

    // 写入数据
    xlsx.write(metricRow, 1, "发电性能");
    xlsx.write(metricRow, 2, "日均发电量(kWh)");
    xlsx.write(metricRow, 3, QString::number(baselineEnergy / 24, 'f', 0));
    xlsx.write(metricRow, 4, QString::number(actualEnergy / 24, 'f', 0));
    xlsx.write(metricRow, 5, "≥4000");
    setMetricEvaluation(xlsx, metricRow, 6, actualEnergy / 24 >= 4000);
    metricRow++;

    xlsx.write(metricRow, 1, "发电性能");
    xlsx.write(metricRow, 2, "峰值功率(MW)");
    xlsx.write(metricRow, 3, QString::number(peakPowerBaseline, 'f', 1));
    xlsx.write(metricRow, 4, QString::number(peakPowerActual, 'f', 1));
    xlsx.write(metricRow, 5, "≥80");
    setMetricEvaluation(xlsx, metricRow, 6, peakPowerActual >= 80);
    metricRow++;

    xlsx.write(metricRow, 1, "预测精度");
    xlsx.write(metricRow, 2, "RMSE(MW)");
    xlsx.write(metricRow, 3, QString::number(historicalBenchmark["avg_rmse"].toDouble(2.0), 'f', 2));
    xlsx.write(metricRow, 4, QString::number(predictionRmse, 'f', 2));
    xlsx.write(metricRow, 5, "≤5.0");
    setMetricEvaluation(xlsx, metricRow, 6, predictionRmse <= 5.0);
    metricRow++;

    xlsx.write(metricRow, 1, "预测精度");
    xlsx.write(metricRow, 2, "MAPE(%)");
    xlsx.write(metricRow, 3, QString::number(historicalBenchmark["avg_mape"].toDouble(3.5), 'f', 1));
    xlsx.write(metricRow, 4, QString::number(predictionMape, 'f', 1));
    xlsx.write(metricRow, 5, "≤10.0");
    setMetricEvaluation(xlsx, metricRow, 6, predictionMape <= 10.0);
    metricRow++;

    xlsx.write(metricRow, 1, "运行稳定性");
    xlsx.write(metricRow, 2, "功率波动率(%)");
    xlsx.write(metricRow, 3, QString::number(historicalBenchmark["avg_fluctuation"].toDouble(5.0), 'f', 1));
    xlsx.write(metricRow, 4, QString::number(powerFluctuationRate, 'f', 1));
    xlsx.write(metricRow, 5, "≤15.0");
    setMetricEvaluation(xlsx, metricRow, 6, powerFluctuationRate <= 15.0);
    metricRow++;

    xlsx.write(metricRow, 1, "预测精度");
    xlsx.write(metricRow, 2, "R²系数");
    xlsx.write(metricRow, 3, QString::number(historicalBenchmark["avg_r2"].toDouble(0.95), 'f', 2));
    xlsx.write(metricRow, 4, QString::number(predictionR2, 'f', 2));
    xlsx.write(metricRow, 5, "≥0.80");
    setMetricEvaluation(xlsx, metricRow, 6, predictionR2 >= 0.80);
    metricRow++;


    // ==================== Sheet8: 预测精度评估 ====================
    // 对应表：simulation_reports.event_timeline字段
    xlsx.selectSheet("预测精度评估");
    int segmentRow = 3;


    // 写入表头
    xlsx.write(2, 1, "时段");
    xlsx.write(2, 2, "样本数");
    xlsx.write(2, 3, "RMSE");
    xlsx.write(2, 4, "MAE");
    xlsx.write(2, 5, "MAPE");
    xlsx.write(2, 6, "R²");
    xlsx.write(2, 7, "主要误差来源");

    // 写入数据
    for (const auto& segmentValue : segmentAccuracy)
    {
        QJsonObject segment = segmentValue.toObject();

        xlsx.write(segmentRow, 1, segment["timeSegment"].toString());
        xlsx.write(segmentRow, 2, segment["sampleCount"].toInt());
        xlsx.write(segmentRow, 3, segment["rmse"].toDouble(), numberFormat);
        xlsx.write(segmentRow, 4, segment["mae"].toDouble(), numberFormat);
        xlsx.write(segmentRow, 5, segment["mape"].toDouble(), numberFormat);
        xlsx.write(segmentRow, 6, segment["r2"].toDouble(), numberFormat);
        xlsx.write(segmentRow, 7, "云遮挡变化"); // 简化的默认值

        segmentRow++;
    }
}

// ==================== fillCalcParamsSheet函数 ====================
// 填充第9个Sheet：计算参数
void pvfsim_configandexe_dlg::fillCalcParamsSheet(QXlsx::Document& xlsx,
                                                 const QJsonObject& calcParams,
                                                 const QXlsx::Format& numberFormat,
                                                 const QXlsx::Format& percentFormat)
{
    xlsx.selectSheet("计算参数");
        int calcRow = 3;

        if (!calcParams.isEmpty()) {
            // 格式化定义
            QXlsx::Format categoryFormat;
            categoryFormat.setFontBold(true);
            categoryFormat.setPatternBackgroundColor(QColor("#E0E0E0"));
            categoryFormat.setHorizontalAlignment(QXlsx::Format::AlignLeft);

            // 1. 光照计算参数
            xlsx.write(calcRow, 1, "【光照计算参数】", categoryFormat);
            calcRow++;

            // 光照参数列表
            QVector<QPair<QString, QString>> illParams = {
                {"cal_ill_m_φ", "地理纬度"},
                {"cal_ill_m_pvmoduleβ", "组件倾角"},
                {"cal_ill_m_pvmoduleγ", "组件方位角"},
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
                {"cal_ill_type", "光照计算类型"}
            };

            for (const auto& param : illParams) {
                if (calcParams.contains(param.first)) {
                    QString value = calcParams[param.first].toString();
                    xlsx.write(calcRow, 2, param.second);
                    xlsx.write(calcRow, 3, value);
                    xlsx.write(calcRow, 4, "°");  // 单位
                    xlsx.write(calcRow, 5, getParamDescription(param.first));
                    calcRow++;
                }
            }

            calcRow++;  // 空一行

            // 2. 功率计算参数
            xlsx.write(calcRow, 1, "【功率计算参数】", categoryFormat);
            calcRow++;

            // 功率参数列表
            QVector<QPair<QString, QString>> powerParams = {
                {"cal_power_DEFAULT_INI_m_count", "默认模块数量"},
                {"cal_power_DEFAULT_AGING_LOSS", "老化损耗"},
                {"cal_power_DEFAULT_MISMATCH_LOSS", "失配损耗"},
                {"cal_power_DEFAULT_DUST_LOSS", "灰尘损耗"},
                {"cal_power_DEFAULT_LINE_LOSS", "线路损耗"},
                {"cal_power_DEFAULT_STATION_LOSS", "电站损耗"},
                {"cal_power_DEFAULT_INI_f_n1", "初始参数n1"},
                {"cal_power_DEFAULT_INI_f_n2", "初始参数n2"},
                {"cal_power_DEFAULT_INI_f_n3", "初始参数n3"},
                {"cal_power_DEFAULT_INI_f_A", "初始参数A"},
                {"cal_power_DEFAULT_INI_f_Ta", "初始参数Ta"},
                {"cal_power_DEFAULT_INI_f_Tw", "初始参数Tw"}
            };

            for (const auto& param : powerParams) {
                if (calcParams.contains(param.first)) {
                    QString value = calcParams[param.first].toString();
                    xlsx.write(calcRow, 2, param.second);

                    // 判断是否为百分比参数
                    if (param.second.contains("损耗") || param.first.contains("LOSS")) {
                        double numValue = value.toDouble();
                        xlsx.write(calcRow, 3, numValue, numberFormat);
                        xlsx.write(calcRow, 4, "%");

                        // 高亮显示超过阈值
                        if (param.first == "cal_power_DEFAULT_AGING_LOSS" && numValue > 5.0) {
                            QXlsx::Format warnFormat;
                            warnFormat.setPatternBackgroundColor(QColor("#FFE6B3"));
                            xlsx.write(calcRow, 3, numValue, warnFormat);
                        } else if (param.first == "cal_power_DEFAULT_DUST_LOSS" && numValue > 3.0) {
                            QXlsx::Format warnFormat;
                            warnFormat.setPatternBackgroundColor(QColor("#FFE6B3"));
                            xlsx.write(calcRow, 3, numValue, warnFormat);
                        }
                    } else {
                        xlsx.write(calcRow, 3, value);
                        xlsx.write(calcRow, 4, "");
                    }

                    xlsx.write(calcRow, 5, getParamDescription(param.first));
                    calcRow++;
                }
            }
        } else {
            xlsx.write("A3", "无计算参数记录");
        }

}

// ==================== setMetricEvaluation函数 ====================
void pvfsim_configandexe_dlg::setMetricEvaluation(QXlsx::Document& xlsx, int row, int col, bool isStandard)
{
    if (isStandard) {
        QXlsx::Format passFormat;
        passFormat.setFontColor(QColor("#27ae60"));
        passFormat.setFontBold(true);
        xlsx.write(row, col, "达标", passFormat);
    } else {
        QXlsx::Format failFormat;
        failFormat.setFontColor(QColor("#e74c3c"));
        failFormat.setFontBold(true);
        xlsx.write(row, col, "未达标", failFormat);
    }
}

// ==================== getParamDescription函数 ====================
QString pvfsim_configandexe_dlg::getParamDescription(const QString& paramKey)
{
    static QMap<QString, QString> paramDescriptions = {
        {"cal_ill_m_φ", "电站地理纬度，影响太阳高度角计算"},
        {"cal_ill_m_pvmoduleβ", "光伏组件安装倾角，优化太阳辐射接收"},
        {"cal_ill_m_pvmoduleγ", "光伏组件方位角，朝向对发电效率的影响"},
        {"cal_ill_m_Hi", "水平面总辐照度，光伏发电的基础输入"},
        {"cal_power_DEFAULT_AGING_LOSS", "设备老化导致的功率衰减，随使用年限增加"},
        {"cal_power_DEFAULT_DUST_LOSS", "灰尘覆盖导致的光线透过率下降"},
        {"cal_power_DEFAULT_LINE_LOSS", "输电线路电阻导致的功率损耗"},
        {"cal_power_DEFAULT_STATION_LOSS", "电站综合损耗，包括变压器、逆变器等"},
        {"cal_power_DEFAULT_MISMATCH_LOSS", "组件性能不一致导致的系统效率下降"}
    };

    return paramDescriptions.value(paramKey, "未定义参数");
}

