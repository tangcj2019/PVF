#ifndef CORE_DATA_MODEL_H
#define CORE_DATA_MODEL_H

#include <QObject>
#include <QDateTime>
#include <QVector>

// 气象数据结构
struct weather_data {
    QDateTime forecast_time;
    QDateTime data_time;
    double temperature;
    double inverter_tem;
    double airpressure;
    double humidity;
    double winddirection;
    double windspeed;
    double rainfall;
    double cloudcover;
    double radiation;
    double radiation_coe1;
    double weather_coe1;
    double model_coe1;
    double inuse_capacity;
    double scatter;
    double normalright;
    double radiation_fz;
    QString station_id;
};

// 功率数据结构
struct power_data {
    QDateTime forecast_time;
    QDateTime data_time;
    QString valuename;
    double powervalue;
    double powervalue_lowerlimit;
    double powervalue_upperlimit;
    QString station_id;
};

// 实测数据结构
struct measure_data {
    QDateTime curtime;
    double powervalue;
    QString station_id;
};

class core_data_model : public QObject
{
    Q_OBJECT

public:
    explicit core_data_model(QObject *parent = nullptr);
    
    // 数据验证方法
    bool validate_weather_data(const weather_data &data);
    bool validate_power_data(const power_data &data);
    bool validate_measure_data(const measure_data &data);
    
    // 数据转换方法
    QVariantMap weather_data_to_map(const weather_data &data);
    weather_data map_to_weather_data(const QVariantMap &map);
    
    QVariantMap power_data_to_map(const power_data &data);
    power_data map_to_power_data(const QVariantMap &map);

private:
    QString m_station_id;
};

#endif // CORE_DATA_MODEL_H