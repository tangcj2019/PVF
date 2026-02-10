package com.myproject.entity;
import java.time.LocalDateTime;

public class Fpower {
    private int id;

    public int getId() {
        return id;
    }

    public void setId(int id) {
        this.id = id;
    }

    public LocalDateTime getForecasttime() {
        return forecasttime;
    }

    public void setForecasttime(LocalDateTime forecasttime) {
        this.forecasttime = forecasttime;
    }

    public LocalDateTime getDatatime() {
        return datatime;
    }

    public void setDatatime(LocalDateTime datatime) {
        this.datatime = datatime;
    }

    public String getValuename() {
        return valuename;
    }

    public void setValuename(String valuename) {
        this.valuename = valuename;
    }

    public String getPowervalue() {
        return powervalue;
    }

    public void setPowervalue(String powervalue) {
        this.powervalue = powervalue;
    }

    public String getPowervaluelowerlimit() {
        return powervaluelowerlimit;
    }

    public void setPowervaluelowerlimit(String powervaluelowerlimit) {
        this.powervaluelowerlimit = powervaluelowerlimit;
    }

    public String getPowervalueupperlimit() {
        return powervalueupperlimit;
    }

    public void setPowervalueupperlimit(String powervalueupperlimit) {
        this.powervalueupperlimit = powervalueupperlimit;
    }

    private LocalDateTime forecasttime;
    private LocalDateTime datatime;
    private String valuename;
    private String powervalue;
    private String powervaluelowerlimit;
    private String powervalueupperlimit;


    @Override
    public String toString() {
        return "forecastpower{" +
                "id=" + id +
                ", forecasttime=" + forecasttime +
                ", datatime=" + datatime +
                ", valuename='" + valuename + '\'' +
                ", powervalue='" + powervalue + '\'' +
                ", powervaluelowerlimit='" + powervaluelowerlimit + '\'' +
                ", powervalueupperlimit='" + powervalueupperlimit + '\'' +
                '}';
    }
}
