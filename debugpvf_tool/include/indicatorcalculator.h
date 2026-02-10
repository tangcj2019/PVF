#ifndef INDICATORCALCULATOR_H
#define INDICATORCALCULATOR_H

#include <QVector>
#include <QPair>
#include <algorithm>
#include <cmath>


struct ConfidenceResult {
    int confidence;       // 置信度（如80,85,90,95）
    double lowerBound;  // 下限
    double upperBound;  // 上限
};

class IndicatorCalculator
{
public:
    IndicatorCalculator();

    // B.1 完整率计算
    double completeness(const QVector<double>& currenttimePower,
                       const QVector<double>& forecastPower,
                       const QVector<double>& forecastShortPower,
                       const QVector<double>& actualWeather,
                       const QVector<double>& forecastWeather,
                       int currenttimePowerNum,
                       int forecastShotPowerNum,
                       int forecastPowerNum,
                       int actulWeatherNum,
                       int forecastWeatherNum);

    // B.2.1 以开机容量为分母的均方根误差
    double rms_capacity(const QVector<double>& forecastPower,
                             const QVector<double>& currenttimePower,
                             const QVector<double>& capacity);

    // B.2.2 以实际功率为分母的均方根误差
    double rms_power(const QVector<double>& forecastPower,
                          const QVector<double>& currenttimePower,
                          const QVector<double>& capacity);

    // B.2.3 平均绝对误差
    double mae(const QVector<double>& forecastPower,
                              const QVector<double>& currenttimePower,
                              const QVector<double>& capacity);

    // B.2.4 相关系数
    double correlation_coefficient(const QVector<double>& forecastPower,
                                  const QVector<double>& currenttimePower);

    // B.2.5 以开机容量为分母的准确率
    double accuracy_capacity(const QVector<double>& forecastPower,
                           const QVector<double>& currenttimePower,
                           const QVector<double>& capacity);

    // B.2.6 以实际功率为分母的准确率
    double accuracy_power(const QVector<double>& forecastPower,
                         const QVector<double>& currenttimePower,
                         const QVector<double>& capacity);

    // B.2.7 合格率
    double qualification_rate(const QVector<double>& forecastPower,
                             const QVector<double>& currenttimePower,
                             const QVector<double>& capacity);

    // B.2.8 午峰准确率
    double noon_peak_accuracy(const QVector<double>& forecastPower,
                             const QVector<double>& currenttimePower);

    // B.2.9 95%分位数偏差率
    QPair<double, double> percentile_95_deviation(const QVector<double>& forecastPower,
                                                 const QVector<double>& currenttimePower,
                                                 const QVector<double>& capacity);

    // B.2.10 年度电量预测准确率
    double annual_energy_accuracy(double forecastEnergy, double actualEnergy);

    // B.2.11 可靠度
    double reliability(const QVector<double>& currenttimePower,
                      const QVector<double>& lowerBound,
                      const QVector<double>& upperBound);

    // B.2.12 平均带宽
    double average_bandwidth(const QVector<double>& lowerBound,
                            const QVector<double>& upperBound);

    // B.2.13 分位数损失
    double quantile_loss(const QVector<double>& actualValues,
                        const QVector<double>& quantileForecast,
                        double quantile);

    //置信度80 85 90 95
    QVector<double> m_errors;  // 存储预测误差数据
    QString calculateConfidenceInterval(
            const QVector<double>& measuredPowers,
            const QVector<double>& forecastPowers,
            const int& confidence);
       // 计算均值
       double calculateMean(const QVector<double>& data);
       // 计算标准差
       double calculateStandardDeviation(const QVector<double>& data, double mean = -1);
      // 获取指定置信度对应的Z分数
      double getZScore(int confidence);
      QString constrainInterval(const QString& intervalStr, double minValid, double maxValid);


    // 辅助函数：计算向量平均值
    double mean(const QVector<double>& values);
 double max(const QVector<double> &data);



    // 新增气象评估计算方法
       double calculate_rmse(const QVector<double> &actual, const QVector<double> &predicted);
       double calculate_variance(const QVector<double> &data);
       double calculate_confidence_interval(const QVector<double> &data, double confidence_level);

       // 辅助方法
       double calculate_standard_deviation(const QVector<double> &data);
       QVector<double> sort_vector(const QVector<double> &data);




};

#endif // INDICATORCALCULATOR_H
