# 数据库与Entity类差异报告

## 统计摘要

- 数据库表数量: 126
- Entity类数量: 27
- 共同表数量: 25
- 完全匹配: 0
- Entity类缺少的表: 101
- Entity类缺少的字段: 24
- 数据库缺少的表: 2
- 数据库缺少的字段: 11

## ⚠️ Entity类缺少的表（需要创建Entity类）

数据库中有以下 101 张表，但没有对应的Entity类：

### PVF_CurrentTimePower (3 字段)

**字段列表：**
```
Id, CurrentTime, PowerValue
```

**操作：** 创建对应的Entity类

### PVF_CurrentTimeWeather (13 字段)

**字段列表：**
```
Id, CurrentTime, InverterTem, WindDirection, IlluminationIntensity, BackTem, WindSpeed, Temperature, Humidity, AirPressure, RainFall, Scatter, NormalRight
```

**操作：** 创建对应的Entity类

### PVF_ForecastData (69 字段)

**字段列表：**
```
Id, ForeCastTime, DataTime, Temperature, InverterTem, AirPressure, Humidity, WindDirection, WindSpeed, RainFall, CloundCover, IlluminationIntensity, IllumCoefficient1, WeatherFactor1, ModelFactor1, InUseCapacity, Scatter, NormalRight, G, G1, hs, KTM, mx, N, LG, LB, LD, p, RD, RR, RH, w, dr, Enthalpy, snow, rho, Sd, Ta, Taminmax, Tadmindmax, Td, Tp, Ts, tl, Bc, Bh, Bk, Bn, Dc, Dh, Dhhor, Dhmin, DK, Gh, Ghhor, Ghmax, Gk, Gn, Gref, Gex, Lin, Lup, Lv, PAR, R, UVA, UVB, UVE, UVIndex
```

**操作：** 创建对应的Entity类

### PVF_ForecastPower (5 字段)

**字段列表：**
```
Id, ForecastTime, DataTime, ValueName, PowerValue
```

**操作：** 创建对应的Entity类

### PVF_ForecastShortPower (5 字段)

**字段列表：**
```
Id, ForecastTime, DataTime, ValueName, PowerValue
```

**操作：** 创建对应的Entity类

### PVF_ForecastShortPower_copy1 (5 字段)

**字段列表：**
```
Id, ForecastTime, DataTime, ValueName, PowerValue
```

**操作：** 创建对应的Entity类

### attr_input_forecast_power (8 字段)

**字段列表：**
```
id, forecast_time, data_time, valuename, powervalue, powervalue_lowerlimit, powervalue_upperlimit, station_id
```

**操作：** 创建对应的Entity类

### attr_input_forecast_weather (20 字段)

**字段列表：**
```
id, forecast_time, data_time, temperature, inverter_tem, airpressure, humidity, winddirection, windspeed, rainfall, cloudcover, radiation, radiation_coe1, weather_coe1, model_coe1, inuse_capacity, scatter, normalright, radiation_fz, station_id
```

**操作：** 创建对应的Entity类

### attr_input_measure_power (6 字段)

**字段列表：**
```
id, curtime, total_p, station_id, total_e, total_kjrl
```

**操作：** 创建对应的Entity类

### attr_input_measure_weather (2 字段)

**字段列表：**
```
id, curtime
```

**操作：** 创建对应的Entity类

### attr_trace1_weather (2 字段)

**字段列表：**
```
id, curtime
```

**操作：** 创建对应的Entity类

### attr_trace2_power (2 字段)

**字段列表：**
```
id, curtime
```

**操作：** 创建对应的Entity类

### attr_trace3_final (2 字段)

**字段列表：**
```
id, curtime
```

**操作：** 创建对应的Entity类

### cal_paras (42 字段)

**字段列表：**
```
run_id, template_id, cal_ill_m_φ, cal_ill_m_pvmoduleβ, cal_ill_m_pvmoduleγ, cal_ill_m_h, cal_ill_m_γ, cal_ill_m_θz, cal_ill_m_Θ, cal_ill_m_δ, cal_ill_m_ω, cal_ill_m_dayyear, cal_ill_m_ai, cal_ill_m_bif, cal_ill_m_Hi, cal_ill_m_a, cal_ill_m_b, cal_ill_m_c, cal_ill_m_fn_1, cal_ill_m_fn_2, cal_ill_m_fn_3, cal_ill_type, cal_power_DEFAULT_INI_m_count, cal_power_DEFAULT_AGING_LOSS, cal_power_DEFAULT_MISMATCH_LOSS, cal_power_DEFAULT_DUST_LOSS, cal_power_DEFAULT_LINE_LOSS, cal_power_DEFAULT_STATION_LOSS, cal_power_DEFAULT_INI_f_n1, cal_power_DEFAULT_INI_f_n2, cal_power_DEFAULT_INI_f_n3, cal_power_DEFAULT_INI_f_A, cal_power_DEFAULT_INI_f_Ta, cal_power_DEFAULT_INI_f_Tw, used_at, id, curtime, cal_ill_m_longitude, cal_power_DEFAULT_ratedPower, cal_power_DEFAULT_moduleCount, cal_power_DEFAULT_inverterEfficiency, station_id
```

**操作：** 创建对应的Entity类

### config_fmeteorandpower (5 字段)

**字段列表：**
```
id, station_id, curtime, config_data, created_at
```

**操作：** 创建对应的Entity类

### config_fmeteorandpower_old (153 字段)

**字段列表：**
```
Id, station_id, m_enableTestLogging, m_enableTimeSimulation, m_simulatedTime, m_freq, m_stationid, m_cal_paras, m_forecast_weathers, m_forecast_powers, m_forecast_ultrashortpowers, m_theory_weathers, m_theory_powers, m_fit2_powers, m_fit3_k3s, m_cal_ill_longitude, m_cal_ill_phi, m_cal_ill_pvmodule_beta, m_cal_ill_pvmodule_gamma, m_cal_ill_h, m_cal_ill_gamma, m_cal_ill_thetaz, m_cal_ill_theta, m_cal_ill_delta, m_cal_ill_omega, m_cal_ill_dayyear, m_cal_ill_ai, m_cal_ill_bif, m_cal_ill_Hi, m_cal_ill_a, m_cal_ill_b, m_cal_ill_c, m_cal_ill_fn_1, m_cal_ill_fn_2, m_cal_ill_fn_3, m_cal_ill_type, m_cal_power_count, m_cal_power_aging_loss, m_cal_power_mismatch_loss, m_cal_power_dust_loss, m_cal_power_line_loss, m_cal_power_station_loss, m_cal_power_fn1, m_cal_power_fn2, m_cal_power_fn3, m_cal_power_fA, m_cal_power_fTa, m_cal_power_fTw, m_geographic_longitude, m_coefficient_a, m_irradiance_utilization, m_rated_power, m_component_count, m_inverter_efficiency, m_airpressure_coef, m_humidity_coef, m_radiation_coef, m_radiation_fz_coef, m_scatter_coef, m_temperature_coef, m_winddirection_coef, m_windspeed_coef, m_rainfall_coef, m_cloud_coef, m_power_coef, m_meteorological_coef, m_rmse_capacitybased, m_rmse_powerbased, m_mae, m_accuracy_capacitybased, m_accuracy_powerbased, m_coe_p, m_coe_weather, m_d_maxError_rmse_capacitybased, m_d_maxError_rmse_powerbased, m_d_maxError_mae, m_d_maxError_accuracy_capacitybased, m_d_maxError_accuracy_powerbased, m_checkcolumnsTime, m_scanHour1, m_scanMinute1, m_scanHour2, m_scanMinute2, m_filePrefix, m_fileSuffix1, m_fileSuffix2, m_downloadDir, evaluate_powers_days, evaluate_powers_months, evaluate_powers_years, d_maxError_rmse_capacitybased, d_maxError_rmse_powerbased, d_maxError_mae, d_maxError_accuracy_capacitybased, d_maxError_accuracy_powerbased, m_meteor_download_enabled, m_meteor_download_time, m_meteor_download_timeout, m_power_forecast_enabled, m_power_forecast_time, m_power_forecast_timeout, m_ultrashort_enabled, m_ultrashort_interval, m_ultrashort_timeout, m_ultrashort_time_offset, m_daily_eval_enabled, m_daily_eval_time, m_daily_eval_timeout, m_monthly_eval_enabled, m_monthly_eval_day, m_monthly_eval_time, m_monthly_eval_timeout, m_yearly_eval_enabled, m_yearly_eval_date, m_yearly_eval_time, m_yearly_eval_timeout, m_meteor_eval_enabled, m_meteor_eval_interval, m_meteor_eval_timeout, m_meteor_eval_time_offset, m_file_yesterday_capacity_enabled, m_file_yesterday_capacity_hour, m_file_yesterday_capacity_minutes, m_file_weather_24h_enabled, m_file_weather_24h_hour, m_file_weather_24h_minutes, m_file_weather_72h_enabled, m_file_weather_72h_hour, m_file_weather_72h_minutes, m_file_realtime_enabled, m_file_realtime_minute_offsets, m_file_short_mid_830_enabled, m_file_short_mid_830_hour, m_file_short_mid_830_minutes, m_file_short_mid_1230_enabled, m_file_short_mid_1230_hour, m_file_short_mid_1230_minutes, m_file_ultrashort_enabled, m_file_ultrashort_minute_offsets, m_file_ultrashort_time_offset, m_data_upload_folder, m_power_station_name, m_province_name, m_max_send_length, m_folder_cdq, m_folder_mdq, m_folder_dq, m_folder_zr, m_folder_24nwp, m_folder_qx, m_folder_dj, m_folder_72nwp, curtime
```

**操作：** 创建对应的Entity类

### config_ftpdownloadfiles (5 字段)

**字段列表：**
```
id, station_id, curtime, config_data, created_at
```

**操作：** 创建对应的Entity类

### config_ftpdownloadfiles_old (19 字段)

**字段列表：**
```
Id, station_id, m_ftpserver, m_ftpport, m_ftpuser, m_ftppassword, m_filePrefix, m_fileSuffix, m_downloadDir, m_scanHour, m_scanMinute, m_enableTestLogging, m_enableTimeSimulation, m_simulatedTime, m_testNetworkFailure, m_testAuthFailure, m_testFileNotFound, m_testSuccessScenario, curtime
```

**操作：** 创建对应的Entity类

### config_http2sqltable_old (15 字段)

**字段列表：**
```
Id, station_id, m_freq, m_storeq, m_enableTestLogging, m_url_nbqzts, m_url_weathers, m_url_powers, m_url_kjrls, m_station_ids, m_measure_nbqzts, m_measure_weathers, m_measure_powers, m_measure_kjrls, curtime
```

**操作：** 创建对应的Entity类

### config_https2sqltable (5 字段)

**字段列表：**
```
id, station_id, curtime, config_data, created_at
```

**操作：** 创建对应的Entity类

### data_anomaly_log (19 字段)

**字段列表：**
```
id, anomaly_id, station_id, data_table, data_id, curtime, anomaly_type, anomaly_severity, anomaly_value, expected_range, detection_rules, context_info, confidence, repair_status, repair_method, repair_time, repair_confidence, create_time, update_time
```

**操作：** 创建对应的Entity类

### data_processing_log (15 字段)

**字段列表：**
```
id, log_id, data_uuid, station_id, data_table, data_id, processing_module, operation_type, operation_params, input_data, output_data, input_quality, output_quality, quality_change, create_time
```

**操作：** 创建对应的Entity类

### data_quality_assessment (24 字段)

**字段列表：**
```
id, assessment_id, station_id, data_table, time_window_start, time_window_end, granularity, completeness_score, accuracy_score, consistency_score, timeliness_score, credibility_score, overall_score, quality_level, anomaly_count, missing_count, out_of_range_count, spike_count, drift_count, frozen_count, repair_success_rate, repair_improvement, create_time, remark
```

**操作：** 创建对应的Entity类

### eval_evaluate_power_yearly (25 字段)

**字段列表：**
```
id, curtime, start_datetime, end_datetime, season, completeness_rate, rmse_capacitybased, rmse_powerbased, mae, correlation_coefficient, accuracy_capacitybased, accuracy_powerbased, qualification_rate, noonpeak_accuracy, percentile95deviation_rate, annualenergy_accuracy, reliability, average_bandwidth, quantile_loss, station_id, system_id, p_90cl, p_95cl, p_80cl, p_85cl
```

**操作：** 创建对应的Entity类

### eval_measure_weather (16 字段)

**字段列表：**
```
Id, curtime, InverterTem, winddirection, radiation, BackTem, windspeed, Temperature, humidity, airpressure, RainFall, scatter, radiation_fz, station_id, data_source, source_date
```

**操作：** 创建对应的Entity类

### eval_sysA_evaluate_power_autumn_0902_1125 (24 字段)

**字段列表：**
```
id, curtime, start_datetime, end_datetime, completeness_rate, rmse_capacitybased, rmse_powerbased, mae, correlation_coefficient, accuracy_capacitybased, accuracy_powerbased, qualification_rate, noonpeak_accuracy, percentile95deviation_rate, annualenergy_accuracy, reliability, average_bandwidth, quantile_loss, station_id, system_id, p_90cl, p_95cl, p_80cl, p_85cl
```

**操作：** 创建对应的Entity类

### eval_sysA_evaluate_power_spring_0211_0531 (24 字段)

**字段列表：**
```
id, curtime, start_datetime, end_datetime, completeness_rate, rmse_capacitybased, rmse_powerbased, mae, correlation_coefficient, accuracy_capacitybased, accuracy_powerbased, qualification_rate, noonpeak_accuracy, percentile95deviation_rate, annualenergy_accuracy, reliability, average_bandwidth, quantile_loss, station_id, system_id, p_90cl, p_95cl, p_80cl, p_85cl
```

**操作：** 创建对应的Entity类

### eval_sysA_evaluate_power_summer_0601_0901 (24 字段)

**字段列表：**
```
id, curtime, start_datetime, end_datetime, completeness_rate, rmse_capacitybased, rmse_powerbased, mae, correlation_coefficient, accuracy_capacitybased, accuracy_powerbased, qualification_rate, noonpeak_accuracy, percentile95deviation_rate, annualenergy_accuracy, reliability, average_bandwidth, quantile_loss, station_id, system_id, p_90cl, p_95cl, p_80cl, p_85cl
```

**操作：** 创建对应的Entity类

### eval_sysA_evaluate_power_winter_1126_0210 (24 字段)

**字段列表：**
```
id, curtime, start_datetime, end_datetime, completeness_rate, rmse_capacitybased, rmse_powerbased, mae, correlation_coefficient, accuracy_capacitybased, accuracy_powerbased, qualification_rate, noonpeak_accuracy, percentile95deviation_rate, annualenergy_accuracy, reliability, average_bandwidth, quantile_loss, station_id, system_id, p_90cl, p_95cl, p_80cl, p_85cl
```

**操作：** 创建对应的Entity类

### eval_sysA_evaluate_power_yearly (25 字段)

**字段列表：**
```
id, curtime, start_datetime, end_datetime, season, completeness_rate, rmse_capacitybased, rmse_powerbased, mae, correlation_coefficient, accuracy_capacitybased, accuracy_powerbased, qualification_rate, noonpeak_accuracy, percentile95deviation_rate, annualenergy_accuracy, reliability, average_bandwidth, quantile_loss, station_id, system_id, p_90cl, p_95cl, p_80cl, p_85cl
```

**操作：** 创建对应的Entity类

### eval_sysB_evaluate_power_autumn_0902_1125 (24 字段)

**字段列表：**
```
id, curtime, start_datetime, end_datetime, completeness_rate, rmse_capacitybased, rmse_powerbased, mae, correlation_coefficient, accuracy_capacitybased, accuracy_powerbased, qualification_rate, noonpeak_accuracy, percentile95deviation_rate, annualenergy_accuracy, reliability, average_bandwidth, quantile_loss, station_id, system_id, p_90cl, p_95cl, p_80cl, p_85cl
```

**操作：** 创建对应的Entity类

### eval_sysB_evaluate_power_spring_0211_0531 (24 字段)

**字段列表：**
```
id, curtime, start_datetime, end_datetime, completeness_rate, rmse_capacitybased, rmse_powerbased, mae, correlation_coefficient, accuracy_capacitybased, accuracy_powerbased, qualification_rate, noonpeak_accuracy, percentile95deviation_rate, annualenergy_accuracy, reliability, average_bandwidth, quantile_loss, station_id, system_id, p_90cl, p_95cl, p_80cl, p_85cl
```

**操作：** 创建对应的Entity类

### eval_sysB_evaluate_power_summer_0601_0901 (24 字段)

**字段列表：**
```
id, curtime, start_datetime, end_datetime, completeness_rate, rmse_capacitybased, rmse_powerbased, mae, correlation_coefficient, accuracy_capacitybased, accuracy_powerbased, qualification_rate, noonpeak_accuracy, percentile95deviation_rate, annualenergy_accuracy, reliability, average_bandwidth, quantile_loss, station_id, system_id, p_90cl, p_95cl, p_80cl, p_85cl
```

**操作：** 创建对应的Entity类

### eval_sysB_evaluate_power_winter_1126_0210 (24 字段)

**字段列表：**
```
id, curtime, start_datetime, end_datetime, completeness_rate, rmse_capacitybased, rmse_powerbased, mae, correlation_coefficient, accuracy_capacitybased, accuracy_powerbased, qualification_rate, noonpeak_accuracy, percentile95deviation_rate, annualenergy_accuracy, reliability, average_bandwidth, quantile_loss, station_id, system_id, p_90cl, p_95cl, p_80cl, p_85cl
```

**操作：** 创建对应的Entity类

### eval_sysB_evaluate_power_yearly (25 字段)

**字段列表：**
```
id, curtime, start_datetime, end_datetime, season, completeness_rate, rmse_capacitybased, rmse_powerbased, mae, correlation_coefficient, accuracy_capacitybased, accuracy_powerbased, qualification_rate, noonpeak_accuracy, percentile95deviation_rate, annualenergy_accuracy, reliability, average_bandwidth, quantile_loss, station_id, system_id, p_90cl, p_95cl, p_80cl, p_85cl
```

**操作：** 创建对应的Entity类

### evaluate_power_day (23 字段)

**字段列表：**
```
id, curtime, start_datetime, completeness_rate, rmse_capacitybased, rmse_powerbased, mae, correlation_coefficient, accuracy_capacitybased, accuracy_powerbased, qualification_rate, noonpeak_accuracy, percentile95deviation_rate, annualenergy_accuracy, reliability, average_bandwidth, quantile_loss, station_id, end_datetime, p_90cl, p_95cl, p_80cl, p_85cl
```

**操作：** 创建对应的Entity类

### evaluate_power_day_old (18 字段)

**字段列表：**
```
id, curtime, data_time, completeness_rate, rmse_capacitybased, rmse_powerbased, mae, correlation_coefficient, accuracy_capacitybased, accuracy_powerbased, qualification_rate, noonpeak_accuracy, percentile95deviation_rate, annualenergy_accuracy, reliability, average_bandwidth, quantile_loss, station_id
```

**操作：** 创建对应的Entity类

### evaluate_power_month (18 字段)

**字段列表：**
```
id, curtime, data_time, completeness_rate, rmse_capacitybased, rmse_powerbased, mae, correlation_coefficient, accuracy_capacitybased, accuracy_powerbased, qualification_rate, noonpeak_accuracy, percentile95deviation_rate, annualenergy_accuracy, reliability, average_bandwidth, quantile_loss, station_id
```

**操作：** 创建对应的Entity类

### evaluate_power_year (18 字段)

**字段列表：**
```
id, curtime, data_time, completeness_rate, rmse_capacitybased, rmse_powerbased, mae, correlation_coefficient, accuracy_capacitybased, accuracy_powerbased, qualification_rate, noonpeak_accuracy, percentile95deviation_rate, annualenergy_accuracy, reliability, average_bandwidth, quantile_loss, station_id
```

**操作：** 创建对应的Entity类

### evaluate_ultrashortpower (17 字段)

**字段列表：**
```
id, curtime, data_time, completeness_rate, rmse_capacitybased, rmse_powerbased, mae, correlation_coefficient, accuracy_capacitybased, accuracy_powerbased, qualification_rate, noonpeak_accuracy, percentile95_deviationrate, annual_energy_accuracy, reliability, average_bandwidth, quantile_loss
```

**操作：** 创建对应的Entity类

### evaluate_ultrashortpower_day (18 字段)

**字段列表：**
```
id, curtime, data_time, completeness_rate, rmse_capacitybased, rmse_powerbased, mae, correlation_coefficient, accuracy_capacitybased, accuracy_powerbased, qualification_rate, noonpeak_accuracy, percentile95deviation_rate, annualenergy_accuracy, reliability, average_bandwidth, quantile_loss, station_id
```

**操作：** 创建对应的Entity类

### evaluate_ultrashortpower_month (18 字段)

**字段列表：**
```
id, curtime, data_time, completeness_rate, rmse_capacitybased, rmse_powerbased, mae, correlation_coefficient, accuracy_capacitybased, accuracy_powerbased, qualification_rate, noonpeak_accuracy, percentile95deviation_rate, annualenergy_accuracy, reliability, average_bandwidth, quantile_loss, station_id
```

**操作：** 创建对应的Entity类

### evaluate_ultrashortpower_year (18 字段)

**字段列表：**
```
id, curtime, data_time, completeness_rate, rmse_capacitybased, rmse_powerbased, mae, correlation_coefficient, accuracy_capacitybased, accuracy_powerbased, qualification_rate, noonpeak_accuracy, percentile95deviation_rate, annualenergy_accuracy, reliability, average_bandwidth, quantile_loss, station_id
```

**操作：** 创建对应的Entity类

### evaluate_weather (54 字段)

**字段列表：**
```
id, station_id, forecast_time, data_time, evaluation_time, measured_temperature, measured_humidity, measured_radiation, measured_radiation_fz, measured_scatter, measured_windspeed, measured_winddirection, measured_airpressure, min_error_temperature, min_error_humidity, min_error_radiation, min_error_radiation_fz, min_error_scatter, min_error_windspeed, min_error_winddirection, min_error_airpressure, best_index_temperature, best_index_humidity, best_index_radiation, best_index_radiation_fz, best_index_scatter, best_index_windspeed, best_index_winddirection, best_index_airpressure, confidence95_lower_temperature, confidence95_upper_temperature, confidence95_lower_humidity, confidence95_upper_humidity, confidence95_lower_radiation, confidence95_upper_radiation, confidence95_lower_radiation_fz, confidence95_upper_radiation_fz, confidence95_lower_scatter, confidence95_upper_scatter, confidence95_lower_windspeed, confidence95_upper_windspeed, confidence95_lower_winddirection, confidence95_upper_winddirection, confidence95_lower_airpressure, confidence95_upper_airpressure, in_confidence95_temperature, in_confidence95_humidity, in_confidence95_radiation, in_confidence95_radiation_fz, in_confidence95_scatter, in_confidence95_windspeed, in_confidence95_winddirection, in_confidence95_airpressure, curtime
```

**操作：** 创建对应的Entity类

### event_instances (11 字段)

**字段列表：**
```
instance_id, run_id, type_id, event_name, trigger_time, duration, priority, parameters, impact_model_params, status, created_at
```

**操作：** 创建对应的Entity类

### event_logs (10 字段)

**字段列表：**
```
log_id, instance_id, log_time, actual_trigger_time, pre_event_power, post_event_power, power_impact, energy_loss, impact_metrics, error_message
```

**操作：** 创建对应的Entity类

### event_parameters (13 字段)

**字段列表：**
```
param_id, type_id, param_name, param_label, param_type, unit, min_value, max_value, default_value, options, is_required, display_order, validation_rule
```

**操作：** 创建对应的Entity类

### event_types (9 字段)

**字段列表：**
```
type_id, parent_id, type_name, category, impact_model, description, version, is_active, created_at
```

**操作：** 创建对应的Entity类

### fit1_weather (59 字段)

**字段列表：**
```
id, curtime, airpressure, airpressure_90cl, airpressure_95cl, airpressure_current_rmse, airpressure_mean, airpressure_theory_rmse, airpressure_var, humidity, humidity_90cl, humidity_95cl, humidity_current_rmse, humidity_mean, humidity_theory_rmse, humidity_var, radiation, radiation_90cl, radiation_95cl, radiation_current_rmse, radiation_fz, radiation_fz_90cl, radiation_fz_95cl, radiation_fz_current_rmse, radiation_fz_mean, radiation_fz_theory_rmse, radiation_fz_var, radiation_mean, radiation_theory_rmse, radiation_var, scatter, scatter_90cl, scatter_95cl, scatter_current_rmse, scatter_mean, scatter_theory_rmse, scatter_var, station_id, temperature, temperature_90cl, temperature_95cl, temperature_current_rmse, temperature_mean, temperature_theory_rmse, temperature_var, winddirection, winddirection_90cl, winddirection_95cl, winddirection_current_rmse, winddirection_mean, winddirection_theory_rmse, winddirection_var, windspeed, windspeed_90cl, windspeed_95cl, windspeed_current_rmse, windspeed_mean, windspeed_theory_rmse, windspeed_var
```

**操作：** 创建对应的Entity类

### fit2_power (16 字段)

**字段列表：**
```
id, curtime, station_id, data_time, airpressure_coef, humidity_coef, radiation_coef, radiation_fz_coef, scatter_coef, temperature_coef, winddirection_coef, windspeed_coef, rainfall_coef, cloud_coef, power_coef, meteorological_coef
```

**操作：** 创建对应的Entity类

### fit3_k3 (15 字段)

**字段列表：**
```
id, curtime, rmse_capacitybased, rmse_powerbased, mae, accuracy_capacitybased, accuracy_powerbased, station_id, coe_p, coe_weather, d_maxError_rmse_capacitybased, d_maxError_rmse_powerbased, d_maxError_mae, d_maxError_accuracy_capacitybased, d_maxError_accuracy_powerbased
```

**操作：** 创建对应的Entity类

### forecast_power (8 字段)

**字段列表：**
```
id, forecast_time, data_time, valuename, powervalue, powervalue_lowerlimit, powervalue_upperlimit, station_id
```

**操作：** 创建对应的Entity类

### forecast_ultrashortpower (8 字段)

**字段列表：**
```
id, forecast_time, data_time, valuename, powervalue, powervalue_lowerlimit, powervalue_upperlimit, station_id
```

**操作：** 创建对应的Entity类

### forecast_weather (20 字段)

**字段列表：**
```
id, forecast_time, data_time, temperature, inverter_tem, airpressure, humidity, winddirection, windspeed, rainfall, cloudcover, radiation, radiation_coe1, weather_coe1, model_coe1, inuse_capacity, scatter, normalright, radiation_fz, station_id
```

**操作：** 创建对应的Entity类

### front_cal_paras_detail (9 字段)

**字段列表：**
```
id, name, code, type, group_field, value, remark, del, site_id
```

**操作：** 创建对应的Entity类

### front_evaluate_power_day (23 字段)

**字段列表：**
```
id, curtime, start_datetime, end_datetime, completeness_rate, rmse_capacitybased, rmse_powerbased, mae, correlation_coefficient, accuracy_capacitybased, accuracy_powerbased, qualification_rate, noonpeak_accuracy, percentile95deviation_rate, annualenergy_accuracy, reliability, average_bandwidth, quantile_loss, station_id, p_90cl, p_95cl, p_80cl, p_85cl
```

**操作：** 创建对应的Entity类

### front_evaluate_power_empty (23 字段)

**字段列表：**
```
id, curtime, start_datetime, completeness_rate, rmse_capacitybased, rmse_powerbased, mae, correlation_coefficient, accuracy_capacitybased, accuracy_powerbased, qualification_rate, noonpeak_accuracy, percentile95deviation_rate, annualenergy_accuracy, reliability, average_bandwidth, quantile_loss, station_id, end_datetime, p_90cl, p_95cl, p_80cl, p_85cl
```

**操作：** 创建对应的Entity类

### front_evaluate_power_yearly (25 字段)

**字段列表：**
```
id, curtime, start_datetime, end_datetime, season, completeness_rate, rmse_capacitybased, rmse_powerbased, mae, correlation_coefficient, accuracy_capacitybased, accuracy_powerbased, qualification_rate, noonpeak_accuracy, percentile95deviation_rate, annualenergy_accuracy, reliability, average_bandwidth, quantile_loss, station_id, system_id, p_90cl, p_95cl, p_80cl, p_85cl
```

**操作：** 创建对应的Entity类

### front_evaluate_ultrashortpower (17 字段)

**字段列表：**
```
id, curtime, data_time, completeness_rate, rmse_capacitybased, rmse_powerbased, mae, correlation_coefficient, accuracy_capacitybased, accuracy_powerbased, qualification_rate, noonpeak_accuracy, percentile95_deviationrate, annual_energy_accuracy, reliability, average_bandwidth, quantile_loss
```

**操作：** 创建对应的Entity类

### front_evaluate_weather (54 字段)

**字段列表：**
```
id, station_id, forecast_time, data_time, evaluation_time, measured_temperature, measured_humidity, measured_radiation, measured_radiation_fz, measured_scatter, measured_windspeed, measured_winddirection, measured_airpressure, min_error_temperature, min_error_humidity, min_error_radiation, min_error_radiation_fz, min_error_scatter, min_error_windspeed, min_error_winddirection, min_error_airpressure, best_index_temperature, best_index_humidity, best_index_radiation, best_index_radiation_fz, best_index_scatter, best_index_windspeed, best_index_winddirection, best_index_airpressure, confidence95_lower_temperature, confidence95_upper_temperature, confidence95_lower_humidity, confidence95_upper_humidity, confidence95_lower_radiation, confidence95_upper_radiation, confidence95_lower_radiation_fz, confidence95_upper_radiation_fz, confidence95_lower_scatter, confidence95_upper_scatter, confidence95_lower_windspeed, confidence95_upper_windspeed, confidence95_lower_winddirection, confidence95_upper_winddirection, confidence95_lower_airpressure, confidence95_upper_airpressure, in_confidence95_temperature, in_confidence95_humidity, in_confidence95_radiation, in_confidence95_radiation_fz, in_confidence95_scatter, in_confidence95_windspeed, in_confidence95_winddirection, in_confidence95_airpressure, curtime
```

**操作：** 创建对应的Entity类

### front_fit2_power (16 字段)

**字段列表：**
```
id, curtime, station_id, data_time, airpressure_coef, humidity_coef, radiation_coef, radiation_fz_coef, scatter_coef, temperature_coef, winddirection_coef, windspeed_coef, rainfall_coef, cloud_coef, power_coef, meteorological_coef
```

**操作：** 创建对应的Entity类

### front_fit3_k3 (15 字段)

**字段列表：**
```
id, curtime, rmse_capacitybased, rmse_powerbased, mae, accuracy_capacitybased, accuracy_powerbased, station_id, coe_p, coe_weather, d_maxError_rmse_capacitybased, d_maxError_rmse_powerbased, d_maxError_mae, d_maxError_accuracy_capacitybased, d_maxError_accuracy_powerbased
```

**操作：** 创建对应的Entity类

### front_forecast_power (10 字段)

**字段列表：**
```
id, forecast_time, data_time, valuename, powervalue, powervalue_lowerlimit, powervalue_upperlimit, station_id, data_modification_record, data_qualified
```

**操作：** 创建对应的Entity类

### front_forecast_power_his (8 字段)

**字段列表：**
```
id, forecast_time, data_time, valuename, powervalue, powervalue_lowerlimit, powervalue_upperlimit, station_id
```

**操作：** 创建对应的Entity类

### front_forecast_setting (8 字段)

**字段列表：**
```
id, curtime, starttime_shortpower, starttime_power, starttime_midpower, station_id, datasource, time
```

**操作：** 创建对应的Entity类

### front_forecast_weather_bzh (20 字段)

**字段列表：**
```
id, forecast_time, data_time, temperature, inverter_tem, airpressure, humidity, winddirection, windspeed, rainfall, cloudcover, radiation, radiation_coe1, weather_coe1, model_coe1, inuse_capacity, scatter, normalright, radiation_fz, station_id
```

**操作：** 创建对应的Entity类

### front_measure_power_bzh (12 字段)

**字段列表：**
```
id, curtime, total_p, station_id, total_e, total_kjrl, NBQ1_test_total_e, NBQ1_test_total_kjrl, NBQ1_test_total_p, NBQ2_test_total_e, NBQ2_test_total_kjrl, NBQ2_test_total_p
```

**操作：** 创建对应的Entity类

### front_measure_weather_bzh (12 字段)

**字段列表：**
```
id, curtime, airpressure, humidity, radiation, radiation_fz, scatter, temperature, winddirection, windspeed, station_id, cloudcover
```

**操作：** 创建对应的Entity类

### front_theory_power (8 字段)

**字段列表：**
```
id, forecast_time, data_time, valuename, powervalue, powervalue_lowerlimit, powervalue_upperlimit, station_id
```

**操作：** 创建对应的Entity类

### front_theory_power_empty (8 字段)

**字段列表：**
```
id, forecast_time, data_time, valuename, powervalue, powervalue_lowerlimit, powervalue_upperlimit, station_id
```

**操作：** 创建对应的Entity类

### front_theory_weather (18 字段)

**字段列表：**
```
id, forecast_time, data_time, temperature, airpressure, humidity, winddirection, windspeed, rainfall, cloundcover, radiation, radiation_coe1, weather_coe1, model_coe1, inuse_capacity, scatter, radiation_fz, station_id
```

**操作：** 创建对应的Entity类

### measure_calcpower (4 字段)

**字段列表：**
```
id, curtime, powervalue, station_id
```

**操作：** 创建对应的Entity类

### measure_dj (4 字段)

**字段列表：**
```
id, curtime, powervalue, station_id
```

**操作：** 创建对应的Entity类

### measure_kjrl (8 字段)

**字段列表：**
```
id, curtime, NBQ1capacity, NBQ2capacity, NBQ3capacity, NBQ5capacity, NBQ7capacity, station_id
```

**操作：** 创建对应的Entity类

### measure_nbqzt (6 字段)

**字段列表：**
```
id, curtime, NBQ1State, NBQ3State, NBQ5State, station_id
```

**操作：** 创建对应的Entity类

### measure_power (12 字段)

**字段列表：**
```
id, curtime, total_p, station_id, total_e, total_kjrl, NBQ1_test_total_e, NBQ1_test_total_kjrl, NBQ1_test_total_p, NBQ2_test_total_e, NBQ2_test_total_kjrl, NBQ2_test_total_p
```

**操作：** 创建对应的Entity类

### measure_power_15 (8 字段)

**字段列表：**
```
id, curtime, NBQ1YG, NBQ2YG, NBQ3YG, NBQ5YG, NBQ7YG, station_id
```

**操作：** 创建对应的Entity类

### measure_weather (12 字段)

**字段列表：**
```
id, curtime, airpressure, humidity, radiation, radiation_fz, scatter, temperature, winddirection, windspeed, station_id, cloudcover
```

**操作：** 创建对应的Entity类

### myuser (4 字段)

**字段列表：**
```
id, username, password, email
```

**操作：** 创建对应的Entity类

### power_data (7 字段)

**字段列表：**
```
data_id, run_id, timestamp, theoretical_power, actual_power, predicted_power, created_at
```

**操作：** 创建对应的Entity类

### power_stations (8 字段)

**字段列表：**
```
station_id, station_name, capacity, location, latitude, longitude, timezone, created_at
```

**操作：** 创建对应的Entity类

### scenario_event_mapping (8 字段)

**字段列表：**
```
mapping_id, template_id, type_id, event_order, trigger_offset, param_mapping, condition_rule, is_required
```

**操作：** 创建对应的Entity类

### scenario_parameters (14 字段)

**字段列表：**
```
param_id, template_id, param_name, param_label, param_type, unit, min_value, max_value, default_value, options, is_required, display_order, group_name, help_text
```

**操作：** 创建对应的Entity类

### scenario_templates (11 字段)

**字段列表：**
```
template_id, scenario_name, category, description, difficulty_level, typical_duration, use_case, thumbnail_url, is_active, sort_order, created_at
```

**操作：** 创建对应的Entity类

### similar_day_feature (20 字段)

**字段列表：**
```
id, target_date, station_id, day_of_year, day_of_week, date_type, season, month, avg_radiation, max_radiation, avg_temperature, temp_range, weather_type, cloud_cover_avg, daily_energy, peak_power, capacity_factor, feature_vector, create_time, update_time
```

**操作：** 创建对应的Entity类

### similar_day_mapping (23 字段)

**字段列表：**
```
id, target_date, station_id, data_type, similar_day_1, similarity_1, weight_1, similar_day_2, similarity_2, weight_2, similar_day_3, similarity_3, weight_3, similar_day_4, similarity_4, weight_4, similar_day_5, similarity_5, weight_5, avg_similarity, match_confidence, match_method, create_time
```

**操作：** 创建对应的Entity类

### simulation_forecast_midpower (8 字段)

**字段列表：**
```
id, forecast_time, data_time, valuename, powervalue, powervalue_lowerlimit, powervalue_upperlimit, station_id
```

**操作：** 创建对应的Entity类

### simulation_forecast_power (2 字段)

**字段列表：**
```
id, curtime
```

**操作：** 创建对应的Entity类

### simulation_forecast_weather (2 字段)

**字段列表：**
```
id, curtime
```

**操作：** 创建对应的Entity类

### simulation_records (7 字段)

**字段列表：**
```
record_id, run_id, record_name, template_id, scenario_params, saved_at, notes
```

**操作：** 创建对应的Entity类

### simulation_reports (22 字段)

**字段列表：**
```
report_id, run_id, report_name, baseline_energy, actual_energy, energy_loss, energy_loss_ratio, peak_power_baseline, peak_power_actual, prediction_rmse, prediction_mae, prediction_mape, prediction_r2, power_fluctuation_rate, ramp_rate_max, impact_attribution, power_curve_data, event_timeline, conclusions, recommendations, risk_warnings, generated_at
```

**操作：** 创建对应的Entity类

### simulation_runs (15 字段)

**字段列表：**
```
run_id, run_name, template_id, station_id, start_time, end_time, time_step, speed_factor, scenario_params, status, progress, created_by, created_at, started_at, completed_at
```

**操作：** 创建对应的Entity类

### station_basic_info (15 字段)

**字段列表：**
```
station_id, station_name, station_code, region, capacity, grid_connection_date, longitude, latitude, altitude, climate_type, contact_person, contact_phone, status, created_at, updated_at
```

**操作：** 创建对应的Entity类

### station_equipment_info (12 字段)

**字段列表：**
```
id, station_id, equipment_type, equipment_name, equipment_model, manufacturer, quantity, rated_power, install_date, specifications, created_at, station_equipment_info_ibfk_1
```

**操作：** 创建对应的Entity类

### station_operation_params (12 字段)

**字段列表：**
```
station_id, rated_power, max_power, power_factor, voltage_level, connection_type, operation_mode, dispatch_mode, data_collection_frequency, created_at, updated_at, station_operation_params_ibfk_1
```

**操作：** 创建对应的Entity类

### sys_menu (18 字段)

**字段列表：**
```
id, parent_id, menu_name, menu_name_zh, menu_name_en, menu_path, component_path, icon, sort_order, menu_type, visible, status, perms, remark, created_by, created_at, updated_by, updated_at
```

**操作：** 创建对应的Entity类

### sys_role_permission (9 字段)

**字段列表：**
```
id, role, menu_id, permission, can_view, can_add, can_edit, can_delete, created_at
```

**操作：** 创建对应的Entity类

### sys_user (14 字段)

**字段列表：**
```
id, username, password, real_name, company, role, gender, phone, email, expire_time, status, created_at, updated_at, last_login_time
```

**操作：** 创建对应的Entity类

### theory_fit2_power (16 字段)

**字段列表：**
```
id, curtime, station_id, data_time, airpressure_coef, humidity_coef, radiation_coef, radiation_fz_coef, scatter_coef, temperature_coef, winddirection_coef, windspeed_coef, rainfall_coef, cloud_coef, power_coef, meteorological_coef
```

**操作：** 创建对应的Entity类

### theory_power (8 字段)

**字段列表：**
```
id, forecast_time, data_time, valuename, powervalue, powervalue_lowerlimit, powervalue_upperlimit, station_id
```

**操作：** 创建对应的Entity类

### theory_weather (18 字段)

**字段列表：**
```
id, forecast_time, data_time, temperature, airpressure, humidity, winddirection, windspeed, rainfall, cloundcover, radiation, radiation_coe1, weather_coe1, model_coe1, inuse_capacity, scatter, radiation_fz, station_id
```

**操作：** 创建对应的Entity类

## 🔵 Entity类缺少的字段（需要补充字段）⚠️ 重点

以下 24 张表的Entity类缺少字段：

### eval_forecast_weather_autumn_0902_1125

- Entity类有: 7 字段
- 数据库有: 20 字段
- 缺少: 13 字段

**需要添加的字段：**
```
airpressure, cloudcover, inuse_capacity, inverter_tem, model_coe1, normalright, radiation_coe1, radiation_fz, rainfall, scatter, station_id, weather_coe1, winddirection
```

**操作步骤：**
1. 打开 `my-project-backend/src/main/java/com/myproject/entity/EvalForecastWeatherAutumn09021125.java`
2. 添加缺少的字段（参考字段类型对应表）
3. 添加getter/setter方法

### eval_forecast_weather_spring_0211_0531

- Entity类有: 7 字段
- 数据库有: 20 字段
- 缺少: 13 字段

**需要添加的字段：**
```
airpressure, cloudcover, inuse_capacity, inverter_tem, model_coe1, normalright, radiation_coe1, radiation_fz, rainfall, scatter, station_id, weather_coe1, winddirection
```

**操作步骤：**
1. 打开 `my-project-backend/src/main/java/com/myproject/entity/EvalForecastWeatherSpring02110531.java`
2. 添加缺少的字段（参考字段类型对应表）
3. 添加getter/setter方法

### eval_forecast_weather_summer_0601_0901

- Entity类有: 7 字段
- 数据库有: 20 字段
- 缺少: 13 字段

**需要添加的字段：**
```
airpressure, cloudcover, inuse_capacity, inverter_tem, model_coe1, normalright, radiation_coe1, radiation_fz, rainfall, scatter, station_id, weather_coe1, winddirection
```

**操作步骤：**
1. 打开 `my-project-backend/src/main/java/com/myproject/entity/EvalForecastWeatherSummer06010901.java`
2. 添加缺少的字段（参考字段类型对应表）
3. 添加getter/setter方法

### eval_forecast_weather_winter_1126_0210

- Entity类有: 7 字段
- 数据库有: 20 字段
- 缺少: 13 字段

**需要添加的字段：**
```
airpressure, cloudcover, inuse_capacity, inverter_tem, model_coe1, normalright, radiation_coe1, radiation_fz, rainfall, scatter, station_id, weather_coe1, winddirection
```

**操作步骤：**
1. 打开 `my-project-backend/src/main/java/com/myproject/entity/EvalForecastWeatherWinter11260210.java`
2. 添加缺少的字段（参考字段类型对应表）
3. 添加getter/setter方法

### eval_measure_power_autumn_0902_1125

- Entity类有: 8 字段
- 数据库有: 12 字段
- 缺少: 6 字段

**需要添加的字段：**
```
NBQ1_test_total_e, NBQ1_test_total_kjrl, NBQ2_test_total_e, NBQ2_test_total_kjrl, total_e, total_kjrl
```

**操作步骤：**
1. 打开 `my-project-backend/src/main/java/com/myproject/entity/EvalMeasurePowerAutumn09021125.java`
2. 添加缺少的字段（参考字段类型对应表）
3. 添加getter/setter方法

### eval_measure_power_summer_0601_0901

- Entity类有: 8 字段
- 数据库有: 12 字段
- 缺少: 6 字段

**需要添加的字段：**
```
NBQ1_test_total_e, NBQ1_test_total_kjrl, NBQ2_test_total_e, NBQ2_test_total_kjrl, total_e, total_kjrl
```

**操作步骤：**
1. 打开 `my-project-backend/src/main/java/com/myproject/entity/EvalMeasurePowerSummer06010901.java`
2. 添加缺少的字段（参考字段类型对应表）
3. 添加getter/setter方法

### eval_measure_power_winter_1126_0210

- Entity类有: 8 字段
- 数据库有: 12 字段
- 缺少: 6 字段

**需要添加的字段：**
```
NBQ1_test_total_e, NBQ1_test_total_kjrl, NBQ2_test_total_e, NBQ2_test_total_kjrl, total_e, total_kjrl
```

**操作步骤：**
1. 打开 `my-project-backend/src/main/java/com/myproject/entity/EvalMeasurePowerWinter11260210.java`
2. 添加缺少的字段（参考字段类型对应表）
3. 添加getter/setter方法

### eval_measure_weather_autumn_0902_1125

- Entity类有: 7 字段
- 数据库有: 14 字段
- 缺少: 8 字段

**需要添加的字段：**
```
BackTem, InverterTem, RainFall, airpressure, radiation_fz, scatter, station_id, winddirection
```

**操作步骤：**
1. 打开 `my-project-backend/src/main/java/com/myproject/entity/EvalMeasureWeatherAutumn09021125.java`
2. 添加缺少的字段（参考字段类型对应表）
3. 添加getter/setter方法

### eval_measure_weather_spring_0211_0531

- Entity类有: 8 字段
- 数据库有: 14 字段
- 缺少: 7 字段

**需要添加的字段：**
```
BackTem, InverterTem, RainFall, airpressure, radiation_fz, scatter, winddirection
```

**操作步骤：**
1. 打开 `my-project-backend/src/main/java/com/myproject/entity/EvalMeasureWeatherSpring02110531.java`
2. 添加缺少的字段（参考字段类型对应表）
3. 添加getter/setter方法

### eval_measure_weather_summer_0601_0901

- Entity类有: 7 字段
- 数据库有: 14 字段
- 缺少: 8 字段

**需要添加的字段：**
```
BackTem, InverterTem, RainFall, airpressure, radiation_fz, scatter, station_id, winddirection
```

**操作步骤：**
1. 打开 `my-project-backend/src/main/java/com/myproject/entity/EvalMeasureWeatherSummer06010901.java`
2. 添加缺少的字段（参考字段类型对应表）
3. 添加getter/setter方法

### eval_measure_weather_winter_1126_0210

- Entity类有: 7 字段
- 数据库有: 14 字段
- 缺少: 8 字段

**需要添加的字段：**
```
BackTem, InverterTem, RainFall, airpressure, radiation_fz, scatter, station_id, winddirection
```

**操作步骤：**
1. 打开 `my-project-backend/src/main/java/com/myproject/entity/EvalMeasureWeatherWinter11260210.java`
2. 添加缺少的字段（参考字段类型对应表）
3. 添加getter/setter方法

### eval_sysA_forecast_power_autumn_0902_1125

- Entity类有: 4 字段
- 数据库有: 9 字段
- 缺少: 5 字段

**需要添加的字段：**
```
powervalue_lowerlimit, powervalue_upperlimit, station_id, system_id, valuename
```

**操作步骤：**
1. 打开 `my-project-backend/src/main/java/com/myproject/entity/EvalSysaForecastPowerAutumn09021125.java`
2. 添加缺少的字段（参考字段类型对应表）
3. 添加getter/setter方法

### eval_sysA_forecast_power_spring_0211_0531

- Entity类有: 7 字段
- 数据库有: 9 字段
- 缺少: 2 字段

**需要添加的字段：**
```
powervalue_lowerlimit, powervalue_upperlimit
```

**操作步骤：**
1. 打开 `my-project-backend/src/main/java/com/myproject/entity/EvalSysaForecastPowerSpring02110531.java`
2. 添加缺少的字段（参考字段类型对应表）
3. 添加getter/setter方法

### eval_sysA_forecast_power_summer_0601_0901

- Entity类有: 4 字段
- 数据库有: 9 字段
- 缺少: 5 字段

**需要添加的字段：**
```
powervalue_lowerlimit, powervalue_upperlimit, station_id, system_id, valuename
```

**操作步骤：**
1. 打开 `my-project-backend/src/main/java/com/myproject/entity/EvalSysaForecastPowerSummer06010901.java`
2. 添加缺少的字段（参考字段类型对应表）
3. 添加getter/setter方法

### eval_sysA_forecast_power_winter_1126_0210

- Entity类有: 4 字段
- 数据库有: 9 字段
- 缺少: 5 字段

**需要添加的字段：**
```
powervalue_lowerlimit, powervalue_upperlimit, station_id, system_id, valuename
```

**操作步骤：**
1. 打开 `my-project-backend/src/main/java/com/myproject/entity/EvalSysaForecastPowerWinter11260210.java`
2. 添加缺少的字段（参考字段类型对应表）
3. 添加getter/setter方法

### eval_sysB_forecast_power_autumn_0902_1125

- Entity类有: 4 字段
- 数据库有: 9 字段
- 缺少: 5 字段

**需要添加的字段：**
```
powervalue_lowerlimit, powervalue_upperlimit, station_id, system_id, valuename
```

**操作步骤：**
1. 打开 `my-project-backend/src/main/java/com/myproject/entity/EvalSysbForecastPowerAutumn09021125.java`
2. 添加缺少的字段（参考字段类型对应表）
3. 添加getter/setter方法

### eval_sysB_forecast_power_spring_0211_0531

- Entity类有: 7 字段
- 数据库有: 9 字段
- 缺少: 2 字段

**需要添加的字段：**
```
powervalue_lowerlimit, powervalue_upperlimit
```

**操作步骤：**
1. 打开 `my-project-backend/src/main/java/com/myproject/entity/EvalSysbForecastPowerSpring02110531.java`
2. 添加缺少的字段（参考字段类型对应表）
3. 添加getter/setter方法

### eval_sysB_forecast_power_summer_0601_0901

- Entity类有: 4 字段
- 数据库有: 9 字段
- 缺少: 5 字段

**需要添加的字段：**
```
powervalue_lowerlimit, powervalue_upperlimit, station_id, system_id, valuename
```

**操作步骤：**
1. 打开 `my-project-backend/src/main/java/com/myproject/entity/EvalSysbForecastPowerSummer06010901.java`
2. 添加缺少的字段（参考字段类型对应表）
3. 添加getter/setter方法

### eval_sysB_forecast_power_winter_1126_0210

- Entity类有: 4 字段
- 数据库有: 9 字段
- 缺少: 5 字段

**需要添加的字段：**
```
powervalue_lowerlimit, powervalue_upperlimit, station_id, system_id, valuename
```

**操作步骤：**
1. 打开 `my-project-backend/src/main/java/com/myproject/entity/EvalSysbForecastPowerWinter11260210.java`
2. 添加缺少的字段（参考字段类型对应表）
3. 添加getter/setter方法

### front_cal_paras

- Entity类有: 62 字段
- 数据库有: 42 字段
- 缺少: 8 字段

**需要添加的字段：**
```
cal_ill_m_longitude, cal_power_DEFAULT_inverterEfficiency, cal_power_DEFAULT_moduleCount, cal_power_DEFAULT_ratedPower, run_id, station_id, template_id, used_at
```

**操作步骤：**
1. 打开 `my-project-backend/src/main/java/com/myproject/entity/FrontCalParas.java`
2. 添加缺少的字段（参考字段类型对应表）
3. 添加getter/setter方法

### front_forecast_ultrashortpower

- Entity类有: 8 字段
- 数据库有: 10 字段
- 缺少: 2 字段

**需要添加的字段：**
```
data_modification_record, data_qualified
```

**操作步骤：**
1. 打开 `my-project-backend/src/main/java/com/myproject/entity/FrontForecastUltrashortpower.java`
2. 添加缺少的字段（参考字段类型对应表）
3. 添加getter/setter方法

### front_forecast_weather

- Entity类有: 20 字段
- 数据库有: 22 字段
- 缺少: 2 字段

**需要添加的字段：**
```
data_modification_record, data_qualified
```

**操作步骤：**
1. 打开 `my-project-backend/src/main/java/com/myproject/entity/FrontForecastWeather.java`
2. 添加缺少的字段（参考字段类型对应表）
3. 添加getter/setter方法

### front_measure_power

- Entity类有: 13 字段
- 数据库有: 14 字段
- 缺少: 8 字段

**需要添加的字段：**
```
NBQ1_test_total_e, NBQ1_test_total_kjrl, NBQ1_test_total_p, NBQ2_test_total_e, NBQ2_test_total_kjrl, NBQ2_test_total_p, data_modification_record, data_qualified
```

**操作步骤：**
1. 打开 `my-project-backend/src/main/java/com/myproject/entity/FrontMeasurePower.java`
2. 添加缺少的字段（参考字段类型对应表）
3. 添加getter/setter方法

### front_measure_weather

- Entity类有: 14 字段
- 数据库有: 16 字段
- 缺少: 6 字段

**需要添加的字段：**
```
BackTem, InverterTem, RainFall, Temperature, data_modification_record, data_qualified
```

**操作步骤：**
1. 打开 `my-project-backend/src/main/java/com/myproject/entity/FrontMeasureWeather.java`
2. 添加缺少的字段（参考字段类型对应表）
3. 添加getter/setter方法

## 数据库缺少的表（可通过页面批量创建）

Entity类中有以下 2 张表，但数据库中不存在：

- extreme_weather_forecast (44 字段)
- extreme_weather_measure (38 字段)

## 数据库缺少的字段（可通过页面批量添加）

以下 11 张表在数据库中缺少字段：

### eval_measure_power_autumn_0902_1125
- 缺少字段: nbq1_test_total_p, nbq2_test_total_p

### eval_measure_power_spring_0211_0531
- 缺少字段: nbq1_test_total_e, nbq1_test_total_kjrl, nbq1_test_total_p, nbq2_test_total_e, nbq2_test_total_kjrl, nbq2_test_total_p

### eval_measure_power_summer_0601_0901
- 缺少字段: nbq1_test_total_p, nbq2_test_total_p

### eval_measure_power_winter_1126_0210
- 缺少字段: nbq1_test_total_p, nbq2_test_total_p

### eval_measure_weather_autumn_0902_1125
- 缺少字段: temperature

### eval_measure_weather_spring_0211_0531
- 缺少字段: temperature

### eval_measure_weather_summer_0601_0901
- 缺少字段: temperature

### eval_measure_weather_winter_1126_0210
- 缺少字段: temperature

### front_cal_paras
- 缺少字段: cal_ill_m_delta, cal_ill_m_fn1, cal_ill_m_fn2, cal_ill_m_fn3, cal_ill_m_gamma, cal_ill_m_hi, cal_ill_m_omega, cal_ill_m_phi, cal_ill_m_pvmodule_beta, cal_ill_m_pvmodule_gamma, cal_ill_m_theta, cal_ill_m_theta_z, cal_ill_ma, cal_ill_mb, cal_ill_mc, cal_ill_mh, cal_power_default_aging_loss, cal_power_default_dust_loss, cal_power_default_ini_f_ta, cal_power_default_ini_f_tw, cal_power_default_ini_fa, cal_power_default_ini_fn1, cal_power_default_ini_fn2, cal_power_default_ini_fn3, cal_power_default_ini_m_count, cal_power_default_line_loss, cal_power_default_mismatch_loss, cal_power_default_station_loss

### front_measure_power
- 缺少字段: nbq1_test_total_e, nbq1_test_total_kjrl, nbq1_test_total_p, nbq2_test_total_e, nbq2_test_total_kjrl, nbq2_test_total_p, total_p_str

### front_measure_weather
- 缺少字段: back_tem, inverter_tem, rainfall, temperature

## 附录：字段类型对应表

| 数据库类型 | Java类型 | 示例 |
|-----------|---------|------|
| INT, BIGINT | Long | private Long id; |
| TINYINT | Integer | private Integer status; |
| VARCHAR, TEXT | String | private String name; |
| DATETIME, TIMESTAMP | LocalDateTime | private LocalDateTime curtime; |
| DATE | LocalDate | private LocalDate sourceDate; |
| DECIMAL | BigDecimal | private BigDecimal totalP; |
