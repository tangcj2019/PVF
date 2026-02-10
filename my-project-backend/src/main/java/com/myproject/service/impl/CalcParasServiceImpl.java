package com.myproject.service.impl;

import com.myproject.entity.CalcParas;
import com.myproject.mapper.CalcParasMapper;
import com.myproject.service.CalcParasService;
import org.springframework.beans.factory.annotation.Autowired;
import org.springframework.stereotype.Service;

import java.time.LocalDateTime;
import java.util.HashMap;
import java.util.List;
import java.util.Map;

/**
 * 计算参数Service实现类
 */
@Service
public class CalcParasServiceImpl implements CalcParasService {
    
    @Autowired
    private CalcParasMapper calcParasMapper;
    
    @Override
    public CalcParas getLatest() {
        try {
            CalcParas latest = calcParasMapper.selectLatest();
            if (latest == null) {
                // 如果没有数据，返回默认参数
                return createDefaultCalcParas();
            }
            return latest;
        } catch (Exception e) {
            e.printStackTrace();
            return createDefaultCalcParas();
        }
    }
    
    @Override
    public List<CalcParas> getAll() {
        return calcParasMapper.selectAll();
    }
    
    @Override
    public boolean save(CalcParas calcParas) {
        try {
            calcParas.setCurtime(LocalDateTime.now());
            
            if (calcParas.getId() != null && calcParas.getId() > 0) {
                // 更新
                return calcParasMapper.update(calcParas) > 0;
            } else {
                // 插入
                return calcParasMapper.insert(calcParas) > 0;
            }
        } catch (Exception e) {
            e.printStackTrace();
            return false;
        }
    }
    
    @Override
    public Map<String, String> getDefaultParams() {
        Map<String, String> defaults = new HashMap<>();
        
        // 辐照度参数默认值
        defaults.put("calIllMPhi", "117.2");  // 经度
        defaults.put("calIllMPvmoduleBeta", "30");  // 倾斜角
        defaults.put("calIllMPvmoduleGamma", "0");  // 方位角
        defaults.put("calIllMH", "0");
        defaults.put("calIllMGamma", "0");
        defaults.put("calIllMThetaZ", "0");
        defaults.put("calIllMTheta", "0");
        defaults.put("calIllMDelta", "0");
        defaults.put("calIllMOmega", "0");
        defaults.put("calIllMDayyear", "0");
        defaults.put("calIllMAi", "0.4");
        defaults.put("calIllMBif", "0.6");
        defaults.put("calIllMHi", "1000");
        defaults.put("calIllMA", "0.17");
        defaults.put("calIllMB", "0.13");
        defaults.put("calIllMC", "0.70");
        defaults.put("calIllMFn1", "1.0");
        defaults.put("calIllMFn2", "1.0");
        defaults.put("calIllMFn3", "1.0");
        defaults.put("calIllType", "physical");
        
        // 功率参数默认值
        defaults.put("calPowerDefaultIniMCount", "100000");  // 组件数量
        defaults.put("calPowerDefaultAgingLoss", "2.5");  // 老化损失
        defaults.put("calPowerDefaultMismatchLoss", "1.5");  // 失配损失
        defaults.put("calPowerDefaultDustLoss", "3.0");  // 灰尘损失
        defaults.put("calPowerDefaultLineLoss", "2.0");  // 线路损失
        defaults.put("calPowerDefaultStationLoss", "1.0");  // 电站损失
        defaults.put("calPowerDefaultIniFN1", "1.0");
        defaults.put("calPowerDefaultIniFN2", "1.0");
        defaults.put("calPowerDefaultIniFN3", "1.0");
        defaults.put("calPowerDefaultIniFA", "1.0");
        defaults.put("calPowerDefaultIniFTa", "25");
        defaults.put("calPowerDefaultIniFTw", "20");
        
        return defaults;
    }
    
    @Override
    public boolean testConnection() {
        try {
            calcParasMapper.selectLatest();
            return true;
        } catch (Exception e) {
            e.printStackTrace();
            return false;
        }
    }
    
    /**
     * 创建默认的CalcParas对象
     */
    private CalcParas createDefaultCalcParas() {
        CalcParas calcParas = new CalcParas();
        Map<String, String> defaults = getDefaultParams();
        
        // 设置辐照度参数
        calcParas.setCalIllMPhi(defaults.get("calIllMPhi"));
        calcParas.setCalIllMPvmoduleBeta(defaults.get("calIllMPvmoduleBeta"));
        calcParas.setCalIllMPvmoduleGamma(defaults.get("calIllMPvmoduleGamma"));
        calcParas.setCalIllMH(defaults.get("calIllMH"));
        calcParas.setCalIllMGamma(defaults.get("calIllMGamma"));
        calcParas.setCalIllMThetaZ(defaults.get("calIllMThetaZ"));
        calcParas.setCalIllMTheta(defaults.get("calIllMTheta"));
        calcParas.setCalIllMDelta(defaults.get("calIllMDelta"));
        calcParas.setCalIllMOmega(defaults.get("calIllMOmega"));
        calcParas.setCalIllMDayyear(defaults.get("calIllMDayyear"));
        calcParas.setCalIllMAi(defaults.get("calIllMAi"));
        calcParas.setCalIllMBif(defaults.get("calIllMBif"));
        calcParas.setCalIllMHi(defaults.get("calIllMHi"));
        calcParas.setCalIllMA(defaults.get("calIllMA"));
        calcParas.setCalIllMB(defaults.get("calIllMB"));
        calcParas.setCalIllMC(defaults.get("calIllMC"));
        calcParas.setCalIllMFn1(defaults.get("calIllMFn1"));
        calcParas.setCalIllMFn2(defaults.get("calIllMFn2"));
        calcParas.setCalIllMFn3(defaults.get("calIllMFn3"));
        calcParas.setCalIllType(defaults.get("calIllType"));
        
        // 设置功率参数
        calcParas.setCalPowerDefaultIniMCount(defaults.get("calPowerDefaultIniMCount"));
        calcParas.setCalPowerDefaultAgingLoss(defaults.get("calPowerDefaultAgingLoss"));
        calcParas.setCalPowerDefaultMismatchLoss(defaults.get("calPowerDefaultMismatchLoss"));
        calcParas.setCalPowerDefaultDustLoss(defaults.get("calPowerDefaultDustLoss"));
        calcParas.setCalPowerDefaultLineLoss(defaults.get("calPowerDefaultLineLoss"));
        calcParas.setCalPowerDefaultStationLoss(defaults.get("calPowerDefaultStationLoss"));
        calcParas.setCalPowerDefaultIniFN1(defaults.get("calPowerDefaultIniFN1"));
        calcParas.setCalPowerDefaultIniFN2(defaults.get("calPowerDefaultIniFN2"));
        calcParas.setCalPowerDefaultIniFN3(defaults.get("calPowerDefaultIniFN3"));
        calcParas.setCalPowerDefaultIniFA(defaults.get("calPowerDefaultIniFA"));
        calcParas.setCalPowerDefaultIniFTa(defaults.get("calPowerDefaultIniFTa"));
        calcParas.setCalPowerDefaultIniFTw(defaults.get("calPowerDefaultIniFTw"));
        
        return calcParas;
    }
}
