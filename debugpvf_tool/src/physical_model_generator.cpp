#include "physical_model_generator.h"
#include <QDateTime>
#include <QRandomGenerator>
#include <QtMath>
#include <cmath>
#include <QString>
#include <QDebug>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

physical_model_generator::physical_model_generator(QObject *parent)
    : QObject(parent)
{
}

QVector<QString> physical_model_generator::generate_power_data(const QDateTime &start_time, const QDateTime &end_time,
                                                            double base_power, double capacity,
                                                            double longitude, double latitude)
{
    QVector<QString> power_values;

    QDateTime current_time = start_time;
    while (current_time <= end_time) {
        QDate current_date = current_time.date();
        QDateTime sunrise = calculate_sunrise_time(current_date, longitude, latitude);
        QDateTime sunset = calculate_sunset_time(current_date, longitude, latitude);

        double power_value = 0.0;

        if (current_time >= sunrise && current_time <= sunset)
        {
            double daylight_factor = calculate_daylight_factor(current_time, sunrise, sunset);
            power_value = base_power * daylight_factor * (0.9 + 0.2 * QRandomGenerator::global()->generateDouble());

            power_value = qMin(power_value, capacity);
            double noise = (QRandomGenerator::global()->generateDouble() - 0.5) * base_power * 0.1;
            power_value += noise;
        }

        power_value = qMax(0.0, power_value);
        power_values.append(QString::number(power_value));

        current_time = current_time.addSecs(15 * 60);
    }

    return power_values;
}
// 添加3个新数据生成函数的实现
QVector<QString> physical_model_generator::generate_total_e_data(const QDateTime &start_time, const QDateTime &end_time,
                                                               double base_value, double capacity,
                                                               double longitude, double latitude)
{
    QVector<QString> total_e_data;
    QDateTime current_time = start_time;

    while (current_time <= end_time) {
        // 基于base_value加上小范围波动
        double variation = (QRandomGenerator::global()->generateDouble() - 0.5) * base_value * 0.05;
        double total_e_value = qMax(0.0, base_value + variation);
        total_e_value = qMin(total_e_value, capacity); // 限制不超过容量

        total_e_data.append(QString::number(total_e_value, 'f', 2));
        current_time = current_time.addSecs(15 * 60);
    }

    return total_e_data;
}

QVector<QString> physical_model_generator::generate_total_p_data(const QDateTime &start_time, const QDateTime &end_time,
                                                               double base_value, double capacity,
                                                               double longitude, double latitude)
{
    QVector<QString> total_p_data;
    QDateTime current_time = start_time;

    while (current_time <= end_time) {
        // 基于base_value加上小范围波动
        double variation = (QRandomGenerator::global()->generateDouble() - 0.5) * base_value * 0.05;
        double total_p_value = qMax(0.0, base_value + variation);
        total_p_value = qMin(total_p_value, capacity); // 限制不超过容量

        total_p_data.append(QString::number(total_p_value, 'f', 2));
        current_time = current_time.addSecs(15 * 60);
    }

    return total_p_data;
}

QVector<QString> physical_model_generator::generate_total_kjrl_data(const QDateTime &start_time, const QDateTime &end_time,
                                                                  double base_value, double capacity,
                                                                  double longitude, double latitude)
{
    QVector<QString> total_kjrl_data;
    QDateTime current_time = start_time;

    while (current_time <= end_time) {
        // 基于base_value加上小范围波动
        double variation = (QRandomGenerator::global()->generateDouble() - 0.5) * base_value * 0.05;
        double total_kjrl_value = qMax(0.0, base_value + variation);
        total_kjrl_value = qMin(total_kjrl_value, capacity); // 限制不超过容量

        total_kjrl_data.append(QString::number(total_kjrl_value, 'f', 2));
        current_time = current_time.addSecs(15 * 60);
    }

    return total_kjrl_data;
}


QVector<QString> physical_model_generator::generate_temperature_data(const QDateTime &start_time, const QDateTime &end_time,
                                                                   double base_values,
                                                                   double longitude, double latitude)
{
    QVector<QString> temperature_data;
    QDateTime current_time = start_time;
    int value_index = 0;

    while (current_time <= end_time)
    {
        QDate current_date = current_time.date();
        QDateTime sunrise = calculate_sunrise_time(current_date, longitude, latitude);
        QDateTime sunset = calculate_sunset_time(current_date, longitude, latitude);

        double daylight_factor = calculate_daylight_factor(current_time, sunrise, sunset);
        double temperature = base_values + (daylight_factor * 15.0) - 5.0;
        temperature += (QRandomGenerator::global()->generateDouble() - 0.5) * 3.0;
        temperature = qBound(-20.0, temperature, 45.0);

        temperature_data.append(QString::number(temperature));
        current_time = current_time.addSecs(15 * 60);
        value_index++;
    }

    return temperature_data;
}

QVector<QString> physical_model_generator::generate_radiation_data(const QDateTime &start_time, const QDateTime &end_time,
                                                                 double base_values,
                                                                 double longitude, double latitude)
{
    QVector<QString> radiation_data;
    QDateTime current_time = start_time;
    int value_index = 0;

    while (current_time <= end_time)
    {
        QDate current_date = current_time.date();
        QDateTime sunrise = calculate_sunrise_time(current_date, longitude, latitude);
        QDateTime sunset = calculate_sunset_time(current_date, longitude, latitude);

        double daylight_factor = calculate_daylight_factor(current_time, sunrise, sunset);
        double radiation = daylight_factor * base_values;
        radiation *= (0.8 + 0.4 * QRandomGenerator::global()->generateDouble());
        radiation = qBound(0.0, radiation, 1500.0);

        radiation_data.append(QString::number(radiation));
        current_time = current_time.addSecs(15 * 60);
        value_index++;
    }

    return radiation_data;
}

QVector<QString> physical_model_generator::generate_humidity_data(const QDateTime &start_time, const QDateTime &end_time,
                                                                double base_values,
                                                                double longitude, double latitude)
{
    QVector<QString> humidity_data;
    QDateTime current_time = start_time;
    int value_index = 0;

    while (current_time <= end_time)
    {
        QDate current_date = current_time.date();
        QDateTime sunrise = calculate_sunrise_time(current_date, longitude, latitude);
        QDateTime sunset = calculate_sunset_time(current_date, longitude, latitude);

        double daylight_factor = calculate_daylight_factor(current_time, sunrise, sunset);
        double humidity = 60.0 - (daylight_factor * 20.0) + (QRandomGenerator::global()->generateDouble() - 0.5) * 15.0;
        humidity = qBound(0.0, humidity, 100.0);

        humidity_data.append(QString::number(humidity));
        current_time = current_time.addSecs(15 * 60);
        value_index++;
    }

    return humidity_data;
}

QVector<QString> physical_model_generator::generate_windspeed_data(const QDateTime &start_time, const QDateTime &end_time,
                                                                 double base_values,
                                                                 double longitude, double latitude)
{
    QVector<QString> windspeed_data;
    QDateTime current_time = start_time;
    int value_index = 0;

    while (current_time <= end_time)
    {
        QDate current_date = current_time.date();
        QDateTime sunrise = calculate_sunrise_time(current_date, longitude, latitude);
        QDateTime sunset = calculate_sunset_time(current_date, longitude, latitude);

        double daylight_factor = calculate_daylight_factor(current_time, sunrise, sunset);
        double windspeed = 3.0 + daylight_factor * 5.0 + (QRandomGenerator::global()->generateDouble() - 0.5) * 4.0;
        windspeed = qBound(0.0, windspeed, 30.0);

        windspeed_data.append(QString::number(windspeed));
        current_time = current_time.addSecs(15 * 60);
        value_index++;
    }

    return windspeed_data;
}

QVector<QString> physical_model_generator::generate_airpressure_data(const QDateTime &start_time, const QDateTime &end_time,
                                                                   double base_values,
                                                                   double longitude, double latitude)
{
    QVector<QString> airpressure_data;
    QDateTime current_time = start_time;
    int value_index = 0;

    while (current_time <= end_time)
    {
        double airpressure = 1013.0 + (QRandomGenerator::global()->generateDouble() - 0.5) * 20.0;
        airpressure = qBound(950.0, airpressure, 1050.0);

        airpressure_data.append(QString::number(airpressure));
        current_time = current_time.addSecs(15 * 60);
        value_index++;
    }

    return airpressure_data;
}

QVector<QString> physical_model_generator::generate_cloudcover_data(const QDateTime &start_time, const QDateTime &end_time,
                                                                  double base_values,
                                                                  double longitude, double latitude)
{
    QVector<QString> cloudcover_data;
    QDateTime current_time = start_time;
    int value_index = 0;

    while (current_time <= end_time)
    {
        double cloudcover = 30.0 + (QRandomGenerator::global()->generateDouble() - 0.5) * 40.0;
        cloudcover = qBound(0.0, cloudcover, 100.0);

        cloudcover_data.append(QString::number(cloudcover));
        current_time = current_time.addSecs(15 * 60);
        value_index++;
    }

    return cloudcover_data;
}

QVector<QString> physical_model_generator::generate_weather_station_data(const QDateTime &start_time, const QDateTime &end_time,
                                                                       double longitude, double latitude)
{
    QVector<QString> station_data;
    QDateTime current_time = start_time;

    while (current_time <= end_time)
    {
        station_data.append("default_station");
        current_time = current_time.addSecs(15 * 60);
    }

    return station_data;
}

QVector<QString> physical_model_generator::generate_weather_forecast_data(const QDateTime &start_time, const QDateTime &end_time,
                                                                        double longitude, double latitude)
{
    QVector<QString> forecast_data;
    QDateTime current_time = start_time;
    QDateTime forecast_time = QDateTime::currentDateTime();

    while (current_time <= end_time)
    {
        forecast_data.append(forecast_time.toString("yyyy-MM-dd hh:mm:ss"));
        current_time = current_time.addSecs(15 * 60);
    }

    return forecast_data;
}

QDateTime physical_model_generator::calculate_sunrise_time(const QDate &date, double longitude, double latitude)
{
    QDateTime date_time(date, QTime(0, 0, 0));
    return SunRiseSet::GetSunrise(latitude, longitude, date_time);
}

QDateTime physical_model_generator::calculate_sunset_time(const QDate &date, double longitude, double latitude)
{
    QDateTime date_time(date, QTime(0, 0, 0));
    return SunRiseSet::GetSunset(latitude, longitude, date_time);
}

double physical_model_generator::calculate_daylight_factor(const QDateTime &data_time, const QDateTime &sunrise, const QDateTime &sunset)
{
    if (data_time < sunrise || data_time > sunset) {
        return 0.0;
    }

    qint64 total_daylight_secs = sunrise.secsTo(sunset);
    qint64 current_secs = sunrise.secsTo(data_time);

    if (total_daylight_secs == 0) {
        return 0.0;
    }

    double normalized_time = (static_cast<double>(current_secs) / total_daylight_secs) * M_PI;
    return std::sin(normalized_time);
}

double physical_model_generator::calculate_solar_declination(int day_of_year)
{
    return 0.4093 * std::sin(2 * M_PI * (day_of_year - 81) / 368.0);
}

double physical_model_generator::calculate_equation_of_time(int day_of_year)
{
    double B = 2 * M_PI * (day_of_year - 81) / 364.0;
    return 9.87 * std::sin(2 * B) - 7.53 * std::cos(B) - 1.5 * std::sin(B);
}

double physical_model_generator::calculate_hour_angle(double latitude, double solar_declination)
{
    double lat_rad = latitude * M_PI / 180.0;
    double cos_ha = -std::tan(lat_rad) * std::tan(solar_declination);
    cos_ha = qBound(-1.0, cos_ha, 1.0);
    return std::acos(cos_ha);
}

double physical_model_generator::generate_weather_value(const QDateTime &timestamp, const QString &data_type,
                                                      double base_value, double longitude, double latitude)
{
    QDate current_date = timestamp.date();
    QDateTime sunrise = calculate_sunrise_time(current_date, longitude, latitude);
    QDateTime sunset = calculate_sunset_time(current_date, longitude, latitude);
    double daylight_factor = calculate_daylight_factor(timestamp, sunrise, sunset);

    if (data_type == "temperature") {
        double temperature = base_value + (daylight_factor * 15.0) - 5.0;
        temperature += (QRandomGenerator::global()->generateDouble() - 0.5) * 3.0;
        return qBound(-20.0, temperature, 45.0);
    }
    else if (data_type == "humidity") {
        double humidity = 60.0 - (daylight_factor * 20.0) + (QRandomGenerator::global()->generateDouble() - 0.5) * 15.0;
        return qBound(0.0, humidity, 100.0);
    }
    else if (data_type == "radiation") {
        double radiation = daylight_factor * base_value;
        radiation *= (0.8 + 0.4 * QRandomGenerator::global()->generateDouble());
        return qBound(0.0, radiation, 1500.0);
    }
    else if (data_type == "windspeed") {
        double windspeed = 3.0 + daylight_factor * 5.0 + (QRandomGenerator::global()->generateDouble() - 0.5) * 4.0;
        return qBound(0.0, windspeed, 30.0);
    }
    else if (data_type == "airpressure") {
        double airpressure = 1013.0 + (QRandomGenerator::global()->generateDouble() - 0.5) * 20.0;
        return qBound(950.0, airpressure, 1050.0);
    }
    else if (data_type == "cloudcover") {
        double cloudcover = 30.0 + (QRandomGenerator::global()->generateDouble() - 0.5) * 40.0;
        return qBound(0.0, cloudcover, 100.0);
    }
    else if (data_type == "weather_station") {
        // 返回固定值，实际使用时可以返回站点ID
        return 1.0;
    }
    else if (data_type == "weather_forecast") {
        // 返回时间戳数值
        return timestamp.toMSecsSinceEpoch() / 1000.0;
    }

    return base_value;
}

QVector<QString> physical_model_generator::generate_weather_batch_data(const QString &data_type,
                                                                     const QDateTime &start_time, const QDateTime &end_time,
                                                                     double base_value, double longitude, double latitude)
{
    QVector<QString> weather_data;
    QDateTime current_time = start_time;

    while (current_time <= end_time) {
        double value = generate_weather_value(current_time, data_type, base_value, longitude, latitude);
        weather_data.append(QString::number(value, 'f', 2));
        current_time = current_time.addSecs(15 * 60);
    }

    return weather_data;
}

QMap<QString, QVector<QString>> physical_model_generator::generate_complete_weather_dataset(const QDateTime &start_time, 
                                                                                          const QDateTime &end_time,
                                                                                          double base_value,
                                                                                          double longitude, double latitude)
{
    QMap<QString, QVector<QString>> weather_dataset;
    
    // 定义8种气象数据类型
    QStringList weather_types = {
        "temperature", "humidity", "radiation", "windspeed", 
        "airpressure", "cloudcover", "weather_station", "weather_forecast"
    };
    
    QDateTime current_time = start_time;
    
    // 初始化数据集
    for (const QString &type : weather_types) {
        weather_dataset[type] = QVector<QString>();
    }
    
    // 生成每个时间点的8种气象数据
    while (current_time <= end_time) {
        for (const QString &type : weather_types) {
            double value = generate_weather_value(current_time, type, base_value, longitude, latitude);
            
            if (type == "weather_station") {
                weather_dataset[type].append("default_station");
            }
            else if (type == "weather_forecast") {
                weather_dataset[type].append(current_time.toString("yyyy-MM-dd hh:mm:ss"));
            }
            else {
                weather_dataset[type].append(QString::number(value, 'f', 2));
            }
        }
        
        current_time = current_time.addSecs(15 * 60);
    }
    
    return weather_dataset;
}

// 固定安装式光伏阵列天气数据生成
QVector<QString> physical_model_generator::generate_fixed_pv_weather_data(const QDateTime &start_time, const QDateTime &end_time,
                                                                        double longitude, double latitude,
                                                                        double ground_reflectance, double slope_angle, double azimuth_angle)
{
    QVector<QString> weather_data;
    QDateTime current_time = start_time;
    
    while (current_time <= end_time) {
        QDate current_date = current_time.date();
        QDateTime sunrise = calculate_sunrise_time(current_date, longitude, latitude);
        QDateTime sunset = calculate_sunset_time(current_date, longitude, latitude);
        
        double radiation = 0.0;
        double temperature = 20.0;
        
        if (current_time >= sunrise && current_time <= sunset) {
            double daylight_factor = calculate_daylight_factor(current_time, sunrise, sunset);
            
            // 考虑斜面倾角和方位角的辐射计算
            double tilt_factor = std::cos(slope_angle * M_PI / 180.0);
            double azimuth_factor = std::cos(azimuth_angle * M_PI / 180.0);
            
            radiation = 1000.0 * daylight_factor * tilt_factor * azimuth_factor;
            radiation *= (0.8 + 0.4 * QRandomGenerator::global()->generateDouble());
            radiation *= (1.0 + ground_reflectance * 0.2); // 考虑地面反射
            
            // 温度计算（考虑辐射加热）
            temperature = 15.0 + (daylight_factor * 20.0) + (QRandomGenerator::global()->generateDouble() - 0.5) * 5.0;
        } else {
            // 夜间温度
            temperature = 10.0 + (QRandomGenerator::global()->generateDouble() - 0.5) * 8.0;
        }
        
        radiation = qMax(0.0, radiation);
        temperature = qBound(-10.0, temperature, 45.0);
        
        QString data = QString("%1|R:%2|T:%3|Type:FIXED_PV|Slope:%4|Azimuth:%5")
            .arg(current_time.toString("yyyy-MM-dd HH:mm:ss"))
            .arg(radiation, 0, 'f', 2)
            .arg(temperature, 0, 'f', 2)
            .arg(slope_angle, 0, 'f', 1)
            .arg(azimuth_angle, 0, 'f', 1);
        
        weather_data.append(data);
        current_time = current_time.addSecs(15 * 60); // 15分钟间隔
    }
    
    return weather_data;
}

// 双轴跟踪式光伏阵列数据生成
QVector<QString> physical_model_generator::generate_dual_axis_tracking_data(const QDateTime &start_time, const QDateTime &end_time,
                                                                          double longitude, double latitude)
{
    QVector<QString> weather_data;
    QDateTime current_time = start_time;
    
    while (current_time <= end_time) {
        QDate current_date = current_time.date();
        QDateTime sunrise = calculate_sunrise_time(current_date, longitude, latitude);
        QDateTime sunset = calculate_sunset_time(current_date, longitude, latitude);
        
        double radiation = 0.0;
        double temperature = 20.0;
        
        if (current_time >= sunrise && current_time <= sunset) {
            double daylight_factor = calculate_daylight_factor(current_time, sunrise, sunset);
            
            // 双轴跟踪始终面向太阳，效率更高
            radiation = 1200.0 * daylight_factor * (0.85 + 0.3 * QRandomGenerator::global()->generateDouble());
            
            // 温度计算
            temperature = 15.0 + (daylight_factor * 22.0) + (QRandomGenerator::global()->generateDouble() - 0.5) * 4.0;
        } else {
            temperature = 10.0 + (QRandomGenerator::global()->generateDouble() - 0.5) * 6.0;
        }
        
        radiation = qMax(0.0, radiation);
        temperature = qBound(-10.0, temperature, 45.0);
        
        QString data = QString("%1|R:%2|T:%3|Type:DUAL_AXIS|Efficiency:0.95")
            .arg(current_time.toString("yyyy-MM-dd HH:mm:ss"))
            .arg(radiation, 0, 'f', 2)
            .arg(temperature, 0, 'f', 2);
        
        weather_data.append(data);
        current_time = current_time.addSecs(15 * 60);
    }
    
    return weather_data;
}

// 平单轴跟踪式光伏阵列数据生成
QVector<QString> physical_model_generator::generate_horizontal_single_axis_data(const QDateTime &start_time, const QDateTime &end_time,
                                                                              double longitude, double latitude)
{
    QVector<QString> weather_data;
    QDateTime current_time = start_time;
    
    while (current_time <= end_time) {
        QDate current_date = current_time.date();
        QDateTime sunrise = calculate_sunrise_time(current_date, longitude, latitude);
        QDateTime sunset = calculate_sunset_time(current_date, longitude, latitude);
        
        double radiation = 0.0;
        double temperature = 20.0;
        
        if (current_time >= sunrise && current_time <= sunset) {
            double daylight_factor = calculate_daylight_factor(current_time, sunrise, sunset);
            
            // 平单轴跟踪，东西方向跟踪
            radiation = 1100.0 * daylight_factor * (0.82 + 0.36 * QRandomGenerator::global()->generateDouble());
            
            temperature = 15.0 + (daylight_factor * 21.0) + (QRandomGenerator::global()->generateDouble() - 0.5) * 4.0;
        } else {
            temperature = 10.0 + (QRandomGenerator::global()->generateDouble() - 0.5) * 7.0;
        }
        
        radiation = qMax(0.0, radiation);
        temperature = qBound(-10.0, temperature, 45.0);
        
        QString data = QString("%1|R:%2|T:%3|Type:HORIZONTAL_SINGLE_AXIS|Tracking:East-West")
            .arg(current_time.toString("yyyy-MM-dd HH:mm:ss"))
            .arg(radiation, 0, 'f', 2)
            .arg(temperature, 0, 'f', 2);
        
        weather_data.append(data);
        current_time = current_time.addSecs(15 * 60);
    }
    
    return weather_data;
}

// 斜单轴跟踪式光伏阵列数据生成
QVector<QString> physical_model_generator::generate_tilted_single_axis_data(const QDateTime &start_time, const QDateTime &end_time,
                                                                          double longitude, double latitude, double tilt_angle)
{
    QVector<QString> weather_data;
    QDateTime current_time = start_time;
    
    while (current_time <= end_time) {
        QDate current_date = current_time.date();
        QDateTime sunrise = calculate_sunrise_time(current_date, longitude, latitude);
        QDateTime sunset = calculate_sunset_time(current_date, longitude, latitude);
        
        double radiation = 0.0;
        double temperature = 20.0;
        
        if (current_time >= sunrise && current_time <= sunset) {
            double daylight_factor = calculate_daylight_factor(current_time, sunrise, sunset);
            
            // 斜单轴跟踪，考虑倾斜角的影响
            double tilt_factor = std::cos(tilt_angle * M_PI / 180.0);
            radiation = 1150.0 * daylight_factor * tilt_factor * (0.83 + 0.34 * QRandomGenerator::global()->generateDouble());
            
            temperature = 15.0 + (daylight_factor * 20.5) + (QRandomGenerator::global()->generateDouble() - 0.5) * 4.5;
        } else {
            temperature = 10.0 + (QRandomGenerator::global()->generateDouble() - 0.5) * 6.5;
        }
        
        radiation = qMax(0.0, radiation);
        temperature = qBound(-10.0, temperature, 45.0);
        
        QString data = QString("%1|R:%2|T:%3|Type:TILTED_SINGLE_AXIS|Tilt:%4")
            .arg(current_time.toString("yyyy-MM-dd HH:mm:ss"))
            .arg(radiation, 0, 'f', 2)
            .arg(temperature, 0, 'f', 2)
            .arg(tilt_angle, 0, 'f', 1);
        
        weather_data.append(data);
        current_time = current_time.addSecs(15 * 60);
    }
    
    return weather_data;
}

// 双面光伏组件背面辐射数据生成
QVector<QString> physical_model_generator::generate_bifacial_backside_radiation(const QDateTime &start_time, const QDateTime &end_time,
                                                                              double longitude, double latitude,
                                                                              double ground_reflectance, double module_height)
{
    QVector<QString> weather_data;
    QDateTime current_time = start_time;
    
    while (current_time <= end_time) {
        QDate current_date = current_time.date();
        QDateTime sunrise = calculate_sunrise_time(current_date, longitude, latitude);
        QDateTime sunset = calculate_sunset_time(current_date, longitude, latitude);
        
        double front_radiation = 0.0;
        double back_radiation = 0.0;
        double temperature = 20.0;
        
        if (current_time >= sunrise && current_time <= sunset) {
            double daylight_factor = calculate_daylight_factor(current_time, sunrise, sunset);
            
            // 正面辐射
            front_radiation = 1000.0 * daylight_factor * (0.8 + 0.4 * QRandomGenerator::global()->generateDouble());
            
            // 背面辐射（考虑地面反射和组件高度）
            double backside_factor = ground_reflectance * (1.0 - std::exp(-module_height / 2.0));
            back_radiation = front_radiation * backside_factor * (0.1 + 0.15 * QRandomGenerator::global()->generateDouble());
            
            temperature = 15.0 + (daylight_factor * 20.0) + (QRandomGenerator::global()->generateDouble() - 0.5) * 5.0;
        } else {
            temperature = 10.0 + (QRandomGenerator::global()->generateDouble() - 0.5) * 8.0;
        }
        
        front_radiation = qMax(0.0, front_radiation);
        back_radiation = qMax(0.0, back_radiation);
        temperature = qBound(-10.0, temperature, 45.0);
        
        QString data = QString("%1|Front_R:%2|Back_R:%3|T:%4|Type:BIFACIAL|Reflectance:%5|Height:%6")
            .arg(current_time.toString("yyyy-MM-dd HH:mm:ss"))
            .arg(front_radiation, 0, 'f', 2)
            .arg(back_radiation, 0, 'f', 2)
            .arg(temperature, 0, 'f', 2)
            .arg(ground_reflectance, 0, 'f', 2)
            .arg(module_height, 0, 'f', 1);
        
        weather_data.append(data);
        current_time = current_time.addSecs(15 * 60);
    }
    
    return weather_data;
}

// 辐照度补数据生成
QVector<QString> physical_model_generator::generate_radiation_fill_data(const QDateTime &start_time, const QDateTime &end_time,
                                                                      double base_radiation, double longitude, double latitude)
{
    QVector<QString> radiation_data;
    QDateTime current_time = start_time;
    
    while (current_time <= end_time) {
        QDate current_date = current_time.date();
        QDateTime sunrise = calculate_sunrise_time(current_date, longitude, latitude);
        QDateTime sunset = calculate_sunset_time(current_date, longitude, latitude);
        
        double radiation = 0.0;
        
        if (current_time >= sunrise && current_time <= sunset) {
            double daylight_factor = calculate_daylight_factor(current_time, sunrise, sunset);
            radiation = base_radiation * daylight_factor * (0.7 + 0.6 * QRandomGenerator::global()->generateDouble());
        }
        
        radiation = qMax(0.0, radiation);
        
        QString data = QString("%1|%2")
            .arg(current_time.toString("yyyy-MM-dd HH:mm:ss"))
            .arg(radiation, 0, 'f', 2);
        
        radiation_data.append(data);
        current_time = current_time.addSecs(15 * 60);
    }
    
    return radiation_data;
}

// 温度补数据生成
QVector<QString> physical_model_generator::generate_temperature_fill_data(const QDateTime &start_time, const QDateTime &end_time,
                                                                        double base_temperature, double longitude, double latitude)
{
    QVector<QString> temperature_data;
    QDateTime current_time = start_time;
    
    while (current_time <= end_time) {
        QDate current_date = current_time.date();
        QDateTime sunrise = calculate_sunrise_time(current_date, longitude, latitude);
        QDateTime sunset = calculate_sunset_time(current_date, longitude, latitude);
        
        double temperature = base_temperature;
        double daylight_factor = calculate_daylight_factor(current_time, sunrise, sunset);
        
        // 温度日变化模拟
        if (current_time >= sunrise && current_time <= sunset) {
            temperature += daylight_factor * 10.0; // 白天升温
        } else {
            temperature -= 5.0; // 夜间降温
        }
        
        // 随机波动
        temperature += (QRandomGenerator::global()->generateDouble() - 0.5) * 4.0;
        temperature = qBound(-15.0, temperature, 45.0);
        
        QString data = QString("%1|%2")
            .arg(current_time.toString("yyyy-MM-dd HH:mm:ss"))
            .arg(temperature, 0, 'f', 2);
        
        temperature_data.append(data);
        current_time = current_time.addSecs(15 * 60);
    }
    
    return temperature_data;
}
// Add new temperature extrapolation implementations
QVector<QString> physical_model_generator::generate_fixed_temperature_data(const QDateTime &start_time, const QDateTime &end_time,
                                                                         const QVector<QString> &measure_temperatures,
                                                                         double longitude, double latitude)
{
    QVector<QString> temperature_data;
    QDateTime current_time = start_time;
    int measure_index = 0;

    qDebug() << "Starting fixed temperature data generation";
    qDebug() << "Time range:" << start_time.toString("yyyy-MM-dd HH:mm:ss") << "to" << end_time.toString("yyyy-MM-dd HH:mm:ss");
    qDebug() << "Historical data points:" << measure_temperatures.size();

    while (current_time <= end_time) {
        double temperature = 20.0; // Default base temperature

        // Use historical data if available
        if (measure_index < measure_temperatures.size()) {
            bool ok;
            double historical_temp = measure_temperatures[measure_index].toDouble(&ok);
            if (ok) {
                temperature = historical_temp;
                measure_index++;
            }
        }

        // Add diurnal variation based on time of day
        double diurnal_variation = calculate_diurnal_variation(current_time, longitude, latitude);
        temperature += diurnal_variation;

        // Add seasonal adjustment
        double seasonal_adj = calculate_seasonal_adjustment(current_time.date().dayOfYear());
        temperature += seasonal_adj;

        // Add small random variation
        temperature += (QRandomGenerator::global()->generateDouble() - 0.5) * 2.0;

        // Apply bounds
        temperature = qBound(-20.0, temperature, 45.0);

        temperature_data.append(QString::number(temperature, 'f', 2));
        current_time = current_time.addSecs(15 * 60);
    }

    qDebug() << "Generated" << temperature_data.size() << "temperature data points";
    return temperature_data;
}

QVector<QString> physical_model_generator::generate_temperature_extrapolation_data(const QDateTime &start_time, const QDateTime &end_time,
                                                                                 const QVector<QString> &historical_temperatures,
                                                                                 double longitude, double latitude)
{
    QVector<QString> extrapolated_data;

    if (historical_temperatures.isEmpty()) {
        qDebug() << "No historical temperature data available for extrapolation";
        return generate_fixed_temperature_data(start_time, end_time, historical_temperatures, longitude, latitude);
    }

    // Convert historical data to double values
    QVector<double> historical_temps;
    for (const QString &temp_str : historical_temperatures) {
        bool ok;
        double temp = temp_str.toDouble(&ok);
        if (ok) {
            historical_temps.append(temp);
        }
    }

    if (historical_temps.isEmpty()) {
        qDebug() << "No valid historical temperature data found";
        return generate_fixed_temperature_data(start_time, end_time, historical_temperatures, longitude, latitude);
    }

    // Calculate temperature trend
    double trend = calculate_temperature_trend(historical_temps);

    QDateTime current_time = start_time;
    double base_temperature = historical_temps.last(); // Use last known temperature as base

    qDebug() << "Starting temperature extrapolation with base temperature:" << base_temperature << "trend:" << trend;

    while (current_time <= end_time) {
        double temperature = base_temperature;

        // Apply trend
        double hours_from_base = historical_temps.size() * 0.25; // Each data point is 15 minutes
        temperature += trend * hours_from_base;

        // Add diurnal variation
        double diurnal_variation = calculate_diurnal_variation(current_time, longitude, latitude);
        temperature += diurnal_variation;

        // Add seasonal adjustment
        double seasonal_adj = calculate_seasonal_adjustment(current_time.date().dayOfYear());
        temperature += seasonal_adj;

        // Add random variation (smaller for extrapolation)
        temperature += (QRandomGenerator::global()->generateDouble() - 0.5) * 1.5;

        // Apply bounds
        temperature = qBound(-20.0, temperature, 45.0);

        extrapolated_data.append(QString::number(temperature, 'f', 2));
        current_time = current_time.addSecs(15 * 60);
    }

    qDebug() << "Generated" << extrapolated_data.size() << "extrapolated temperature data points";
    return extrapolated_data;
}

QVector<QString> physical_model_generator::generate_cal_paras_temperature_data(const QDateTime &start_time, const QDateTime &end_time,
                                                                             double base_temperature, double longitude, double latitude,
                                                                             double param1, double param2, double param3)
{
    QVector<QString> temperature_data;
    QDateTime current_time = start_time;

    qDebug() << "Starting cal_paras temperature generation with parameters:"
             << "base:" << base_temperature << "params:" << param1 << param2 << param3;

    while (current_time <= end_time) {
        double temperature = base_temperature;

        // Calculate diurnal variation with parameters
        double diurnal_variation = calculate_diurnal_variation(current_time, longitude, latitude);
        temperature += diurnal_variation * param1;

        // Calculate seasonal adjustment with parameters
        double seasonal_adj = calculate_seasonal_adjustment(current_time.date().dayOfYear());
        temperature += seasonal_adj * param2;

        // Add parameter-controlled random variation
        double random_variation = (QRandomGenerator::global()->generateDouble() - 0.5) * 2.0 * param3;
        temperature += random_variation;

        // Apply bounds
        temperature = qBound(-20.0, temperature, 45.0);

        temperature_data.append(QString::number(temperature, 'f', 2));
        current_time = current_time.addSecs(15 * 60);
    }

    qDebug() << "Generated" << temperature_data.size() << "cal_paras temperature data points";
    return temperature_data;
}

// Helper method implementations
double physical_model_generator::calculate_temperature_trend(const QVector<double> &historical_temps)
{
    if (historical_temps.size() < 2) {
        return 0.0;
    }

    // Simple linear regression for trend calculation
    double sum_x = 0.0, sum_y = 0.0, sum_xy = 0.0, sum_x2 = 0.0;
    int n = historical_temps.size();

    for (int i = 0; i < n; ++i) {
        sum_x += i;
        sum_y += historical_temps[i];
        sum_xy += i * historical_temps[i];
        sum_x2 += i * i;
    }

    double denominator = n * sum_x2 - sum_x * sum_x;
    if (denominator == 0) {
        return 0.0;
    }

    double slope = (n * sum_xy - sum_x * sum_y) / denominator;
    return slope * 4.0; // Convert to hourly trend (each point is 15 minutes)
}

double physical_model_generator::calculate_seasonal_adjustment(int day_of_year)
{
    // Simple sinusoidal seasonal adjustment
    double seasonal_phase = 2.0 * M_PI * (day_of_year - 80) / 365.0;
    return 10.0 * sin(seasonal_phase); // ±10°C seasonal variation
}

double physical_model_generator::calculate_diurnal_variation(const QDateTime &timestamp, double longitude, double latitude)
{
    QDate current_date = timestamp.date();
    QDateTime sunrise = calculate_sunrise_time(current_date, longitude, latitude);
    QDateTime sunset = calculate_sunset_time(current_date, longitude, latitude);

    double daylight_factor = calculate_daylight_factor(timestamp, sunrise, sunset);

    // Diurnal temperature pattern: cooler at night, warmer during day
    // Peak around 2PM, minimum around 6AM
    int hour = timestamp.time().hour();
    double diurnal_pattern = 0.0;

    if (hour >= 6 && hour <= 18) {
        // Daytime: temperature increases then decreases
        double normalized_hour = (hour - 6) / 12.0;
        diurnal_pattern = sin(normalized_hour * M_PI) * 8.0; // ±8°C diurnal variation
    } else {
        // Nighttime: cooler temperatures
        diurnal_pattern = -4.0 + (QRandomGenerator::global()->generateDouble() - 0.5) * 2.0;
    }

    return diurnal_pattern * daylight_factor;
}
// Add temperature data validation and enhancement
QVector<QString> physical_model_generator::validateAndCleanTemperatureData(const QVector<QString>& temperatureData)
{
    QVector<QString> cleanedData;

    for (const QString& tempStr : temperatureData) {
        bool ok;
        double temperature = tempStr.toDouble(&ok);

        if (ok && temperature >= -50.0 && temperature <= 60.0) {
            // Valid temperature within reasonable range
            cleanedData.append(tempStr);
        } else {
            // Replace invalid data with interpolated value
            if (!cleanedData.isEmpty()) {
                cleanedData.append(cleanedData.last());
            } else {
                cleanedData.append("20.0"); // Default fallback
            }
        }
    }

    return cleanedData;
}

QVector<QString> physical_model_generator::smoothTemperatureData(const QVector<QString>& temperatureData, int windowSize)
{
    if (temperatureData.size() <= windowSize) {
        return temperatureData;
    }

    QVector<QString> smoothedData;
    QVector<double> tempValues;

    // Convert to double values
    for (const QString& tempStr : temperatureData) {
        bool ok;
        double temp = tempStr.toDouble(&ok);
        if (ok) {
            tempValues.append(temp);
        } else {
            tempValues.append(20.0); // Default fallback
        }
    }

    // Apply moving average smoothing
    for (int i = 0; i < tempValues.size(); ++i) {
        double sum = 0.0;
        int count = 0;

        for (int j = qMax(0, i - windowSize/2); j <= qMin(tempValues.size() - 1, i + windowSize/2); ++j) {
            sum += tempValues[j];
            count++;
        }

        double smoothedValue = sum / count;
        smoothedData.append(QString::number(smoothedValue, 'f', 2));
    }

    return smoothedData;
}



