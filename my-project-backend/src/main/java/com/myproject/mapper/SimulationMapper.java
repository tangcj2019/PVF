package com.myproject.mapper;

import com.myproject.entity.*;
import org.apache.ibatis.annotations.Mapper;
import org.apache.ibatis.annotations.Param;

import java.time.LocalDateTime;
import java.util.List;
import java.util.Map;

/**
 * Simulation Mapper Interface
 */
@Mapper
public interface SimulationMapper {
    
    // Scenario Templates
    List<ScenarioTemplate> selectAllScenarios();
    ScenarioTemplate selectScenarioById(@Param("templateId") String templateId);
    List<ScenarioParameter> selectScenarioParameters(@Param("templateId") String templateId);
    
    // Event Types
    List<EventType> selectRootEventTypes();
    List<EventType> selectEventTypesByParentId(@Param("parentId") String parentId);
    EventType selectEventTypeById(@Param("typeId") String typeId);
    List<EventParameter> selectEventParameters(@Param("typeId") String typeId);
    
    // Simulation Runs
    int insertSimulationRun(SimulationRun run);
    int updateSimulationRun(SimulationRun run);
    SimulationRun selectSimulationRunById(@Param("runId") String runId);
    int updateRunStatus(@Param("runId") String runId, @Param("status") String status, 
                       @Param("progress") Double progress, @Param("completedAt") LocalDateTime completedAt);
    
    // Event Instances
    int insertEventInstance(EventInstance instance);
    List<EventInstance> selectEventInstancesByRunId(@Param("runId") String runId);
    int updateEventInstanceStatus(@Param("instanceId") String instanceId, @Param("status") String status);
    
    // Event Logs
    int insertEventLog(Map<String, Object> log);
    List<Map<String, Object>> selectEventLogsByRunId(@Param("runId") String runId);
    
    // Power Data
    int insertPowerData(Map<String, Object> data);
    List<Map<String, Object>> selectPowerDataByRunId(@Param("runId") String runId);
    int deletePowerDataByRunId(@Param("runId") String runId);
    
    // Calculation Parameters
    Map<String, Object> selectCalcParasByRunId(@Param("runId") String runId);
    int insertCalcParas(Map<String, Object> params);
    int updateCalcParas(Map<String, Object> params);
    
    // Simulation Records
    int insertSimulationRecord(Map<String, Object> record);
    Map<String, Object> selectLatestRecordByRunId(@Param("runId") String runId);
    List<Map<String, Object>> selectAllRecords();
    
    // Weather Data (from front_measure_weather)
    Map<String, Object> selectLatestWeatherData(@Param("stationId") String stationId, 
                                                @Param("timestamp") LocalDateTime timestamp);
    
    // Power Stations
    Map<String, Object> selectPowerStationById(@Param("stationId") String stationId);
}
