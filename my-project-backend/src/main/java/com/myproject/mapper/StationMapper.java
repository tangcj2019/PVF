package com.myproject.mapper;

import com.myproject.entity.StationBasicInfo;
import org.apache.ibatis.annotations.Mapper;
import org.apache.ibatis.annotations.Param;
import java.util.List;

@Mapper
public interface StationMapper {
    List<StationBasicInfo> selectAllStations();
    StationBasicInfo selectStationById(@Param("stationId") String stationId);
    int insertStation(StationBasicInfo station);
    int updateStation(StationBasicInfo station);
    int deleteStation(@Param("stationId") String stationId);
    List<String> selectAllRegions();
}
