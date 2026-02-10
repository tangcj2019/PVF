package com.myproject.controller;

import com.myproject.service.DispatchFileService;
import org.springframework.beans.factory.annotation.Autowired;
import org.springframework.http.HttpHeaders;
import org.springframework.http.MediaType;
import org.springframework.http.ResponseEntity;
import org.springframework.web.bind.annotation.*;

import java.nio.charset.StandardCharsets;
import java.time.LocalDateTime;
import java.time.format.DateTimeFormatter;
import java.util.HashMap;
import java.util.Map;

/**
 * 调度文件生成Controller
 */
@RestController
@RequestMapping("/api/dispatch-file")
@CrossOrigin
public class DispatchFileController {
    
    @Autowired
    private DispatchFileService dispatchFileService;
    
    /**
     * 生成超短期功率文件
     */
    @PostMapping("/generate/ultrashort")
    public Map<String, Object> generateUltrashort(@RequestBody Map<String, String> params) {
        Map<String, Object> result = new HashMap<>();
        try {
            String timeStr = params.get("generateTime");
            LocalDateTime generateTime = LocalDateTime.parse(timeStr, 
                    DateTimeFormatter.ofPattern("yyyy-MM-dd HH:mm:ss"));
            
            String content = dispatchFileService.generateUltrashortPowerFile(generateTime);
            String filename = dispatchFileService.getFileName("ultrashort", generateTime);
            
            result.put("success", true);
            result.put("content", content);
            result.put("filename", filename);
            result.put("message", "超短期功率文件生成成功");
        } catch (Exception e) {
            result.put("success", false);
            result.put("message", "生成失败：" + e.getMessage());
            e.printStackTrace();
        }
        return result;
    }
    
    /**
     * 生成短期功率文件
     */
    @PostMapping("/generate/short")
    public Map<String, Object> generateShort(@RequestBody Map<String, String> params) {
        Map<String, Object> result = new HashMap<>();
        try {
            String timeStr = params.get("generateTime");
            LocalDateTime generateTime = LocalDateTime.parse(timeStr,
                    DateTimeFormatter.ofPattern("yyyy-MM-dd HH:mm:ss"));
            
            String content = dispatchFileService.generateShortPowerFile(generateTime);
            String filename = dispatchFileService.getFileName("short", generateTime);
            
            result.put("success", true);
            result.put("content", content);
            result.put("filename", filename);
            result.put("message", "短期功率文件生成成功");
        } catch (Exception e) {
            result.put("success", false);
            result.put("message", "生成失败：" + e.getMessage());
            e.printStackTrace();
        }
        return result;
    }
    
    /**
     * 下载文件
     */
    @PostMapping("/download")
    public ResponseEntity<byte[]> downloadFile(@RequestBody Map<String, String> params) {
        try {
            String content = params.get("content");
            String filename = params.get("filename");
            
            byte[] bytes = content.getBytes(StandardCharsets.UTF_8);
            
            HttpHeaders headers = new HttpHeaders();
            headers.setContentType(MediaType.APPLICATION_OCTET_STREAM);
            headers.setContentDispositionFormData("attachment", 
                    new String(filename.getBytes(StandardCharsets.UTF_8), StandardCharsets.ISO_8859_1));
            
            return ResponseEntity.ok()
                    .headers(headers)
                    .body(bytes);
        } catch (Exception e) {
            e.printStackTrace();
            return ResponseEntity.badRequest().build();
        }
    }
    
    /**
     * 测试数据库连接
     */
    @GetMapping("/test-connection")
    public Map<String, Object> testConnection() {
        Map<String, Object> result = new HashMap<>();
        try {
            boolean connected = dispatchFileService.testConnection();
            result.put("success", connected);
            result.put("message", connected ? "数据库连接正常" : "数据库连接失败");
        } catch (Exception e) {
            result.put("success", false);
            result.put("message", "连接测试失败：" + e.getMessage());
            e.printStackTrace();
        }
        return result;
    }
}
