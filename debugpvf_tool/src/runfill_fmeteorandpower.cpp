#include "runfill_fmeteorandpower.h"
#include <QDebug>
#include <QDateTime>
#include <QTextCodec>
#include <QTime>
#include <QRandomGenerator>
#include <QDir>
#include <QDomDocument>
#include "irradiancecalculator.h"
#include "pvpowercalculator.h"

const int MAX_DAY = 10; // Assume maximum days is 10 days

runfill_fmeteorandpower::runfill_fmeteorandpower()
    : m_dbManager(nullptr)
    , m_databaseConnected(false)
    , m_localfile(nullptr)
    , m_dom(nullptr)
    , m_dailymeteorandpower_timer(nullptr)
    , m_dailyultrashortpower_timer(nullptr)
    , m_dconncurcapacity()
    , m_currenttime_power(0)
    ,m_physical_model()
{
    init();
}

runfill_fmeteorandpower::~runfill_fmeteorandpower()
{
    stop_daily_autorun();
    stop_cycle_autorun();

    if (m_localfile) {
        delete m_localfile;
        m_localfile = nullptr;
    }
    if (m_dom) {
        delete m_dom;
        m_dom = nullptr;
    }

    if (m_dbManager) {
        m_dbManager->closeConnection(db_mysql_mng::TemporaryConnection);
    }
}

// DatabaseConfigInterface implementation
void runfill_fmeteorandpower::setDatabaseManager(std::shared_ptr<db_mysql_mng> manager)
{
    if (m_dbManager)
    {
            m_dbManager->closeConnection(db_mysql_mng::TemporaryConnection);
    }
    m_dbManager = manager;
    if (m_dbManager)
    {

        if (m_dbManager->connectDB(db_mysql_mng::TemporaryConnection)) {
            m_databaseConnected = true;
            qDebug() << "Database manager injected and connected successfully";
        }
    }
}

void runfill_fmeteorandpower::updateDatabaseConfig(const db_config &newConfig)
{
    m_currentDbConfig = newConfig;

    if (m_dbManager) {
        m_dbManager->setConfig(m_currentDbConfig);
        m_dbManager->connectDB(db_mysql_mng::TemporaryConnection);
    }

    qDebug() << "Database configuration updated";
}

void runfill_fmeteorandpower::onDatabaseConnectionChanged(bool connected, db_mysql_mng::ConnectionType type)
{
    m_databaseConnected = connected;

    QString connectionType = (type == db_manager::PersistentConnection) ? "Persistent" : "Temporary";
    QString status = connected ? "connected" : "disconnected";

    qDebug() << QString("Database %1 %2").arg(connectionType).arg(status);
}

void runfill_fmeteorandpower::onAutoRunStatusChanged(bool running, const QString& moduleName)
{
    QString status = running ? "started" : "stopped";
    qDebug() << QString("Auto-run %1 for module: %2").arg(status).arg(moduleName);
}

void runfill_fmeteorandpower::Config()
{
    QString msg;
    try {
        msg = "---runfill_fmeteorandpower::ConfigXml()";
        qDebug() << msg;

        QString filenamePath = QDir::currentPath() + "/config/runfill_fmeteorandpower.config";
        m_localfile = new QFile(filenamePath);
        if (!m_localfile->open(QFile::ReadOnly)) {
            qDebug() << "Failed to open config file:" << filenamePath;
            return;
        }

        m_dom = new QDomDocument();
        if (!m_dom->setContent(m_localfile)) {
            m_localfile->close();
            qDebug() << "Failed to parse config file as XML";
            return;
        }

        // Read database configuration from config file
        m_dbhost = getValue("m_dbhost", "Explain");
        m_dbport = getValue("m_dbport", "Explain");
        m_dbuser = getValue("m_dbuser", "Explain");
        m_dbpassword = getValue("m_dbpassword", "Explain");
        m_dbname = getValue("pvfforecast", "Explain");
        m_dbname = "pvfforecast";
        m_freq = getValue("m_freq", "Explain");
        m_resulttable = getValue("m_resulttable", "Explain");
        m_connname = getValue("m_connname", "Explain");

        // Irradiance calculation parameters
        m_cal_ill_m_longitude = getValue("m_cal_ill_m_longitude", "Explain");
        m_cal_ill_m_pvmodule_tilt = getValue("m_cal_ill_m_pvmodule_tilt", "Explain");
        m_cal_ill_m_pvmodule_azimuth = getValue("m_cal_ill_m_pvmodule_azimuth", "Explain");
        m_cal_ill_m_azimuth = getValue("m_cal_ill_m_azimuth", "Explain");
        m_cal_ill_m_zenith_angle = getValue("m_cal_ill_m_zenith_angle", "Explain");
        m_cal_ill_m_incidence_angle = getValue("m_cal_ill_m_incidence_angle", "Explain");
        m_cal_ill_m_declination = getValue("m_cal_ill_m_declination", "Explain");
        m_cal_ill_m_latitude = getValue("m_cal_ill_m_latitude", "Explain");
        m_cal_ill_m_day_of_year = getValue("m_cal_ill_m_day_of_year", "Explain");
        m_cal_ill_m_albedo = getValue("m_cal_ill_m_albedo", "Explain");
        m_cal_ill_m_bifacial_factor = getValue("m_cal_ill_m_bifacial_factor", "Explain");
        m_cal_ill_m_irradiance = getValue("m_cal_ill_m_irradiance", "Explain");
        m_cal_ill_m_area = getValue("m_cal_ill_m_area", "Explain");
        m_cal_ill_m_coeff_b = getValue("m_cal_ill_m_coeff_b", "Explain");
        m_cal_ill_m_coeff_c = getValue("m_cal_ill_m_coeff_c", "Explain");
        m_cal_ill_m_correction_factor1 = getValue("m_cal_ill_m_correction_factor1", "Explain");
        m_cal_ill_type = getValue("m_cal_ill_type", "Explain");

        // Power calculation parameters
        m_cal_power_DEFAULT_INI_m_count = getValue("m_cal_power_DEFAULT_INI_m_count", "Explain");
        m_cal_power_DEFAULT_AGING_LOSS = getValue("m_cal_power_DEFAULT_AGING_LOSS", "Explain");
        m_cal_power_DEFAULT_MISMATCH_LOSS = getValue("m_cal_power_DEFAULT_MISMATCH_LOSS", "Explain");
        m_cal_power_DEFAULT_DUST_LOSS = getValue("m_cal_power_DEFAULT_DUST_LOSS", "Explain");
        m_cal_power_DEFAULT_LINE_LOSS = getValue("m_cal_power_DEFAULT_LINE_LOSS", "Explain");
        m_cal_power_DEFAULT_STATION_LOSS = getValue("m_cal_power_DEFAULT_STATION_LOSS", "Explain");
        m_cal_power_DEFAULT_INI_f_n1 = getValue("m_cal_power_DEFAULT_INI_f_n1", "Explain");
        m_cal_power_DEFAULT_INI_f_n2 = getValue("m_cal_power_DEFAULT_INI_f_n2", "Explain");
        m_cal_power_DEFAULT_INI_f_n3 = getValue("m_cal_power_DEFAULT_INI_f_n3", "Explain");
        m_cal_power_DEFAULT_INI_f_A = getValue("m_cal_power_DEFAULT_INI_f_A", "Explain");
        m_cal_power_DEFAULT_INI_f_Ta = getValue("m_cal_power_DEFAULT_INI_f_Ta", "Explain");
        m_cal_power_DEFAULT_INI_f_Tw = getValue("m_cal_power_DEFAULT_INI_f_Tw", "Explain");

        // Initialize data filling parameters
        m_fill_start_date = "";
        m_fill_end_date = "";
        m_fill_method = "";
        m_fill_table_names.clear();

        m_localfile->close();
        msg = "---runfill_fmeteorandpower::ConfigXml() successful()!";
        qDebug() << msg;
    }
    catch (const std::exception& e) {
        QString strmsg = "Exception in runfill_fmeteorandpower::ConfigXml() ";
        strmsg += e.what();
        qDebug() << strmsg;
    }
    catch (...) {
        QString strmsg = "Unknown exception in runfill_fmeteorandpower::ConfigXml()";
        qDebug() << strmsg;
    }
}

QString runfill_fmeteorandpower::getValue(const QString &key, const QString &type) {
    QString msg;
    try {
        QString result = "";
        if (!m_dom) return result;

        QDomNodeList nodelist = m_dom->elementsByTagName(type);
        for (int i = 0; i < nodelist.count(); i++) {
            QDomNode node = nodelist.at(i);
            QDomNodeList itemlist = node.childNodes();
            for (int j = 0; j < itemlist.count(); j++) {
                QDomNode mynode = itemlist.at(j);
                if (mynode.toElement().attribute("key") == key) {
                    result = mynode.toElement().attribute("value");
                    break;
                }
            }
        }
        return result;
    }
    catch (const std::exception& e) {
        QString strmsg = "Exception in runfill_fmeteorandpower::getValue() ";
        strmsg += e.what();
        qDebug() << strmsg;
        return "";
    }
    catch (...) {
        QString strmsg = "Unknown exception in runfill_fmeteorandpower::getValue()";
        qDebug() << strmsg;
        return "";
    }
}

void runfill_fmeteorandpower::setDefaultparas()
{
    // First group parameter initialization - 使用新的变量名
    m_cal_ill_m_latitude = "30";
    m_cal_ill_m_longitude = "118";
    m_cal_ill_m_pvmodule_tilt = "30";
    m_cal_ill_m_pvmodule_azimuth = "0";
    m_cal_ill_m_height = "45";
    m_cal_ill_m_azimuth = "30";
    m_cal_ill_m_zenith_angle = "45";
    m_cal_ill_m_incidence_angle = "20";
    m_cal_ill_m_declination = "10";
    m_cal_ill_m_hour_angle = "30";
    m_cal_ill_m_day_of_year = "180";
    m_cal_ill_m_albedo = "0.2";
    m_cal_ill_m_bifacial_factor = "0.7";
    m_cal_ill_m_irradiance = "1.5";
    m_cal_ill_m_area = "5";
    m_cal_ill_m_coeff_a = "1.0";
    m_cal_ill_m_coeff_b = "1.0";
    m_cal_ill_m_coeff_c = "1.0";
    m_cal_ill_m_correction_factor1 = "1.0";
    m_cal_ill_m_correction_factor2 = "1.0";
    m_cal_ill_m_correction_factor3 = "1.0";
    m_cal_ill_type = "1.0";

    // Second group parameter initialization
    m_cal_power_DEFAULT_INI_m_count = "1";
    m_cal_power_DEFAULT_AGING_LOSS = "0.01";
    m_cal_power_DEFAULT_MISMATCH_LOSS = "0.02";
    m_cal_power_DEFAULT_DUST_LOSS = "0.03";
    m_cal_power_DEFAULT_LINE_LOSS = "0.02";
    m_cal_power_DEFAULT_STATION_LOSS = "0.01";
    m_cal_power_DEFAULT_INI_f_n1 = "0.17";
    m_cal_power_DEFAULT_INI_f_n2 = "0.9";
    m_cal_power_DEFAULT_INI_f_n3 = "0.95";
    m_cal_power_DEFAULT_INI_f_A = "120000";
    m_cal_power_DEFAULT_INI_f_Ta = "0.02";
    m_cal_power_DEFAULT_INI_f_Tw = "21";

    // Meteorological influence factors initialization
    m_temperature_coe = "1";            // Temperature
    m_airpressure_coe = "1";            // Air pressure
    m_humidity_coe = "1";              // Humidity
    m_winddirection_coe = "1";          // Wind direction
    m_windspeed_coe = "1";              // Wind speed
    m_rainfall_coe = "1";               // Rainfall
    m_cloudcover_coe = "1";             // Cloud cover
    m_radiation_coe = "1";




       m_temperature_base = "25";           // 默认温度25°C
        m_airpressure_base = "1013";         // 默认气压1013hPa
        m_humidity_base = "50";              // 默认湿度50%
        m_winddirection_base = "180";        // 默认风向180°（南风）
        m_windspeed_base = "3";              // 默认风速3m/s
        m_rainfall_base = "0";               // 默认降雨量0mm
        m_cloudcover_base = "30";            // 默认云量30%
        m_radiation_base = "800";            // 默认辐射800W/m²

    // Power influence factors initialization
    m_p_coe = "1";                     // Power
    m_weather_coe = "1";               // Weather
}

void runfill_fmeteorandpower::init()
{
    m_tfreq.start();
    QString msg;
    try {
        msg = "---runfill_fmeteorandpower::Init---1.Config";
        qDebug() << msg;
        Config();

        msg = "---runfill_fmeteorandpower::Init---2.setDefaultparas";
        qDebug() << msg;
        setDefaultparas();

        msg = "---runfill_fmeteorandpower::Init---3.cleanallvars";
        qDebug() << msg;
        cleanallvars();

        // Note: Database connection is now set through dependency injection, not initialized here
    }
    catch (const std::exception& e) {
        QString strmsg = "Exception in runfill_fmeteorandpower::InitUnit ";
        strmsg += e.what();
        qDebug() << strmsg;
    }
    catch (...) {
        QString strmsg = "Unknown exception in runfill_fmeteorandpower::InitUnit";
        qDebug() << strmsg;
    }
}

// Auto run control
void runfill_fmeteorandpower::start_daily_autorun()
{
    if (!m_dbManager || !m_dbManager->isConnected(db_mysql_mng::PersistentConnection)) {
        qDebug() << "Cannot start auto-run: database not connected";
        return;
    }

    // Set auto run status
    m_dbManager->setAutoRunning(true, "meteor_power_forecast");

    // 2.1 Start daily at 7:30, 1-minute timer triggered tasks
    m_dailymeteorandpower_timer = new QTimer(this);
    connect(m_dailymeteorandpower_timer, &QTimer::timeout, this, [this]() {
        qDebug() << "Executing daily meteor and power forecast task";
        run_Fmeteorandpower();
    });

    // Calculate milliseconds to next day 7:30
    QTime meteor_target_time(7, 00);
    QDateTime meteor_next_run = QDateTime::currentDateTime();
    if (meteor_next_run.time() > meteor_target_time) {
        meteor_next_run = meteor_next_run.addDays(1);
    }
    meteor_next_run.setTime(meteor_target_time);

    int msec_to_meteor_run = QDateTime::currentDateTime().msecsTo(meteor_next_run);

    // First single trigger, after reaching 7:30 start 1-minute periodic execution
    QTimer::singleShot(msec_to_meteor_run, this, [this]() {
        qDebug() << "Starting 1-minute timer for meteor and power forecast";
        if (m_dailymeteorandpower_timer) {
            m_dailymeteorandpower_timer->start(60 * 1000);
            run_Fmeteorandpower();
        }
    });

    // 2.2 Run all day, 1-minute timer triggered tasks
    m_dailyultrashortpower_timer = new QTimer(this);
    connect(m_dailyultrashortpower_timer, &QTimer::timeout, this, [this]() {
        qDebug() << "Executing ultra short power forecast task";
        run_FUltraShortPower();
    });

    // Immediately start ultra short-term power forecast, 1-minute interval
    qDebug() << "Starting 1-minute timer for ultra short power forecast";
    m_dailyultrashortpower_timer->start(60 * 1000);
    run_FUltraShortPower();
}

void runfill_fmeteorandpower::stop_daily_autorun()
{
    // Set auto run status
    if (m_dbManager) {
        m_dbManager->setAutoRunning(false, "meteor_power_forecast");
    }

    // Stop short-term meteorology and power forecast timer
    if (m_dailymeteorandpower_timer) {
        m_dailymeteorandpower_timer->stop();
        delete m_dailymeteorandpower_timer;
        m_dailymeteorandpower_timer = nullptr;
    }

    // Stop ultra short-term power forecast timer
    if (m_dailyultrashortpower_timer) {
        m_dailyultrashortpower_timer->stop();
        delete m_dailyultrashortpower_timer;
        m_dailyultrashortpower_timer = nullptr;
    }
}

void runfill_fmeteorandpower::run_Fmeteorandpower()
{
    QString msg;
    try {
        // Check database connection
        if (!m_dbManager || !m_dbManager->isConnected(db_mysql_mng::PersistentConnection)) {
            qDebug() << "Database not connected for auto-run";
            return;
        }

        // Get current time
        QDateTime curDateTime = QDateTime::currentDateTime();
        QDate curDate = curDateTime.date();
        int year = curDate.year();
        int month = curDate.month();
        int day = curDate.day();
        QTime curTime = curDateTime.time();
        int hour = curTime.hour();
        int minute = curTime.minute();

        QDateTime forecastdatetime(QDate(year, month, day), QTime(0, 0, 0));

        if ((hour == 7) && (minute == 10)) {
            checkertables();
            freshtableCalparas();
        }

        if ((hour > 7) && (minute > 30)) {
            if (m_tfreq.elapsed() > (m_freq.toInt() * 10 * 1000)) {
                cleanallvars();
                 // Get table names list containing "forecast_power"
                QStringList forecastPowerTables = getTablesContaining("forecast_power");
                // Get table names list containing "forecast_weather"
                QStringList forecastWeatherTables = getTablesContaining("forecast_weather");
                // Get table names list containing "theory_power"
                QStringList theoryPowerTables = getTablesContaining("theory_power");

                if (!preFPower(forecastdatetime, m_station_id, forecastPowerTables)) {
                    if (getFweather(forecastdatetime, m_station_id, "forecast_weather")) {
                        getfit2_power(m_station_id, "fit2_power");
                        calFradiation(forecastdatetime, m_cal_ill_type);
                        getfit_k3(forecastdatetime, m_station_id, "fit3_k3");
                        calandstoreFPower(forecastdatetime, m_station_id, forecastPowerTables);
                    }
                }

                if (!preTheoryPower(forecastdatetime, m_station_id, theoryPowerTables))
                {
                    if (generateTheoryweather(forecastdatetime,m_cal_ill_type)) ////2.Generate theoretical meteorological data, no database operation
                     {
                        getTheorycoe(m_station_id);                             //3.Get theoretical meteorological calculation coefficients
                        storeTheoryweather(forecastdatetime);
                        calandstoreTheorypower(forecastdatetime, m_station_id, theoryPowerTables);
                    }
                }
                m_tfreq.restart();
            }
        }
    }
    catch (const std::exception& e) {
        QString strmsg = "Exception in runfill_fmeteorandpower::run_forecast ";
        strmsg += e.what();
        qDebug() << strmsg;
    }
    catch (...) {
        QString strmsg = "Unknown exception in runfill_fmeteorandpower::run_forecast()";
        qDebug() << strmsg;
    }
}

void runfill_fmeteorandpower::run_FUltraShortPower()
{
    try {
        // Check database connection
        if (!m_dbManager || !m_dbManager->isConnected(db_mysql_mng::PersistentConnection)) {
            qDebug() << "Database not connected for ultra short power forecast";
            return;
        }

        QDateTime curDateTime = QDateTime::currentDateTime();
        QTime curTime = curDateTime.time();
        int minute = curTime.minute();
        QDateTime forecastdatetime(curDateTime.date(), QTime(0, 0, 0));

        // Get table names list containing "forecast_ultrashortpower"
        QStringList ultraShortPowerTables = getTablesContaining("forecast_ultrashortpower");

        if ((minute == 4) || (minute == 19) || (minute == 34) || (minute == 49)) {
            cleanallvars();

            if (!preFUltraShortPower(forecastdatetime, m_station_id, ultraShortPowerTables)) {
                if (getFweather(forecastdatetime, m_station_id, "forecast_weather")) {
                    getfit2_power(m_station_id, "fit2_power");
                    calFradiation(forecastdatetime, m_cal_ill_type);
                    getfit_k3(forecastdatetime, m_station_id, "fit3_k3");
                    calandstoreFUltraShortPower(forecastdatetime, m_station_id, ultraShortPowerTables);
                }
            }        }
    }
    catch (const std::exception& e) {
        QString strmsg = "Exception in runfill_fmeteorandpower::run_fmeteorandpower() ";
        strmsg += e.what();
        qDebug() << strmsg;
    }
    catch (...) {
        QString strmsg = "Unknown exception in runfill_fmeteorandpower::run_fmeteorandpower()";
        qDebug() << strmsg;
    }
}

// Auxiliary function: Get table names list containing specific string
QStringList runfill_fmeteorandpower::getTablesContaining(const QString& pattern)
{
    QStringList tableList;
    try {
        if (!m_dbManager || !m_dbManager->isConnected(db_mysql_mng::TemporaryConnection)) {
            qDebug() << "Database not connected for getTablesContaining";
            return tableList;
        }

        QString sql = QString("SHOW TABLES LIKE '%%1%'").arg(pattern);

        if (m_dbManager->executeQuery(sql)) {
            while (m_dbManager->m_query.next()) {
                QString tableName = m_dbManager->m_query.value(0).toString();
                tableList.append(tableName);
            }
            qDebug() << "Found" << tableList.size() << "tables containing pattern:" << pattern;
        } else {
            qDebug() << "getTablesContaining query failed:" << m_dbManager->m_query.lastError().text();
        }    }
    catch (const std::exception& e) {
        QString strmsg = "Exception in getTablesContaining: ";
        strmsg += e.what();
        qDebug() << strmsg;
    }
    catch (...) {
        QString strmsg = "Unknown exception in getTablesContaining";
        qDebug() << strmsg;
    }

    return tableList;
}

// Database operation methods
bool runfill_fmeteorandpower::preFPower(const QDateTime forecastdatetime, QString stationid, const QStringList& tableNames)
{
    QString strmsg, sql;
    try {
        if (!m_dbManager || !m_dbManager->isConnected(db_mysql_mng::TemporaryConnection)) {
            qDebug() << "Database not connected for preFPower check";
            return false;
        }

        // Check if each table has records
        for (const QString& tableName : tableNames) {
            sql = QString("SELECT count(*) FROM `%1` WHERE forecast_time ='%2' AND station_id ='%3'")
                  .arg(tableName)
                  .arg(forecastdatetime.toString("yyyy-MM-dd 00:00:00"))
                  .arg(stationid);

            if (m_dbManager->executeQuery(sql))
            {
                if (m_dbManager->m_query.next())
                {
                    int record_count = m_dbManager->m_query.value("count(*)").toInt();
                    qDebug() << "preFPower check for table" << tableName << ":" << record_count << "records found";
                    if (record_count == 0)
                    {
                        // If any table has no records, return false
                        qDebug() << "Table" << tableName << "has no records, need to generate data";
                        return false;
                    }
                }            } else {
                qDebug() << "preFPower query failed for table" << tableName << ":" << m_dbManager->m_query.lastError().text();
                return false;
            }        }

        // All tables have records
            qDebug() << "All forecast power tables have records, no need to generate data";        return true;
    }
    catch (const std::exception& e) {
        QString strmsg = "Exception in preFPower: ";
        strmsg += e.what();
        qDebug() << strmsg;
        return false;
    }
    catch (...) {
        QString strmsg = "Unknown exception in preFPower";
        qDebug() << strmsg;
        return false;
    }
}

bool runfill_fmeteorandpower::getFweather(const QDateTime forecastdatetime, QString stationid, QString tableName)
{
    QString strmsg;
    try {
          if (!m_dbManager || !m_dbManager->isConnected(db_mysql_mng::TemporaryConnection))
          {
            qDebug() << "Database not connected for getFweather";
            return false;
          }
          qDebug() << "start getFweather";
        // Check if each table has records
        bool hasData = false;
            // Build SQL query statement
         QString strSql = QString("SELECT * FROM `pvfforecast`.`%1` WHERE forecast_time >= '%2' AND station_id = '%3'")
                                  .arg(tableName)
                                  .arg(forecastdatetime.toString("yyyy-MM-dd 00:00:00"))
                                  .arg(stationid);

        if (m_dbManager->executeQuery(strSql))
        {
            // Process query results
            QString str;
            int i = 0;
            while (m_dbManager->m_query.next())
            {
                str = m_dbManager->m_query.value("temperature").toString();
                if (!str.isEmpty()) {
                    m_temperatures.append(str);
                }

                str = m_dbManager->m_query.value("inverter_tem").toString();
                if (!str.isEmpty()) {
                    m_inverter_tems.append(str);
                }

                str = m_dbManager->m_query.value("airpressure").toString();
                if (!str.isEmpty()) {
                    m_airpressures.append(str);
                }

                str = m_dbManager->m_query.value("humidity").toString();
                if (!str.isEmpty()) {
                    m_humiditys.append(str);
                }

                str = m_dbManager->m_query.value("winddirection").toString();
                if (!str.isEmpty()) {
                    m_winddirections.append(str);
                }

                str = m_dbManager->m_query.value("windspeed").toString();
                if (!str.isEmpty()) {
                    m_windspeeds.append(str);
                }

                str = m_dbManager->m_query.value("rainfall").toString();
                if (!str.isEmpty()) {
                    m_rainfalls.append(str);
                }

                str = m_dbManager->m_query.value("radiation").toString();
                if (!str.isEmpty()) {
                    m_radiationDBValues.append(str);
                }

                str = m_dbManager->m_query.value("radiation_coe1").toString();
                if (!str.isEmpty()) {
                    m_radiation_coe1s.append(str);
                }

                str = m_dbManager->m_query.value("model_coe1").toString();
                if (!str.isEmpty()) {
                    m_model_coe1s.append(str);
                }

                str = m_dbManager->m_query.value("inuse_capacity").toString();
                if (!str.isEmpty()) {
                    m_inusecapacitys.append(str);
                }

                str = m_dbManager->m_query.value("scatter").toString();
                if (!str.isEmpty()) {
                    m_scatters.append(str);
                }

                str = m_dbManager->m_query.value("radiation_fz").toString();
                if (!str.isEmpty()) {
                    m_radiation_fzs.append(str);
                }

                str = m_dbManager->m_query.value("weather_coe1").toString();
                if (!str.isEmpty()) {
                    m_weather_coe1s.append(str);
                }

                i++;
                if (i >= (MAX_DAY * 96))
                {

                    qDebug() << "getFweather: reached maximum record limit";
                    break;
                }
            }

         return true;
         }
        else
        {
                qDebug() << "getFweather query failed for table" << tableName << ":" << m_dbManager->m_query.lastError().text();
                return false;
        }

        return hasData;
    }
    catch (const std::exception& e) {
        QString strmsg = "Exception in getFweather: ";
        strmsg += e.what();
        qDebug() << strmsg;
        return false;
    }
    catch (...) {
        QString strmsg = "Unknown exception in getFweather";
        qDebug() << strmsg;
        return false;
    }
}

void runfill_fmeteorandpower::getfit2_power(QString station_id, const QString& tableName)
{
    QString strmsg, sql;
    try {
        if (!m_dbManager) {
            qDebug() << "Database not connected for getfit2_power";
            return;
        }

        sql = QString("SELECT * FROM `%1` WHERE station_id ='%2' ORDER BY `curtime` DESC LIMIT 1")
              .arg(tableName)
              .arg(station_id);

        if (m_dbManager->executeQuery(sql)) {
            QString str;
            if (m_dbManager->m_query.next()) {
                str = m_dbManager->m_query.value("temperature_coef").toString();
                if (!str.isEmpty()) {
                    m_temperature_coe = str;
                }

                str = m_dbManager->m_query.value("airpressure_coef").toString();
                if (!str.isEmpty()) {
                    m_airpressure_coe = str;
                }

                str = m_dbManager->m_query.value("humidity_coef").toString();
                if (!str.isEmpty()) {
                    m_humidity_coe = str;
                }

                str = m_dbManager->m_query.value("winddirection_coef").toString();
                if (!str.isEmpty()) {
                    m_winddirection_coe = str;
                }

                str = m_dbManager->m_query.value("windspeed_coef").toString();
                if (!str.isEmpty()) {
                    m_windspeed_coe = str;
                }

                str = m_dbManager->m_query.value("radiation_coef").toString();
                if (!str.isEmpty()) {
                    m_radiation_coe = str;
                }

                qDebug() << "getfit2_power: coefficients loaded successfully from table" << tableName;
            }
        } else {
            qDebug() << "getfit2_power query failed:" << m_dbManager->m_query.lastError().text();
        }
    }
    catch (const std::exception& e) {
        QString strmsg = "Exception in getfit2_power: ";
        strmsg += e.what();
        qDebug() << strmsg;
    }
    catch (...) {
        QString strmsg = "Unknown exception in getfit2_power";
        qDebug() << strmsg;
    }
}

void runfill_fmeteorandpower::calFradiation(const QDateTime forecastTime, QString cal_ill_type)
{
    QString msg;
    try {
        // Use IrradianceCalculator class to calculate irradiance
        IrradianceCalculator irradianceCalc;
        m_radiationUseValues.clear();

        // Set parameters using new variable names
        irradianceCalc.setLongitude(m_cal_ill_m_longitude.toDouble());
        irradianceCalc.setLatitude(m_cal_ill_m_latitude.toDouble());           // 原: setPhi
        irradianceCalc.setPVModuleTilt(m_cal_ill_m_pvmodule_tilt.toDouble());  // 原: setBeta
        irradianceCalc.setPVModuleAzimuth(m_cal_ill_m_pvmodule_azimuth.toDouble()); // 原: setGamma
        irradianceCalc.setHeight(m_cal_ill_m_height.toDouble());
        irradianceCalc.setAzimuth(m_cal_ill_m_azimuth.toDouble());
        irradianceCalc.setZenithAngle(m_cal_ill_m_zenith_angle.toDouble());
        irradianceCalc.setIncidenceAngle(m_cal_ill_m_incidence_angle.toDouble());
        irradianceCalc.setDeclination(m_cal_ill_m_declination.toDouble());
        irradianceCalc.setHourAngle(m_cal_ill_m_hour_angle.toDouble());
        irradianceCalc.setDayOfYear(m_cal_ill_m_day_of_year.toInt());
        irradianceCalc.setAlbedo(m_cal_ill_m_albedo.toDouble());
        irradianceCalc.setBifacialFactor(m_cal_ill_m_bifacial_factor.toDouble());
        irradianceCalc.setIrradiance(m_cal_ill_m_irradiance.toDouble());
        irradianceCalc.setArea(m_cal_ill_m_area.toDouble());

        // Set calculation coefficients
        irradianceCalc.setCoefficients(
            m_cal_ill_m_coeff_a.toDouble(),
            m_cal_ill_m_coeff_b.toDouble(),
            m_cal_ill_m_coeff_c.toDouble()
        );
        // Set correction factors
        irradianceCalc.setCorrectionFactors(
            m_cal_ill_m_correction_factor1.toDouble(),
            m_cal_ill_m_correction_factor2.toDouble(),
            m_cal_ill_m_correction_factor3.toDouble()
        );

        QDate curDate = forecastTime.addDays(1).date();
        double d_value = 0;
        double d_illdb = 0;
        double d_scatter = 0;

        irradianceCalc.m_directRadiation = 0;
        irradianceCalc.m_longitude = 118.78;
        irradianceCalc.m_latitude_val = 32.04;
        irradianceCalc.m_localMeridian = 117;
        irradianceCalc.m_day = curDate.dayOfYear();
        irradianceCalc.m_padType = 1;
        irradianceCalc.m_installAngle = 37.22;
        irradianceCalc.m_reflectance = 0.5;
        irradianceCalc.m_plateAzimuth = 45;

        if (m_radiationDBValues.size() >= (MAX_DAY * 96))
        {
            for (int i = 0; i < 960; i++)
            {
                d_illdb = m_radiationDBValues.at(i).toDouble();
                if (d_illdb < 0)
                {
                    d_illdb = 0;
                }
                d_scatter = m_scatters.at(i).toDouble();
                if (d_scatter < 0) {
                    d_scatter = 0;
                }
                d_value = irradianceCalc.calculate(cal_ill_type, d_illdb, d_scatter);
                if (d_value < 1) {
                    d_value = 0;
                }
                m_radiationUseValues.append(d_illdb);
            }
            qDebug() << "calFradiation: calculated" << m_radiationUseValues.size() << "radiation values";
        } else {
            qDebug() << "calFradiation: insufficient radiation data";
        }
    }
    catch (const std::exception& e) {
        QString strmsg = "Exception in calFradiation: ";
        strmsg += e.what();
        qDebug() << strmsg;
    }
    catch (...) {
        QString strmsg = "Unknown exception in calFradiation";
        qDebug() << strmsg;
    }
}

void runfill_fmeteorandpower::getfit_k3(const QDateTime forecastdatetime, QString stationid, const QString& tableName)
{
    QString strmsg, sql;
    try {
        if (!m_dbManager || !m_dbManager->isConnected(db_mysql_mng::TemporaryConnection)) {
            qDebug() << "Database not connected for getfit_k3";
            return;
        }

        sql = QString("SELECT * FROM `%1` WHERE station_id ='%2' ORDER BY `curtime` DESC LIMIT 1")
              .arg(tableName)
              .arg(stationid);

        if (m_dbManager->executeQuery(sql)) {
            QString str;
            if (m_dbManager->m_query.next()) {
                str = m_dbManager->m_query.value("k3").toString();
                if (!str.isEmpty()) {
                    m_k3 = str;
                }

                str = m_dbManager->m_query.value("coe_p").toString();
                if (!str.isEmpty()) {
                    m_p_coe = str;
                }

                str = m_dbManager->m_query.value("coe_weather").toString();
                if (!str.isEmpty()) {
                    m_weather_coe = str;
                }

                qDebug() << "getfit_k3: k3 and coefficients loaded successfully from table" << tableName;
            }
        } else {
            qDebug() << "getfit_k3 query failed:" << m_dbManager->m_query.lastError().text();
        }
    }
    catch (const std::exception& e) {
        QString strmsg = "Exception in getfit_k3: ";
        strmsg += e.what();
        qDebug() << strmsg;
    }
    catch (...) {
        QString strmsg = "Unknown exception in getfit_k3";
        qDebug() << strmsg;
    }
}

void runfill_fmeteorandpower::calandstoreFPower(const QDateTime forecastdatetime, QString stationid, const QStringList& tableNames)
{
    QString strmsg;
    try {
        if (!m_dbManager) {
            qDebug() << "Database not connected for calandstoreFPower";
            return;
        }
        // Create power calculator instance
        PowerCalculator powerCalculator;

        // Set power calculation parameters
        powerCalculator.setAgingLoss(m_cal_power_DEFAULT_AGING_LOSS.toDouble());
        powerCalculator.setMismatchLoss(m_cal_power_DEFAULT_MISMATCH_LOSS.toDouble());
        powerCalculator.setDustLoss(m_cal_power_DEFAULT_DUST_LOSS.toDouble());
        powerCalculator.setLineLoss(m_cal_power_DEFAULT_LINE_LOSS.toDouble());
        powerCalculator.setStationLoss(m_cal_power_DEFAULT_STATION_LOSS.toDouble());

        // Set inverter parameters
        powerCalculator.setInverterParameters(
            m_cal_power_DEFAULT_INI_f_n1.toDouble(),
            m_cal_power_DEFAULT_INI_f_n2.toDouble(),
            m_cal_power_DEFAULT_INI_f_n3.toDouble(),
            m_cal_power_DEFAULT_INI_f_A.toDouble(),
            m_cal_power_DEFAULT_INI_f_Ta.toDouble(),
            m_cal_power_DEFAULT_INI_f_Tw.toDouble()
        );

        // Calculate 960 power values
        QVector<double> powerValues;
        QVector<double> powervalue_upperlimits;
        QVector<double> powervalue_lowerlimits;
        for (int i = 0; i < 960; i++) {
            // Get input parameters
            double radiation = m_radiationUseValues.value(i, 0.0);
            double temperature = m_temperatures.value(i, "0").toDouble();
            double inverterTemperature = m_inverter_tems.value(i, "0").toDouble();
            double airPressure = m_airpressures.value(i, "0").toDouble();
            double humidity = m_humiditys.value(i, "0").toDouble();
            double windDirection = m_winddirections.value(i, "0").toDouble();
            double windSpeed = m_windspeeds.value(i, "0").toDouble();
            double rainfall = m_rainfalls.value(i, "0").toDouble();
            double inuseCapacity = m_inusecapacitys.value(i, "0").toDouble();

            // Set meteorological influence factors
            powerCalculator.setMeteorologicalFactors(
                m_temperature_coe.toDouble(),
                m_airpressure_coe.toDouble(),
                m_humidity_coe.toDouble(),
                m_winddirection_coe.toDouble(),
                m_windspeed_coe.toDouble(),
                m_rainfall_coe.toDouble(),
                m_cloudcover_coe.toDouble(),
                m_radiation_coe.toDouble()
            );

            // Set power influence factors
            powerCalculator.setPowerFactors(
                m_p_coe.toDouble(),
                m_weather_coe.toDouble()
            );

            // Calculate power
            double power = powerCalculator.calculatePower(
                radiation, temperature, inverterTemperature, airPressure,
                humidity, windDirection, windSpeed, rainfall, inuseCapacity
            );
            double powervalue_upperlimit = power * 1.2;
            double powervalue_lowerlimit = power * 0.8;

            powerValues.append(power);
            powervalue_upperlimits.append(powervalue_upperlimit);
            powervalue_lowerlimits.append(powervalue_lowerlimit);
        }

        // Store to database tables
        for (const QString& tableName : tableNames) {
            // Delete existing records
            QString deleteSql = QString("DELETE FROM `%1` WHERE forecast_time = '%2' AND station_id = '%3'")
                                .arg(tableName)
                                .arg(forecastdatetime.toString("yyyy-MM-dd 00:00:00"))
                                .arg(stationid);

            if (!m_dbManager->executeQuery(deleteSql)) {
                qDebug() << "Failed to delete existing records from" << tableName << ":" << m_dbManager->m_query.lastError().text();
                continue;
            }

            // Insert new records
            QDateTime recordTime = forecastdatetime.addDays(1);
            for (int i = 0; i < powerValues.size(); i++)
            {
                QString insertSql = QString(
                    "INSERT INTO `%1` (forecast_time, station_id, powervalue, powervalue_lowerlimit, powervalue_upperlimit, data_time) "
                    "VALUES ('%2', '%3', %4, %5, %6, '%7')"
                ).arg(tableName)
                 .arg(forecastdatetime.toString("yyyy-MM-dd 00:00:00"))
                 .arg(stationid)
                 .arg(QString::number(powerValues[i], 'f', 2))
                 .arg(QString::number(powervalue_lowerlimits[i], 'f', 2))
                 .arg(QString::number(powervalue_upperlimits[i], 'f', 2))
                 .arg(recordTime.toString("yyyy-MM-dd hh:mm:00"));
                 
                if (!m_dbManager->executeQuery(insertSql)) {
                    qDebug() << "Failed to insert record into" << tableName << ":" << m_dbManager->m_query.lastError().text();
                    break;
                }

                recordTime = recordTime.addSecs(15 * 60);
            }

            qDebug() << "calandstoreFPower: stored" << powerValues.size() << "power values to table" << tableName;
        }
    }
    catch (const std::exception& e) {
        QString strmsg = "Exception in calandstoreFPower: ";
        strmsg += e.what();
        qDebug() << strmsg;
    }
    catch (...) {
        QString strmsg = "Unknown exception in calandstoreFPower";
        qDebug() << strmsg;
    }
}

void runfill_fmeteorandpower::calandstoreFUltraShortPower(const QDateTime forecastdatetime, QString stationid, const QStringList& tableNames)
{
    QString strmsg;
    try {
         if (!m_dbManager) {
            qDebug() << "Database not connected for calandstoreFUltraShortPower";
            return;
        }

        // Create power calculator instance
        PowerCalculator powerCalculator;

        // Set power calculation parameters
        powerCalculator.setAgingLoss(m_cal_power_DEFAULT_AGING_LOSS.toDouble());
        powerCalculator.setMismatchLoss(m_cal_power_DEFAULT_MISMATCH_LOSS.toDouble());
        powerCalculator.setDustLoss(m_cal_power_DEFAULT_DUST_LOSS.toDouble());
        powerCalculator.setLineLoss(m_cal_power_DEFAULT_LINE_LOSS.toDouble());
        powerCalculator.setStationLoss(m_cal_power_DEFAULT_STATION_LOSS.toDouble());

        // Set inverter parameters
        powerCalculator.setInverterParameters(
            m_cal_power_DEFAULT_INI_f_n1.toDouble(),
            m_cal_power_DEFAULT_INI_f_n2.toDouble(),
            m_cal_power_DEFAULT_INI_f_n3.toDouble(),
            m_cal_power_DEFAULT_INI_f_A.toDouble(),
            m_cal_power_DEFAULT_INI_f_Ta.toDouble(),
            m_cal_power_DEFAULT_INI_f_Tw.toDouble()
        );

        // Calculate 24 power values (ultra short-term forecast)
        QVector<double> powerValues;
        QVector<double> powervalue_upperlimits;
        QVector<double> powervalue_lowerlimits;
        for (int i = 0; i < 24; i++) {
            // Get input parameters
            double radiation = m_radiationUseValues.value(i, 0.0);
            double temperature = m_temperatures.value(i, "0").toDouble();
            double inverterTemperature = m_inverter_tems.value(i, "0").toDouble();
            double airPressure = m_airpressures.value(i, "0").toDouble();
            double humidity = m_humiditys.value(i, "0").toDouble();
            double windDirection = m_winddirections.value(i, "0").toDouble();
            double windSpeed = m_windspeeds.value(i, "0").toDouble();
            double rainfall = m_rainfalls.value(i, "0").toDouble();
            double inuseCapacity = m_inusecapacitys.value(i, "0").toDouble();

            // Set meteorological influence factors
            powerCalculator.setMeteorologicalFactors(
                m_temperature_coe.toDouble(),
                m_airpressure_coe.toDouble(),
                m_humidity_coe.toDouble(),
                m_winddirection_coe.toDouble(),
                m_windspeed_coe.toDouble(),
                m_rainfall_coe.toDouble(),
                m_cloudcover_coe.toDouble(),
                m_radiation_coe.toDouble()
            );

            // Set power influence factors
            powerCalculator.setPowerFactors(
                m_p_coe.toDouble(),
                m_weather_coe.toDouble()
            );

            // Calculate power
            double power = powerCalculator.calculatePower(
                radiation, temperature, inverterTemperature, airPressure,
                humidity, windDirection, windSpeed, rainfall, inuseCapacity
            );
            
            double powervalue_upperlimit = power * 1.2;
            double powervalue_lowerlimit = power * 0.8;

            powerValues.append(power);
            powervalue_upperlimits.append(powervalue_upperlimit);
            powervalue_lowerlimits.append(powervalue_lowerlimit);
        }

        // Store to database tables
        for (const QString& tableName : tableNames) {
            // Delete existing records
            QString deleteSql = QString("DELETE FROM `%1` WHERE forecast_time = '%2' AND station_id = '%3'")
                                           .arg(tableName)
                                .arg(forecastdatetime.toString("yyyy-MM-dd 00:00:00"))
                                .arg(stationid);

            if (!m_dbManager->executeQuery(deleteSql)) {
                qDebug() << "Failed to delete existing records from" << tableName << ":" << m_dbManager->m_query.lastError().text();
                continue;
            }
            QDateTime recordTime = forecastdatetime.addSecs(15 * 60);

            // Insert new records
            for (int i = 0; i < powerValues.size(); i++) {
                QString insertSql = QString(
                    "INSERT INTO `%1` (forecast_time, station_id, powervalue, powervalue_lowerlimit, powervalue_upperlimit, data_time) "
                    "VALUES ('%2', '%3', %4, %5, %6, '%7')"
                ).arg(tableName)
                        .arg(forecastdatetime.toString("yyyy-MM-dd 00:00:00"))
                 .arg(stationid)
                 .arg(QString::number(powerValues[i], 'f', 2))
                        .arg(QString::number(powervalue_lowerlimits[i], 'f', 2))
                 .arg(QString::number(powervalue_upperlimits[i], 'f', 2))
                 .arg(recordTime.toString("yyyy-MM-dd hh:mm:ss"));

                if (!m_dbManager->executeQuery(insertSql)) {
                    qDebug() << "Failed to insert record into" << tableName << ":" << m_dbManager->m_query.lastError().text();
                    break;
                }

                recordTime = recordTime.addSecs(15 * 60);
            }

            qDebug() << "calandstoreFUltraShortPower: stored" << powerValues.size() << "ultra short power values to table" << tableName;
        }
    }
    catch (const std::exception& e) {
        QString strmsg = "Exception in calandstoreFUltraShortPower: ";
        strmsg += e.what();
        qDebug() << strmsg;
    }
    catch (...) {
        QString strmsg = "Unknown exception in calandstoreFUltraShortPower";
        qDebug() << strmsg;
    }
}

void runfill_fmeteorandpower::calandstoreTheorypower(const QDateTime forecastdatetime, QString stationid, const QStringList& tableNames)
{
    QString strmsg;
    try {
        if (!m_dbManager ) {
            qDebug() << "Database not connected for calandstoreTheorypower";
            return;
        }

        // Create power calculator instance
        PowerCalculator powerCalculator;

        // Set power calculation parameters
        powerCalculator.setAgingLoss(m_cal_power_DEFAULT_AGING_LOSS.toDouble());
        powerCalculator.setMismatchLoss(m_cal_power_DEFAULT_MISMATCH_LOSS.toDouble());
        powerCalculator.setDustLoss(m_cal_power_DEFAULT_DUST_LOSS.toDouble());
        powerCalculator.setLineLoss(m_cal_power_DEFAULT_LINE_LOSS.toDouble());
        powerCalculator.setStationLoss(m_cal_power_DEFAULT_STATION_LOSS.toDouble());

        // Set inverter parameters
        powerCalculator.setInverterParameters(
            m_cal_power_DEFAULT_INI_f_n1.toDouble(),
            m_cal_power_DEFAULT_INI_f_n2.toDouble(),
            m_cal_power_DEFAULT_INI_f_n3.toDouble(),
            m_cal_power_DEFAULT_INI_f_A.toDouble(),
            m_cal_power_DEFAULT_INI_f_Ta.toDouble(),
            m_cal_power_DEFAULT_INI_f_Tw.toDouble()
        );

        // Calculate 960 theoretical power values
        QVector<double> powerValues;
        QVector<double> powervalue_upperlimits;
        QVector<double> powervalue_lowerlimits;
        for (int i = 0; i < 960; i++) {
            // Get input parameters
            double radiation = m_radiationUseValues.value(i, 0.0);
            double temperature = m_temperatures.value(i, "0").toDouble();
            double inverterTemperature = m_inverter_tems.value(i, "0").toDouble();
            double airPressure = m_airpressures.value(i, "0").toDouble();
            double humidity = m_humiditys.value(i, "0").toDouble();
            double windDirection = m_winddirections.value(i, "0").toDouble();
            double windSpeed = m_windspeeds.value(i, "0").toDouble();
            double rainfall = m_rainfalls.value(i, "0").toDouble();
            double inuseCapacity = m_inusecapacitys.value(i, "0").toDouble();

            // Set meteorological influence factors
            powerCalculator.setMeteorologicalFactors(
                m_temperature_coe.toDouble(),
                m_airpressure_coe.toDouble(),
                m_humidity_coe.toDouble(),
                m_winddirection_coe.toDouble(),
                m_windspeed_coe.toDouble(),
                m_rainfall_coe.toDouble(),
                m_cloudcover_coe.toDouble(),
                m_radiation_coe.toDouble()
            );

            // Set power influence factors
            powerCalculator.setPowerFactors(
                m_p_coe.toDouble(),
                m_weather_coe.toDouble()
            );

            // Calculate theoretical power
            double power = powerCalculator.calculateTheoreticalPower();
            
            double powervalue_upperlimit = power * 1.2;
            double powervalue_lowerlimit = power * 0.8;

            powerValues.append(power);
            powervalue_upperlimits.append(powervalue_upperlimit);
            powervalue_lowerlimits.append(powervalue_lowerlimit);
        }

        // Store to database tables
        for (const QString& tableName : tableNames) {
            // Delete existing records
            QString deleteSql = QString("DELETE FROM `%1` WHERE forecast_time = '%2' AND station_id = '%3'")
                                .arg(tableName)
                                .arg(forecastdatetime.toString("yyyy-MM-dd 00:00:00"))
                                .arg(stationid);

            if (!m_dbManager->executeQuery(deleteSql)) {
                qDebug() << "Failed to delete existing records from" << tableName << ":" << m_dbManager->m_query.lastError().text();
                continue;
            }

            // Insert new records
            QDateTime recordTime = forecastdatetime.addDays(1);
            recordTime = recordTime.addSecs(15 * 60);
            for (int i = 0; i < powerValues.size(); i++) {
                QString insertSql = QString(
                    "INSERT INTO `%1` (forecast_time, station_id, powervalue, powervalue_lowerlimit, powervalue_upperlimit, data_time) "
                    "VALUES ('%2', '%3', %4, %5, %6, '%7')"
                ).arg(tableName)
                        .arg(forecastdatetime.toString("yyyy-MM-dd 00:00:00"))
                 .arg(stationid)
                 .arg(QString::number(powerValues[i], 'f', 2))
                 .arg(QString::number(powervalue_lowerlimits[i], 'f', 2))
                 .arg(QString::number(powervalue_upperlimits[i], 'f', 2))
                 .arg(recordTime.toString("yyyy-MM-dd hh:mm:ss"));

                if (!m_dbManager->executeQuery(insertSql)) {
                    qDebug() << "Failed to insert record into" << tableName << ":" << m_dbManager->m_query.lastError().text();
                    break;
                }
                recordTime = recordTime.addSecs(15 * 60);
            }

            qDebug() << "calandstoreTheorypower: stored" << powerValues.size() << "theory power values to table" << tableName;
        }
    }
    catch (const std::exception& e) {
        QString strmsg = "Exception in calandstoreTheorypower: ";
        strmsg += e.what();
        qDebug() << strmsg;
    }
    catch (...) {
        QString strmsg = "Unknown exception in calandstoreTheorypower";
        qDebug() << strmsg;
    }
}

// Other auxiliary methods
void runfill_fmeteorandpower::cleanallvars()
{
    m_temperatures.clear();
    m_inverter_tems.clear();
    m_airpressures.clear();
    m_humiditys.clear();
    m_winddirections.clear();
    m_windspeeds.clear();
    m_rainfalls.clear();
    m_radiationDBValues.clear();
    m_radiation_coe1s.clear();
    m_model_coe1s.clear();
    m_inusecapacitys.clear();
    m_scatters.clear();
    m_radiation_fzs.clear();
    m_weather_coe1s.clear();
    m_radiationUseValues.clear();
}

bool runfill_fmeteorandpower::preFUltraShortPower(const QDateTime forecastdatetime, QString stationid, const QStringList& tableNames)
{
    QString strmsg, sql;
    try {
        if (!m_dbManager || !m_dbManager->isConnected(db_mysql_mng::TemporaryConnection)) {
            qDebug() << "Database not connected for preFUltraShortPower check";
            return false;
        }

        // Check if each table has records
        for (const QString& tableName : tableNames) {
            sql = QString("SELECT count(*) FROM `%1` WHERE forecast_time ='%2' AND station_id ='%3'")
                  .arg(tableName)
                  .arg(forecastdatetime.toString("yyyy-MM-dd 00:00:00"))
                  .arg(stationid);

            if (m_dbManager->executeQuery(sql)) {
                if (m_dbManager->m_query.next()) {
                    int record_count = m_dbManager->m_query.value("count(*)").toInt();
                    qDebug() << "preFUltraShortPower check for table" << tableName << ":" << record_count << "records found";
                    if (record_count == 0) {
                        // If any table has no records, return false
                        qDebug() << "Table" << tableName << "has no records, need to generate data";
                        return false;
                    }
                }
            } else {
                qDebug() << "preFUltraShortPower query failed for table" << tableName << ":" << m_dbManager->m_query.lastError().text();
                return false;
            }
        }

        // All tables have records
        qDebug() << "All ultra short power forecast tables have records, no need to generate data";
        return true;
    }
    catch (const std::exception& e) {
        QString strmsg = "Exception in preFUltraShortPower: ";
        strmsg += e.what();
        qDebug() << strmsg;
        return false;
    }
    catch (...) {
        QString strmsg = "Unknown exception in preFUltraShortPower";
        qDebug() << strmsg;
        return false;
    }
}

void runfill_fmeteorandpower::checkertables()
{
    QString strmsg, sql;
    try {
        if (!m_dbManager || !m_dbManager->isConnected(db_mysql_mng::TemporaryConnection)) {
            qDebug() << "Database not connected for table check";
            return;
        }

        // Use mysqlchecker to check tables
        mysqlchecker checker(m_dbManager->m_persistentDb);
        //bool allOk = checker.checkallTables();
        //bool fpowerOk = checker.checkfpowerTables();

       // qDebug() << "Table check completed - All tables:" << allOk << "Power tables:" << fpowerOk;
    }
    catch (const std::exception& e) {
        QString strmsg = "Exception in checkertables: ";
        strmsg += e.what();
        qDebug() << strmsg;
    }
    catch (...) {
        QString strmsg = "Unknown exception in checkertables";
        qDebug() << strmsg;
    }
}

bool runfill_fmeteorandpower::freshtableCalparas()
{
    QString msg;
    try {
        if (!m_dbManager || !m_dbManager->isConnected(db_mysql_mng::TemporaryConnection)) {
            qDebug() << "Database not connected for freshtableCalparas";
            return false;
        }

        QString tablename = "cal_paras";
        QString sql = QString("SELECT * FROM `%1` ORDER BY `curtime` DESC LIMIT 1").arg(tablename);

        if (m_dbManager->executeQuery(sql)) {
            if (m_dbManager->m_query.next()) {
                // Read values from database and assign to member variables
               m_cal_ill_m_longitude = m_dbManager->m_query.value("m_longitude").toString();
            m_cal_ill_m_latitude =m_dbManager->m_query.value("m_latitude").toString();
            m_cal_ill_m_pvmodule_tilt =m_dbManager->m_query.value("m_pvmodule_tilt").toString();
            m_cal_ill_m_pvmodule_azimuth = m_dbManager->m_query.value("m_pvmodule_azimuth").toString();
            m_cal_ill_m_height = m_dbManager->m_query.value("m_height").toString();
            m_cal_ill_m_azimuth = m_dbManager->m_query.value("m_azimuth").toString();
            m_cal_ill_m_zenith_angle = m_dbManager->m_query.value("m_zenith_angle").toString();
            m_cal_ill_m_incidence_angle = m_dbManager->m_query.value("m_incidence_angle").toString();
            m_cal_ill_m_declination = m_dbManager->m_query.value("m_declination").toString();
            m_cal_ill_m_hour_angle = m_dbManager->m_query.value("m_hour_angle").toString();
            m_cal_ill_m_day_of_year = m_dbManager->m_query.value("m_day_of_year").toString();
            m_cal_ill_m_albedo = m_dbManager->m_query.value("m_albedo").toString();
            m_cal_ill_m_bifacial_factor = m_dbManager->m_query.value("m_bifacial_factor").toString();
            m_cal_ill_m_irradiance = m_dbManager->m_query.value("m_irradiance").toString();
            m_cal_ill_m_area = m_dbManager->m_query.value("m_area").toString();
            m_cal_ill_m_coeff_a = m_dbManager->m_query.value("m_coeff_a").toString();
            m_cal_ill_m_coeff_b = m_dbManager->m_query.value("m_coeff_b").toString();
            m_cal_ill_m_coeff_c = m_dbManager->m_query.value("m_coeff_c").toString();
            m_cal_ill_m_correction_factor1 = m_dbManager->m_query.value("m_correction_factor1").toString();
            m_cal_ill_m_correction_factor2 = m_dbManager->m_query.value("m_correction_factor2").toString();
            m_cal_ill_m_correction_factor3 = m_dbManager->m_query.value("m_correction_factor3").toString();
                m_cal_ill_type = m_dbManager->m_query.value("m_cal_ill_type").toString();

                m_cal_power_DEFAULT_INI_m_count = m_dbManager->m_query.value("m_cal_power_DEFAULT_INI_m_count").toString();
                m_cal_power_DEFAULT_AGING_LOSS = m_dbManager->m_query.value("m_cal_power_DEFAULT_AGING_LOSS").toString();
                m_cal_power_DEFAULT_MISMATCH_LOSS = m_dbManager->m_query.value("m_cal_power_DEFAULT_MISMATCH_LOSS").toString();
                m_cal_power_DEFAULT_DUST_LOSS = m_dbManager->m_query.value("m_cal_power_DEFAULT_DUST_LOSS").toString();
                m_cal_power_DEFAULT_LINE_LOSS = m_dbManager->m_query.value("m_cal_power_DEFAULT_LINE_LOSS").toString();
                m_cal_power_DEFAULT_STATION_LOSS = m_dbManager->m_query.value("m_cal_power_DEFAULT_STATION_LOSS").toString();
                m_cal_power_DEFAULT_INI_f_n1 = m_dbManager->m_query.value("m_cal_power_DEFAULT_INI_f_n1").toString();
                m_cal_power_DEFAULT_INI_f_n2 = m_dbManager->m_query.value("m_cal_power_DEFAULT_INI_f_n2").toString();
                m_cal_power_DEFAULT_INI_f_n3 = m_dbManager->m_query.value("m_cal_power_DEFAULT_INI_f_n3").toString();
                m_cal_power_DEFAULT_INI_f_A = m_dbManager->m_query.value("m_cal_power_DEFAULT_INI_f_A").toString();
                m_cal_power_DEFAULT_INI_f_Ta = m_dbManager->m_query.value("m_cal_power_DEFAULT_INI_f_Ta").toString();
                m_cal_power_DEFAULT_INI_f_Tw = m_dbManager->m_query.value("m_cal_power_DEFAULT_INI_f_Tw").toString();
                m_cal_power_DEFAULT_ratedPower = m_dbManager->m_query.value("m_cal_power_DEFAULT_ratedPower").toString();
                m_cal_power_DEFAULT_moduleCount = m_dbManager->m_query.value("m_cal_power_DEFAULT_moduleCount").toString();
                m_cal_power_DEFAULT_inverterEfficiency = m_dbManager->m_query.value("m_cal_power_DEFAULT_inverterEfficiency").toString();

                printallparas();
                qDebug() << "freshtableCalparas: parameters refreshed successfully";
                return true;
            }
        } else {
            qDebug() << "freshtableCalparas query failed:" << m_dbManager->m_query.lastError().text();
        }
        return false;
    }
    catch (const std::exception& e) {
        QString strmsg = "Exception in freshtableCalparas: ";
        strmsg += e.what();
        qDebug() << strmsg;
        return false;
    }
    catch (...) {
        QString strmsg = "Unknown exception in freshtableCalparas";
        qDebug() << strmsg;
        return false;
    }
}

bool runfill_fmeteorandpower::preTheoryPower(const QDateTime forecastdatetime, QString stationid, const QStringList& tableNames)
{
    QString strmsg, sql;
    try {
        if (!m_dbManager || !m_dbManager->isConnected(db_mysql_mng::TemporaryConnection)) {
            qDebug() << "Database not connected for preTheoryPower check";
            return false;
        }

        // Check if each table has records
        for (const QString& tableName : tableNames) {
            sql = QString("SELECT count(*) FROM `%1` WHERE forecast_time ='%2' AND station_id ='%3'")
                  .arg(tableName)
                  .arg(forecastdatetime.toString("yyyy-MM-dd 00:00:00"))
                  .arg(stationid);

            if (m_dbManager->executeQuery(sql)) {
                if (m_dbManager->m_query.next()) {
                    int record_count = m_dbManager->m_query.value("count(*)").toInt();
                    qDebug() << "preTheoryPower check for table" << tableName << ":" << record_count << "records found";
                    if (record_count == 0) {
                        // If any table has no records, return false
                        qDebug() << "Table" << tableName << "has no records, need to generate data";
                        return false;
                    }
                }
            } else {
                qDebug() << "preTheoryPower query failed for table" << tableName << ":" << m_dbManager->m_query.lastError().text();
                return false;
            }
        }

        // All tables have records
        qDebug() << "All theory power tables have records, no need to generate data";
        return true;
    }
    catch (const std::exception& e) {
        QString strmsg = "Exception in preTheoryPower: ";
        strmsg += e.what();
        qDebug() << strmsg;
        return false;
    }
    catch (...) {
        QString strmsg = "Unknown exception in preTheoryPower";
        qDebug() << strmsg;
        return false;
    }
}

void runfill_fmeteorandpower::storeTheoryweather(const QDateTime forecastdatetime)
{
    QString msg, sql;
    try {
        if (!m_dbManager || !m_dbManager->isConnected(db_mysql_mng::TemporaryConnection)) {
            qDebug() << "Database not connected for storeTheoryweather";
            return;
        }

        int radiationsize = m_radiationtheoryValues.size();
        if (radiationsize != 960) {
            msg = "storeTheoryweather: radiation values count mismatch";
            qDebug() << msg;
            return;
        }

        QDateTime dataDatetime = forecastdatetime.addDays(1);
        int valueCounter = 15;

        // Start transaction
        if (!m_dbManager->m_db.transaction()) {
            qDebug() << "Failed to start transaction:" << m_dbManager->m_db.lastError().text();
            return;
        }

        for (int i = 0; i < 960; i++) {
            // Generate meteorological related data
            QString temperature = QString::number(25 + (valueCounter * 0.1));
            QString airpressure = QString::number(1005 + (valueCounter * 0.3));
            QString humidity = QString::number(50 + (valueCounter * 0.5));
            QString winddirection = QString::number(110 + (valueCounter * 0.3));
            QString windspeed = QString::number(4 + (valueCounter * 0.1));
            QString rainfall = QString::number(10 + (valueCounter * 0.5));
            QString cloundcover = QString::number(20 + (valueCounter * 0.8));
            QString radiation_coe1 = "1";
            QString weather_coe1 = "1";
            QString model_coe1 = "1";
            QString inuse_capacity = "1";

            double d_radiation = m_radiationtheoryValues.at(i);

            sql = QString("INSERT INTO `pvfforecast`.`theory_weather` "
                         "(forecast_time, data_time, temperature, airpressure, humidity, "
                         "winddirection, windspeed, rainfall, cloundcover, radiation, "
                         "radiation_coe1, weather_coe1, model_coe1, inuse_capacity, "
                         "scatter, radiation_fz, station_id) "
                         "VALUES ('%1', '%2', '%3', '%4', '%5', '%6', '%7', '%8', '%9', '%10', "
                         "'%11', '%12', '%13', '%14', '%15', '%16', '%17')")
                  .arg(forecastdatetime.toString("yyyy-MM-dd 00:00:00"))
                  .arg(dataDatetime.toString("yyyy-MM-dd hh:mm:00"))
                  .arg(temperature).arg(airpressure).arg(humidity)
                  .arg(winddirection).arg(windspeed).arg(rainfall).arg(cloundcover)
                  .arg(QString::number(d_radiation))
                  .arg(radiation_coe1).arg(weather_coe1).arg(model_coe1).arg(inuse_capacity)
                  .arg(QString::number(d_radiation * 0.5 + (valueCounter * 0.5)))
                  .arg(QString::number(d_radiation * 0.5 + (valueCounter * 0.6)))
                  .arg(m_station_id);

            if (!m_dbManager->executeQuery(sql)) {
                qDebug() << "Failed to insert theory weather data:" << m_dbManager->m_query.lastError().text();
                m_dbManager->m_db.rollback();
                return;
            }

            dataDatetime = dataDatetime.addSecs(15 * 60);
            valueCounter++;
        }

        // Commit transaction
        if (!m_dbManager->m_db.commit()) {
            qDebug() << "Failed to commit transaction:" << m_dbManager->m_db.lastError().text();
            return;
        }

        qDebug() << "storeTheoryweather: successfully stored 960 theory weather records";
    }
    catch (const std::exception& e) {
        QString strmsg = "Exception in storeTheoryweather: ";
        strmsg += e.what();
        qDebug() << strmsg;
        if (m_dbManager && m_dbManager->m_db.isOpen()) {
            m_dbManager->m_db.rollback();
        }
    }
    catch (...) {
        QString strmsg = "Unknown exception in storeTheoryweather";
        qDebug() << strmsg;
        if (m_dbManager && m_dbManager->m_db.isOpen()) {
            m_dbManager->m_db.rollback();
        }
    }
}

// Data filling function
bool runfill_fmeteorandpower::fill_forecastpower_data(const QDateTime& start_time, const QDateTime& end_time,
                                                     const QString& fill_method, const QStringList& table_names)
{

    m_fill_table_names = table_names;
    if (!m_dbManager || !m_dbManager->isConnected(db_mysql_mng::TemporaryConnection)) {
        qDebug() << "Database not connected for fill_forecastpower_data";
        return false;
    }

    try {


        QDateTime modified_start_time = start_time;
        modified_start_time.setTime(QTime(0, 0, 0));

        QDateTime modified_end_time = end_time;
        modified_end_time.setTime(QTime(0, 0, 0));



        qDebug() << "Filling forecast power data from" << modified_start_time.toString("yyyy-MM-dd hh:mm:ss")
                 << "to" << modified_end_time.toString("yyyy-MM-dd hh:mm:ss")
                 << "using method:" << fill_method
                 << "for tables:" << table_names.join(", ");

        if (fill_method == "calc_param")
        {
            return fill_forecastpower_bycalcparam(modified_start_time, modified_end_time, table_names);
        }
        else if (fill_method == "cal_sysA")
        {
            return fill_forecastpower_bycal_sysA(modified_start_time, modified_end_time, table_names);
        }
        else if (fill_method == "cal_sysB")
        {
            return fill_forecastpower_bycal_sysB(modified_start_time, modified_end_time, table_names);
        }
        else if
         (fill_method == "Physical Model Generator")
        {
            return fill_forecastpower_bysimulator(modified_start_time, modified_end_time, table_names);
        } else {
            qDebug() << "Unknown fill method:" << fill_method;
            return false;
        }
    }
    catch (const std::exception& e) {
        qDebug() << "Exception in fill_forecastpower_data:" << e.what();
        return false;
    }
    catch (...) {
        qDebug() << "Unknown exception in fill_forecastpower_data";
        return false;
    }
}

bool runfill_fmeteorandpower::fill_forecastpower_bycalcparam(const QDateTime& start_time, const QDateTime& end_time,
                                                            const QStringList& table_names)
{
    if (!m_dbManager ) {
        qDebug() << "Database not connected for fill_forecastpower_bycalcparam";
        return false;
    }

    try {
        int totalDays = start_time.daysTo(end_time) + 1;
        if (totalDays <= 0) {
            qDebug() << "Invalid date range for fill_forecastpower_bycalcparam";
            return false;
        }

        QDateTime currentDate = start_time;
        int successCount = 0;

        for (int day = 0; day < totalDays; ++day) {
            if (insertForecastPower(currentDate,table_names))
            {
                successCount++;
            }
            currentDate = currentDate.addDays(1);
        }

        qDebug() << "fill_forecastpower_bycalcparam: completed" << successCount << "/" << totalDays << "days";
        return successCount == totalDays;
    }
    catch (const std::exception& e) {
        qDebug() << "Exception in fill_forecastpower_bycalcparam:" << e.what();
        return false;
    }
    catch (...) {
        qDebug() << "Unknown exception in fill_forecastpower_bycalcparam";
        return false;
    }
}

bool runfill_fmeteorandpower::insertForecastPower(const QDateTime forecastTime,const QStringList& tableNames)
{
    QString strmsg;
    try {
        if (!m_dbManager ) {
            qDebug() << "Database not connected for insertForecastPower";
            return false;
        }

        // Get table names list containing "forecast_power"
   //     QStringList forecastPowerTables = getTablesContaining("forecast_power");

        if (!preFPower(forecastTime, m_station_id, tableNames))
        {
            if (getFweather(forecastTime, m_station_id, "forecast_weather"))
            {
                getfit2_power(m_station_id, "fit2_power");
                calFradiation(forecastTime, m_cal_ill_type);
                getfit_k3(forecastTime, m_station_id, "fit3_k3");
                calandstoreFPower(forecastTime, m_station_id, tableNames);
                return true;
            }

        }
        return false;
    }
    catch (const std::exception& e) {
        QString strmsg = "Exception in insertForecastPower: ";
        strmsg += e.what();
        qDebug() << strmsg;
        return false;
    }
    catch (...) {
        QString strmsg = "Unknown exception in insertForecastPower";
        qDebug() << strmsg;
        return false;
    }
}

// Periodic auto run
void runfill_fmeteorandpower::setup_cycle_autorun()
{
    // Set periodic run parameters
    qDebug() << "Cycle auto-run setup completed";
}

void runfill_fmeteorandpower::start_cycle_autorun()
{
    if (!m_dbManager ) {
        qDebug() << "Cannot start cycle auto-run: database not connected";
        return;
    }

    m_dbManager->setAutoRunning(true, "cycle_meteor_power");
    qDebug() << "Cycle auto-run started";
}

void runfill_fmeteorandpower::stop_cycle_autorun()
{
    if (m_dbManager) {
        m_dbManager->setAutoRunning(false, "cycle_meteor_power");
    }
    qDebug() << "Cycle auto-run stopped";
}

// Auxiliary functions
void runfill_fmeteorandpower::printallparas()
{
    qDebug() << "=== Current Parameters ===";
    qDebug() << "Station ID:" << m_station_id;
    qDebug() << "Installed Capacity:" << m_dconncurcapacity;
    qDebug() << "Frequency:" << m_freq;

    // Irradiance calculation parameters - 使用新的变量名
    qDebug() << "--- Irradiance Calculation Parameters ---";
    qDebug() << "Longitude:" << m_cal_ill_m_longitude;
    qDebug() << "Latitude:" << m_cal_ill_m_latitude;
    qDebug() << "PV Module Tilt:" << m_cal_ill_m_pvmodule_tilt;
    qDebug() << "PV Module Azimuth:" << m_cal_ill_m_pvmodule_azimuth;
    qDebug() << "Height:" << m_cal_ill_m_height;
    qDebug() << "Azimuth:" << m_cal_ill_m_azimuth;
    qDebug() << "Zenith Angle:" << m_cal_ill_m_zenith_angle;
    qDebug() << "Incidence Angle:" << m_cal_ill_m_incidence_angle;
    qDebug() << "Declination:" << m_cal_ill_m_declination;
    qDebug() << "Hour Angle:" << m_cal_ill_m_hour_angle;
    qDebug() << "Day of Year:" << m_cal_ill_m_day_of_year;
    qDebug() << "Albedo:" << m_cal_ill_m_albedo;
    qDebug() << "Bifacial Factor:" << m_cal_ill_m_bifacial_factor;
    qDebug() << "Irradiance:" << m_cal_ill_m_irradiance;
    qDebug() << "Area:" << m_cal_ill_m_area;
    qDebug() << "Coefficient A:" << m_cal_ill_m_coeff_a;
    qDebug() << "Coefficient B:" << m_cal_ill_m_coeff_b;
    qDebug() << "Coefficient C:" << m_cal_ill_m_coeff_c;
    qDebug() << "Correction Factor 1:" << m_cal_ill_m_correction_factor1;
    qDebug() << "Correction Factor 2:" << m_cal_ill_m_correction_factor2;
    qDebug() << "Correction Factor 3:" << m_cal_ill_m_correction_factor3;
    qDebug() << "Calculation Type:" << m_cal_ill_type;

    qDebug() << "\nPower Calculation Variables:";
    qDebug() << "---------------------------";
    qDebug() << "m_cal_power_DEFAULT_INI_m_count:" << m_cal_power_DEFAULT_INI_m_count;
    qDebug() << "m_cal_power_DEFAULT_AGING_LOSS:" << m_cal_power_DEFAULT_AGING_LOSS;
    qDebug() << "m_cal_power_DEFAULT_MISMATCH_LOSS:" << m_cal_power_DEFAULT_MISMATCH_LOSS;
    qDebug() << "m_cal_power_DEFAULT_DUST_LOSS:" << m_cal_power_DEFAULT_DUST_LOSS;
    qDebug() << "m_cal_power_DEFAULT_LINE_LOSS:" << m_cal_power_DEFAULT_LINE_LOSS;
    qDebug() << "m_cal_power_DEFAULT_STATION_LOSS:" << m_cal_power_DEFAULT_STATION_LOSS;
    qDebug() << "m_cal_power_DEFAULT_INI_f_n1:" << m_cal_power_DEFAULT_INI_f_n1;
    qDebug() << "m_cal_power_DEFAULT_INI_f_n2:" << m_cal_power_DEFAULT_INI_f_n2;
    qDebug() << "m_cal_power_DEFAULT_INI_f_n3:" << m_cal_power_DEFAULT_INI_f_n3;
    qDebug() << "m_cal_power_DEFAULT_INI_f_A:" << m_cal_power_DEFAULT_INI_f_A;
    qDebug() << "m_cal_power_DEFAULT_INI_f_Ta:" << m_cal_power_DEFAULT_INI_f_Ta;
    qDebug() << "m_cal_power_DEFAULT_INI_f_Tw:" << m_cal_power_DEFAULT_INI_f_Tw;
    qDebug() << "m_cal_power_DEFAULT_ratedPower:" << m_cal_power_DEFAULT_ratedPower;
    qDebug() << "m_cal_power_DEFAULT_moduleCount:" << m_cal_power_DEFAULT_moduleCount;
    qDebug() << "m_cal_power_DEFAULT_inverterEfficiency:" << m_cal_power_DEFAULT_inverterEfficiency;
}

void runfill_fmeteorandpower::printStringList(const QStringList &strList, const QString& listName)
{
    qDebug() << "List:" << listName << "Size:" << strList.size();
    for (int i = 0; i < qMin(strList.size(), 10); ++i) {
        qDebug() << "  " << i << ":" << strList.at(i);
    }
    if (strList.size() > 10) {
        qDebug() << "  ... and" << (strList.size() - 10) << "more items";
    }
}

void runfill_fmeteorandpower::printDoubleList(const QList<double>& m_datas, const QString& listName)
{
    qDebug() << "List:" << listName << "Size:" << m_datas.size();
    for (int i = 0; i < qMin(m_datas.size(), 10); ++i) {
        qDebug() << "  " << i << ":" << m_datas[i];
    }
    if (m_datas.size() > 10) {
        qDebug() << "  ... and" << (m_datas.size() - 10) << "more items";
    }
}

void runfill_fmeteorandpower::print10days(int year, int month, int day)
{
    QDate dataDate = QDate(year, month, day).addDays(1);
    QDateTime forecastDatetime(QDate(year, month, day), QTime(0, 0, 0));
    QDateTime dataDatetime(QDate(year, month, day), QTime(0, 0, 0));

    qDebug() << "Printing 10 days forecast schedule";

    for (int i = 0; i < 960; i++) {
        qDebug() << "print10days---i=" << i
                 << "---forecastTime=" << forecastDatetime.toString("yyyy-MM-dd hh:mm:00")
                 << "---dataTime=" << dataDatetime.toString("yyyy-MM-dd hh:mm:00");
        dataDatetime = dataDatetime.addSecs(15 * 60);
    }

    qDebug() << "10 days forecast schedule printing completed";
}

void runfill_fmeteorandpower::printNextSixHours()
{
    QDateTime forecastDatetime = QDateTime::currentDateTime();
    qDebug() << "Printing next 6 hours schedule";

    // Adjust minutes to next 15-minute interval
    int currentMinute = forecastDatetime.time().minute();
    int adjustMinutes = 15 - (currentMinute % 15);
    if (adjustMinutes == 15) adjustMinutes = 0;

    forecastDatetime = forecastDatetime.addSecs(adjustMinutes * 60);
    QDateTime dataDateTime = forecastDatetime.addSecs(15 * 60);

    for (int i = 0; i < 24; i++) {
        qDebug() << "printNextSixHours--i=" << i
                 << "forecastDatetime=" << forecastDatetime.toString("yyyy-MM-dd hh:mm:00")
                 << "dataDatetime=" << dataDateTime.toString("yyyy-MM-dd hh:mm:00");
        dataDateTime = dataDateTime.addSecs(15 * 60);
    }

    qDebug() << "Next 6 hours schedule printing completed";
}

// Other methods that need implementation (placeholder implementation)
bool runfill_fmeteorandpower::getTheoryweather(const QDateTime forecastdatetime, QString m_station_id)
{
    // To be implemented
    qDebug() << "getTheoryweather called - method not implemented";
    return false;
}

bool runfill_fmeteorandpower::generateTheoryweather(const QDateTime forecastdatetime, QString cal_ill_type)
{
    // To be implemented
    qDebug() << "generateTheoryweather called - method not implemented";
    return false;
}

void runfill_fmeteorandpower::getTheorycoe(QString stationid)
{
    // To be implemented
    qDebug() << "getTheorycoe called - method not implemented";
}

bool runfill_fmeteorandpower::store_power_data_to_table(const QDateTime& start_time,const QDateTime& end_time,const QVector<QString>& power_values,const QString& table_name)
{
    QString msg;
       try {
           if (!m_dbManager || !m_dbManager->isConnected(db_mysql_mng::TemporaryConnection)) {
               qDebug() << "store_power_data_to_table: database not connected";
               return false;
           }

           // Clear existing data for the date range
           QString delete_sql = QString("DELETE FROM `pvfforecast`.`%1` WHERE forecast_time ='%2'  AND station_id = '%3'")
                               .arg(table_name)
                               .arg(start_time.toString("yyyy-MM-dd 00:00:00"))
                               .arg(m_station_id);

           if (!m_dbManager->executeQuery(delete_sql)) {
               qDebug() << "store_power_data_to_table: failed to clear existing data:" << m_dbManager->m_query.lastError().text();
               return false;
           }

           // Calculate time intervals (15 minutes)
           int total_intervals = start_time.daysTo(end_time) * 96 + 1; // 96 intervals per day
           QDateTime current_time = start_time.addDays(1);
           int value_index = 0;


           // Insert generated power data
           for (int i = 0; i < total_intervals && value_index < power_values.size(); i++)
           {
               double power_value = power_values[value_index].toDouble();
               double lower_limit = power_value * 0.8;
               double upper_limit = power_value * 1.2;

               QString insert_sql = QString(
                   "INSERT INTO `pvfforecast`.`%1` (forecast_time, data_time, powervalue, "
                   "powervalue_lowerlimit, powervalue_upperlimit, station_id) "
                   "VALUES ('%2', '%3', %4, %5, %6, '%7')")
                   .arg(table_name)
                   .arg(start_time.toString("yyyy-MM-dd 00:00:00"))
                   .arg(current_time.toString("yyyy-MM-dd hh:mm:00"))
                   .arg(QString::number(power_value, 'f', 2))
                   .arg(QString::number(lower_limit, 'f', 2))
                   .arg(QString::number(upper_limit, 'f', 2))
                   .arg(m_station_id);

               if (!m_dbManager->executeQuery(insert_sql))
               {
                   qDebug() << "store_power_data_to_table: failed to insert record:" << m_dbManager->m_query.lastError().text();
                   m_dbManager->m_db.rollback();
                   return false;
               }

               current_time = current_time.addSecs(15 * 60); // 15 minutes
               value_index++;
           }


           qDebug() << "store_power_data_to_table: successfully stored" << value_index << "records to table" << table_name;
           return true;
       }
       catch (const std::exception& e) {
           QString strmsg = "Exception in store_power_data_to_table: ";
           strmsg += e.what();
           qDebug() << strmsg;
           if (m_dbManager && m_dbManager->m_db.isOpen()) {
               m_dbManager->m_db.rollback();
           }
           return false;
       }
       catch (...) {
           QString strmsg = "Unknown exception in store_power_data_to_table";
           qDebug() << strmsg;
           if (m_dbManager && m_dbManager->m_db.isOpen()) {
               m_dbManager->m_db.rollback();
           }
           return false;
       }
}
bool runfill_fmeteorandpower::fill_forecastpower_bysimulator(const QDateTime& start_time, const QDateTime& end_time, const QStringList& table_names)
{
    QString msg;
        try {
            if (!m_dbManager || !m_dbManager->isConnected(db_mysql_mng::TemporaryConnection)) {
                qDebug() << "Database not connected for fill_forecastpower_bysimulator";
                return false;
            }

            //1.计算总共要预测的天数
            int total_days = start_time.daysTo(end_time) + 1;  // 包含起止日期
            if (total_days <= 0)
            {
                qDebug()<<"fill_forecastpower_bysimulator: total_days"<<total_days;
                return false;
            }
            qDebug()<<"fill_forecastpower_bysimulator: total_days"<<total_days;
            QDateTime forecast_time=start_time;
            //2.for 循环处理每天的预测流程
            for(int i =0;i<total_days;i++)
            {

               // 2.1 多表判断，是否有值 Check if any table already has data in the date range
                bool hasDataInAnyTable = false;
                for (const QString& tableName : table_names)
                {
                    QString sql = QString("SELECT count(*) FROM `pvfforecast`.`%1` WHERE forecast_time = '%2'  AND station_id = '%3'")
                                  .arg(tableName)
                                  .arg(forecast_time.toString("yyyy-MM-dd 00:00:00"))
                                  .arg(m_station_id);

                    if (m_dbManager->executeQuery(sql))
                     {
                        if (m_dbManager->m_query.next())
                        {
                            int record_count = m_dbManager->m_query.value("count(*)").toInt();
                            qDebug() << "fill_forecastpower_bysimulator: table" << tableName << "has" << record_count << "records in date range";

                            if (record_count > 0)
                            {
                                hasDataInAnyTable = true;
                                qDebug() << "fill_forecastpower_bysimulator: forecasttime:"<< forecast_time << "tableName:"<< tableName<< "already has data, skipping generation";
                                break;
                            }
                        }
                    }
                    else
                    {
                        qDebug() << "fill_forecastpower_bysimulator: query failed for table" << tableName << ":" << m_dbManager->m_query.lastError().text();
                        // If query fails, assume data exists to avoid duplicate generation
                        hasDataInAnyTable = true;
                        break;
                    }
                }
                // If any table has data, skip generation
                if (hasDataInAnyTable)
                {
                    qDebug() << "fill_forecastpower_bysimulator: data already exists in one or more tables, skipping simulator generation";
                    forecast_time=forecast_time.addDays(1);
                    continue;
                }


                qDebug() << "continue后  forecast_time："<<forecast_time;

                // 2.2每次预测生成10天的数据
                double station_capacity = m_dconncurcapacity.isEmpty() ? 1000.0 : m_dconncurcapacity.toDouble();
                double longitude = m_cal_ill_m_longitude.isEmpty() ? 118.78 : m_cal_ill_m_longitude.toDouble();
                double latitude = m_cal_ill_m_latitude.isEmpty() ? 32.04 : m_cal_ill_m_latitude.toDouble();
                double base_power = station_capacity * 0.8;

               // Generate power data for each day
               QVector<QString> all_power_values;
               QDateTime current_date = start_time;
               for (int day = 0; day < 10; ++day)
               {

                   QDateTime day_start = QDateTime(current_date.date(), QTime(0, 0, 0));
                   QDateTime day_end = QDateTime(current_date.date(), QTime(23, 45, 0)); // 15-minute intervals until 23:45

                   // Generate power data for this day using physical model
                    QVector<QString> daily_power_values = m_physical_model.generate_power_data(
                        day_start, day_end, base_power, station_capacity, longitude, latitude);
                    qDebug() << "fill_forecastpower_bysimulator: generated  day_start:" <<day_start <<"day_end:"<<day_end<<"daily_power_values.size()"<<daily_power_values.size();

                    all_power_values.append(daily_power_values);
                    current_date = current_date.addDays(1);
               }
               qDebug() << "fill_forecastpower_bysimulator: generated  forecast_time:"<<forecast_time<<" all_power_values.size():" << all_power_values.size();


              // 2.3 向多表插入数据 Store generated data to database tables
               bool all_tables_success = true;
               for (const QString& table_name : table_names)
               {
                    //预测时间 start_time
                   bool table_success = store_power_data_to_table( forecast_time, end_time, all_power_values,table_name);
                   if (!table_success)
                   {
                        all_tables_success = false;
                        qDebug() << "fill_forecastpower_bysimulator: failed to store data to table" << table_name;
                   }
                   else
                   {
                        qDebug() << "fill_forecastpower_bysimulator: successfully stored data to table" << table_name;
                    }
                }

                if (all_tables_success)
                {
                    qDebug() << "fill_forecastpower_bysimulator: data generation and storage completed successfully";
                    continue;
                }
                else
                {
                    qDebug() << "fill_forecastpower_bysimulator: data generation completed with some table storage failures";
                    continue;
                }
                forecast_time=forecast_time.addDays(1);
            }


        }
        catch (const std::exception& e)
        {
            QString strmsg = "Exception in fill_forecastpower_bysimulator: ";
            strmsg += e.what();
            qDebug() << strmsg;
            return false;
        }
        catch (...)
       {
            QString strmsg = "Unknown exception in fill_forecastpower_bysimulator";
            qDebug() << strmsg;
            return false;
        }
}



bool runfill_fmeteorandpower::fill_fUltraShortPower_data(const QDateTime& start_time, const QDateTime& end_time, const QString& fill_method, const QStringList& table_names)
{
    m_fill_table_names = table_names;
    if (!m_dbManager || !m_dbManager->isConnected(db_mysql_mng::TemporaryConnection)) {
        qDebug() << "Database not connected for fill_fUltraShortPower_data";
        return false;
    }

    try {


        QDateTime modified_start_time = start_time;
        modified_start_time.setTime(QTime(0, 0, 0));

        QDateTime modified_end_time = end_time;
        modified_end_time.setTime(QTime(0, 0, 0));



        qDebug() << "Filling fUltraShortPower_data data from" << modified_start_time.toString("yyyy-MM-dd hh:mm:ss")
                 << "to" << modified_end_time.toString("yyyy-MM-dd hh:mm:ss")
                 << "using method:" << fill_method
                 << "for tables:" << table_names.join(", ");

        if (fill_method == "calc_param")
        {
            return fill_fUltraShortPower_bycalcparam(modified_start_time, modified_end_time, table_names);
        }
        else if
         (fill_method == "Physical Model Generator")
        {
            return fill_fUltraShortPower_bysimulator(modified_start_time, modified_end_time, table_names);
        } else {
            qDebug() << "Unknown fill method:" << fill_method;
            return false;
        }
    }
    catch (const std::exception& e) {
        qDebug() << "Exception in fill_fUltraShortPower_data:" << e.what();
        return false;
    }
    catch (...) {
        qDebug() << "Unknown exception in fill_fUltraShortPower_data";
        return false;
    }
}


bool runfill_fmeteorandpower::fill_fUltraShortPower_bycalcparam(const QDateTime& start_time, const QDateTime& end_time,
                                                                  const QStringList& table_names)
    {
        if (!m_dbManager || !m_dbManager->isConnected(db_mysql_mng::TemporaryConnection)) {
            qDebug() << "Database not connected for fill_fUltraShortPower_bycalcparam";
            return false;
        }

        try {
            int totalDays = start_time.daysTo(end_time) + 1;
            if (totalDays <= 0) {
                qDebug() << "Invalid date range for fill_fUltraShortPower_bycalcparam";
                return false;
            }

            QDateTime currentDate = start_time;
            int successCount = 0;

            for (int day = 0; day < totalDays; ++day) {
                // 清理变量，确保每次计算都是独立的
                cleanallvars();

                // 获取包含"forecast_weather"的表名
                QStringList forecastWeatherTables = getTablesContaining("forecast_weather");
                QString weatherTableName = forecastWeatherTables.isEmpty() ? "forecast_weather" : forecastWeatherTables.first();

                // 执行超短期功率预测的计算流程
                if (!preFUltraShortPower(currentDate, m_station_id, table_names)) {
                    if (getFweather(currentDate, m_station_id, "forecast_weather")) {
                        getfit2_power(m_station_id, "fit2_power");
                        calFradiation(currentDate, m_cal_ill_type);
                        getfit_k3(currentDate, m_station_id, "fit3_k3");
                        calandstoreFUltraShortPower(currentDate, m_station_id, table_names);
                        successCount++;
                        qDebug() << "fill_fUltraShortPower_bycalcparam: successfully processed day"
                                 << currentDate.toString("yyyy-MM-dd");
                    } else {
                        qDebug() << "fill_fUltraShortPower_bycalcparam: failed to get weather data for day"
                                 << currentDate.toString("yyyy-MM-dd");
                    }
                } else {
                    qDebug() << "fill_fUltraShortPower_bycalcparam: data already exists for day"
                             << currentDate.toString("yyyy-MM-dd") << "- skipping";
                    successCount++; // 数据已存在也算成功
                }

                currentDate = currentDate.addDays(1);
            }

            qDebug() << "fill_fUltraShortPower_bycalcparam: completed" << successCount << "/" << totalDays << "days";
            return successCount == totalDays;
        }
        catch (const std::exception& e) {
            qDebug() << "Exception in fill_fUltraShortPower_bycalcparam:" << e.what();
            return false;
        }
        catch (...) {
            qDebug() << "Unknown exception in fill_fUltraShortPower_bycalcparam";
            return false;
        }
    }



bool runfill_fmeteorandpower::store_UltraShortpower_data_to_table(const QDateTime& start_time,const QDateTime& end_time,const QVector<QString>& power_values,const QString& table_name)
{
    QString msg;
       try {
           if (!m_dbManager || !m_dbManager->isConnected(db_mysql_mng::TemporaryConnection)) {
               qDebug() << "store_UltraShortpower_data_to_table: database not connected";
               return false;
           }

           // Clear existing data for the date range
           QString delete_sql = QString("DELETE FROM `pvfforecast`.`%1` WHERE forecast_time >= '%2' AND forecast_time <= '%3' AND station_id = '%4'")
                               .arg(table_name)
                               .arg(start_time.toString("yyyy-MM-dd 00:00:00"))
                               .arg(end_time.toString("yyyy-MM-dd 23:59:59"))
                               .arg(m_station_id);

           if (!m_dbManager->executeQuery(delete_sql)) {
               qDebug() << "store_UltraShortpower_data_to_table: failed to clear existing data:" << m_dbManager->m_query.lastError().text();
               return false;
           }

           // Calculate time intervals (15 minutes)
           int total_intervals = start_time.daysTo(end_time) * 96 + 1; // 96 intervals per day
           QDateTime current_time = start_time;
           int value_index = 0;


           // Insert generated power data
           for (int i = 0; i < total_intervals && value_index < power_values.size(); i++)
           {
               double power_value = power_values[value_index].toDouble();
               double lower_limit = power_value * 0.8;
               double upper_limit = power_value * 1.2;

               QString insert_sql = QString(
                   "INSERT INTO `pvfforecast`.`%1` (forecast_time, data_time, powervalue, "
                   "powervalue_lowerlimit, powervalue_upperlimit, station_id) "
                   "VALUES ('%2', '%3', %4, %5, %6, '%7')")
                   .arg(table_name)
                   .arg(start_time.toString("yyyy-MM-dd 00:00:00"))
                   .arg(current_time.toString("yyyy-MM-dd hh:mm:00"))
                   .arg(QString::number(power_value, 'f', 2))
                   .arg(QString::number(lower_limit, 'f', 2))
                   .arg(QString::number(upper_limit, 'f', 2))
                   .arg(m_station_id);

               if (!m_dbManager->executeQuery(insert_sql))
               {
                   qDebug() << "store_UltraShortpower_data_to_table: failed to insert record:" << m_dbManager->m_query.lastError().text();
                   m_dbManager->m_db.rollback();
                   return false;
               }

               current_time = current_time.addSecs(15 * 60); // 15 minutes
               value_index++;
           }


           qDebug() << "store_UltraShortpower_data_to_table: successfully stored" << value_index << "records to table" << table_name;
           return true;
       }
       catch (const std::exception& e) {
           QString strmsg = "Exception in store_UltraShortpower_data_to_table: ";
           strmsg += e.what();
           qDebug() << strmsg;
           if (m_dbManager && m_dbManager->m_db.isOpen()) {
               m_dbManager->m_db.rollback();
           }
           return false;
       }
       catch (...) {
           QString strmsg = "Unknown exception in store_UltraShortpower_data_to_table";
           qDebug() << strmsg;
           if (m_dbManager && m_dbManager->m_db.isOpen()) {
               m_dbManager->m_db.rollback();
           }
           return false;
       }
}


bool runfill_fmeteorandpower::fill_fUltraShortPower_bysimulator(const QDateTime& start_time, const QDateTime& end_time, const QStringList& table_names)
{
    QString msg;
    try {
        if (!m_dbManager || !m_dbManager->isConnected(db_mysql_mng::TemporaryConnection)) {
            qDebug() << "Database not connected for fill_fUltraShortPower_bysimulator";
            return false;
        }

        // Check if any table already has data in the date range
        bool hasDataInAnyTable = false;
        for (const QString& tableName : table_names)
        {
            QString sql = QString("SELECT count(*) FROM `pvfforecast`.`%1` WHERE forecast_time >= '%2' AND forecast_time <= '%3' AND station_id = '%4'")
                          .arg(tableName)
                          .arg(start_time.toString("yyyy-MM-dd 00:00:00"))
                          .arg(end_time.toString("yyyy-MM-dd 23:59:59"))
                          .arg(m_station_id);

            if (m_dbManager->executeQuery(sql)) {
                if (m_dbManager->m_query.next()) {
                    int record_count = m_dbManager->m_query.value("count(*)").toInt();
                    qDebug() << "fill_fUltraShortPower_bysimulator: table" << tableName << "has" << record_count << "records in date range";

                    if (record_count > 0) {
                        hasDataInAnyTable = true;
                        qDebug() << "fill_fUltraShortPower_bysimulator: table" << tableName << "already has data, skipping generation";
                        break;
                    }
                }
            } else {
                qDebug() << "fill_fUltraShortPower_bysimulator: query failed for table" << tableName << ":" << m_dbManager->m_query.lastError().text();
                // If query fails, assume data exists to avoid duplicate generation
                hasDataInAnyTable = true;
                break;
            }
        }

        // If any table has data, skip generation
        if (hasDataInAnyTable) {
            qDebug() << "fill_fUltraShortPower_bysimulator: data already exists in one or more tables, skipping simulator generation";
            return false;
        }

        qDebug() << "fill_fUltraShortPower_bysimulator: no existing data found, proceeding with simulator data generation";

        // Calculate total days and time intervals
        int total_days = start_time.daysTo(end_time) + 1;
        if (total_days <= 0) {
            qDebug() << "fill_fUltraShortPower_bysimulator: invalid date range";
            return false;
        }

        qDebug() << "fill_fUltraShortPower_bysimulator: generating data for" << total_days << "days";

        // Get station parameters for physical model
        double station_capacity = m_dconncurcapacity.isEmpty() ? 1000.0 : m_dconncurcapacity.toDouble();
        double longitude = m_cal_ill_m_longitude.isEmpty() ? 118.78 : m_cal_ill_m_longitude.toDouble();
        double latitude = m_cal_ill_m_latitude.isEmpty() ? 32.04 : m_cal_ill_m_latitude.toDouble();
        double base_power = station_capacity * 0.8; // Use 80% of capacity as base power

        // Generate and insert data for each table
        bool all_tables_success = true;

        for (const QString& table_name : table_names) {
            bool table_success = generateAndInsertUltraShortPowerData(start_time, end_time, table_name,
                                                                      station_capacity, base_power,
                                                                      longitude, latitude);
            if (!table_success) {
                all_tables_success = false;
                qDebug() << "fill_fUltraShortPower_bysimulator: failed to generate and insert data to table" << table_name;
            } else {
                qDebug() << "fill_fUltraShortPower_bysimulator: successfully generated and inserted data to table" << table_name;
            }
        }

        if (all_tables_success) {
            qDebug() << "fill_fUltraShortPower_bysimulator: data generation and insertion completed successfully";
            return true;
        } else {
            qDebug() << "fill_fUltraShortPower_bysimulator: data generation completed with some table insertion failures";
            return false;
        }
    }
    catch (const std::exception& e) {
        QString strmsg = "Exception in fill_fUltraShortPower_bysimulator: ";
        strmsg += e.what();
        qDebug() << strmsg;
        return false;
    }
    catch (...) {
        QString strmsg = "Unknown exception in fill_fUltraShortPower_bysimulator";
        qDebug() << strmsg;
        return false;
    }
}

bool runfill_fmeteorandpower::generateAndInsertUltraShortPowerData(const QDateTime& start_time, const QDateTime& end_time,
                                                                       const QString& table_name, double station_capacity,
                                                                       double base_power, double longitude, double latitude)
    {
        const int POINTS_PER_DAY = 96;      // 96 forecast_time points per day
        const int DATAPOINTS_PER_FORECAST = 16;  // 16 data_time points per forecast_time

        // Calculate total days
        int total_days = start_time.daysTo(end_time) + 1;
        if (total_days <= 0) {
            qDebug() << "generateAndInsertUltraShortPowerData: invalid date range";
            return false;
        }

        QDate currentDate = start_time.date();
        int recordCount = 0;
        int valueCounter = 1;

        // Process each day
        for (int day = 0; day < total_days; day++) {
            // Define day start and end times
            QDateTime dayStart(currentDate, QTime(0, 0, 0));
            QDateTime dayEnd(currentDate, QTime(23, 45, 0));

            // Generate power data for the entire day using physical model
            QVector<QString> dailyPowerData = m_physical_model.generate_power_data(
                dayStart, dayEnd, base_power, station_capacity, longitude, latitude);

            if (dailyPowerData.size() != POINTS_PER_DAY) {
                qDebug() << "generateAndInsertUltraShortPowerData: generated data count mismatch for day" << currentDate.toString("yyyy-MM-dd");
                return false;
            }

            // Process each forecast time (every 15 minutes)
            QDateTime forecastTime(dayStart);
            int powerDataIndex = 0;

            for (int hour = 0; hour < 24; hour++) {
                for (int minute = 0; minute < 4; minute++) {
                    // Generate data_time starting from forecast_time + 15 minutes
                    QDateTime dataTime = forecastTime.addSecs(15 * 60);

                    // Generate 16 data points for each forecast time
                    for (int i = 1; i <= DATAPOINTS_PER_FORECAST; i++) {
                        // Get power value from pre-generated daily data
                        if (powerDataIndex + i - 1 >= dailyPowerData.size()) {
                            qDebug() << "generateAndInsertUltraShortPowerData: power data index out of range";
                            return false;
                        }

                        double powerValue = dailyPowerData[powerDataIndex + i - 1].toDouble();

                        // Calculate limits based on generated power value
                        double lowerLimit = powerValue * 0.8;
                        double upperLimit = powerValue * 1.2;
                        QString valueName = QString("value%1").arg(valueCounter);

                        // Build SQL insert statement
                        QString sql = QString("INSERT INTO `pvfforecast`.`%1` "
                                              "(forecast_time, data_time, valuename, "
                                              "powervalue, powervalue_lowerlimit, powervalue_upperlimit, station_id) "
                                              "VALUES ('%2', '%3', '%4', '%5', '%6', '%7', '%8')")
                                      .arg(table_name)
                                      .arg(forecastTime.toString("yyyy-MM-dd hh:mm:ss"))
                                      .arg(dataTime.toString("yyyy-MM-dd hh:mm:ss"))
                                      .arg(valueName)
                                      .arg(QString::number(powerValue))
                                      .arg(QString::number(lowerLimit))
                                      .arg(QString::number(upperLimit))
                                      .arg(m_station_id);

                        // Execute SQL insert
                        if (!m_dbManager->executeQuery(sql)) {
                            qDebug() << "generateAndInsertUltraShortPowerData: insert failed for table" << table_name
                                     << ":" << m_dbManager->m_query.lastError().text();
                            return false;
                        }

                        recordCount++;
                        valueCounter++;
                        dataTime = dataTime.addSecs(15 * 60); // Increment by 15 minutes
                    }

                    forecastTime = forecastTime.addSecs(15 * 60); // Move to next forecast time
                    powerDataIndex++; // Move to next power data point
                }
            }

            currentDate = currentDate.addDays(1); // Move to next day
        }

        qDebug() << "generateAndInsertUltraShortPowerData: inserted" << recordCount << "records to table" << table_name;
        return true;
    }


bool runfill_fmeteorandpower::fill_theorypower_data(const QDateTime& start_time, const QDateTime& end_time, const QString& fill_method, const QStringList& table_names)
{
    // To be implemented
    qDebug() << "fill_theorypower_data called - method not implemented";
    return false;
}

bool runfill_fmeteorandpower::fill_theorypower_bycalcparam(const QDateTime& start_time, const QDateTime& end_time, const QStringList& table_names)
{
    // To be implemented
    qDebug() << "fill_theorypower_bycalcparam called - method not implemented";
    return false;
}

bool runfill_fmeteorandpower::fill_theorypower_bysimulator(const QDateTime& start_time, const QDateTime& end_time, const QStringList& table_names)
{
    // To be implemented
    qDebug() << "fill_theorypower_bysimulator called - method not implemented";
    return false;
}

bool runfill_fmeteorandpower::fill_forecastweather_data(const QDateTime& start_time, const QDateTime& end_time, const QString& fill_method, const QStringList& table_names)
{
    m_fill_table_names = table_names;
        if (!m_dbManager || !m_dbManager->isConnected(db_mysql_mng::TemporaryConnection)) {
            qDebug() << "Database not connected for fill_forecastweather_data";
            return false;
        }

        try {
            QDateTime modified_start_time = start_time;
            modified_start_time.setTime(QTime(0, 0, 0));

            QDateTime modified_end_time = end_time;
            modified_end_time.setTime(QTime(0, 0, 0));

            qDebug() << "Filling forecast weather data from" << modified_start_time.toString("yyyy-MM-dd hh:mm:ss")
                     << "to" << modified_end_time.toString("yyyy-MM-dd hh:mm:ss")
                     << "using method:" << fill_method
                     << "for tables:" << table_names.join(", ");

            if (fill_method == "calc_param") {
                return fill_forecastweather_bycalcparam(modified_start_time, modified_end_time, table_names);
            }
            else if (fill_method == "Physical Model Generator") {
                return fill_forecastweather_bysimulator(modified_start_time, modified_end_time, table_names);
            } else {
                qDebug() << "Unknown fill method:" << fill_method;
                return false;
            }
        }
        catch (const std::exception& e) {
            qDebug() << "Exception in fill_forecastweather_data:" << e.what();
            return false;
        }
        catch (...) {
            qDebug() << "Unknown exception in fill_forecastweather_data";
            return false;
        }
}


bool runfill_fmeteorandpower::fill_forecastweather_bycalcparam(const QDateTime& start_time, const QDateTime& end_time, const QStringList& table_names)
{
    if (!m_dbManager || !m_dbManager->isConnected(db_mysql_mng::TemporaryConnection)) {
        qDebug() << "Database not connected for fill_forecastweather_bycalcparam";
        return false;
    }

    try {
        // 这里我们忽略传入的start_time和end_time，使用当前日期作为预测时间
        // 生成从第二天开始的10天数据

        QDateTime current_date = QDateTime::currentDateTime();
        QDateTime forecast_time(current_date.date(), QTime(0, 0, 0));

        qDebug() << "fill_forecastweather_bycalcparam: Starting 10-day forecast weather data generation";
        qDebug() << "Forecast Time:" << forecast_time.toString("yyyy-MM-dd hh:mm:ss");
        qDebug() << "Data Time Range:" << forecast_time.addDays(1).toString("yyyy-MM-dd hh:mm:ss")
                 << "to" << forecast_time.addDays(10).toString("yyyy-MM-dd 23:45:00");

        // 检查是否已存在该预测时间的数据
        bool shouldGenerateData = false;
        for (const QString& table_name : table_names) {
            QString check_sql = QString("SELECT COUNT(*) FROM `pvfforecast`.`%1` WHERE forecast_time = '%2' AND station_id = '%3'")
                              .arg(table_name)
                              .arg(forecast_time.toString("yyyy-MM-dd 00:00:00"))
                              .arg(m_station_id);

            if (m_dbManager->executeQuery(check_sql) && m_dbManager->m_query.next()) {
                int existing_count = m_dbManager->m_query.value(0).toInt();
                if (existing_count == 0) {
                    shouldGenerateData = true;
                    qDebug() << "No existing data found for forecast time" << forecast_time.toString("yyyy-MM-dd") << "in table" << table_name;
                    break;
                } else {
                    qDebug() << "Data already exists for forecast time" << forecast_time.toString("yyyy-MM-dd")
                             << "in table" << table_name << "(" << existing_count << "records)";
                }
            }
        }

        if (!shouldGenerateData) {
            qDebug() << "Data already exists for forecast time" << forecast_time.toString("yyyy-MM-dd") << ", skipping generation";
            return true;
        }

        // 清理变量，准备生成数据
        cleanallvars();

        // 获取源气象数据表名
        QString weatherSourceTable = "forecast_weather"; // 默认源表

        // 尝试从源表获取10天气象数据
        bool hasSourceData = false;

        // 计算源数据的日期范围（从明天开始的10天）
        QDateTime source_start_time = forecast_time.addDays(1);
        QDateTime source_end_time = forecast_time.addDays(10);

        qDebug() << "Looking for source weather data from" << source_start_time.toString("yyyy-MM-dd")
                 << "to" << source_end_time.toString("yyyy-MM-dd");

        // 检查源表中是否有足够的数据
        QString check_source_sql = QString("SELECT COUNT(*) FROM `pvfforecast`.`%1` WHERE data_time >= '%2' AND data_time <= '%3' AND station_id = '%4'")
                                  .arg(weatherSourceTable)
                                  .arg(source_start_time.toString("yyyy-MM-dd 00:00:00"))
                                  .arg(source_end_time.toString("yyyy-MM-dd 23:59:59"))
                                  .arg(m_station_id);

        if (m_dbManager->executeQuery(check_source_sql) && m_dbManager->m_query.next()) {
            int source_count = m_dbManager->m_query.value(0).toInt();
            if (source_count >= 960) { // 需要至少960个数据点
                hasSourceData = true;
                qDebug() << "Found" << source_count << "source weather data records";
            } else {
                qDebug() << "Insufficient source data:" << source_count << "records found, need 960";
            }
        }

        if (hasSourceData) {
            // 从源表获取气象数据
            QString get_source_sql = QString("SELECT * FROM `pvfforecast`.`%1` WHERE data_time >= '%2' AND data_time <= '%3' AND station_id = '%4' ORDER BY data_time LIMIT 960")
                                    .arg(weatherSourceTable)
                                    .arg(source_start_time.toString("yyyy-MM-dd 00:00:00"))
                                    .arg(source_end_time.toString("yyyy-MM-dd 23:59:59"))
                                    .arg(m_station_id);

            if (m_dbManager->executeQuery(get_source_sql)) {
                int record_count = 0;
                while (m_dbManager->m_query.next() && record_count < 960) {
                    // 读取各种气象数据
                    QString temperature = m_dbManager->m_query.value("temperature").toString();
                    QString radiation = m_dbManager->m_query.value("radiation").toString();
                    QString humidity = m_dbManager->m_query.value("humidity").toString();
                    QString windspeed = m_dbManager->m_query.value("windspeed").toString();
                    QString airpressure = m_dbManager->m_query.value("airpressure").toString();
                    QString cloudcover = m_dbManager->m_query.value("cloudcover").toString();

                    if (!temperature.isEmpty()) m_temperatures.append(temperature);
                    if (!radiation.isEmpty()) m_radiationDBValues.append(radiation);
                    if (!humidity.isEmpty()) m_humiditys.append(humidity);
                    if (!windspeed.isEmpty()) m_windspeeds.append(windspeed);
                    if (!airpressure.isEmpty()) m_airpressures.append(airpressure);
                    if (!cloudcover.isEmpty()) m_cloudcovers.append(cloudcover);

                    record_count++;
                }

                if (record_count == 960) {
                    qDebug() << "Successfully loaded" << record_count << "source weather records";

                    // 存储计算后的气象数据到目标表
                    bool all_tables_success = true;
                    for (const QString& table_name : table_names) {
                        bool table_success = storeCalculated10DayWeatherData(forecast_time, table_name);
                        if (!table_success) {
                            all_tables_success = false;
                            qDebug() << "Failed to store calculated weather data to table" << table_name;
                        } else {
                            qDebug() << "Successfully stored calculated weather data to table" << table_name;
                        }
                    }

                    return all_tables_success;
                } else {
                    qDebug() << "Insufficient records loaded from source:" << record_count << "instead of 960";
                }
            } else {
                qDebug() << "Failed to query source weather data:" << m_dbManager->m_query.lastError().text();
            }
        }

        // 如果源数据不足，使用模拟器作为备选方案
        qDebug() << "Insufficient source data, using simulator as fallback";
        return fill_forecastweather_bysimulator(start_time, end_time, table_names);
    }
    catch (const std::exception& e) {
        qDebug() << "Exception in fill_forecastweather_bycalcparam:" << e.what();
        return false;
    }
    catch (...) {
        qDebug() << "Unknown exception in fill_forecastweather_bycalcparam";
        return false;
    }
}


bool runfill_fmeteorandpower::storeCalculatedWeatherData(const QDateTime& forecast_time, const QStringList& table_names)
{
    try {
        if (!m_dbManager || !m_dbManager->isConnected(db_mysql_mng::TemporaryConnection)) {
            qDebug() << "Database not connected for storeCalculatedWeatherData";
            return false;
        }

        // 检查是否有足够的气象数据
        if (m_temperatures.isEmpty() || m_radiationDBValues.isEmpty()) {
            qDebug() << "Insufficient weather data for calculation";
            return false;
        }

        bool allTablesSuccess = true;

        for (const QString& table_name : table_names) {
            // 删除该日期的现有数据
            QString deleteSql = QString("DELETE FROM `pvfforecast`.`%1` WHERE forecast_time = '%2' AND station_id = '%3'")
                                .arg(table_name)
                                .arg(forecast_time.toString("yyyy-MM-dd 00:00:00"))
                                .arg(m_station_id);

            if (!m_dbManager->executeQuery(deleteSql)) {
                qDebug() << "Failed to delete existing data from" << table_name << ":" << m_dbManager->m_query.lastError().text();
                allTablesSuccess = false;
                continue;
            }

            // 插入新的气象数据
            QDateTime dataTime = forecast_time.addDays(1); // 数据时间从第二天开始
            int recordsInserted = 0;

            for (int i = 0; i < m_temperatures.size() && i < 960; i++) { // 最多960条记录
                // 构建插入语句，使用获取到的气象数据
                QString insertSql = QString("INSERT INTO `pvfforecast`.`%1` "
                                          "(forecast_time, data_time, temperature, radiation, humidity, "
                                          "windspeed, airpressure, cloudcover, station_id) "
                                          "VALUES ('%2', '%3', '%4', '%5', '%6', '%7', '%8', '%9', '%10')")
                                  .arg(table_name)
                                  .arg(forecast_time.toString("yyyy-MM-dd 00:00:00"))
                                  .arg(dataTime.toString("yyyy-MM-dd hh:mm:00"))
                                  .arg(m_temperatures.value(i, "0"))
                                  .arg(m_radiationDBValues.value(i, "0"))
                                  .arg(m_humiditys.value(i, "50"))
                                  .arg(m_windspeeds.value(i, "0"))
                                  .arg(m_airpressures.value(i, "1013"))
                                  .arg("50") // 默认云量
                                  .arg(m_station_id);

                if (!m_dbManager->executeQuery(insertSql)) {
                    qDebug() << "Failed to insert weather data into" << table_name << ":" << m_dbManager->m_query.lastError().text();
                    allTablesSuccess = false;
                    break;
                }

                recordsInserted++;
                dataTime = dataTime.addSecs(15 * 60); // 15分钟间隔
            }

            if (recordsInserted > 0) {
                qDebug() << "Stored" << recordsInserted << "weather records to table" << table_name;
            }
        }

        return allTablesSuccess;
    }
    catch (const std::exception& e) {
        qDebug() << "Exception in storeCalculatedWeatherData:" << e.what();
        return false;
    }
    catch (...) {
        qDebug() << "Unknown exception in storeCalculatedWeatherData";
        return false;
    }
}
bool runfill_fmeteorandpower::fill_forecastweather_bysimulator(const QDateTime& start_time, const QDateTime& end_time,
                                                              const QStringList& table_names)
{
    QString msg;
    try {
        if (!m_dbManager || !m_dbManager->isConnected(db_mysql_mng::TemporaryConnection)) {
            qDebug() << "Database not connected for fill_forecastweather_bysimulator";
            return false;
        }

        // 获取站点参数
        double longitude = m_cal_ill_m_longitude.isEmpty() ? 118.78 : m_cal_ill_m_longitude.toDouble();
        double latitude = m_cal_ill_m_latitude.isEmpty() ? 32.04 : m_cal_ill_m_latitude.toDouble();

        qDebug() << "fill_forecastweather_bysimulator: starting 10-day forecast weather data generation";

        // 为每个表生成并插入10天预测数据
        bool all_tables_success = true;

        for (const QString& table_name : table_names) {
            qDebug() << "Processing table:" << table_name;

            // 使用当前日期作为预测时间，生成从明天开始的10天数据
            bool table_success = fill_10day_forecast_weather(start_time, QStringList() << table_name);

            if (table_success) {
                qDebug() << "Successfully generated 10-day forecast data for table" << table_name;
            } else {
                qDebug() << "Failed to generate 10-day forecast data for table" << table_name;
                all_tables_success = false;
            }
        }

        if (all_tables_success) {
            qDebug() << "fill_forecastweather_bysimulator: 10-day forecast data generation completed successfully";
            return true;
        } else {
            qDebug() << "fill_forecastweather_bysimulator: data generation completed with some table failures";
            return false;
        }
    }
    catch (const std::exception& e) {
        QString strmsg = "Exception in fill_forecastweather_bysimulator: ";
        strmsg += e.what();
        qDebug() << strmsg;
        return false;
    }
    catch (...) {
        QString strmsg = "Unknown exception in fill_forecastweather_bysimulator";
        qDebug() << strmsg;
        return false;
    }
}
bool runfill_fmeteorandpower::fill_10day_forecast_weather(const QDateTime& current_date, const QStringList& table_names)
{
    try {
        if (!m_dbManager || !m_dbManager->isConnected(db_mysql_mng::TemporaryConnection)) {
            qDebug() << "Database not connected for fill_10day_forecast_weather";
            return false;
        }

        // 获取站点参数
        double longitude = m_cal_ill_m_longitude.isEmpty() ? 118.78 : m_cal_ill_m_longitude.toDouble();
        double latitude = m_cal_ill_m_latitude.isEmpty() ? 32.04 : m_cal_ill_m_latitude.toDouble();

        // 预测时间：当前日期的 00:00:00
        QDateTime forecast_time(current_date.date(), QTime(0, 0, 0));

        qDebug() << "Starting 10-day forecast weather generation:";
        qDebug() << "Forecast Time:" << forecast_time.toString("yyyy-MM-dd hh:mm:ss");
        qDebug() << "Data Time Range:" << forecast_time.addDays(1).toString("yyyy-MM-dd hh:mm:ss")
                 << "to" << forecast_time.addDays(10).toString("yyyy-MM-dd 23:45:00");

        // 检查是否已存在该预测时间的数据
        bool shouldGenerateData = false;
        for (const QString& table_name : table_names) {
            QString check_sql = QString("SELECT COUNT(*) FROM `pvfforecast`.`%1` WHERE forecast_time = '%2' AND station_id = '%3'")
                                .arg(table_name)
                                .arg(forecast_time.toString("yyyy-MM-dd 00:00:00"))
                                .arg(m_station_id);

            if (m_dbManager->executeQuery(check_sql) && m_dbManager->m_query.next()) {
                int existing_count = m_dbManager->m_query.value(0).toInt();
                if (existing_count == 0) {
                    shouldGenerateData = true;
                    qDebug() << "No existing data found for forecast time" << forecast_time.toString("yyyy-MM-dd") << "in table" << table_name;
                    break;
                } else {
                    qDebug() << "Data already exists for forecast time" << forecast_time.toString("yyyy-MM-dd")
                             << "in table" << table_name << "(" << existing_count << "records)";
                }
            }
        }

        if (!shouldGenerateData) {
            qDebug() << "Data already exists for forecast time" << forecast_time.toString("yyyy-MM-dd") << ", skipping generation";
            return true;
        }

        // 为每个表生成10天预测数据
        bool all_tables_success = true;
        for (const QString& table_name : table_names) {
            bool table_success = generate10DayWeatherData(forecast_time, table_name, longitude, latitude);
            if (!table_success) {
                all_tables_success = false;
                qDebug() << "Failed to generate 10-day data for table" << table_name;
            }
        }

        return all_tables_success;
    }
    catch (const std::exception& e) {
        qDebug() << "Exception in fill_10day_forecast_weather:" << e.what();
        return false;
    }
    catch (...) {
        qDebug() << "Unknown exception in fill_10day_forecast_weather";
        return false;
    }
}
bool runfill_fmeteorandpower::generate10DayWeatherData(const QDateTime& forecast_time, const QString& table_name,
                                                     double longitude, double latitude)
{
    const int DAYS_TO_FORECAST = 10;
    const int POINTS_PER_DAY = 96;
    const int TOTAL_POINTS = DAYS_TO_FORECAST * POINTS_PER_DAY;

    try {
        // 检查数据库连接
        if (!m_dbManager || !m_dbManager->isConnected(db_mysql_mng::TemporaryConnection)) {
            qDebug() << "Database not connected in generate10DayWeatherData";
            return false;
        }

        // 先删除该预测时间的现有数据
        QString delete_sql = QString("DELETE FROM `pvfforecast`.`%1` WHERE forecast_time = '%2' AND station_id = '%3'")
                            .arg(table_name)
                            .arg(forecast_time.toString("yyyy-MM-dd 00:00:00"))
                            .arg(m_station_id);

        if (!m_dbManager->executeQuery(delete_sql)) {
            qDebug() << "Failed to delete existing data:" << m_dbManager->m_query.lastError().text();
            // 不返回，继续尝试插入新数据
        }

        // 获取基础气象参数
        double temp_base = m_temperature_base.toDouble();
        double pressure_base = m_airpressure_base.toDouble();
        double humidity_base = m_humidity_base.toDouble();
        double wind_speed_base = m_windspeed_base.toDouble();
        double wind_dir_base = m_winddirection_base.toDouble();
        double rainfall_base = m_rainfall_base.toDouble();
        double cloud_base = m_cloudcover_base.toDouble();
        double radiation_base = m_radiation_base.toDouble();

        // 数据时间从预测时间的第二天开始
        QDateTime data_time_start = forecast_time.addDays(1);
        QDateTime current_data_time = data_time_start;
        int record_count = 0;
        int success_count = 0;

        // 生成10天的数据（960个点）
        for (int day = 0; day < DAYS_TO_FORECAST; day++) {
            QDate current_date = data_time_start.date().addDays(day);

            // 生成当天的气象数据
            QDateTime day_start(current_date, QTime(0, 0, 0));
            QDateTime day_end(current_date, QTime(23, 45, 0));

            qDebug() << "Generating weather data for day:" << current_date.toString("yyyy-MM-dd");

            // 使用物理模型生成各种气象数据
            QVector<QString> temperature_data = m_physical_model.generate_temperature_data(
                day_start, day_end, temp_base, longitude, latitude);

            QVector<QString> radiation_data = m_physical_model.generate_radiation_data(
                day_start, day_end, radiation_base, longitude, latitude);

            QVector<QString> humidity_data = m_physical_model.generate_humidity_data(
                day_start, day_end, humidity_base, longitude, latitude);

            QVector<QString> windspeed_data = m_physical_model.generate_windspeed_data(
                day_start, day_end, wind_speed_base, longitude, latitude);

            QVector<QString> airpressure_data = m_physical_model.generate_airpressure_data(
                day_start, day_end, pressure_base, longitude, latitude);

            QVector<QString> cloudcover_data = m_physical_model.generate_cloudcover_data(
                day_start, day_end, cloud_base, longitude, latitude);

            // 插入当天的96个数据点
            QDateTime point_time = day_start;
            for (int i = 0; i < POINTS_PER_DAY; i++) {
                // 使用生成的数据，如果数据不足则使用默认值
                QString temperature = temperature_data.value(i, QString::number(temp_base + (day * 0.5) + (i * 0.1)));
                QString radiation = radiation_data.value(i, QString::number(radiation_base * (1.0 + day * 0.05)));
                QString humidity = humidity_data.value(i, QString::number(humidity_base + (day * 1.0)));
                QString windspeed = windspeed_data.value(i, QString::number(wind_speed_base + (day * 0.2)));
                QString airpressure = airpressure_data.value(i, QString::number(pressure_base + (day * 0.1)));
                QString cloudcover = cloudcover_data.value(i, QString::number(cloud_base + (day * 2.0)));

                // 构建插入语句
                QString insert_sql = QString(
                    "INSERT INTO `pvfforecast`.`%1` "
                    "(forecast_time, data_time, temperature, radiation, humidity, "
                    "windspeed, airpressure, cloudcover, station_id) "
                    "VALUES ('%2', '%3', '%4', '%5', '%6', '%7', '%8', '%9', '%10')")
                    .arg(table_name)
                    .arg(forecast_time.toString("yyyy-MM-dd 00:00:00"))  // 预测时间固定
                    .arg(point_time.toString("yyyy-MM-dd hh:mm:00"))     // 数据时间
                    .arg(temperature)
                    .arg(radiation)
                    .arg(humidity)
                    .arg(windspeed)
                    .arg(airpressure)
                    .arg(cloudcover)
                    .arg(m_station_id);

                if (m_dbManager->executeQuery(insert_sql)) {
                    success_count++;
                } else {
                    qDebug() << "Failed to insert record at" << point_time.toString("yyyy-MM-dd hh:mm:00")
                             << ":" << m_dbManager->m_query.lastError().text();
                    // 继续插入其他记录，不中断
                }

                record_count++;
                point_time = point_time.addSecs(15 * 60); // 增加15分钟
            }
        }

        qDebug() << "Weather data generation completed for table" << table_name;
        qDebug() << "Records attempted:" << record_count << "Successfully inserted:" << success_count;
        qDebug() << "Forecast Time:" << forecast_time.toString("yyyy-MM-dd hh:mm:ss");
        qDebug() << "Data Time Range:" << data_time_start.toString("yyyy-MM-dd hh:mm:ss")
                 << "to" << data_time_start.addDays(DAYS_TO_FORECAST - 1).toString("yyyy-MM-dd 23:45:00");

        // 如果成功插入的记录数超过一半，认为操作成功
        return success_count >= (TOTAL_POINTS / 2);
    }
    catch (const std::exception& e) {
        qDebug() << "Exception in generate10DayWeatherData:" << e.what();
        return false;
    }
    catch (...) {
        qDebug() << "Unknown exception in generate10DayWeatherData";
        return false;
    }
}
bool runfill_fmeteorandpower::storeCalculated10DayWeatherData(const QDateTime& forecast_time, const QString& table_name)
{
    const int DAYS_TO_FORECAST = 10;
    const int POINTS_PER_DAY = 96;
    const int TOTAL_POINTS = DAYS_TO_FORECAST * POINTS_PER_DAY;

    try {
        // 检查数据库连接
        if (!m_dbManager || !m_dbManager->isConnected(db_mysql_mng::TemporaryConnection)) {
            qDebug() << "Database not connected in storeCalculated10DayWeatherData";
            return false;
        }

        // 先删除该预测时间的现有数据
        QString delete_sql = QString("DELETE FROM `pvfforecast`.`%1` WHERE forecast_time = '%2' AND station_id = '%3'")
                            .arg(table_name)
                            .arg(forecast_time.toString("yyyy-MM-dd 00:00:00"))
                            .arg(m_station_id);

        if (!m_dbManager->executeQuery(delete_sql)) {
            qDebug() << "Failed to delete existing data:" << m_dbManager->m_query.lastError().text();
            // 继续尝试插入新数据
        }

        // 数据时间从预测时间的第二天开始
        QDateTime data_time_start = forecast_time.addDays(1);
        QDateTime current_data_time = data_time_start;
        int record_count = 0;
        int success_count = 0;

        // 插入960个数据点（10天 × 96点/天）
        for (int i = 0; i < TOTAL_POINTS; i++) {
            // 构建插入语句，使用从源表获取的数据
            QString insert_sql = QString(
                "INSERT INTO `pvfforecast`.`%1` "
                "(forecast_time, data_time, temperature, radiation, humidity, "
                "windspeed, airpressure, cloudcover, station_id) "
                "VALUES ('%2', '%3', '%4', '%5', '%6', '%7', '%8', '%9', '%10')")
                .arg(table_name)
                .arg(forecast_time.toString("yyyy-MM-dd 00:00:00"))  // 预测时间固定
                .arg(current_data_time.toString("yyyy-MM-dd hh:mm:00")) // 数据时间
                .arg(m_temperatures.value(i, "25"))                   // 温度，默认25
                .arg(m_radiationDBValues.value(i, "800"))             // 辐射，默认800
                .arg(m_humiditys.value(i, "50"))                      // 湿度，默认50
                .arg(m_windspeeds.value(i, "3"))                      // 风速，默认3
                .arg(m_airpressures.value(i, "1013"))                 // 气压，默认1013
                .arg(m_cloudcovers.value(i, "30"))                    // 云量，默认30
                .arg(m_station_id);                                   // 站点ID

            if (m_dbManager->executeQuery(insert_sql)) {
                success_count++;
            } else {
                qDebug() << "Failed to insert record at" << current_data_time.toString("yyyy-MM-dd hh:mm:00")
                         << ":" << m_dbManager->m_query.lastError().text();
                // 继续插入其他记录，不中断
            }

            record_count++;
            current_data_time = current_data_time.addSecs(15 * 60); // 增加15分钟
        }

        qDebug() << "Calculated weather data storage completed for table" << table_name;
        qDebug() << "Records attempted:" << record_count << "Successfully inserted:" << success_count;
        qDebug() << "Forecast Time:" << forecast_time.toString("yyyy-MM-dd hh:mm:ss");
        qDebug() << "Data Time Range:" << data_time_start.toString("yyyy-MM-dd hh:mm:ss")
                 << "to" << data_time_start.addDays(DAYS_TO_FORECAST - 1).toString("yyyy-MM-dd 23:45:00");

        // 如果成功插入的记录数超过一半，认为操作成功
        return success_count >= (TOTAL_POINTS / 2);
    }
    catch (const std::exception& e) {
        qDebug() << "Exception in storeCalculated10DayWeatherData:" << e.what();
        return false;
    }
    catch (...) {
        qDebug() << "Unknown exception in storeCalculated10DayWeatherData";
        return false;
    }
}

// 辅助函数：生成并插入气象数据
bool runfill_fmeteorandpower::generateAndInsertWeatherData(const QDateTime& start_time, const QDateTime& end_time,
                                                         const QString& table_name, double longitude, double latitude)
{
    const int POINTS_PER_DAY = 96; // 每天96个数据点（15分钟间隔）

    // 计算总天数
    int total_days = start_time.daysTo(end_time) + 1;
    if (total_days <= 0) {
        qDebug() << "generateAndInsertWeatherData: invalid date range";
        return false;
    }

    QDate currentDate = start_time.date();
    int recordCount = 0;

    // 处理每一天
    for (int day = 0; day < total_days; day++) {
        // 定义天的开始和结束时间
        QDateTime dayStart(currentDate, QTime(0, 0, 0));
        QDateTime dayEnd(currentDate, QTime(23, 45, 0));


        double temp_base = m_temperature_base.toDouble();
          double pressure_base = m_airpressure_base.toDouble();
          double humidity_base = m_humidity_base.toDouble();
          double wind_dir_base = m_winddirection_base.toDouble();
          double wind_speed_base = m_windspeed_base.toDouble();
          double rainfall_base = m_rainfall_base.toDouble();
          double cloud_base = m_cloudcover_base.toDouble();
          double radiation_base = m_radiation_base.toDouble();

        QVector<QString> temperature_data = m_physical_model.generate_temperature_data(
            dayStart, dayEnd, temp_base, longitude, latitude);

        QVector<QString> radiation_data = m_physical_model.generate_radiation_data(
            dayStart, dayEnd, radiation_base, longitude, latitude);

        QVector<QString> humidity_data = m_physical_model.generate_humidity_data(
            dayStart, dayEnd, humidity_base, longitude, latitude);

        QVector<QString> windspeed_data = m_physical_model.generate_windspeed_data(
            dayStart, dayEnd, wind_speed_base, longitude, latitude);

        QVector<QString> airpressure_data = m_physical_model.generate_airpressure_data(
            dayStart, dayEnd, pressure_base, longitude, latitude);

        QVector<QString> cloudcover_data = m_physical_model.generate_cloudcover_data(
            dayStart, dayEnd, cloud_base, longitude, latitude);

        // 检查数据长度
        if (temperature_data.size() != POINTS_PER_DAY) {
            qDebug() << "generateAndInsertWeatherData: generated data count mismatch for day" << currentDate.toString("yyyy-MM-dd");
            return false;
        }

        // 处理每个时间点
        QDateTime dataTime = dayStart;
        for (int i = 0; i < POINTS_PER_DAY; i++) {
            // 构建SQL插入语句
            QString sql = QString("INSERT INTO `pvfforecast`.`%1` "
                                  "(forecast_time, data_time, temperature, radiation, humidity, "
                                  "windspeed, airpressure, cloudcover, station_id) "
                                  "VALUES ('%2', '%3', '%4', '%5', '%6', '%7', '%8', '%9', '%10')")
                          .arg(table_name)
                          .arg(dayStart.toString("yyyy-MM-dd 00:00:00")) // forecast_time
                          .arg(dataTime.toString("yyyy-MM-dd hh:mm:00"))   // data_time
                          .arg(temperature_data[i])                        // temperature
                          .arg(radiation_data[i])                          // radiation
                          .arg(humidity_data[i])                           // humidity
                          .arg(windspeed_data[i])                          // windspeed
                          .arg(airpressure_data[i])                        // airpressure
                          .arg(cloudcover_data[i])                         // cloudcover
                          .arg(m_station_id);                              // station_id

            // 执行SQL插入
            if (!m_dbManager->executeQuery(sql)) {
                qDebug() << "generateAndInsertWeatherData: insert failed for table" << table_name
                         << ":" << m_dbManager->m_query.lastError().text();
                return false;
            }

            recordCount++;
            dataTime = dataTime.addSecs(15 * 60); // 增加15分钟
        }

        currentDate = currentDate.addDays(1); // 移动到下一天
    }

    qDebug() << "generateAndInsertWeatherData: inserted" << recordCount << "weather records to table" << table_name;
    return true;
}

bool runfill_fmeteorandpower::fill_theoryweather_data(const QDateTime& start_time, const QDateTime& end_time, const QString& fill_method, const QStringList& table_names)
{
    // To be implemented
    qDebug() << "fill_theoryweather_data called - method not implemented";
    return false;
}

bool runfill_fmeteorandpower::fill_theoryweather_bycalcparam(const QDateTime& start_time, const QDateTime& end_time, const QStringList& table_names)
{
    // To be implemented
    qDebug() << "fill_theoryweather_bycalcparam called - method not implemented";
    return false;
}

bool runfill_fmeteorandpower::fill_theoryweather_bysimulator(const QDateTime& start_time, const QDateTime& end_time, const QStringList& table_names)
{
    // To be implemented
    qDebug() << "fill_theoryweather_bysimulator called - method not implemented";
    return false;
}

bool runfill_fmeteorandpower::duplicate_measure_data(const QDateTime& start_time,const QDateTime& end_time,const QString& table_name)
{
    try {
            if (!m_dbManager || !m_dbManager->isConnected(db_mysql_mng::TemporaryConnection)) {
                qDebug() << "Database not connected for duplicate_measure_data";
                return false;
            }

            qDebug() << "Starting measure data deduplication for table:" << table_name
                     << "from" << start_time.toString("yyyy-MM-dd hh:mm:ss")
                     << "to" << end_time.toString("yyyy-MM-dd hh:mm:ss");

            // 构建去重SQL语句 - 删除重复数据，保留最新的一条
            QString dedup_sql = QString(
                "DELETE t1 FROM `%1` t1 "
                "INNER JOIN `%1` t2 "
                "WHERE t1.id < t2.id "  // 假设有自增ID字段
                "AND t1.data_time = t2.data_time "
                "AND t1.station_id = t2.station_id "
                "AND t1.data_time >= '%2' "
                "AND t1.data_time <= '%3'")
                .arg(table_name)
                .arg(start_time.toString("yyyy-MM-dd hh:mm:ss"))
                .arg(end_time.toString("yyyy-MM-dd hh:mm:ss"));

            if (m_dbManager->executeQuery(dedup_sql)) {
                int affected_rows = m_dbManager->m_query.numRowsAffected();
                qDebug() << "Measure data deduplication completed for table" << table_name
                         << ":" << affected_rows << "duplicate records removed";
                return true;
            } else {
                qDebug() << "Measure data deduplication failed for table" << table_name
                         << ":" << m_dbManager->m_query.lastError().text();
                return false;
            }
        }
        catch (const std::exception& e) {
            qDebug() << "Exception in duplicate_measure_data:" << e.what();
            return false;
        }
        catch (...) {
            qDebug() << "Unknown exception in duplicate_measure_data";
            return false;
        }
}

bool runfill_fmeteorandpower::duplicate_forecast_data(const QDateTime& start_time, const QDateTime& end_time,const QString& table_name)
{
    try {
            if (!m_dbManager || !m_dbManager->isConnected(db_mysql_mng::TemporaryConnection)) {
                qDebug() << "Database not connected for duplicate_forecast_data";
                return false;
            }

            qDebug() << "Starting forecast data deduplication for table:" << table_name
                     << "from" << start_time.toString("yyyy-MM-dd hh:mm:ss")
                     << "to" << end_time.toString("yyyy-MM-dd hh:mm:ss");

            // 构建去重SQL语句 - 根据实际表结构调整
            QString dedup_sql = QString(
                "DELETE t1 FROM `%1` t1 "
                "INNER JOIN `%1` t2 "
                "WHERE t1.id < t2.id "  // 假设有自增ID字段，保留ID大的记录（较新的）
                "AND t1.forecast_time = t2.forecast_time "
                "AND t1.data_time = t2.data_time "
                "AND t1.station_id = t2.station_id "
                "AND t1.forecast_time >= '%2' "
                "AND t1.forecast_time <= '%3'")
                .arg(table_name)
                .arg(start_time.toString("yyyy-MM-dd hh:mm:ss"))
                .arg(end_time.toString("yyyy-MM-dd hh:mm:ss"));

            if (m_dbManager->executeQuery(dedup_sql)) {
                int affected_rows = m_dbManager->m_query.numRowsAffected();
                qDebug() << "Forecast data deduplication completed for table" << table_name
                         << ":" << affected_rows << "duplicate records removed";
                return true;
            } else {
                qDebug() << "Forecast data deduplication failed for table" << table_name
                         << ":" << m_dbManager->m_query.lastError().text();
                return false;
            }
        }
        catch (const std::exception& e) {
            qDebug() << "Exception in duplicate_forecast_data:" << e.what();
            return false;
        }
        catch (...) {
            qDebug() << "Unknown exception in duplicate_forecast_data";
            return false;
        }
}

void runfill_fmeteorandpower::insertdatas(const QDateTime& startDate, const QDateTime& endDate)
{
    // To be implemented
    qDebug() << "insertdatas called - method not implemented";
}

bool runfill_fmeteorandpower::insertTheoryPower(const QDateTime forecastTime)
{
    // To be implemented
    qDebug() << "insertTheoryPower called - method not implemented";
    return false;
}

void runfill_fmeteorandpower::setFillDataParams(const QString& startDate, const QString& endDate, const QString& method, const QStringList& tableNames)
{
    m_fill_start_date = startDate;
    m_fill_end_date = endDate;
    m_fill_method = method;
    m_fill_table_names = tableNames;
}

void runfill_fmeteorandpower::run_fill_data()
{
    if (m_fill_start_date.isEmpty() || m_fill_end_date.isEmpty() || m_fill_method.isEmpty() || m_fill_table_names.isEmpty()) {
        qDebug() << "Fill data parameters not set properly";
        return;
    }

    QDateTime startTime = QDateTime::fromString(m_fill_start_date, "yyyy-MM-dd hh:mm:ss");
    QDateTime endTime = QDateTime::fromString(m_fill_end_date, "yyyy-MM-dd hh:mm:ss");

    if (m_fill_table_names.contains("forecast_power")) {
        fill_forecastpower_data(startTime, endTime, m_fill_method, m_fill_table_names);
    }
    // 可以添加其他表类型的处理
}

// New implementation for cal_sysA algorithm
bool runfill_fmeteorandpower::fill_forecastpower_bycal_sysA(const QDateTime& start_time, const QDateTime& end_time, const QStringList& table_names)
{
    QString msg;
    try {
        if (!m_dbManager || !m_dbManager->isConnected(db_mysql_mng::TemporaryConnection)) {
            qDebug() << "Database not connected for fill_forecastpower_bycal_sysA";
            return false;
        }

        qDebug() << "fill_forecastpower_bycal_sysA: starting from" << start_time.toString("yyyy-MM-dd hh:mm:ss")
                 << "to" << end_time.toString("yyyy-MM-dd hh:mm:ss");

        int totalDays = start_time.daysTo(end_time) + 1;
        if (totalDays <= 0) {
            qDebug() << "fill_forecastpower_bycal_sysA: invalid date range";
            return false;
        }

        QDateTime currentDate = start_time;
        int successCount = 0;

        for (int day = 0; day < totalDays; ++day) {
            // Determine season for current date
            QString season = getSeason(currentDate.date());
            QString seasonSuffix = getSeasonTableSuffix(season);
            
            qDebug() << "fill_forecastpower_bycal_sysA: processing date" << currentDate.toString("yyyy-MM-dd")
                     << "season:" << season << "suffix:" << seasonSuffix;

            // Get season-specific table names
            QString measure_power_table = "eval_measure_power_" + season + "_" + seasonSuffix;
            QString measure_weather_table = "eval_measure_weather_" + season + "_" + seasonSuffix;
            QString forecast_weather_table = "eval_forecast_weather_" + season + "_" + seasonSuffix;
            QStringList forecast_power_tables = getSeasonPowerTables(season, "sysA");

            // Execute insertForecastPower logic for cal_sysA
            if (!preFPower(currentDate, m_station_id, forecast_power_tables)) {
                if (getFweather(currentDate, m_station_id, forecast_weather_table)) {
                    getfit2_power(m_station_id, "fit2_power");
                    calFradiation(currentDate, m_cal_ill_type);
                    getfit_k3(currentDate, m_station_id, "fit3_k3");
                    calandstoreFPower(currentDate, m_station_id, forecast_power_tables);
                    successCount++;
                    qDebug() << "fill_forecastpower_bycal_sysA: successfully processed" << currentDate.toString("yyyy-MM-dd");
                } else {
                    qDebug() << "fill_forecastpower_bycal_sysA: failed to get weather data for" << currentDate.toString("yyyy-MM-dd");
                }
            } else {
                qDebug() << "fill_forecastpower_bycal_sysA: data already exists for" << currentDate.toString("yyyy-MM-dd");
                successCount++;
            }

            currentDate = currentDate.addDays(1);
        }

        qDebug() << "fill_forecastpower_bycal_sysA: completed" << successCount << "/" << totalDays << "days";
        return successCount == totalDays;
    }
    catch (const std::exception& e) {
        QString strmsg = "Exception in fill_forecastpower_bycal_sysA: ";
        strmsg += e.what();
        qDebug() << strmsg;
        return false;
    }
    catch (...) {
        qDebug() << "Unknown exception in fill_forecastpower_bycal_sysA";
        return false;
    }
}

// New implementation for cal_sysB algorithm
bool runfill_fmeteorandpower::fill_forecastpower_bycal_sysB(const QDateTime& start_time, const QDateTime& end_time, const QStringList& table_names)
{
    QString msg;
    try {
        if (!m_dbManager || !m_dbManager->isConnected(db_mysql_mng::TemporaryConnection)) {
            qDebug() << "Database not connected for fill_forecastpower_bycal_sysB";
            return false;
        }

        qDebug() << "fill_forecastpower_bycal_sysB: starting from" << start_time.toString("yyyy-MM-dd hh:mm:ss")
                 << "to" << end_time.toString("yyyy-MM-dd hh:mm:ss");

        int totalDays = start_time.daysTo(end_time) + 1;
        if (totalDays <= 0) {
            qDebug() << "fill_forecastpower_bycal_sysB: invalid date range";
            return false;
        }

        QDateTime currentDate = start_time;
        int successCount = 0;

        for (int day = 0; day < totalDays; ++day) {
            // Determine season for current date
            QString season = getSeason(currentDate.date());
            QString seasonSuffix = getSeasonTableSuffix(season);
            
            qDebug() << "fill_forecastpower_bycal_sysB: processing date" << currentDate.toString("yyyy-MM-dd")
                     << "season:" << season << "suffix:" << seasonSuffix;

            // Get season-specific table names
            QString measure_power_table = "eval_measure_power_" + season + "_" + seasonSuffix;
            QString measure_weather_table = "eval_measure_weather_" + season + "_" + seasonSuffix;
            QString forecast_weather_table = "eval_forecast_weather_" + season + "_" + seasonSuffix;
            QStringList forecast_power_tables = getSeasonPowerTables(season, "sysB");

            // Execute simplified insertForecastPower logic for cal_sysB (skip getfit2_power and getfit_k3)
            if (!preFPower(currentDate, m_station_id, forecast_power_tables)) {
                if (getFweather(currentDate, m_station_id, forecast_weather_table)) {
                    // Skip: getfit2_power(m_station_id, "fit2_power");
                    calFradiation(currentDate, m_cal_ill_type);
                    // Skip: getfit_k3(currentDate, m_station_id, "fit3_k3");
                    calandstoreFPower(currentDate, m_station_id, forecast_power_tables);
                    successCount++;
                    qDebug() << "fill_forecastpower_bycal_sysB: successfully processed" << currentDate.toString("yyyy-MM-dd");
                } else {
                    qDebug() << "fill_forecastpower_bycal_sysB: failed to get weather data for" << currentDate.toString("yyyy-MM-dd");
                }
            } else {
                qDebug() << "fill_forecastpower_bycal_sysB: data already exists for" << currentDate.toString("yyyy-MM-dd");
                successCount++;
            }

            currentDate = currentDate.addDays(1);
        }

        qDebug() << "fill_forecastpower_bycal_sysB: completed" << successCount << "/" << totalDays << "days";
        return successCount == totalDays;
    }
    catch (const std::exception& e) {
        QString strmsg = "Exception in fill_forecastpower_bycal_sysB: ";
        strmsg += e.what();
        qDebug() << strmsg;
        return false;
    }
    catch (...) {
        qDebug() << "Unknown exception in fill_forecastpower_bycal_sysB";
        return false;
    }
}

// Helper function to determine season from date
QString runfill_fmeteorandpower::getSeason(const QDate& date)
{
    int month = date.month();
    int day = date.day();

    // Spring: 02-11 to 05-31
    if ((month == 2 && day >= 11) || month == 3 || month == 4 || (month == 5 && day <= 31)) {
        return "spring";
    }
    // Summer: 06-01 to 09-01
    else if ((month == 6 && day >= 1) || month == 7 || month == 8 || (month == 9 && day == 1)) {
        return "summer";
    }
    // Autumn: 09-02 to 11-25
    else if ((month == 9 && day >= 2) || month == 10 || (month == 11 && day <= 25)) {
        return "autumn";
    }
    // Winter: 11-26 to 02-10
    else {
        return "winter";
    }
}

// Helper function to get season table suffix
QString runfill_fmeteorandpower::getSeasonTableSuffix(const QString& season)
{
    if (season == "spring") {
        return "0211_0531";
    } else if (season == "summer") {
        return "0601_0901";
    } else if (season == "autumn") {
        return "0902_1125";
    } else if (season == "winter") {
        return "1126_0210";
    }
    return "";
}

// Helper function to get season-specific weather tables
QStringList runfill_fmeteorandpower::getSeasonWeatherTables(const QString& season, const QString& table_type)
{
    QStringList tables;
    QString suffix = getSeasonTableSuffix(season);
    
    if (table_type == "measure_weather") {
        tables << ("eval_measure_weather_" + season + "_" + suffix);
    } else if (table_type == "forecast_weather") {
        tables << ("eval_forecast_weather_" + season + "_" + suffix);
    } else if (table_type == "measure_power") {
        tables << ("eval_measure_power_" + season + "_" + suffix);
    }
    
    return tables;
}

// Helper function to get season-specific power tables
QStringList runfill_fmeteorandpower::getSeasonPowerTables(const QString& season, const QString& algorithm)
{
    QStringList tables;
    QString suffix = getSeasonTableSuffix(season);
    
    if (algorithm == "sysA") {
        tables << ("eval_sysA_forecast_power_" + season + "_" + suffix);
    } else if (algorithm == "sysB") {
        tables << ("eval_sysB_forecast_power_" + season + "_" + suffix);
    }
    
    return tables;
}


