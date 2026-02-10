package com.myproject.controller;

import com.alibaba.fastjson2.JSON;
import org.apache.ibatis.annotations.*;
import org.springframework.beans.factory.annotation.Autowired;
import org.springframework.core.io.ByteArrayResource;
import org.springframework.http.HttpHeaders;
import org.springframework.http.MediaType;
import org.springframework.http.ResponseEntity;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.web.bind.annotation.*;
import java.time.*;
import java.util.*;

@RestController
@RequestMapping("/api/config")
@CrossOrigin
public class ConfigFileController {
    
    @Autowired
    private JdbcTemplate jdbcTemplate;
    
    @PostMapping("/save")
    public Map<String, Object> saveConfig(@RequestBody Map<String, Object> request) {
        Map<String, Object> result = new HashMap<>();
        try {
            String stationId = (String) request.get("stationId");
            String configType = (String) request.get("configType");
            Map<String, Object> configData = (Map<String, Object>) request.get("configData");
            
            LocalDateTime now = LocalDateTime.now();
            int minute = now.getMinute();
            int roundedMinute = (minute / 15) * 15;
            LocalDateTime curtime = now.withMinute(roundedMinute).withSecond(0).withNano(0);
            
            String tableName = "config_" + configType;
            String checkSql = "SELECT COUNT(*) FROM " + tableName + " WHERE station_id = ? AND curtime = ?";
            Integer count = jdbcTemplate.queryForObject(checkSql, Integer.class, stationId, curtime);
            
            String configJson = JSON.toJSONString(configData);
            
            if (count > 0) {
                String updateSql = "UPDATE " + tableName + " SET config_data = ? WHERE station_id = ? AND curtime = ?";
                jdbcTemplate.update(updateSql, configJson, stationId, curtime);
            } else {
                String insertSql = "INSERT INTO " + tableName + " (station_id, curtime, config_data) VALUES (?, ?, ?)";
                jdbcTemplate.update(insertSql, stationId, curtime, configJson);
            }
            
            result.put("success", true);
            result.put("message", "保存成功");
        } catch (Exception e) {
            result.put("success", false);
            result.put("message", e.getMessage());
        }
        return result;
    }
    
    @GetMapping("/export/{configType}")
    public ResponseEntity<ByteArrayResource> exportConfig(
            @PathVariable String configType,
            @RequestParam String stationId) {
        try {
            String tableName = "config_" + configType;
            String sql = "SELECT config_data FROM " + tableName + 
                        " WHERE station_id = ? ORDER BY curtime DESC LIMIT 1";
            String configJson = jdbcTemplate.queryForObject(sql, String.class, stationId);
            Map<String, Object> configData = JSON.parseObject(configJson, Map.class);
            
            String xmlContent = generateXML(configData);
            byte[] bytes = xmlContent.getBytes("UTF-8");
            
            ByteArrayResource resource = new ByteArrayResource(bytes);
            
            // 根据配置类型设置文件名
            String filename = "";
            if ("fmeteorandpower".equals(configType)) {
                filename = "CSU_fmeteorandpower.config";
            } else if ("ftpdownloadfiles".equals(configType)) {
                filename = "CSU_ftpdownloadfiles.config";
            } else if ("https2sqltable".equals(configType)) {
                filename = "CSU_http2sqltable.config";
            }
            
            return ResponseEntity.ok()
                    .header(HttpHeaders.CONTENT_DISPOSITION, "attachment; filename=\"" + filename + "\"")
                    .contentType(MediaType.APPLICATION_OCTET_STREAM)
                    .contentLength(bytes.length)
                    .body(resource);
        } catch (Exception e) {
            return ResponseEntity.badRequest().build();
        }
    }
    
    private String generateXML(Map<String, Object> config) {
        StringBuilder xml = new StringBuilder();
        xml.append("<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n");
        xml.append("<configuration>\n");
        xml.append("  <Explain>\n");
        
        // 按照原配置文件的顺序输出参数
        List<String> keyOrder = getKeyOrder(config);
        for (String key : keyOrder) {
            if (config.containsKey(key)) {
                Object value = config.get(key);
                xml.append("    <item key=\"").append(key)
                   .append("\" value=\"").append(value != null ? value : "").append("\"/>\n");
            }
        }
        
        xml.append("  </Explain>\n");
        xml.append("</configuration>\n");
        return xml.toString();
    }
    
    private List<String> getKeyOrder(Map<String, Object> config) {
        // 根据配置内容判断是哪个配置文件
        if (config.containsKey("m_cal_ill_m_longitude")) {
            // CSU_fmeteorandpower.config
            return Arrays.asList(
                "m_enableTestLogging", "m_enableTimeSimulation", "m_simulatedTime",
                "m_dbhost", "m_dbport", "m_dbuser", "m_dbpassword", "m_dbconnname", "m_dbname", "m_freq", "m_stationid",
                "m_cal_paras", "m_forecast_weathers", "m_forecast_powers", "m_forecast_ultrashortpowers",
                "m_theory_weathers", "m_theory_powers", "m_fit2_powers", "m_fit3_k3s", "m_forecast_ultrashortpowers",
                "m_cal_ill_m_longitude", "m_cal_ill_m_φ", "m_cal_ill_m_pvmoduleβ", "m_cal_ill_m_pvmoduleγ",
                "m_cal_ill_m_h", "m_cal_ill_m_γ", "m_cal_ill_m_θz", "m_cal_ill_m_Θ", "m_cal_ill_m_δ", "m_cal_ill_m_ω",
                "m_cal_ill_m_dayyear", "m_cal_ill_m_ai", "m_cal_ill_m_bif", "m_cal_ill_m_Hi",
                "m_cal_ill_m_a", "m_cal_ill_m_b", "m_cal_ill_m_c",
                "m_cal_ill_m_fn_1", "m_cal_ill_m_fn_2", "m_cal_ill_m_fn_3", "m_cal_ill_type",
                "m_cal_power_DEFAULT_INI_m_count", "m_cal_power_DEFAULT_AGING_LOSS", "m_cal_power_DEFAULT_MISMATCH_LOSS",
                "m_cal_power_DEFAULT_DUST_LOSS", "m_cal_power_DEFAULT_LINE_LOSS", "m_cal_power_DEFAULT_STATION_LOSS",
                "m_cal_power_DEFAULT_INI_f_n1", "m_cal_power_DEFAULT_INI_f_n2", "m_cal_power_DEFAULT_INI_f_n3",
                "m_cal_power_DEFAULT_INI_f_A", "m_cal_power_DEFAULT_INI_f_Ta", "m_cal_power_DEFAULT_INI_f_Tw",
                "m_geographic_longitude", "m_coefficient_a", "m_irradiance_utilization",
                "m_rated_power", "m_component_count", "m_inverter_efficiency",
                "m_airpressure_coef", "m_humidity_coef", "m_radiation_coef", "m_radiation_fz_coef",
                "m_scatter_coef", "m_temperature_coef", "m_winddirection_coef", "m_windspeed_coef",
                "m_rainfall_coef", "m_cloud_coef", "m_power_coef", "m_meteorological_coef",
                "m_rmse_capacitybased", "m_rmse_powerbased", "m_mae", "m_accuracy_capacitybased", "m_accuracy_powerbased",
                "m_station_id", "m_coe_p", "m_coe_weather",
                "m_d_maxError_rmse_capacitybased", "m_d_maxError_rmse_powerbased", "m_d_maxError_mae",
                "m_d_maxError_accuracy_capacitybased", "m_d_maxError_accuracy_powerbased",
                "m_checkcolumnsTime", "m_scanHour1", "m_scanMinute1", "m_scanHour2", "m_scanMinute2",
                "m_filePrefix", "m_station_id", "m_fileSuffix1", "m_fileSuffix2", "m_downloadDir",
                "evaluate_powers_days", "evaluate_powers_months", "evaluate_powers_years",
                "d_maxError_rmse_capacitybased", "d_maxError_rmse_powerbased", "d_maxError_mae",
                "d_maxError_accuracy_capacitybased", "d_maxError_accuracy_powerbased",
                "m_meteor_download_enabled", "m_meteor_download_time", "m_meteor_download_timeout",
                "m_power_forecast_enabled", "m_power_forecast_time", "m_power_forecast_timeout",
                "m_ultrashort_enabled", "m_ultrashort_interval", "m_ultrashort_timeout", "m_ultrashort_time_offset",
                "m_daily_eval_enabled", "m_daily_eval_time", "m_daily_eval_timeout",
                "m_monthly_eval_enabled", "m_monthly_eval_day", "m_monthly_eval_time", "m_monthly_eval_timeout",
                "m_yearly_eval_enabled", "m_yearly_eval_date", "m_yearly_eval_time", "m_yearly_eval_timeout",
                "m_meteor_eval_enabled", "m_meteor_eval_interval", "m_meteor_eval_timeout", "m_meteor_eval_time_offset",
                "m_file_yesterday_capacity_enabled", "m_file_yesterday_capacity_hour", "m_file_yesterday_capacity_minutes",
                "m_file_weather_24h_enabled", "m_file_weather_24h_hour", "m_file_weather_24h_minutes",
                "m_file_weather_72h_enabled", "m_file_weather_72h_hour", "m_file_weather_72h_minutes",
                "m_file_realtime_enabled", "m_file_realtime_minute_offsets",
                "m_file_short_mid_830_enabled", "m_file_short_mid_830_hour", "m_file_short_mid_830_minutes",
                "m_file_short_mid_1230_enabled", "m_file_short_mid_1230_hour", "m_file_short_mid_1230_minutes",
                "m_file_ultrashort_enabled", "m_file_ultrashort_minute_offsets", "m_file_ultrashort_time_offset",
                "m_data_upload_folder", "m_power_station_name", "m_province_name", "m_max_send_length",
                "m_folder_cdq", "m_folder_mdq", "m_folder_dq", "m_folder_zr",
                "m_folder_24nwp", "m_folder_qx", "m_folder_dj", "m_folder_72nwp"
            );
        } else if (config.containsKey("m_ftpserver")) {
            // CSU_ftpdownloadfiles.config
            return Arrays.asList(
                "m_ftpserver", "m_ftpport", "m_ftpuser", "m_ftppassword",
                "m_filePrefix", "m_fileSuffix", "m_downloadDir",
                "m_scanHour", "m_scanMinute",
                "m_enableTestLogging", "m_enableTimeSimulation", "m_simulatedTime",
                "m_testNetworkFailure", "m_testAuthFailure", "m_testFileNotFound", "m_testSuccessScenario"
            );
        } else {
            // CSU_http2sqltable.config
            return Arrays.asList(
                "m_dbhost", "m_dbport", "m_dbuser", "m_dbpassword", "m_freq", "m_dbconnname", "m_dbname", "m_storeq",
                "m_enableTestLogging",
                "m_url_nbqzts", "m_url_weathers", "m_url_powers", "m_url_kjrls",
                "m_station_ids", "m_measure_nbqzts", "m_measure_weathers", "m_measure_powers", "m_measure_kjrls"
            );
        }
    }
}
