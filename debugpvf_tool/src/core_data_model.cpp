#include "include/core_data_model.h"
#include <QVariantMap>

core_data_model::core_data_model(QObject *parent)
    : QObject(parent)
    , m_station_id("default_station")
{
}

bool core_data_model::validate_weather_data(const weather_data &data)
{
    // 基本验证逻辑
    if (!data.forecast_time.isValid() || !data.data_time.isValid()) {
        return false;
    }
    
    if (data.temperature < -50 || data.temperature > 60) {
        return false;
    }
    
    if (data.radiation < 0 || data.radiation > 1500) {
        return false;
    }
    
    return true;
}

bool core_data_model::validate_power_data(const power_data &data)
{
    if (!data.forecast_time.isValid() || !data.data_time.isValid()) {
        return false;
    }
    
    if (data.powervalue < 0) {
        return false;
    }
    
    return true;
}

bool core_data_model::validate_measure_data(const measure_data &data)
{
    if (!data.curtime.isValid()) {
        return false;
    }
    
    if (data.powervalue < 0) {
        return false;
    }
    
    return true;
}

QVariantMap core_data_model::weather_data_to_map(const weather_data &data)
{
    QVariantMap map;
    map["forecast_time"] = data.forecast_time;
    map["data_time"] = data.data_time;
    map["temperature"] = data.temperature;
    map["inverter_tem"] = data.inverter_tem;
    map["airpressure"] = data.airpressure;
    map["humidity"] = data.humidity;
    map["winddirection"] = data.winddirection;
    map["windspeed"] = data.windspeed;
    map["rainfall"] = data.rainfall;
    map["cloudcover"] = data.cloudcover;
    map["radiation"] = data.radiation;
    map["radiation_coe1"] = data.radiation_coe1;
    map["weather_coe1"] = data.weather_coe1;
    map["model_coe1"] = data.model_coe1;
    map["inuse_capacity"] = data.inuse_capacity;
    map["scatter"] = data.scatter;
    map["normalright"] = data.normalright;
    map["radiation_fz"] = data.radiation_fz;
    map["station_id"] = data.station_id;
    
    return map;
}

weather_data core_data_model::map_to_weather_data(const QVariantMap &map)
{
    weather_data data;
    data.forecast_time = map.value("forecast_time").toDateTime();
    data.data_time = map.value("data_time").toDateTime();
    data.temperature = map.value("temperature").toDouble();
    data.inverter_tem = map.value("inverter_tem").toDouble();
    data.airpressure = map.value("airpressure").toDouble();
    data.humidity = map.value("humidity").toDouble();
    data.winddirection = map.value("winddirection").toDouble();
    data.windspeed = map.value("windspeed").toDouble();
    data.rainfall = map.value("rainfall").toDouble();
    data.cloudcover = map.value("cloudcover").toDouble();
    data.radiation = map.value("radiation").toDouble();
    data.radiation_coe1 = map.value("radiation_coe1").toDouble();
    data.weather_coe1 = map.value("weather_coe1").toDouble();
    data.model_coe1 = map.value("model_coe1").toDouble();
    data.inuse_capacity = map.value("inuse_capacity").toDouble();
    data.scatter = map.value("scatter").toDouble();
    data.normalright = map.value("normalright").toDouble();
    data.radiation_fz = map.value("radiation_fz").toDouble();
    data.station_id = map.value("station_id").toString();
    
    return data;
}

QVariantMap core_data_model::power_data_to_map(const power_data &data)
{
    QVariantMap map;
    map["forecast_time"] = data.forecast_time;
    map["data_time"] = data.data_time;
    map["valuename"] = data.valuename;
    map["powervalue"] = data.powervalue;
    map["powervalue_lowerlimit"] = data.powervalue_lowerlimit;
    map["powervalue_upperlimit"] = data.powervalue_upperlimit;
    map["station_id"] = data.station_id;
    
    return map;
}

power_data core_data_model::map_to_power_data(const QVariantMap &map)
{
    power_data data;
    data.forecast_time = map.value("forecast_time").toDateTime();
    data.data_time = map.value("data_time").toDateTime();
    data.valuename = map.value("valuename").toString();
    data.powervalue = map.value("powervalue").toDouble();
    data.powervalue_lowerlimit = map.value("powervalue_lowerlimit").toDouble();
    data.powervalue_upperlimit = map.value("powervalue_upperlimit").toDouble();
    data.station_id = map.value("station_id").toString();
    
    return data;
}