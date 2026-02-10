QT += core widgets sql gui network xml concurrent
QT += 3dcore 3drender 3dinput 3dextras


CONFIG += c++17 console
CONFIG+= utf8_source
QT += charts network

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets
# 包含QXlsx库
include(qxlsx/qtxlsx.pri)
INCLUDEPATH += $$PWD/qxlsx
DEPENDPATH += $$PWD/qxlsx

TARGET = debugpvf_tool
TEMPLATE = app
CONFIG += console
INCLUDEPATH += include\

# 源文件
SOURCES += \
    main.cpp \
    mainwindow.cpp \
    src/scene3dmanager.cpp \
    src/core_data_model.cpp \
    src/core_calculation_engine.cpp \
    src/db_manager.cpp \
    src/db_mysql_mng.cpp \
    src/config_manager.cpp \
    src/main_dlg.cpp \
    src/debug_steps_dlg.cpp \
    src/load_forecast_weather_dlg.cpp \
    src/load_measure_data_dlg.cpp \
    src/calc_used_weather_dlg.cpp \
    src/calc_preliminary_power_dlg.cpp \
    src/calc_evaluation_weather_dlg.cpp \
    src/calc_evaluation_power_dlg.cpp \
    src/calc_evaluate_dlg.cpp\
    src/dispatch_upload_dlg.cpp \
    src/config_sys_dlg.cpp \
    src/config_calc_paras_dlg.cpp \
    src/check_hisdbtables_dlg.cpp\
    src/physical_model_generator.cpp \
    src/sunriseset.cpp\
    src/pvpowercalculator.cpp\
    src/irradiancecalculator.cpp\
    src/indicatorcalculator.cpp\
    src/util_file.cpp \
    src/util_plot.cpp\
    src/mysqlchecker.cpp\
    src/runfill_fmeteorandpower.cpp\
    src/runfill_measure.cpp\
    src/logger.cpp\
    src/table_schema.cpp\
    src/sql_schema_parser.cpp\
    src/data_deduplication_engine.cpp\
    src/pvfsim_attrandcompare_dlg.cpp\
    src/pvfsim_configandexe_dlg.cpp\
    src/pvfsim_configandexe_dlg_3d.cpp\
    src/pvfsim_configandexe_dlg_events.cpp\
    src/pvfsim_configandexe_dlg_report.cpp\
    src/pvfsim_configandexe_dlg_storage.cpp\
    src/pvfsim_configandexe_dlg_scenario.cpp\
    src/pvfsim_resultandmng_dlg.cpp\
    src/config_scheduler_dlg.cpp\
    src/config_ftp_http_dlg.cpp\
    src/ftpdownloader.cpp
  

# 头文件
HEADERS += \
    mainwindow.h \
    include/core_data_model.h \
    include/core_calculation_engine.h \
    include/db_manager.h \
    include/db_mysql_mng.h \
    include/config_manager.h \
    include/main_dlg.h \
    include/debug_steps_dlg.h \
    include/load_forecast_weather_dlg.h \
    include/load_measure_data_dlg.h \
    include/calc_used_weather_dlg.h \
    include/calc_preliminary_power_dlg.h \
    include/calc_evaluation_weather_dlg.h \
    include/calc_evaluation_power_dlg.h \
    include/calc_evaluate_dlg.h\
    include/dispatch_upload_dlg.h \
    include/config_sys_dlg.h \
    include/config_calc_paras_dlg.h \
    include/check_hisdbtables_dlg.h\
    include/physical_model_generator.h \
    include/sunriseset.h\
    include/pvpowercalculator.h\
    include/irradiancecalculator.h\
    include/indicatorcalculator.h\
    include/util_file.h \
    include/util_plot.h\
    include/database_config_interface.h\
    include/mysqlchecker.h\
    include/runfill_fmeteorandpower.h\
    include/runfill_measure.h\
    include/logger.h\
    include/table_schema.h\
    include/sql_schema_parser.h\
    include/data_deduplication_engine.h\
    include/pvfsim_attrandcompare_dlg.h\
    include/pvfsim_configandexe_dlg.h\
    include/pvfsim_resultandmng_dlg.h\
    include/config_scheduler_dlg.h\
    include/config_ftp_http_dlg.h\
    include/ftpdownloader.h \
    include/scene3dmanager.h

# UI文件
FORMS += \
    mainwindow.ui \
    ui/main_dlg.ui \
    ui/debug_steps_dlg.ui \
    ui/load_forecast_weather_dlg.ui \
    ui/load_measure_data_dlg.ui \
    ui/calc_used_weather_dlg.ui \
    ui/calc_preliminary_power_dlg.ui \
    ui/calc_evaluation_weather_dlg.ui \
    ui/calc_evaluation_power_dlg.ui \
    ui/calc_evaluate_dlg.ui\
    ui/dispatch_upload_dlg.ui \
    ui/config_sys_dlg.ui \
    ui/config_calc_paras_dlg.ui \
    ui/check_hisdbtables_dlg.ui\
    ui/pvfsim_attrandcompare_dlg.ui\
    ui/pvfsim_configandexe_dlg.ui\
    ui/pvfsim_resultandmng_dlg.ui\
    ui/config_scheduler_dlg.ui\
    ui/config_ftp_http_dlg.ui

# 部署设置
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
