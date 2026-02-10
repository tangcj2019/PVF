#ifndef POWERCALCULATOR_H 
#define POWERCALCULATOR_H 
 
#include <QObject>
 
class PowerCalculator : public QObject 
{
    Q_OBJECT 
 
public:
    explicit PowerCalculator(QObject *parent = nullptr);

    QString m_cal_power_DEFAULT_INI_m_count;
    QString m_cal_power_DEFAULT_Illuminationuse;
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
    QString m_cal_power_DEFAULT_ratedPower;          // 额定功率 (W)
    QString m_cal_power_DEFAULT_moduleCount;         // 组件数量
    QString m_cal_power_DEFAULT_inverterEfficiency;  // 逆变器效率 (0-1)

    double m_Illuminationuse;
    double m_count;
    double m_AGING_LOSS;
    double m_MISMATCH_LOSS;
    double m_DUST_LOSS;
    double m_LINE_LOSS;
    double m_STATION_LOSS;
    double m_f_n1;
    double m_f_n2;
    double m_f_n3;
    double m_f_A;
    double m_f_Ta;
    double m_f_Tw;
    double m_ratedPower;          // 额定功率 (W)
    double m_moduleCount;         // 组件数量
    double m_inverterEfficiency;  // 逆变器效率 (0-1)

    // 新增：气象影响因子
    double m_temperature_coe;
    double m_airpressure_coe;
    double m_humidity_coe;
    double m_winddirection_coe;
    double m_windspeed_coe;
    double m_rainfall_coe;
    double m_cloudcover_coe;
    double m_radiation_coe;

    // 新增：功率影响因子
    double m_p_coe;
    double m_weather_coe;

    // 0.设置基本参数
    void setdefaultParas();
    void setParas2double();

    // 新增：设置损失参数的方法
    void setAgingLoss(double loss);
    void setMismatchLoss(double loss);
    void setDustLoss(double loss);
    void setLineLoss(double loss);
    void setStationLoss(double loss);
    
    // 新增：设置逆变器参数
    void setInverterParameters(double n1, double n2, double n3, double A, double Ta, double Tw);
    
    // 新增：设置气象影响因子
    void setMeteorologicalFactors(double temp_coe, double airpressure_coe, double humidity_coe,
                                 double winddirection_coe, double windspeed_coe, double rainfall_coe,
                                 double cloudcover_coe, double radiation_coe);
    
    // 新增：设置功率影响因子
    void setPowerFactors(double p_coe, double weather_coe);
    
    // 新增：综合功率计算方法
    double calculatePower(double radiation, double temperature, double inverterTemperature,
                         double airPressure, double humidity, double windDirection,
                         double windSpeed, double rainfall, double inuseCapacity);

    //1.计算INT功率输出值
    double calculatePowerINT();
        
    //2.计算理论功率输出值 
    double calculateTheoreticalPower();
  
    // 3.环温修正功率 
    double calculateTemperatureAdjustedPower();
  
    // 4.最佳电流电压功率 
    double calculateOptimalIVPower(double Isc, double Voc, 
        double Ki, double Kv,
        double FF, double Tcell,
        double irradiance);
  
    // 5.综合功率计算（考虑所有修正因素）
    double calculateComprehensivePower();

};
 
#endif // POWERCALCULATOR_H