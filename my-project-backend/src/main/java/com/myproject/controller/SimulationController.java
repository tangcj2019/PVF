package com.myproject.controller;

import com.myproject.entity.*;
import com.myproject.service.SimulationService;
import org.springframework.beans.factory.annotation.Autowired;
import org.springframework.http.HttpHeaders;
import org.springframework.http.HttpStatus;
import org.springframework.http.MediaType;
import org.springframework.http.ResponseEntity;
import org.springframework.web.bind.annotation.*;

import java.util.HashMap;
import java.util.List;
import java.util.Map;

/**
 * Simulation Controller
 */
@RestController
@RequestMapping("/api/simulation")
@CrossOrigin
public class SimulationController {
    
    @Autowired
    private SimulationService simulationService;
    
    /**
     * Get all scenario templates
     */
    @GetMapping("/scenarios")
    public Map<String, Object> getAllScenarios() {
        Map<String, Object> result = new HashMap<>();
        try {
            List<ScenarioTemplate> scenarios = simulationService.getAllScenarios();
            result.put("success", true);
            result.put("data", scenarios);
        } catch (Exception e) {
            result.put("success", false);
            result.put("message", e.getMessage());
        }
        return result;
    }
    
    /**
     * Get scenario details
     */
    @GetMapping("/scenarios/{templateId}")
    public Map<String, Object> getScenarioById(@PathVariable String templateId) {
        Map<String, Object> result = new HashMap<>();
        try {
            ScenarioTemplate scenario = simulationService.getScenarioById(templateId);
            result.put("success", true);
            result.put("data", scenario);
        } catch (Exception e) {
            result.put("success", false);
            result.put("message", e.getMessage());
        }
        return result;
    }
    
    /**
     * Get scenario parameters
     */
    @GetMapping("/scenarios/{templateId}/parameters")
    public Map<String, Object> getScenarioParameters(@PathVariable String templateId) {
        Map<String, Object> result = new HashMap<>();
        try {
            List<ScenarioParameter> parameters = simulationService.getScenarioParameters(templateId);
            result.put("success", true);
            result.put("data", parameters);
        } catch (Exception e) {
            result.put("success", false);
            result.put("message", e.getMessage());
        }
        return result;
    }
    
    /**
     * Get root event types (level 1)
     */
    @GetMapping("/events/root")
    public Map<String, Object> getRootEventTypes() {
        Map<String, Object> result = new HashMap<>();
        try {
            List<EventType> eventTypes = simulationService.getRootEventTypes();
            result.put("success", true);
            result.put("data", eventTypes);
        } catch (Exception e) {
            result.put("success", false);
            result.put("message", e.getMessage());
        }
        return result;
    }
    
    /**
     * Get child event types
     */
    @GetMapping("/events/{parentId}/children")
    public Map<String, Object> getEventTypesByParentId(@PathVariable String parentId) {
        Map<String, Object> result = new HashMap<>();
        try {
            List<EventType> eventTypes = simulationService.getEventTypesByParentId(parentId);
            result.put("success", true);
            result.put("data", eventTypes);
        } catch (Exception e) {
            result.put("success", false);
            result.put("message", e.getMessage());
        }
        return result;
    }
    
    /**
     * Get event parameters
     */
    @GetMapping("/events/{typeId}/parameters")
    public Map<String, Object> getEventParameters(@PathVariable String typeId) {
        Map<String, Object> result = new HashMap<>();
        try {
            List<EventParameter> parameters = simulationService.getEventParameters(typeId);
            result.put("success", true);
            result.put("data", parameters);
        } catch (Exception e) {
            result.put("success", false);
            result.put("message", e.getMessage());
        }
        return result;
    }
    
    /**
     * Start simulation
     */
    @PostMapping("/start")
    public Map<String, Object> startSimulation(@RequestBody Map<String, Object> config) {
        Map<String, Object> result = new HashMap<>();
        try {
            String runId = simulationService.startSimulation(config);
            if (runId != null) {
                result.put("success", true);
                result.put("runId", runId);
                result.put("message", "Simulation started");
            } else {
                result.put("success", false);
                result.put("message", "Failed to start simulation");
            }
        } catch (Exception e) {
            result.put("success", false);
            result.put("message", e.getMessage());
        }
        return result;
    }
    
    /**
     * Stop simulation
     */
    @PostMapping("/stop")
    public Map<String, Object> stopSimulation(@RequestBody Map<String, String> params) {
        Map<String, Object> result = new HashMap<>();
        try {
            String runId = params.get("runId");
            boolean success = simulationService.stopSimulation(runId);
            result.put("success", success);
            result.put("message", success ? "Simulation stopped" : "Failed to stop");
        } catch (Exception e) {
            result.put("success", false);
            result.put("message", e.getMessage());
        }
        return result;
    }
    
    /**
     * Pause simulation
     */
    @PostMapping("/pause")
    public Map<String, Object> pauseSimulation(@RequestBody Map<String, String> params) {
        Map<String, Object> result = new HashMap<>();
        try {
            String runId = params.get("runId");
            boolean success = simulationService.pauseSimulation(runId);
            result.put("success", success);
            result.put("message", success ? "Simulation paused" : "Failed to pause");
        } catch (Exception e) {
            result.put("success", false);
            result.put("message", e.getMessage());
        }
        return result;
    }
    
    /**
     * Resume simulation
     */
    @PostMapping("/resume")
    public Map<String, Object> resumeSimulation(@RequestBody Map<String, String> params) {
        Map<String, Object> result = new HashMap<>();
        try {
            String runId = params.get("runId");
            boolean success = simulationService.resumeSimulation(runId);
            result.put("success", success);
            result.put("message", success ? "Simulation resumed" : "Failed to resume");
        } catch (Exception e) {
            result.put("success", false);
            result.put("message", e.getMessage());
        }
        return result;
    }
    
    /**
     * Get simulation progress
     */
    @GetMapping("/progress/{runId}")
    public Map<String, Object> getSimulationProgress(@PathVariable String runId) {
        return simulationService.getSimulationProgress(runId);
    }
    
    /**
     * Get simulation result
     */
    @GetMapping("/result/{runId}")
    public Map<String, Object> getSimulationResult(@PathVariable String runId) {
        return simulationService.getSimulationResult(runId);
    }
    
    /**
     * Add event instance
     */
    @PostMapping("/events/add")
    public Map<String, Object> addEventInstance(@RequestBody Map<String, Object> eventConfig) {
        Map<String, Object> result = new HashMap<>();
        try {
            String runId = (String) eventConfig.get("runId");
            boolean success = simulationService.addEventInstance(runId, eventConfig);
            result.put("success", success);
            result.put("message", success ? "Event added" : "Failed to add event");
        } catch (Exception e) {
            result.put("success", false);
            result.put("message", e.getMessage());
        }
        return result;
    }
    
    /**
     * Remove event instance
     */
    @PostMapping("/events/remove")
    public Map<String, Object> removeEventInstance(@RequestBody Map<String, String> params) {
        Map<String, Object> result = new HashMap<>();
        try {
            String instanceId = params.get("instanceId");
            boolean success = simulationService.removeEventInstance(instanceId);
            result.put("success", success);
            result.put("message", success ? "Event removed" : "Failed to remove event");
        } catch (Exception e) {
            result.put("success", false);
            result.put("message", e.getMessage());
        }
        return result;
    }
    
    /**
     * Get event instances
     */
    @GetMapping("/events/{runId}")
    public Map<String, Object> getEventInstances(@PathVariable String runId) {
        Map<String, Object> result = new HashMap<>();
        try {
            List<EventInstance> events = simulationService.getEventInstances(runId);
            result.put("success", true);
            result.put("data", events);
        } catch (Exception e) {
            result.put("success", false);
            result.put("message", e.getMessage());
        }
        return result;
    }
    
    /**
     * Generate report
     */
    @GetMapping("/report/{runId}")
    public Map<String, Object> generateReport(@PathVariable String runId) {
        return simulationService.generateReport(runId);
    }
    
    /**
     * Export report to Excel
     */
    @GetMapping("/report/{runId}/export")
    public ResponseEntity<byte[]> exportReport(@PathVariable String runId) {
        try {
            byte[] excelData = simulationService.exportReportToExcel(runId);
            
            HttpHeaders headers = new HttpHeaders();
            headers.setContentType(MediaType.APPLICATION_OCTET_STREAM);
            headers.setContentDispositionFormData("attachment", "simulation_report_" + runId + ".xlsx");
            
            return new ResponseEntity<>(excelData, headers, HttpStatus.OK);
        } catch (Exception e) {
            return new ResponseEntity<>(HttpStatus.INTERNAL_SERVER_ERROR);
        }
    }
    
    /**
     * Save configuration
     */
    @PostMapping("/config/save")
    public Map<String, Object> saveConfiguration(@RequestBody Map<String, Object> config) {
        Map<String, Object> result = new HashMap<>();
        try {
            String runId = (String) config.get("runId");
            boolean success = simulationService.saveConfiguration(runId, config);
            result.put("success", success);
            result.put("message", success ? "Configuration saved" : "Failed to save");
        } catch (Exception e) {
            result.put("success", false);
            result.put("message", e.getMessage());
        }
        return result;
    }
    
    /**
     * Load configuration
     */
    @GetMapping("/config/load/{runId}")
    public Map<String, Object> loadConfiguration(@PathVariable String runId) {
        return simulationService.loadConfiguration(runId);
    }
    
    /**
     * Get all configurations
     */
    @GetMapping("/config/all")
    public Map<String, Object> getAllConfigurations() {
        Map<String, Object> result = new HashMap<>();
        try {
            List<Map<String, Object>> configs = simulationService.getAllConfigurations();
            result.put("success", true);
            result.put("data", configs);
        } catch (Exception e) {
            result.put("success", false);
            result.put("message", e.getMessage());
        }
        return result;
    }
    
    /**
     * Test database connection
     */
    @GetMapping("/test-connection")
    public Map<String, Object> testConnection() {
        Map<String, Object> result = new HashMap<>();
        try {
            boolean connected = simulationService.testConnection();
            result.put("success", connected);
            result.put("message", connected ? "Database connected" : "Database connection failed");
        } catch (Exception e) {
            result.put("success", false);
            result.put("message", e.getMessage());
        }
        return result;
    }
}
