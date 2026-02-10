package com.myproject.service.impl;

import com.myproject.service.DispatchFileService;
import org.springframework.beans.factory.annotation.Autowired;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.stereotype.Service;

import java.time.LocalDateTime;
import java.time.format.DateTimeFormatter;
import java.util.List;
import java.util.Map;

/**
 * 调度文件生成服务实现
 */
@Service
public class DispatchFileServiceImpl implements DispatchFileService {
    
    @Autowired
    private JdbcTemplate jdbcTemplate;
    
    private static final String PROVINCE_NAME = "蚌埠.";
    private static final String POWER_STATION_NAME = "固镇钓鱼台光伏";
    private static final String STATION_ID = "INT";
    
    @Override
    public String generateUltrashortPowerFile(LocalDateTime generateTime) {
        StringBuilder content = new StringBuilder();
        
        // 计算预测时间（对齐到15分钟）
        int minutes = generateTime.getMinute();
        int alignedMinutes = (minutes / 15) * 15;
        LocalDateTime forecastTime = generateTime.withMinute(alignedMinutes).withSecond(0).withNano(0);
        
        // 文件头
        content.append(String.format("<WinEnergyPlan::Anhui\tdate='%s'\tcap='20.00'\trunningcap='18.00'>\n",
                forecastTime.format(DateTimeFormatter.ofPattern("yyyy-MM-dd HH:mm:00"))));
        content.append("@顺序\t统一编码\t时间\t上报出力值\n");
        
        // 查询数据
        String sql = "SELECT powervalue FROM front_forecast_ultrashortpower " +
                    "WHERE station_id = ? AND forecast_time = ? " +
                    "ORDER BY data_time ASC LIMIT 16";
        
        List<Map<String, Object>> rows = jdbcTemplate.queryForList(sql, 
                STATION_ID, 
                forecastTime.format(DateTimeFormatter.ofPattern("yyyy-MM-dd HH:mm:00")));
        
        // 生成数据行
        int sequence = 1;
        for (Map<String, Object> row : rows) {
            Object powerObj = row.get("powervalue");
            double power = 0.0;
            if (powerObj != null) {
                power = Double.parseDouble(powerObj.toString()) / 1000.0;
            }
            
            content.append(String.format("#%d\t%s\t%d\t%.2f\n",
                    sequence,
                    "蚌埠.固镇钓鱼台光伏P",
                    sequence,
                    power));
            sequence++;
        }
        
        // 文件尾
        content.append("</WinEnergyPlan::Anhui>\n");
        
        return content.toString();
    }
    
    @Override
    public String generateShortPowerFile(LocalDateTime generateTime) {
        StringBuilder content = new StringBuilder();
        
        // 计算预测时间（对齐到15分钟）
        int minutes = generateTime.getMinute();
        int alignedMinutes = (minutes / 15) * 15;
        LocalDateTime queryTime = generateTime.withMinute(alignedMinutes).withSecond(0).withNano(0);
        
        // 计算预测日期（明天）
        LocalDateTime forecastDate = queryTime.plusDays(1);
        
        // 判断时间后缀
        String timeSuffix = "";
        if (generateTime.getHour() >= 12) {
            timeSuffix = "_1500";
        }
        
        // 文件头
        content.append(String.format("<WindEnergyPlan::Anhui\tdate='%s 00:15:00'\tcap='20.00'>\n",
                forecastDate.format(DateTimeFormatter.ofPattern("yyyy-MM-dd"))));
        content.append("@顺序\t统一编码\t时间\t上报出力值\t停机检修容量\n");
        
        // 查询数据
        String sql = "SELECT powervalue FROM front_forecast_power " +
                    "WHERE station_id = ? AND forecast_time >= ? " +
                    "ORDER BY data_time ASC LIMIT 288";
        
        List<Map<String, Object>> rows = jdbcTemplate.queryForList(sql,
                STATION_ID,
                queryTime.format(DateTimeFormatter.ofPattern("yyyy-MM-dd")) + " 00:00:00");
        
        // 生成数据行
        int sequence = 1;
        for (Map<String, Object> row : rows) {
            Object powerObj = row.get("powervalue");
            double power = 0.0;
            if (powerObj != null) {
                power = Double.parseDouble(powerObj.toString()) / 1000.0;
            }
            
            content.append(String.format("#%d\t%s\t%d\t%.2f\t0.00\n",
                    sequence,
                    "蚌埠.固镇钓鱼台光伏P",
                    sequence,
                    power));
            sequence++;
        }
        
        // 文件尾
        content.append("</WindEnergyPlan::Anhui>\n");
        
        return content.toString();
    }
    
    @Override
    public String getFileName(String fileType, LocalDateTime generateTime) {
        if ("ultrashort".equals(fileType)) {
            return String.format("%s%s_4Cwind_%s.rb",
                    PROVINCE_NAME,
                    POWER_STATION_NAME,
                    generateTime.format(DateTimeFormatter.ofPattern("yyyyMMddHHmm")));
        } else if ("short".equals(fileType)) {
            // 计算预测日期（明天）
            LocalDateTime forecastDate = generateTime.plusDays(1);
            String timeSuffix = "";
            if (generateTime.getHour() >= 12) {
                timeSuffix = "_1500";
            }
            return String.format("%s%s_72wind_%s%s.rb",
                    PROVINCE_NAME,
                    POWER_STATION_NAME,
                    forecastDate.format(DateTimeFormatter.ofPattern("yyyyMMdd")),
                    timeSuffix);
        }
        return "unknown.rb";
    }
    
    @Override
    public boolean testConnection() {
        try {
            jdbcTemplate.queryForObject("SELECT 1", Integer.class);
            return true;
        } catch (Exception e) {
            return false;
        }
    }
}
