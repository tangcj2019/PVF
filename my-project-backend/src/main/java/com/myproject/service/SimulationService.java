package com.myproject.service;

import com.myproject.entity.*;

import java.util.List;
import java.util.Map;

/**
 * Simulation Service Interface
 */
public interface SimulationService {
    
    // Scenario Management
    List<ScenarioTemplate> getAllScenarios();
    ScenarioTemplate getScenarioById(String templateId);
    List<ScenarioParameter> getScenarioParameters(String templateId);
    
    // Event Management
    List<EventType> getRootEventTypes();
    List<EventType> getEventTypesByParentId(String parentId);
    List<EventParameter> getEventParameters(String typeId);
    
    // Simulation Execution
    String startSimulation(Map<String, Object> config);
    boolean stopSimulation(String runId);
    boolean pauseSimulation(String runId);
    boolean resumeSimulation(String runId);
    Map<String, Object> getSimulationProgress(String runId);
    Map<String, Object> getSimulationResult(String runId);
    
    // Configuration Management
    boolean saveConfiguration(String runId, Map<String, Object> config);
    Map<String, Object> loadConfiguration(String runId);
    List<Map<String, Object>> getAllConfigurations();
    
    // Event Instance Management
    boolean addEventInstance(String runId, Map<String, Object> eventConfig);
    boolean removeEventInstance(String instanceId);
    List<EventInstance> getEventInstances(String runId);
    
    // Power Calculation
    Map<String, Object> calculatePower(String runId, Map<String, Object> params);
    
    // Report Generation
    Map<String, Object> generateReport(String runId);
    byte[] exportReportToExcel(String runId);
    
    // Database Connection Test
    boolean testConnection();
}
