#include "indicatorcalculator.h"
#include <QDebug>

IndicatorCalculator::IndicatorCalculator()
{
}

double IndicatorCalculator::completeness(const QVector<double>& currenttimePower,
                                        const QVector<double>& forecastPower,
                                        const QVector<double>& forecastShortPower,
                                        const QVector<double>& actualWeather,
                                        const QVector<double>& forecastWeather,
                                         int currenttimePowerNum,
                                         int forecastShotPowerNum,
                                         int forecastPowerNum,
                                         int actulWeatherNum,
                                         int forecastWeatherNum)
{
    // 计算理论应采集的数据条数
    int N1 = currenttimePowerNum+forecastShotPowerNum+forecastPowerNum+actulWeatherNum+forecastWeatherNum;

    // 计算实际采集的数据条数
    int N2 = currenttimePower.size() + forecastPower.size() + forecastShortPower.size()+
             actualWeather.size() + forecastWeather.size();

    if (N1 == 0) return 0.0;
    return static_cast<double>(N2) / N1;
}

double IndicatorCalculator::rms_capacity(const QVector<double>& forecastPower,
                                             const QVector<double>& currenttimePower,
                                             const QVector<double>& capacity)
{
    if (forecastPower.size() != currenttimePower.size() ||
        forecastPower.size() != capacity.size() || 
        forecastPower.isEmpty())
        return 0.0;

    double sum = 0.0;
    int n = forecastPower.size();

    for (int i = 0; i < n; ++i) {
        if (capacity[i] != 0) {
            double error = (forecastPower[i] - currenttimePower[i]) / capacity[i];
            sum += error * error;
        }
    }

    return std::sqrt(sum / n);
}

double IndicatorCalculator::rms_power(const QVector<double>& forecastPower,
                                          const QVector<double>& currenttimePower,
                                          const QVector<double>& capacity)
{
    if (forecastPower.size() != currenttimePower.size() ||
        forecastPower.size() != capacity.size() || 
        forecastPower.isEmpty())
        return 0.0;

    double sum = 0.0;
    int validCount = 0;

    for (int i = 0; i < forecastPower.size(); ++i) {
        if (currenttimePower[i] >= 0.1 * capacity[i] && currenttimePower[i] != 0) {
            double error = (forecastPower[i] - currenttimePower[i]) / currenttimePower[i];
            sum += error * error;
            validCount++;
        }
    }

    if (validCount == 0) return 0.0;
    return std::sqrt(sum / validCount);
}

double IndicatorCalculator::mae(const QVector<double>& forecastPower,
                                              const QVector<double>& currenttimePower,
                                              const QVector<double>& capacity)
{
    if (forecastPower.size() != currenttimePower.size() ||
        forecastPower.size() != capacity.size() || 
        forecastPower.isEmpty())
        return 0.0;

    double sum = 0.0;
    int n = forecastPower.size();

    for (int i = 0; i < n; ++i) {
        if (capacity[i] != 0) {
            sum += std::abs((forecastPower[i] - currenttimePower[i]) / capacity[i]);
        }
    }

    return sum / n;
}

double IndicatorCalculator::correlation_coefficient(const QVector<double>& forecastPower,
                                                  const QVector<double>& currenttimePower)
{
    if (forecastPower.size() != currenttimePower.size() ||
        forecastPower.size() < 2)
        return 0.0;

    double meanForecast = mean(forecastPower);
    double meanActual = mean(currenttimePower);

    double numerator = 0.0;
    double denominatorForecast = 0.0;
    double denominatorActual = 0.0;

    for (int i = 0; i < forecastPower.size(); ++i) {
        double diffForecast = forecastPower[i] - meanForecast;
        double diffActual = currenttimePower[i] - meanActual;

        numerator += diffForecast * diffActual;
        denominatorForecast += diffForecast * diffForecast;
        denominatorActual += diffActual * diffActual;
    }

    if (denominatorForecast == 0 || denominatorActual == 0)
        return 0.0;

    return numerator / std::sqrt(denominatorForecast * denominatorActual);
}

double IndicatorCalculator::accuracy_capacity(const QVector<double>& forecastPower,
                                           const QVector<double>& currenttimePower,
                                           const QVector<double>& capacity)
{
    return 1 - mae(forecastPower, currenttimePower, capacity);
}

double IndicatorCalculator::accuracy_power(const QVector<double>& forecastPower,
                                         const QVector<double>& currenttimePower,
                                         const QVector<double>& capacity)
{
    return 1 - rms_power(forecastPower, currenttimePower, capacity);
}

double IndicatorCalculator::qualification_rate(const QVector<double>& forecastPower,
                                             const QVector<double>& currenttimePower,
                                             const QVector<double>& capacity)
{
    if (forecastPower.size() != currenttimePower.size() ||
        forecastPower.size() != capacity.size() || 
        forecastPower.isEmpty())
        return 0.0;

    int qualifiedCount = 0;

    for (int i = 0; i < forecastPower.size(); ++i) {
        if (capacity[i] != 0) {
            double error = std::abs(forecastPower[i] - currenttimePower[i]) / capacity[i];
            if (error < 0.25) {
                qualifiedCount++;
            }
        }
    }

    return static_cast<double>(qualifiedCount) / forecastPower.size();
}

double IndicatorCalculator::noon_peak_accuracy(const QVector<double>& forecastPower,
                                             const QVector<double>& currenttimePower)
{
    if (forecastPower.size() != currenttimePower.size() || forecastPower.isEmpty() )
        return 0.0;



    double sum = 0.0;
    int validCount = 0;

    for (int i = 0; i < 24; ++i) {
        if (currenttimePower[i] != 0) {
            double error = (forecastPower[i] - currenttimePower[i]) / currenttimePower[i];
            sum += error * error;
            validCount++;
        }
    }

    if (validCount == 0) return 0.0;
    return 1 - std::sqrt(sum / validCount);
}

QPair<double, double> IndicatorCalculator::percentile_95_deviation(const QVector<double>& forecastPower,
                                                                  const QVector<double>& currenttimePower,
                                                                  const QVector<double>& capacity)
{
    QPair<double, double> result(0.0, 0.0);
    if (forecastPower.size() != currenttimePower.size() ||
        forecastPower.size() != capacity.size() || 
        forecastPower.isEmpty())
        return result;

    QVector<double> positiveErrors;
    QVector<double> negativeErrors;

    for (int i = 0; i < forecastPower.size(); ++i) {
        if (capacity[i] != 0) {
            double error = (forecastPower[i] - currenttimePower[i]) / capacity[i];
            if (error >= 0) {
                positiveErrors.append(error);
            } else {
                negativeErrors.append(-error); // 存储绝对值
            }
        }
    }

    // 计算正偏差率
    if (!positiveErrors.isEmpty()) {
        std::sort(positiveErrors.begin(), positiveErrors.end());
        int index = static_cast<int>(0.95 * positiveErrors.size()) - 1;
        index = std::max(0, std::min(index, positiveErrors.size() - 1));
        result.first = positiveErrors[index];
    }

    // 计算负偏差率
    if (!negativeErrors.isEmpty()) {
        std::sort(negativeErrors.begin(), negativeErrors.end());
        int index = static_cast<int>(0.95 * negativeErrors.size()) - 1;
        index = std::max(0, std::min(index, negativeErrors.size() - 1));
        result.second = negativeErrors[index];
    }

    return result;
}

double IndicatorCalculator::annual_energy_accuracy(double forecastEnergy, double actualEnergy)
{
    if (actualEnergy == 0) return 0.0;
    return 1 - std::abs((forecastEnergy - actualEnergy) / actualEnergy);
}

double IndicatorCalculator::reliability(const QVector<double>& currenttimePower,
                                      const QVector<double>& lowerBound,
                                      const QVector<double>& upperBound)
{
    if (currenttimePower.size() != lowerBound.size() ||
        currenttimePower.size() != upperBound.size() ||
        currenttimePower.isEmpty())
        return 0.0;

    int count = 0;

    for (int i = 0; i < currenttimePower.size(); ++i) {
        if (currenttimePower[i] >= lowerBound[i] && currenttimePower[i] <= upperBound[i]) {
            count++;
        }
    }

    return static_cast<double>(count) / currenttimePower.size();
}

double IndicatorCalculator::average_bandwidth(const QVector<double>& lowerBound,
                                            const QVector<double>& upperBound)
{
    if (lowerBound.size() != upperBound.size() || lowerBound.isEmpty())
        return 0.0;

    double sum = 0.0;

    for (int i = 0; i < lowerBound.size(); ++i) {
        sum += (upperBound[i] - lowerBound[i]);
    }

    return sum / lowerBound.size();
}

double IndicatorCalculator::quantile_loss(const QVector<double>& actualValues,
                                        const QVector<double>& quantileForecast,
                                        double quantile)
{
    if (actualValues.size() != quantileForecast.size() || 
        actualValues.isEmpty() || 
        quantile <= 0 || quantile >= 1)
        return 0.0;

    double sum = 0.0;

    for (int i = 0; i < actualValues.size(); ++i) {
        double error = actualValues[i] - quantileForecast[i];
        if (error < 0) {
            sum += (1 - quantile) * (-error);
        } else {
            sum += quantile * error;
        }
    }

    return sum / actualValues.size();
}

double IndicatorCalculator::mean(const QVector<double>& values)
{
    if (values.isEmpty()) return 0.0;
    double sum = 0.0;
    for (double value : values) {
        sum += value;
    }
    return sum / values.size();
}


QString IndicatorCalculator::constrainInterval(const QString& intervalStr, double minValid, double maxValid)
    {
        // 分割字符串获取上下限部分
        QStringList parts = intervalStr.split('-');
        if (parts.size() != 2) {
            return intervalStr; // 格式错误，返回原始字符串
        }

        // 转换为数值
        bool okLower, okUpper;
        double lower = parts[0].toDouble(&okLower);
        double upper = parts[1].toDouble(&okUpper);

        // 转换失败则返回原始值
        if (!okLower || !okUpper) {
            return intervalStr;
        }

        // 约束在有效范围内
        lower = qBound(minValid, lower, maxValid);
        upper = qBound(minValid, upper, maxValid);

        // 确保下限不大于上限
        if (lower > upper) {
            qSwap(lower, upper);
        }

        // 格式化返回（保留2位小数）
        return QString("%.2f-%.2f").arg(lower).arg(upper);
    }

QString IndicatorCalculator::calculateConfidenceInterval(
    const QVector<double>& measuredPowers,
    const QVector<double>& forecastPowers,
    const int & confidence)
{
    QString result;

    // 检查输入数据有效性
    if (measuredPowers.isEmpty() || forecastPowers.isEmpty() ||
        measuredPowers.size() != forecastPowers.size())
    {
        qDebug() << "输入功率数据为空或长度不匹配";
        return result;
    }



    // 计算预测误差 (实测值 - 预测值)
    m_errors.clear();
    for (int i = 0; i < measuredPowers.size(); ++i)
    {
        m_errors.append(measuredPowers[i] - forecastPowers[i]);
    }

    // 计算误差的均值和标准差
    double meanError = calculateMean(m_errors);
    double stdError = calculateStandardDeviation(m_errors, meanError);

    // 获取对应置信度的Z分数
    double zScore = getZScore(confidence);



  // 计算误差边际
   double marginOfError = zScore * stdError;

   // 计算整体功率范围
   double minPower = INFINITY;
   double maxPower = -INFINITY;

   for (double forecast : forecastPowers)
   {
       double lower = forecast + (meanError - marginOfError);
       double upper = forecast + (meanError + marginOfError);

       if (lower < minPower) minPower = lower;
       if (upper > maxPower) maxPower = upper;
   }

   // 格式化结果为"下限-上限"字符串，保留2位小数
   return QString("%.2f-%.2f").arg(minPower).arg(maxPower);


}

double IndicatorCalculator::calculateMean(const QVector<double>& data)
{
    if (data.isEmpty()) return 0.0;

    double sum = 0.0;
    foreach (double value, data) {
        sum += value;
    }

    return sum / data.size();
}

double IndicatorCalculator::calculateStandardDeviation(const QVector<double>& data, double mean)
{
    if (data.size() < 2) return 0.0;

    double mu = (mean >= 0) ? mean : calculateMean(data);
    double variance = 0.0;

    foreach (double value, data) {
        variance += pow(value - mu, 2);
    }

    // 样本标准差（n-1）
    variance /= (data.size() - 1);
    return sqrt(variance);
}

double IndicatorCalculator::getZScore(int confidence)
{
    switch (confidence) {
        case 80:  return 1.28;
        case 85:  return 1.44;
        case 90:  return 1.645;
        case 95:  return 1.96;
        default:  return -1;
    }
}


// ============================================================================
// 气象评估计算方法实现
// ============================================================================

/**
 * @brief 计算均方根误差 (RMSE)
 * @param actual 实际值向量
 * @param predicted 预测值向量
 * @return RMSE值
 */
double IndicatorCalculator::calculate_rmse(const QVector<double> &actual, const QVector<double> &predicted)
{
    if (actual.isEmpty() || predicted.isEmpty() || actual.size() != predicted.size()) {
        return 0.0;
    }

    double sum_squared_errors = 0.0;
    int count = actual.size();

    for (int i = 0; i < count; ++i) {
        double error = actual[i] - predicted[i];
        sum_squared_errors += error * error;
    }

    return sqrt(sum_squared_errors / count);
}

/**
 * @brief 计算方差
 * @param data 数据向量
 * @return 方差值
 */
double IndicatorCalculator::calculate_variance(const QVector<double> &data)
{
    if (data.isEmpty()) {
        return 0.0;
    }

    double mean_val = mean(data);
    double sum_squared_deviations = 0.0;
    int count = data.size();

    for (int i = 0; i < count; ++i) {
        double deviation = data[i] - mean_val;
        sum_squared_deviations += deviation * deviation;
    }

    return sum_squared_deviations / count;
}

/**
 * @brief 计算标准差（辅助方法）
 * @param data 数据向量
 * @return 标准差
 */
double IndicatorCalculator::calculate_standard_deviation(const QVector<double> &data)
{
    return sqrt(calculate_variance(data));
}

/**
 * @brief 对向量进行排序（辅助方法）
 * @param data 数据向量
 * @return 排序后的向量
 */
QVector<double> IndicatorCalculator::sort_vector(const QVector<double> &data)
{
    QVector<double> sorted_data = data;
    std::sort(sorted_data.begin(), sorted_data.end());
    return sorted_data;
}

/**
 * @brief 计算置信区间
 * @param data 数据向量
 * @param confidence_level 置信水平 (0.90 表示90%, 0.95 表示95%)
 * @return 置信区间半宽
 */
double IndicatorCalculator::calculate_confidence_interval(const QVector<double> &data, double confidence_level)
{
    if (data.isEmpty()) {
        return 0.0;
    }

    // 计算均值和标准差
    double mean_val = mean(data);
    double std_dev = calculate_standard_deviation(data);
    int sample_size = data.size();

    // 使用Z分数近似（对于大样本）
    // 对于90%置信水平，Z=1.645；对于95%置信水平，Z=1.96
    double z_score;
    if (qFuzzyCompare(confidence_level, 0.90)) {
        z_score = 1.645;
    } else if (qFuzzyCompare(confidence_level, 0.95)) {
        z_score = 1.96;
    } else {
        // 默认使用95%
        z_score = 1.96;
    }

    // 计算置信区间半宽
    double margin_of_error = z_score * (std_dev / sqrt(sample_size));

    return margin_of_error;
}
// 在indicatorcalculator.cpp中添加
double IndicatorCalculator::max(const QVector<double> &data)
{
    if (data.isEmpty()) {
        return 0.0;
    }

    double max_value = data[0];
    for (int i = 1; i < data.size(); ++i) {
        if (data[i] > max_value) {
            max_value = data[i];
        }
    }
    return max_value;
}





