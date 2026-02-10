#include "pvpowercalculator.h"
#include <QDebug>
#include <cmath>

// 默认常量定义
const int DEFAULT_INI_m_count = 1;         // 组件个数
const double DEFAULT_INI_f_n1 = 0.17;      // 组件光电转换率 (单晶硅0.18-0.16 多晶硅0.13-0.14 非晶硅0.06-0.07)
const double DEFAULT_INI_f_n2 = 0.9;       // 最大功率点工作效率 (0.8-0.9)
const double DEFAULT_INI_f_n3 = 0.95;      // 逆变器效率 (0.8-0.95)
const double DEFAULT_INI_f_A = 120000;     // 组件面积 (单晶硅每平米170W)
const double DEFAULT_INI_f_Ta = 0.005;     // 温度系数
const double DEFAULT_INI_f_Tw = 21.0;      // 组件板温

// 默认修正系数 
const double DEFAULT_TEMP_COEFF = 0.005;  // 温度系数 (%/°C)
const double DEFAULT_AGING_LOSS = 0.01;     // 年老化损失率 
const double DEFAULT_MISMATCH_LOSS = 0.02;  // 失配损失 
const double DEFAULT_DUST_LOSS = 0.03;      // 尘埃遮挡损失 
const double DEFAULT_LINE_LOSS = 0.02;      // 线损 
const double DEFAULT_STATION_LOSS = 0.01;   // 站用电损 

PowerCalculator::PowerCalculator(QObject *parent)
: QObject(parent)
{
    setdefaultParas();
}

void PowerCalculator::setdefaultParas()
{
    m_cal_power_DEFAULT_ratedPower = QString::number(1.0);
    m_cal_power_DEFAULT_moduleCount = QString::number(1.0);
    m_cal_power_DEFAULT_inverterEfficiency = QString::number(0.96);
    m_cal_power_DEFAULT_INI_m_count = QString::number(DEFAULT_INI_m_count);
    m_cal_power_DEFAULT_AGING_LOSS = QString::number(DEFAULT_AGING_LOSS);
    m_cal_power_DEFAULT_MISMATCH_LOSS = QString::number(DEFAULT_MISMATCH_LOSS);
    m_cal_power_DEFAULT_DUST_LOSS = QString::number(DEFAULT_DUST_LOSS);
    m_cal_power_DEFAULT_LINE_LOSS = QString::number(DEFAULT_LINE_LOSS);
    m_cal_power_DEFAULT_STATION_LOSS = QString::number(DEFAULT_STATION_LOSS);
    m_cal_power_DEFAULT_INI_f_n1 = QString::number(DEFAULT_INI_f_n1);
    m_cal_power_DEFAULT_INI_f_n2 = QString::number(DEFAULT_INI_f_n2);
    m_cal_power_DEFAULT_INI_f_n3 = QString::number(DEFAULT_INI_f_n3);
    m_cal_power_DEFAULT_INI_f_A = QString::number(DEFAULT_INI_f_A);
    m_cal_power_DEFAULT_INI_f_Ta = QString::number(DEFAULT_INI_f_Ta);
    m_cal_power_DEFAULT_INI_f_Tw = QString::number(DEFAULT_INI_f_Tw);

    // 初始化影响因子
    m_temperature_coe = 1.0;
    m_airpressure_coe = 1.0;
    m_humidity_coe = 1.0;
    m_winddirection_coe = 1.0;
    m_windspeed_coe = 1.0;
    m_rainfall_coe = 1.0;
    m_cloudcover_coe = 1.0;
    m_radiation_coe = 1.0;
    m_p_coe = 1.0;
    m_weather_coe = 1.0;
}

void PowerCalculator::setParas2double()
{
    m_count = m_cal_power_DEFAULT_moduleCount.toDouble();
    m_AGING_LOSS = m_cal_power_DEFAULT_AGING_LOSS.toDouble();
    m_MISMATCH_LOSS = m_cal_power_DEFAULT_MISMATCH_LOSS.toDouble();
    m_DUST_LOSS = m_cal_power_DEFAULT_DUST_LOSS.toDouble();
    m_LINE_LOSS = m_cal_power_DEFAULT_LINE_LOSS.toDouble();
    m_STATION_LOSS = m_cal_power_DEFAULT_STATION_LOSS.toDouble();
    m_f_n1 = m_cal_power_DEFAULT_INI_f_n1.toDouble();
    m_f_n2 = m_cal_power_DEFAULT_INI_f_n2.toDouble();
    m_f_n3 = m_cal_power_DEFAULT_INI_f_n3.toDouble();
    m_f_A = m_cal_power_DEFAULT_INI_f_A.toDouble();
    m_f_Ta = m_cal_power_DEFAULT_INI_f_Ta.toDouble();
    m_f_Tw = m_cal_power_DEFAULT_INI_f_Tw.toDouble();
    m_ratedPower = m_cal_power_DEFAULT_ratedPower.toDouble();
    m_moduleCount = m_cal_power_DEFAULT_moduleCount.toDouble();
    m_inverterEfficiency = m_cal_power_DEFAULT_inverterEfficiency.toDouble();
}

// 新增：设置损失参数的方法实现
void PowerCalculator::setAgingLoss(double loss)
{
    m_AGING_LOSS = loss;
}

void PowerCalculator::setMismatchLoss(double loss)
{
    m_MISMATCH_LOSS = loss;
}

void PowerCalculator::setDustLoss(double loss)
{
    m_DUST_LOSS = loss;
}

void PowerCalculator::setLineLoss(double loss)
{
    m_LINE_LOSS = loss;
}

void PowerCalculator::setStationLoss(double loss)
{
    m_STATION_LOSS = loss;
}

void PowerCalculator::setInverterParameters(double n1, double n2, double n3, double A, double Ta, double Tw)
{
    m_f_n1 = n1;
    m_f_n2 = n2;
    m_f_n3 = n3;
    m_f_A = A;
    m_f_Ta = Ta;
    m_f_Tw = Tw;
}

void PowerCalculator::setMeteorologicalFactors(double temp_coe, double airpressure_coe, double humidity_coe,
                                              double winddirection_coe, double windspeed_coe, double rainfall_coe,
                                              double cloudcover_coe, double radiation_coe)
{
    m_temperature_coe = temp_coe;
    m_airpressure_coe = airpressure_coe;
    m_humidity_coe = humidity_coe;
    m_winddirection_coe = winddirection_coe;
    m_windspeed_coe = windspeed_coe;
    m_rainfall_coe = rainfall_coe;
    m_cloudcover_coe = cloudcover_coe;
    m_radiation_coe = radiation_coe;
}

void PowerCalculator::setPowerFactors(double p_coe, double weather_coe)
{
    m_p_coe = p_coe;
    m_weather_coe = weather_coe;
}

double PowerCalculator::calculatePower(double radiation, double temperature, double inverterTemperature,
                                     double airPressure, double humidity, double windDirection,
                                     double windSpeed, double rainfall, double inuseCapacity)
{
    // 设置辐照度
    m_Illuminationuse = radiation;
    
    // 设置组件温度（使用逆变器温度或环境温度）
    m_f_Tw = inverterTemperature;
    
    // 计算基础理论功率
    double basePower = calculateTheoreticalPower();
    
    // 应用气象影响因子
    double meteorFactor = m_temperature_coe * m_airpressure_coe * m_humidity_coe *
                         m_winddirection_coe * m_windspeed_coe * m_rainfall_coe *
                         m_cloudcover_coe * m_radiation_coe;
    
    // 应用功率影响因子
    double powerFactor = m_p_coe * m_weather_coe;
    
    // 计算最终功率
    double finalPower = basePower * meteorFactor * powerFactor;
    
    // 应用各种损失系数
    finalPower *= (1.0 - m_AGING_LOSS) *
                  (1.0 - m_MISMATCH_LOSS) *
                  (1.0 - m_DUST_LOSS) *
                  (1.0 - m_LINE_LOSS) *
                  (1.0 - m_STATION_LOSS);
    
    // 确保功率不为负
    return qMax(0.0, finalPower);
}

double PowerCalculator::calculatePowerINT()
{
    double d_power = 0;
    d_power = m_count * m_f_n1 * m_f_n2 * m_f_n3 * m_f_A * m_Illuminationuse * (1 - m_f_Ta * (m_f_Tw - 25));
    return d_power;
}

double PowerCalculator::calculateTheoreticalPower()
{   
    double d_power = 0;
    if(m_Illuminationuse != 0)
    {
        d_power = m_count * m_f_n1 * m_f_n2 * m_f_n3 * m_f_A * m_Illuminationuse * (1 - m_f_Ta * (m_f_Tw - 25));
    }
    else
    {
        d_power = m_count * m_f_n1 * m_f_n2 * m_f_n3 * m_f_A * m_Illuminationuse * (1 - m_f_Ta * (m_f_Tw - 25));
    }
    return d_power;
}

// 输入温度为环境温度
double PowerCalculator::calculateTemperatureAdjustedPower()
{
    double d_power = 0;
    // 标准测试条件温度25°C 
    const double STC_TEMP = 25.0;
    
    // 计算组件温度 (简化模型: 组件温度 = 环境温度 + 温度系数*光伏组件有效辐照度强度)
    double moduleT = m_f_Tw + m_f_Ta * m_Illuminationuse;
    d_power = m_count * m_f_n1 * m_f_n2 * m_f_n3 * m_f_A * moduleT;
    return d_power;
}

double PowerCalculator::calculateOptimalIVPower(double Isc, double Voc,
    double Ki, double Kv,
    double FF, double Tcell,
    double irradiance)
{
    // 基于最佳电流电压的功率 = 最佳电流 × 最佳电压 × 组件数量 × 逆变器效率 
    // 公式2：电流计算（考虑温度效应和光照强度）
    double I = (Isc - Ki * (Tcell - 25)) * (irradiance / 1000.0);
 
    // 公式3：电压计算（考虑温度效应）
    double V = Voc - Kv * Tcell;
 
    // 公式4：功率计算 
    double P = FF * V * I;
    return P;
}

// 5.综合功率计算（考虑所有修正因素）
double PowerCalculator::calculateComprehensivePower() 
{
    // 1. 计算理论功率 
    double theoreticalPower = calculateTheoreticalPower();
    
    // 2. 温度修正 
    double tempAdjustedPower = calculateTemperatureAdjustedPower();
    
    double Isc = 1.0;
    double Voc = 1.0;
    double Ki = 1.0;
    double Kv = 1.0;
    double FF = 1.0;
    double Tcell = 1.0;
    double irradiance = 1000.0;
    
    // 3. 最佳IV功率 
    double optimalIVPower = calculateOptimalIVPower(Isc, Voc, Ki, Kv, FF, Tcell, irradiance);
    
    // 取三者最小值作为基础功率（实际功率不会超过这三个值的最小值）
    double basePower = qMin(qMin(theoreticalPower, tempAdjustedPower), optimalIVPower);
    
    // 4. 应用各种损失系数 
    double finalPower = basePower * 
                       (1.0 - m_AGING_LOSS) *
                       (1.0 - m_MISMATCH_LOSS) *
                       (1.0 - m_DUST_LOSS) *
                       (1.0 - m_LINE_LOSS) *
                       (1.0 - m_STATION_LOSS);
    
    return finalPower;
}