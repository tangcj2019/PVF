#ifndef PVFSIM_CONFIGANDEXE_DLG_H
#define PVFSIM_CONFIGANDEXE_DLG_H

#include <QDialog>
#include <QSplitter>
#include <QComboBox>
#include <QDateTimeEdit>
#include <QLineEdit>
#include <QTextEdit>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QLabel>
#include <QFrame>
#include <QTableWidget>
#include <QProgressBar>
#include <QCheckBox>
#include <QSpinBox>
#include <QDoubleSpinBox>
#include <QScrollArea>
#include <QMap>
#include <QVector>
#include <QTimer>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QFileDialog>
#include <memory>

// Qt Charts
#include <QtCharts/QChartView>
#include <QtCharts/QChart>
#include <QtCharts/QLineSeries>
#include <QtCharts/QValueAxis>
#include <QtCharts/QDateTimeAxis>
#include "scene3dmanager.h"
#include "xlsxdocument.h"
#include "xlsxformat.h"


#include "database_config_interface.h"
#include "db_mysql_mng.h"
#include "logger.h"

QT_CHARTS_USE_NAMESPACE
class db_mysql_mng;
namespace Ui {
class pvfsim_configandexe_dlg;
}

// ============================================
// 场景参数结构体
// ============================================
struct ScenarioParameter {
    QString paramId;
    QString paramName;
    QString paramLabel;
    QString paramType;      // int/float/string/boolean/datetime
    QString unit;
    double minValue;
    double maxValue;
    QString defaultValue;
    QString options;        // 下拉选项，逗号分隔
    bool isRequired;
    int displayOrder;
    QString groupName;
    QString helpText;
    QVariant currentValue;
};

// ============================================
// 场景模板结构体
// ============================================
struct ScenarioTemplate {
    QString templateId;
    QString scenarioName;
    QString category;
    QString description;
    int difficultyLevel;
    int typicalDuration;
    QString useCase;
    bool isActive;
};

// ============================================
// 功率预测参数结构体
// ============================================
struct PowerPredictionParameter {
    QString paramId;
    QString paramName;
    QString paramLabel;
    QString paramType;      // int/float/string/boolean/datetime
    QString unit;
    QString defaultValue;
    QString helpText;
    QVariant currentValue;
};

// ============================================
// 仿真运行记录结构体
// ============================================
struct SimulationRun {
    QString runId;
    QString runName;
    QString templateId;
    QString stationId;
    QDateTime startTime;
    QDateTime endTime;
    int timeStep;
    int speedFactor;
    QJsonObject scenarioParams;
    QJsonObject powerPredictionParams;
    QString status;
    double progress;
    QString createdBy;
    QDateTime createdAt;
};

// ============================================
// 事件实例结构体
// ============================================
struct EventInstance {
    QString instanceId;
    QString runId;
    QString typeId;
    QString eventName;
    QDateTime triggerTime;
    int duration;
    int priority;
    QJsonObject parameters;
    QString status;
};
// ============================================
// 事件参数结构体
// ============================================
struct EventParameter {
    QString paramId;
    QString typeId;
    QString paramName;
    QString paramLabel;
    QString paramType;
    QString unit;
    double minValue;
    double maxValue;
    QString defaultValue;
    QString options;
    bool isRequired;
    int displayOrder;
    QString validationRule;
    QVariant currentValue;
};

// ============================================
// 事件类型结构体
// ============================================
struct EventType {
    QString typeId;
    QString parentId;
    QString typeName;
    QString category;
    QString impactModel;
    QString description;
    int level; // 1-一级, 2-二级, 3-三级
};


// ============================================
// 仿真报告结构体
// ============================================
struct SimulationReport {
    QString reportId;
    QString runId;
    QString reportName;

    // 核心指标（合并为JSON）
    QJsonObject metrics;           // 包含所有指标数据
    QJsonObject benchmark;         // 历史基准数据
    QJsonObject scenarioParams;    // 场景参数
    QJsonObject calcParams;        // 计算参数

    // 时间序列数据（用JSON存储，避免单独结构体）
    QJsonArray events;             // 事件序列 [{instanceId, typeName, triggerTime, duration, ...}]
    QJsonArray powerData;          // 功率数据 [{timestamp, theoretical, actual, predicted, ...}]
    QJsonArray impactAnalysis;     // 影响分析 [{factor, loss_kwh, ratio_percent, ...}]
    QJsonArray accuracySegments;   // 精度分段 [{timeSegment, rmse, mae, ...}]

    // 文本内容
    QString conclusions;
    QString recommendations;

    QDateTime generatedAt;
};



// ============================================
// 主对话框类
// ============================================
namespace Ui {
    class pvfsim_configandexe_dlg;
}

class pvfsim_configandexe_dlg : public QDialog, public DatabaseConfigInterface
{
    Q_OBJECT

public:
    explicit pvfsim_configandexe_dlg(QWidget *parent = nullptr);
    ~pvfsim_configandexe_dlg();

    // 数据库接口
    void setDatabaseManager(std::shared_ptr<db_mysql_mng> manager);
    void updateDatabaseConfig(const db_config &newConfig);


signals:
    void simulationStarted(const QString& runId);
    void simulationStopped(const QString& runId);
    void simulationCompleted(const QString& runId);
    void simulationProgress(int progress, const QString& message);
    void reportGenerated(const QString& reportId);



protected:
    bool eventFilter(QObject* obj, QEvent* event) override;
    void resizeEvent(QResizeEvent *event) override;

private slots:
    // UI事件
    void onScenarioComboChanged(int index);
    void onStartTimeChanged(const QDateTime &dt);
    void onEndTimeChanged(const QDateTime &dt);
    void onTimeStepChanged(int value);
    void onSpeedFactorChanged(int value);

    // 按钮事件
    void onStartSimulationClicked();
    void onStopSimulationClicked();
    void onLoadConfigClicked();
    void onSaveConfigClicked();
    void onOpenReportClicked();
    void onExportReportClicked();
    void onClearLogsClicked();
    void onAutoScrollToggled(bool checked);

    // 结果标签页
    void onResultTabChanged(int index);

    // 仿真定时器
    void onSimulationTick();

    // 3D动画
    void onAnimationFrameUpdated(const QJsonObject& frameData);
    void do3DInitOnce();
    void on3DSceneInitialized();

    // 保存记录
    void onSaveSimulationRecordClicked();

    // 数据库状态
    void onDatabaseConnectionChanged(bool connected, db_mysql_mng::ConnectionType type);
    void onAutoRunStatusChanged(bool running, const QString& moduleName);


    // 事件注入相关槽函数
    void onEventCategoryChanged(int index);
    void onEventSubCategoryChanged(int index);
    void onEventTypeChanged(int index);
    void onEventAddClicked();
    void onEventRemoveClicked();
    void onEventLoadConfigClicked();
    void onEventSaveConfigClicked();
    void onEventClearAllClicked();
    void onEventApplyClicked();


    void onPowerConfigClicked();



private:
    // UI组件
    Ui::pvfsim_configandexe_dlg *ui;

    // 3D
    Scene3DManager* m_scene3DManager;
    bool m_3DCoreInited;
    bool m_3DSceneReady;
    QString m_pending3DSceneId;

    // 数据库
    std::shared_ptr<db_mysql_mng> m_dbManager;
    db_config m_currentDbConfig;
    //日志
    std::shared_ptr<Logger> m_logger;

    // 仿真状态
    bool m_isSimulationRunning;
    QTimer* m_simulationTimer;
    int m_simulationProgress;
    QDateTime m_currentSimTime;

    // 当前运行
    QString m_currentRunId;
    QString m_currentTemplateId;
    QString m_currentStationId;
    SimulationRun m_currentRun;

    // 场景数据
    QList<ScenarioTemplate> m_scenarioTemplates;
    QMap<QString, ScenarioTemplate> m_templateIdToScenario;
    QList<ScenarioParameter> m_currentParams;

    // 功率预测参数数据（新增）
    QPushButton* m_btnPowerConfig;
    QList<PowerPredictionParameter> m_powerPredictionParams;
    bool m_isPowerParamsVisible;

    // 图表
    QtCharts::QChart* m_powerChart;
    QtCharts::QChartView* m_powerChartView;
    QtCharts::QLineSeries* m_theoreticalPowerSeries;
    QtCharts::QLineSeries* m_actualPowerSeries;
    QtCharts::QLineSeries* m_predictedPowerSeries;
    QtCharts::QDateTimeAxis* m_timeAxis;
    QtCharts::QValueAxis* m_powerAxis;



    // 场景参数控件
    QMap<QString, QWidget*> m_paramWidgets;
    QMap<QString, QLabel*> m_paramLabels;

    // 功率预测参数控件（新增）
   QMap<QString, QWidget*> m_powerParamWidgets;
   QMap<QString, QLabel*> m_powerParamLabels;

    //系统配置
    QString m_configPath;
    bool m_autoScroll;

    // 常量
    static const int SIMULATION_TICK_INTERVAL = 100;
    static const QString DEFAULT_STATION_ID;

    // 事件管理相关
    QMap<QString, EventType> m_eventTypes;
    QMap<QString, QList<EventParameter>> m_eventParameters;
    QList<EventInstance> m_configuredEvents;
    QList<QString> m_activeEvents;

    // 参数备份（用于场景参数和功率参数切换）
     QJsonObject m_scenarioParamsBackup;


     // 当前选择的事件
     QString m_currentEventCategoryId;   // 一级分类ID
     QString m_currentEventSubCategoryId; // 二级分类ID
     QString m_currentEventTypeId;       // 三级分类ID

     // 事件参数控件
     QMap<QString, QWidget*> m_eventParamWidgets;
     QMap<QString, QLabel*> m_eventParamLabels;





    // UI设置
    void setupSizePolicy();
    void adjustSplitterRatios();
    void setupUI();
    void setupCharts();
    void setupConnections();
    void initializeDatabase();

    // 场景模板
    void loadScenarioTemplates();
    void updateScenarioDescription(const ScenarioTemplate& scenario);
    void loadScenarioParameters(const QString& templateId);
    void loadSavedScenarioParams(const QString& templateId);

    // 功率预测参数（新增）
    void loadPowerPredictionParameters(const QString& templateId);
    void showPowerPredictionParams(bool show = true);
    void createPowerParamWidgets();
    void clearPowerParamWidgets();
    QWidget* createPowerParamWidget(const PowerPredictionParameter& param);
    void savePowerPredictionParams();
    QString getPowerParamsFields();
    QString getPowerParamsValues(const QJsonObject& params);
    QString getPowerParamsUpdate(const QJsonObject& params);
    void createDefaultPowerPredictionParams();


    // 参数控件
    void clearDynamicParamWidgets();
    void createDynamicParamWidgets();
    QWidget* createParamWidget(const ScenarioParameter& param);
    QVariant getParamWidgetValue(const QString& paramName);
    void setParamWidgetValue(const QString& paramName, const QVariant& value);
    QJsonObject collectCurrentParams();
    void applyParamsToWidgets(const QJsonObject& params);

    // 仿真运行
    QString generateRunId();
    bool saveSimulationRun(const SimulationRun& run);
    bool createEventInstances(const QString& runId);
    bool loadSimulationRun(const QString& runId, SimulationRun& run);
    bool updateRunStatus(const QString& runId, const QString& status, double progress);

    // 功率计算
    double calculateCurrentPower();
    double calculateEventImpact(const QString& typeId, const QJsonObject& params);
    double calculateScene01Power(const QJsonObject& params, QJsonObject& state3D);
    double calculateScene02Power(const QJsonObject& params, QJsonObject& state3D);
    double calculateScene03Power(const QJsonObject& params, QJsonObject& state3D);
    double calculateScene04Power(const QJsonObject& params, QJsonObject& state3D);
    double calculateScene05Power(const QJsonObject& params, QJsonObject& state3D);
    double calculateScene06Power(const QJsonObject& params, QJsonObject& state3D);

    double calculateScene08Power(const QJsonObject& params, QJsonObject& state3D);
    double calculateScene09Power(const QJsonObject& params, QJsonObject& state3D);

    // 事件处理
    void checkAndTriggerEvents(const QDateTime& currentTime);
    void triggerEvent(const QString& instanceId, const QString& typeId,
                      const QString& eventName, const QJsonObject& params,
                      int duration, const QDateTime& triggerTime);

    void writeEventImpactToDatabase(const QString& instanceId,
                                    const QDateTime& triggerTime,
                                    double prePower, double postPower,
                                    double impact, double energyLoss);

    // 数据存储
    void ensurePowerDataTable();
    void writePowerToDatabase(const QDateTime& timestamp, double currentPower);
    void refreshPowerChartFromDatabase();
    void refreshEventTableFromDatabase();

    // 仿真报告
    bool exportReportToExcel(SimulationReport report,QString filePath);


   // 新增的辅助函数
   QJsonObject queryAllReportData(QString runId);
   void fillMainSheets(QXlsx::Document& xlsx,
                      const SimulationReport& report,
                      const QJsonObject& runInfo,
                      const QJsonObject& reportMetrics,
                      const QJsonObject& scenarioParams,
                      const QJsonObject& eventList,
                      const QJsonArray& powerData,
                      const QJsonObject& impactAnalysis,
                      const QJsonObject& historicalBenchmark,
                      const QJsonArray& segmentAccuracy,
                      const QString& scenarioName);

   void fillCalcParamsSheet(QXlsx::Document& xlsx,
                           const QJsonObject& calcParams,
                           const QXlsx::Format& numberFormat,
                           const QXlsx::Format& percentFormat);



   void setMetricEvaluation(QXlsx::Document& xlsx, int row, int col, bool isStandard);
   QString getParamDescription(const QString& paramKey);



    // 图表显示
    void displayPowerCurve(const QJsonArray& powerData);
    void displayEventImpactTable(const QString& runId);
   // void clearCharts();

    // 3D场景接口
    void setup3DView();
    void setupScenario3DScene(const QString& templateId);
    void update3DScene(const QJsonObject& state);
    void start3DAnimation();
    void stop3DAnimation();
    void reset3DScene();
    void showEvent(QShowEvent *event) override;

    // 日志
    void appendLog(const QString& level, const QString& message);
    void appendInfoLog(const QString& message);
    void appendWarningLog(const QString& message);
    void appendErrorLog(const QString& message);
    void appendDebugLog(const QString& message);

    // 状态更新
    void updateProgressBar(int value, const QString& message);
    void updateStatusLabel(const QString& status, const QString& color);
    void setSimulationRunning(bool running);

    // 配置文件
    void saveConfigToFile(const QString& filePath);
    void loadConfigFromFile(const QString& filePath);
    QString getDefaultConfigPath();

    // 记录保存
    bool saveSimulationRecord(const QString& recordId);


    // 事件类型管理
    void loadEventTypesFromDatabase();
    void loadEventParametersFromDatabase();
    void populateEventCategoryComboBox();
    void populateEventSubCategoryComboBox(const QString& parentId);
    void populateEventTypeComboBox(const QString& parentId);
    void updateEventDescription(const QString& typeId);
    
    // 事件参数控件
    void clearDynamicEventParamWidgets();
    void createDynamicEventParamWidgets(const QString& typeId);
    QWidget* createEventParamWidget(const EventParameter& param);
    QVariant getEventParamWidgetValue(const QString& paramName);
    void setEventParamWidgetValue(const QString& paramName, const QVariant& value);
    QJsonObject collectCurrentEventParams();
    void applyEventParamsToWidgets(const QJsonObject& params, const QString& typeId);
    
    // 事件配置管理
    void addEventToConfiguration();
    void removeSelectedEvent();
    void clearAllEvents();
    void saveEventConfiguration();
    void loadEventConfiguration();
    bool saveEventsToDatabase();

    // 事件文件操作
    void saveEventConfigurationToFile(const QString& filePath);
    void loadEventConfigurationFromFile(const QString& filePath);
    
    // 事件表格刷新
    void refreshEventConfigurationTable();

    QJsonObject calculateRealMetrics(const QString& runId);
    double predictPower(const QDateTime& predictTime, const QString& runId);
    void  advanceSimulationTime();
    double calculateDynamicEventImpact(const EventInstance& event,
                                                               const QDateTime& currentTime);


private:
    // 气象数据存储
    QStringList m_temperatures;
    QStringList m_airpressures;
    QStringList m_humiditys;
    QStringList m_winddirections;
    QStringList m_windspeeds;
    QStringList m_radiations;
    QStringList m_scatters;
    QStringList m_radiation_fzs;

    // 计算参数
    QString m_cal_ill_type;
    QString m_cal_ill_m_longitude;
    QString m_cal_ill_m_latitude;
    QString m_cal_ill_m_pvmodule_tilt;
    QString m_cal_ill_m_pvmodule_azimuth;
    QString m_cal_ill_m_height;
    QString m_cal_ill_m_azimuth;
    QString m_cal_ill_m_zenith_angle;
    QString m_cal_ill_m_incidence_angle;
    QString m_cal_ill_m_declination;
    QString m_cal_ill_m_hour_angle;
    QString m_cal_ill_m_day_of_year;
    QString m_cal_ill_m_albedo;
    QString m_cal_ill_m_bifacial_factor;
    QString m_cal_ill_m_irradiance;
    QString m_cal_ill_m_area;
    QString m_cal_ill_m_coeff_a;
    QString m_cal_ill_m_coeff_b;
    QString m_cal_ill_m_coeff_c;
    QString m_cal_ill_m_correction_factor1;
    QString m_cal_ill_m_correction_factor2;
    QString m_cal_ill_m_correction_factor3;

    QString m_cal_power_DEFAULT_INI_m_count;
    QString m_cal_power_DEFAULT_AGING_LOSS;
    QString m_cal_power_DEFAULT_MISMATCH_LOSS;
    QString m_cal_power_DEFAULT_DUST_LOSS;
    QString m_cal_power_DEFAULT_LINE_LOSS;
    QString m_cal_power_DEFAULT_STATION_LOSS;
    QString m_cal_power_DEFAULT_INI_f_n1;
    QString m_cal_power_DEFAULT_INI_f_n2;
    QString m_cal_power_DEFAULT_INI_f_n3;
    QString m_cal_power_DEFAULT_INI_f_A;
    QString m_cal_power_DEFAULT_INI_f_Ta;
    QString m_cal_power_DEFAULT_INI_f_Tw;

    // 功率计算系数
    QString m_temperature_coe;
    QString m_airpressure_coe;
    QString m_humidity_coe;
    QString m_winddirection_coe;
    QString m_windspeed_coe;
    QString m_radiation_coe;
    QString m_rainfall_coe;
    QString m_cloudcover_coe;
    QString m_p_coe;
    QString m_weather_coe;
    QString m_k3;
    QString m_latitude_val;  // 默认南京纬度
    QString m_longitude_val;// 默认南京经度
    // 辐射计算使用值
    QVector<double> m_radiationUseValues;
    void setDefaultCalcParameters();




    // 辅助函数声明
    bool loadWeatherData(const QDateTime& time, const QString& stationId);
    bool loadCalcParameters();
    bool loadPowerCoefficients(const QString& stationId);
    double calculatePhysicsPower(const QDateTime& time, const QString& stationId,
                                 const QJsonObject& params = QJsonObject());
    double calculateSolarRadiation(const QDateTime& time);
    double getLatestRadiationValue(const QDateTime& time, const QString& stationId);
    QJsonObject getLatestWeatherData(const QDateTime& time, const QString& stationId);
    void cleanWeatherVars();
    double calculateRadiationWithIrradianceCalculator(
        const QDateTime& time,
        const QString& calIllType,
        double radiationDB,
        double scatter);
    double getCurrentRadiation(const QDateTime& time, const QString& stationId);
    bool prepareRadiationValues(const QDateTime& time, const QString& stationId);

};

#endif // PVFSIM_CONFIGANDEXE_DLG_H
