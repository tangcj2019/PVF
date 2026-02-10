#ifndef PHYSICAL_MODEL_GENERATOR_H
#define PHYSICAL_MODEL_GENERATOR_H

#include <QObject>
#include <QDateTime>
#include <QVector>
#include <QMap>
#include <QVariantMap>
#include <QString>
#include "sunriseset.h"

class physical_model_generator : public QObject
{
    Q_OBJECT

public:
    explicit physical_model_generator(QObject *parent = nullptr);

    // Power data generation - returns QVector<QString>
    QVector<QString> generate_power_data(const QDateTime &start_time, const QDateTime &end_time,
                                      double base_power, double capacity,
                                      double longitude, double latitude);

    // Weather data generation functions - each returns QVector<QString>
    QVector<QString> generate_temperature_data(const QDateTime &start_time, const QDateTime &end_time,
                                             double base_values,
                                             double longitude, double latitude);

    QVector<QString> generate_radiation_data(const QDateTime &start_time, const QDateTime &end_time,
                                           double base_values,
                                           double longitude, double latitude);

    QVector<QString> generate_humidity_data(const QDateTime &start_time, const QDateTime &end_time,
                                          double base_values,
                                          double longitude, double latitude);

    QVector<QString> generate_windspeed_data(const QDateTime &start_time, const QDateTime &end_time,
                                           double base_values,
                                           double longitude, double latitude);

    QVector<QString> generate_airpressure_data(const QDateTime &start_time, const QDateTime &end_time,
                                             double base_values,
                                             double longitude, double latitude);

    QVector<QString> generate_cloudcover_data(const QDateTime &start_time, const QDateTime &end_time,
                                            double base_values,
                                            double longitude, double latitude);

    QVector<QString> generate_weather_station_data(const QDateTime &start_time, const QDateTime &end_time,
                                                 double longitude, double latitude);

    QVector<QString> generate_weather_forecast_data(const QDateTime &start_time, const QDateTime &end_time,
                                                  double longitude, double latitude);

    // Sunrise and sunset calculation using SunRiseSet class
    QDateTime calculate_sunrise_time(const QDate &date, double longitude, double latitude);
    QDateTime calculate_sunset_time(const QDate &date, double longitude, double latitude);

    // Daylight factor calculation
    double calculate_daylight_factor(const QDateTime &data_time, const QDateTime &sunrise, const QDateTime &sunset);

    double calculate_hour_angle(double latitude, double solar_declination);

    // 统一的天气数据生成接口
    double generate_weather_value(const QDateTime &timestamp, const QString &data_type,
                                double base_value, double longitude, double latitude);

    // 批量生成指定类型的天气数据
    QVector<QString> generate_weather_batch_data(const QString &data_type,
                                               const QDateTime &start_time, const QDateTime &end_time,
                                               double base_value, double longitude, double latitude);

    // 生成完整的气象数据集（8种数据类型）
    QMap<QString, QVector<QString>> generate_complete_weather_dataset(const QDateTime &start_time, 
                                                                    const QDateTime &end_time,
                                                                    double base_value,
                                                                    double longitude, double latitude);
    QVector<QString> generate_total_e_data(const QDateTime &start_time, const QDateTime &end_time,
                                         double base_value, double capacity,
                                         double longitude, double latitude);

    QVector<QString> generate_total_p_data(const QDateTime &start_time, const QDateTime &end_time,
                                         double base_value, double capacity,
                                         double longitude, double latitude);

    QVector<QString> generate_total_kjrl_data(const QDateTime &start_time, const QDateTime &end_time,
                                            double base_value, double capacity,
                                            double longitude, double latitude);

                                            // 计算可用气象数据的函数
QVector<QString> generate_used_weather_data(const QDateTime &start_time, const QDateTime &end_time,
                                          const QString &algorithm, double longitude, double latitude,
                                          double ground_reflectance, double slope_angle, 
                                          double azimuth_angle, double param1, double param2, double param3);

                                        // 请在 physical_model_generator.h 的 public 部分添加这些函数：


// 光伏阵列相关的天气数据生成函数
QVector<QString> generate_fixed_pv_weather_data(const QDateTime &start_time, const QDateTime &end_time,
                                              double longitude, double latitude,
                                              double ground_reflectance, double slope_angle, double azimuth_angle);

QVector<QString> generate_dual_axis_tracking_data(const QDateTime &start_time, const QDateTime &end_time,
                                                double longitude, double latitude);

QVector<QString> generate_horizontal_single_axis_data(const QDateTime &start_time, const QDateTime &end_time,
                                                    double longitude, double latitude);

QVector<QString> generate_tilted_single_axis_data(const QDateTime &start_time, const QDateTime &end_time,
                                                double longitude, double latitude, double tilt_angle);

QVector<QString> generate_bifacial_backside_radiation(const QDateTime &start_time, const QDateTime &end_time,
                                                    double longitude, double latitude,
                                                    double ground_reflectance, double module_height);













// 气象数据补全函数
QVector<QString> generate_radiation_fill_data(const QDateTime &start_time, const QDateTime &end_time,
                                            double base_radiation, double longitude, double latitude);

QVector<QString> generate_temperature_fill_data(const QDateTime &start_time, const QDateTime &end_time,
                                              double base_temperature, double longitude, double latitude);



// Add new temperature extrapolation functions
    QVector<QString> generate_fixed_temperature_data(const QDateTime &start_time, const QDateTime &end_time,
                                                   const QVector<QString> &measure_temperatures,
                                                   double longitude, double latitude);

    QVector<QString> generate_temperature_extrapolation_data(const QDateTime &start_time, const QDateTime &end_time,
                                                           const QVector<QString> &historical_temperatures,
                                                           double longitude, double latitude);

    QVector<QString> generate_cal_paras_temperature_data(const QDateTime &start_time, const QDateTime &end_time,
                                                       double base_temperature, double longitude, double latitude,
                                                       double param1, double param2, double param3);


    double calculate_temperature_trend(const QVector<double> &historical_temps);
        double calculate_seasonal_adjustment(int day_of_year);
        double calculate_diurnal_variation(const QDateTime &timestamp, double longitude, double latitude);
QVector<QString> validateAndCleanTemperatureData(const QVector<QString>& temperatureData);
QVector<QString> smoothTemperatureData(const QVector<QString>& temperatureData, int windowSize);
private:
    double calculate_solar_declination(int day_of_year);
    double calculate_equation_of_time(int day_of_year);
};

#endif // PHYSICAL_MODEL_GENERATOR_H
