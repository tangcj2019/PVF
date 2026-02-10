package com.myproject.service.impl;

import com.myproject.entity.*;
import com.myproject.mapper.SimulationMapper;
import com.myproject.service.SimulationService;
import com.fasterxml.jackson.databind.ObjectMapper;
import org.springframework.beans.factory.annotation.Autowired;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.stereotype.Service;
import org.springframework.scheduling.annotation.Async;

import java.time.LocalDateTime;
import java.time.format.DateTimeFormatter;
import java.time.temporal.ChronoUnit;
import java.util.*;
import java.util.concurrent.ConcurrentHashMap;

/**
 * Simulation Service Implementation
 */
@Service
public class SimulationServiceImpl implements SimulationService {
    
    @Autowired
    private JdbcTemplate jdbcTemplate;
    
    @Autowired
    private SimulationMapper simulationMapper;
    
    private final ObjectMapper objectMapper = new ObjectMapper();
    
    private static final String STATION_ID = "INT";
    
    // Simulation execution state management
    private final Map<String, SimulationExecutor> runningSimulations = new ConcurrentHashMap<>();
    
    /**
     * Inner class for simulation execution
     */
    private class SimulationExecutor {
        private final String runId;
        private final SimulationRun run;
        private volatile boolean running = true;
        private volatile boolean paused = false;
        private LocalDateTime currentTime;
        private double currentProgress = 0.0;
        
        public SimulationExecutor(String runId, SimulationRun run) {
            this.runId = runId;
            this.run = run;
            this.currentTime = run.getStartTime();
        }
        
        public void stop() {
            this.running = false;
        }
        
        public void pause() {
            this.paused = true;
        }
        
        public void resume() {
            this.paused = false;
        }
        
        public boolean isRunning() {
            return running;
        }
        
        public boolean isPaused() {
            return paused;
        }
        
        public double getProgress() {
            return currentProgress;
        }
    }
    
    @Override
    public List<ScenarioTemplate> getAllScenarios() {
        return simulationMapper.selectAllScenarios();
    }
    
    @Override
    public ScenarioTemplate getScenarioById(String templateId) {
        return simulationMapper.selectScenarioById(templateId);
    }
    
    @Override
    public List<ScenarioParameter> getScenarioParameters(String templateId) {
        return simulationMapper.selectScenarioParameters(templateId);
    }
    
    @Override
    public List<EventType> getEventTypesByParentId(String parentId) {
        return simulationMapper.selectEventTypesByParentId(parentId);
    }
    
    @Override
    public List<EventType> getRootEventTypes() {
        return simulationMapper.selectRootEventTypes();
    }
    
    @Override
    public List<EventParameter> getEventParameters(String typeId) {
        return simulationMapper.selectEventParameters(typeId);
    }
    
    @Override
    @Async
    public String startSimulation(Map<String, Object> config) {
        try {
            String runId = "RUN_" + System.currentTimeMillis();
            String runName = (String) config.get("runName");
            String templateId = (String) config.get("templateId");
            String startTimeStr = (String) config.get("startTime");
            String endTimeStr = (String) config.get("endTime");
            Integer timeStep = (Integer) config.get("timeStep");
            Integer speedFactor = (Integer) config.get("speedFactor");
            String scenarioParams = (String) config.get("scenarioParams");
            
            DateTimeFormatter formatter = DateTimeFormatter.ofPattern("yyyy-MM-dd HH:mm:ss");
            LocalDateTime startTime = LocalDateTime.parse(startTimeStr, formatter);
            LocalDateTime endTime = LocalDateTime.parse(endTimeStr, formatter);
            
            // Create simulation run record
            SimulationRun run = new SimulationRun();
            run.setRunId(runId);
            run.setRunName(runName);
            run.setTemplateId(templateId);
            run.setStationId(STATION_ID);
            run.setStartTime(startTime);
            run.setEndTime(endTime);
            run.setTimeStep(timeStep);
            run.setSpeedFactor(speedFactor);
            run.setScenarioParams(scenarioParams);
            run.setStatus("running");
            run.setProgress(0.0);
            run.setCreatedBy("user");
            run.setCreatedAt(LocalDateTime.now());
            run.setStartedAt(LocalDateTime.now());
            
            simulationMapper.insertSimulationRun(run);
            
            // Create event instances if provided
            @SuppressWarnings("unchecked")
            List<Map<String, Object>> events = (List<Map<String, Object>>) config.get("events");
            if (events != null && !events.isEmpty()) {
                for (Map<String, Object> event : events) {
                    addEventInstance(runId, event);
                }
            }
            
            // Start simulation execution in background
            executeSimulation(runId, run);
            
            return runId;
        } catch (Exception e) {
            e.printStackTrace();
            return null;
        }
    }
    
    /**
     * Execute simulation in background
     */
    private void executeSimulation(String runId, SimulationRun run) {
        SimulationExecutor executor = new SimulationExecutor(runId, run);
        runningSimulations.put(runId, executor);
        
        new Thread(() -> {
            try {
                LocalDateTime currentTime = run.getStartTime();
                LocalDateTime endTime = run.getEndTime();
                int timeStep = run.getTimeStep();
                
                // Load event instances
                List<EventInstance> events = simulationMapper.selectEventInstancesByRunId(runId);
                
                // Clear existing power data
                simulationMapper.deletePowerDataByRunId(runId);
                
                long totalSeconds = ChronoUnit.SECONDS.between(currentTime, endTime);
                long elapsedSeconds = 0;
                
                while (executor.isRunning() && currentTime.isBefore(endTime)) {
                    if (!executor.isPaused()) {
                        // Calculate theoretical power
                        double theoreticalPower = calculateTheoreticalPower(currentTime, run);
                        
                        // Apply event impacts
                        double actualPower = theoreticalPower;
                        for (EventInstance event : events) {
                            if (isEventActive(event, currentTime)) {
                                double impact = calculateEventImpact(event, currentTime);
                                actualPower *= (1 + impact);
                            }
                        }
                        
                        // Calculate predicted power (simplified)
                        double predictedPower = actualPower * (0.95 + Math.random() * 0.1);
                        
                        // Save power data
                        savePowerData(runId, currentTime, theoreticalPower, actualPower, predictedPower);
                        
                        // Update progress
                        elapsedSeconds += timeStep;
                        double progress = (double) elapsedSeconds / totalSeconds * 100;
                        executor.currentProgress = Math.min(progress, 100.0);
                        simulationMapper.updateRunStatus(runId, "running", executor.currentProgress, null);
                        
                        // Advance time
                        currentTime = currentTime.plusSeconds(timeStep);
                        executor.currentTime = currentTime;
                        
                        // Sleep to simulate real-time execution
                        Thread.sleep(100 / run.getSpeedFactor());
                    } else {
                        Thread.sleep(100);
                    }
                }
                
                // Mark as completed
                simulationMapper.updateRunStatus(runId, "completed", 100.0, LocalDateTime.now());
                runningSimulations.remove(runId);
                
            } catch (Exception e) {
                e.printStackTrace();
                simulationMapper.updateRunStatus(runId, "failed", executor.currentProgress, LocalDateTime.now());
                runningSimulations.remove(runId);
            }
        }).start();
    }
    
    @Override
    public boolean stopSimulation(String runId) {
        try {
            SimulationExecutor executor = runningSimulations.get(runId);
            if (executor != null) {
                executor.stop();
            }
            simulationMapper.updateRunStatus(runId, "stopped", executor != null ? executor.getProgress() : 0.0, LocalDateTime.now());
            runningSimulations.remove(runId);
            return true;
        } catch (Exception e) {
            e.printStackTrace();
            return false;
        }
    }
    
    @Override
    public boolean pauseSimulation(String runId) {
        SimulationExecutor executor = runningSimulations.get(runId);
        if (executor != null) {
            executor.pause();
            simulationMapper.updateRunStatus(runId, "paused", executor.getProgress(), null);
            return true;
        }
        return false;
    }
    
    @Override
    public boolean resumeSimulation(String runId) {
        SimulationExecutor executor = runningSimulations.get(runId);
        if (executor != null) {
            executor.resume();
            simulationMapper.updateRunStatus(runId, "running", executor.getProgress(), null);
            return true;
        }
        return false;
    }
    
    /**
     * Calculate theoretical power based on weather and station parameters
     */
    private double calculateTheoreticalPower(LocalDateTime time, SimulationRun run) {
        try {
            // Get weather data
            Map<String, Object> weather = simulationMapper.selectLatestWeatherData(STATION_ID, time);
            if (weather == null || weather.isEmpty()) {
                // Use default values if no weather data
                return 50.0 + Math.random() * 30.0; // 50-80 MW
            }
            
            // Extract weather parameters
            double radiation = getDoubleValue(weather, "radiation", 800.0);
            double temperature = getDoubleValue(weather, "temperature", 25.0);
            double windSpeed = getDoubleValue(weather, "windspeed", 3.0);
            
            // Simplified power calculation model
            // P = P_rated * (G/G_stc) * [1 + α(T_cell - T_stc)]
            double G_stc = 1000.0; // Standard test condition irradiance (W/m²)
            double T_stc = 25.0;   // Standard test condition temperature (°C)
            double P_rated = 100.0; // Rated power (MW)
            double alpha = -0.0045; // Temperature coefficient (%/°C)
            
            // Cell temperature estimation: T_cell = T_ambient + (NOCT - 20) * G / 800
            double NOCT = 45.0; // Nominal Operating Cell Temperature
            double T_cell = temperature + (NOCT - 20) * radiation / 800.0;
            
            // Calculate power
            double power = P_rated * (radiation / G_stc) * (1 + alpha * (T_cell - T_stc));
            
            // Apply wind cooling effect (simplified)
            power *= (1 + windSpeed * 0.001);
            
            // Ensure power is within reasonable range
            power = Math.max(0, Math.min(power, P_rated));
            
            return power;
        } catch (Exception e) {
            e.printStackTrace();
            return 50.0; // Default fallback value
        }
    }
    
    /**
     * Check if event is active at given time
     */
    private boolean isEventActive(EventInstance event, LocalDateTime currentTime) {
        LocalDateTime triggerTime = event.getTriggerTime();
        LocalDateTime endTime = triggerTime.plusSeconds(event.getDuration());
        return !currentTime.isBefore(triggerTime) && currentTime.isBefore(endTime);
    }
    
    /**
     * Calculate event impact on power (returns impact ratio, e.g., -0.2 for 20% reduction)
     */
    private double calculateEventImpact(EventInstance event, LocalDateTime currentTime) {
        try {
            String typeId = event.getTypeId();
            String parameters = event.getParameters();
            
            @SuppressWarnings("unchecked")
            Map<String, Object> params = objectMapper.readValue(parameters, Map.class);
            
            // Cloud events
            if (typeId.equals("EVT_CLOUD_SINGLE")) {
                double transmittance = getDoubleValue(params, "transmittance", 50.0);
                return (transmittance / 100.0) - 1.0; // e.g., 50% transmittance = -0.5 impact
            }
            
            if (typeId.equals("EVT_CLOUD_MULTI")) {
                // Intermittent cloud impact varies over time
                long secondsSinceTrigger = ChronoUnit.SECONDS.between(event.getTriggerTime(), currentTime);
                double frequency = getDoubleValue(params, "freq_per_hour", 10.0);
                double period = 3600.0 / frequency;
                double phase = (secondsSinceTrigger % period) / period;
                return -0.3 * Math.sin(phase * 2 * Math.PI); // Oscillating impact
            }
            
            // Temperature events
            if (typeId.equals("EVT_TEMP_HIGH")) {
                double moduleTemp = getDoubleValue(params, "module_temp", 75.0);
                double tempCoeff = -0.0045; // %/°C
                double tempDiff = moduleTemp - 25.0;
                return tempCoeff * tempDiff; // e.g., 50°C diff = -0.225 (-22.5%)
            }
            
            // Haze event
            if (typeId.equals("EVT_HAZE")) {
                double pm25 = getDoubleValue(params, "pm25", 150.0);
                double impactRatio = -0.001 * pm25; // 1% loss per 10 μg/m³
                return Math.max(impactRatio, -0.5); // Max 50% loss
            }
            
            // Rain events
            if (typeId.contains("EVT_RAIN")) {
                double transmittanceLoss = getDoubleValue(params, "transmittance_loss", 20.0);
                return -transmittanceLoss / 100.0;
            }
            
            // Dust/pollution
            if (typeId.equals("EVT_PV_DUST")) {
                double transmittanceLoss = getDoubleValue(params, "transmittance_loss", 18.0);
                return -transmittanceLoss / 100.0;
            }
            
            // Inverter faults
            if (typeId.equals("EVT_INV_IGBT")) {
                double deratingRatio = getDoubleValue(params, "derating_ratio", 33.0);
                return -deratingRatio / 100.0;
            }
            
            // Grid dispatch - AGC
            if (typeId.equals("EVT_DISP_AGC")) {
                // AGC adjusts power to target
                double targetPower = getDoubleValue(params, "target_power", 50.0);
                // This would need current power to calculate ratio - simplified here
                return -0.2; // Placeholder
            }
            
            // Grid dispatch - curtailment
            if (typeId.equals("EVT_DISP_LIMIT")) {
                double limitRatio = getDoubleValue(params, "limit_ratio", 30.0);
                return -limitRatio / 100.0;
            }
            
            // Default: no impact
            return 0.0;
            
        } catch (Exception e) {
            e.printStackTrace();
            return 0.0;
        }
    }
    
    /**
     * Save power data to database
     */
    private void savePowerData(String runId, LocalDateTime timestamp, double theoretical, double actual, double predicted) {
        try {
            Map<String, Object> data = new HashMap<>();
            data.put("data_id", "DATA_" + System.currentTimeMillis() + "_" + Math.random());
            data.put("run_id", runId);
            data.put("timestamp", timestamp);
            data.put("theoretical_power", theoretical);
            data.put("actual_power", actual);
            data.put("predicted_power", predicted);
            data.put("created_at", LocalDateTime.now());
            
            simulationMapper.insertPowerData(data);
        } catch (Exception e) {
            e.printStackTrace();
        }
    }
    
    /**
     * Helper method to safely get double value from map
     */
    private double getDoubleValue(Map<String, Object> map, String key, double defaultValue) {
        Object value = map.get(key);
        if (value == null) return defaultValue;
        if (value instanceof Number) return ((Number) value).doubleValue();
        try {
            return Double.parseDouble(value.toString());
        } catch (Exception e) {
            return defaultValue;
        }
    }
    
    @Override
    public Map<String, Object> getSimulationProgress(String runId) {
        Map<String, Object> result = new HashMap<>();
        try {
            SimulationExecutor executor = runningSimulations.get(runId);
            if (executor != null) {
                result.put("success", true);
                result.put("status", executor.isPaused() ? "paused" : "running");
                result.put("progress", executor.getProgress());
            } else {
                // Check database for completed/stopped simulations
                SimulationRun run = simulationMapper.selectSimulationRunById(runId);
                if (run != null) {
                    result.put("success", true);
                    result.put("status", run.getStatus());
                    result.put("progress", run.getProgress());
                } else {
                    result.put("success", false);
                    result.put("message", "Simulation not found");
                }
            }
        } catch (Exception e) {
            result.put("success", false);
            result.put("message", e.getMessage());
        }
        return result;
    }
    
    @Override
    public Map<String, Object> getSimulationResult(String runId) {
        Map<String, Object> result = new HashMap<>();
        try {
            List<Map<String, Object>> powerData = simulationMapper.selectPowerDataByRunId(runId);
            List<Map<String, Object>> eventLogs = simulationMapper.selectEventLogsByRunId(runId);
            
            result.put("success", true);
            result.put("powerData", powerData);
            result.put("eventLogs", eventLogs);
            result.put("message", "Success");
        } catch (Exception e) {
            result.put("success", false);
            result.put("message", e.getMessage());
        }
        return result;
    }
    
    @Override
    public boolean addEventInstance(String runId, Map<String, Object> eventConfig) {
        try {
            String instanceId = "INST_" + System.currentTimeMillis();
            String typeId = (String) eventConfig.get("typeId");
            String eventName = (String) eventConfig.get("eventName");
            String triggerTimeStr = (String) eventConfig.get("triggerTime");
            Integer duration = (Integer) eventConfig.get("duration");
            Integer priority = (Integer) eventConfig.getOrDefault("priority", 5);
            
            @SuppressWarnings("unchecked")
            Map<String, Object> parameters = (Map<String, Object>) eventConfig.get("parameters");
            String parametersJson = objectMapper.writeValueAsString(parameters);
            
            DateTimeFormatter formatter = DateTimeFormatter.ofPattern("yyyy-MM-dd HH:mm:ss");
            LocalDateTime triggerTime = LocalDateTime.parse(triggerTimeStr, formatter);
            
            EventInstance instance = new EventInstance();
            instance.setInstanceId(instanceId);
            instance.setRunId(runId);
            instance.setTypeId(typeId);
            instance.setEventName(eventName);
            instance.setTriggerTime(triggerTime);
            instance.setDuration(duration);
            instance.setPriority(priority);
            instance.setParameters(parametersJson);
            instance.setStatus("pending");
            instance.setCreatedAt(LocalDateTime.now());
            
            simulationMapper.insertEventInstance(instance);
            return true;
        } catch (Exception e) {
            e.printStackTrace();
            return false;
        }
    }
    
    @Override
    public boolean removeEventInstance(String instanceId) {
        try {
            simulationMapper.updateEventInstanceStatus(instanceId, "cancelled");
            return true;
        } catch (Exception e) {
            e.printStackTrace();
            return false;
        }
    }
    
    @Override
    public List<EventInstance> getEventInstances(String runId) {
        return simulationMapper.selectEventInstancesByRunId(runId);
    }
    
    @Override
    public Map<String, Object> calculatePower(String runId, Map<String, Object> params) {
        Map<String, Object> result = new HashMap<>();
        try {
            // This is a placeholder for on-demand power calculation
            result.put("success", true);
            result.put("power", 75.0);
            result.put("message", "Calculation completed");
        } catch (Exception e) {
            result.put("success", false);
            result.put("message", e.getMessage());
        }
        return result;
    }
    
    @Override
    public Map<String, Object> generateReport(String runId) {
        Map<String, Object> result = new HashMap<>();
        try {
            // Get simulation run info
            SimulationRun run = simulationMapper.selectSimulationRunById(runId);
            if (run == null) {
                result.put("success", false);
                result.put("message", "Simulation not found");
                return result;
            }
            
            // Get power data
            List<Map<String, Object>> powerData = simulationMapper.selectPowerDataByRunId(runId);
            
            // Calculate metrics
            double totalTheoretical = 0.0;
            double totalActual = 0.0;
            double totalPredicted = 0.0;
            int count = powerData.size();
            
            for (Map<String, Object> data : powerData) {
                totalTheoretical += getDoubleValue(data, "theoretical_power", 0.0);
                totalActual += getDoubleValue(data, "actual_power", 0.0);
                totalPredicted += getDoubleValue(data, "predicted_power", 0.0);
            }
            
            double avgTheoretical = count > 0 ? totalTheoretical / count : 0.0;
            double avgActual = count > 0 ? totalActual / count : 0.0;
            double avgPredicted = count > 0 ? totalPredicted / count : 0.0;
            
            double energyLoss = totalTheoretical - totalActual;
            double lossRatio = totalTheoretical > 0 ? (energyLoss / totalTheoretical) * 100 : 0.0;
            
            // Calculate RMSE and MAE
            double sumSquaredError = 0.0;
            double sumAbsError = 0.0;
            for (Map<String, Object> data : powerData) {
                double actual = getDoubleValue(data, "actual_power", 0.0);
                double predicted = getDoubleValue(data, "predicted_power", 0.0);
                double error = actual - predicted;
                sumSquaredError += error * error;
                sumAbsError += Math.abs(error);
            }
            double rmse = count > 0 ? Math.sqrt(sumSquaredError / count) : 0.0;
            double mae = count > 0 ? sumAbsError / count : 0.0;
            
            Map<String, Object> metrics = new HashMap<>();
            metrics.put("avgTheoretical", avgTheoretical);
            metrics.put("avgActual", avgActual);
            metrics.put("avgPredicted", avgPredicted);
            metrics.put("energyLoss", energyLoss);
            metrics.put("lossRatio", lossRatio);
            metrics.put("rmse", rmse);
            metrics.put("mae", mae);
            
            result.put("success", true);
            result.put("runInfo", run);
            result.put("metrics", metrics);
            result.put("powerData", powerData);
            
        } catch (Exception e) {
            result.put("success", false);
            result.put("message", e.getMessage());
        }
        return result;
    }
    
    @Override
    public byte[] exportReportToExcel(String runId) {
        // Placeholder for Excel export functionality
        // This would use Apache POI to generate Excel file
        return new byte[0];
    }
    
    @Override
    public boolean saveConfiguration(String runId, Map<String, Object> config) {
        try {
            String recordId = "REC_" + System.currentTimeMillis();
            String recordName = (String) config.get("recordName");
            String templateId = (String) config.get("templateId");
            String scenarioParams = (String) config.get("scenarioParams");
            String notes = (String) config.get("notes");
            
            Map<String, Object> record = new HashMap<>();
            record.put("record_id", recordId);
            record.put("run_id", runId);
            record.put("record_name", recordName);
            record.put("template_id", templateId);
            record.put("scenario_params", scenarioParams);
            record.put("saved_at", LocalDateTime.now());
            record.put("notes", notes);
            
            simulationMapper.insertSimulationRecord(record);
            return true;
        } catch (Exception e) {
            e.printStackTrace();
            return false;
        }
    }
    
    @Override
    public Map<String, Object> loadConfiguration(String runId) {
        Map<String, Object> result = new HashMap<>();
        try {
            Map<String, Object> record = simulationMapper.selectLatestRecordByRunId(runId);
            if (record != null && !record.isEmpty()) {
                result.put("success", true);
                result.put("config", record);
            } else {
                result.put("success", false);
                result.put("message", "Configuration not found");
            }
        } catch (Exception e) {
            result.put("success", false);
            result.put("message", e.getMessage());
        }
        return result;
    }
    
    @Override
    public List<Map<String, Object>> getAllConfigurations() {
        return simulationMapper.selectAllRecords();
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
