#ifndef IRRADIANCECALCULATOR_H
#define IRRADIANCECALCULATOR_H

#include <QObject>
#include <cmath>
#include <QtMath>
#include <QDateTime>

// Cloud cover correction factor calculator class
class CloudCoverCalculator {
public:
    // Calculate cloud correction factor and apply to solar radiation intensity
    static double calculateCloudCorrectedRadiation(
        double totalRadiation,      // Uncorrected solar radiation intensity (W/m²)
        double totalCloudCover,     // Total cloud cover (1-10 scale)
        double thinCloudCover,      // Thin cloud cover (1-10 scale)
        double thickCloudCover,     // Thick cloud cover (1-10 scale)
        double solarElevationAngle  // Solar elevation angle (radians)
    ) {
        // Input validation
        if (totalCloudCover < 0 || thinCloudCover < 0 || thickCloudCover < 0 ||
            thinCloudCover + thickCloudCover > totalCloudCover ||
            totalCloudCover > 10 || solarElevationAngle < 0) {
            // Invalid input, return original radiation intensity or 0, can be adjusted as needed
            return totalRadiation;
        }

        // Calculate the ratio of thin and thick cloud cover to total cloud cover
        double thinCloudRatio = (totalCloudCover > 0) ? thinCloudCover / totalCloudCover : 0;
        double thickCloudRatio = (totalCloudCover > 0) ? thickCloudCover / totalCloudCover : 0;

        // Calculate thin and thick cloud correction factors
        double thinCloudCorrection = calculateThinCloudCorrection(thinCloudRatio, solarElevationAngle);
        double thickCloudCorrection = calculateThickCloudCorrection(thickCloudRatio, solarElevationAngle);

        // Calculate total cloud correction factor
        double cloudCorrectionFactor =
            (1 - thinCloudRatio) * thinCloudCorrection +
            (1 - thickCloudRatio) * thickCloudCorrection;

        // Apply correction factor
        return totalRadiation * cloudCorrectionFactor;
    }
private:
    // Calculate thin cloud correction factor (thin clouds have less attenuation, correction factor close to 1)
    static double calculateThinCloudCorrection(double thinCloudRatio, double solarElevationAngle) {
        // Use empirical formula or lookup table to calculate thin cloud correction factor
        // Here using a simplified formula: correction factor = 1 - thin cloud ratio * weakening factor
        // Weakening factor is related to solar elevation angle, higher angle means less attenuation
        double weakeningFactor = 0.25 * (1 - std::sin(solarElevationAngle));
        return 1 - thinCloudRatio * weakeningFactor;
    }

    // Calculate thick cloud correction factor (thick clouds have more attenuation, smaller correction factor)
    static double calculateThickCloudCorrection(double thickCloudRatio, double solarElevationAngle) {
        // Use empirical formula or lookup table to calculate thick cloud correction factor
        // Here using a simplified formula: correction factor = 1 - thick cloud ratio * weakening factor
        // Thick cloud weakening factor is larger and related to solar elevation angle
        double weakeningFactor = 0.7 * (1 - std::sin(solarElevationAngle));
        return 1 - thickCloudRatio * weakeningFactor;
    }
};

class IrradianceCalculator : public QObject
{
    Q_OBJECT
public:
    explicit IrradianceCalculator(QObject *parent = nullptr);
    ~IrradianceCalculator();

    // Input parameter structure
    struct InputParams {
        double Ib;     // Horizontal direct irradiance [kWh/m²]
        double Ibeta;  // Tilted surface direct irradiance [kWh/m²]
        double Rb;     // Ratio of hourly direct radiation on tilted surface to horizontal surface
        double IH;     // Horizontal total irradiance [kWh/m²]
        double rho;    // Ground reflectance
        double beta;   // Module tilt angle [°]
        double Id;     // Horizontal diffuse irradiance [kWh/m²]

        double theta;  // Solar incidence angle on tilted surface [°]
        double thetaz; // Solar zenith angle
        double I0;     // Extraterrestrial solar irradiance [kWh/m²]

        double phi;    // Local latitude [°]
        double gamma;  // Module azimuth angle [°]
        double omega;  // Hour angle [°]
        int n;         // Day of year

        bool useHayModel;
    };

    // Calculation results structure
    struct CalculationResults {
        double LiuJordan;   // Liu and Jordan model result
        double Hay;         // Hay model result

        double delta;       // Formula C.7: Solar declination angle
        double thetaz;      // Formula C.6: Solar zenith angle costhetaz
        double costheta;    // Formula C.5: Solar incidence angle costheta
        double Rb;          // Formula C.3: Direct radiation ratio Rb
        double fHer;        // Formula C.4: Sky clearness factor fHer

        double cosbeta;     // Formula C.8: PV module tilt angle formula
        double RbC9;        // Formula C.9: PV module tilt angle formula
    };

    // Add missing member variables
    QDateTime m_sunrisedatetime;
    QDateTime m_sunsetdatetime;
    double m_directRadiation;
    double m_longitude_val;
    double m_latitude_val;
    double m_localMeridian;
    unsigned int m_day;
    unsigned int m_hour;
    unsigned int m_minute;
    unsigned int m_padType;
    double m_installAngle;
    double m_reflectance;
    double m_plateAzimuth;

    // Add these function declarations
    double IDH(unsigned int day, double latitude, double longitude, double localMeridian, unsigned int hour, unsigned int minute);
    double IBH(double latitude, double longitude, double localMeridian, unsigned int hour, unsigned int minute, unsigned int day);
    double directInsolation1(double latitude, double longitude, double localMeridian, unsigned int hour, unsigned int minute, unsigned int day, double installAngle, double plateAzimuth);
    double scatteringIntensity1(unsigned int day, double latitude, double longitude, double localMeridian, unsigned int hour, unsigned int minute, double installAngle);
    double diffuseRadiation1(double latitude, double longitude, double localMeridian, unsigned int hour, unsigned int minute, unsigned int day, double installAngle, double reflectance);
    double scatteringIntensity2(double latitude, double longitude, double localMeridian, unsigned int hour, unsigned int minute, unsigned int day);
    double diffuseRadiation2(double reflectance, unsigned int day, double latitude, double longitude, double localMeridian, unsigned int hour, unsigned int minute);
    double directInsolation3(double latitude, double longitude, double localMeridian, unsigned int hour, unsigned int minute, unsigned int day);
    double scatteringIntensity3(double latitude, double longitude, double localMeridian, unsigned int hour, unsigned int minute, unsigned int day);
    double diffuseRadiation3(double reflectance, unsigned int day, double latitude, double longitude, double localMeridian, unsigned int hour, unsigned int minute);

    // Set calculation parameters
    void setLatitude(double value);
    void setLongitude(double value);
    void setPVModuleTilt(double value);
    void setPVModuleAzimuth(double value);
    void setHeight(double value);
    void setAzimuth(double value);
    void setZenithAngle(double value);
    void setIncidenceAngle(double value);
    void setDeclination(double value);
    void setHourAngle(double value);
    void setDayOfYear(int value);
    void setAlbedo(double value);
    void setBifacialFactor(double value);
    void setIrradiance(double value);
    void setArea(double value);
    void useHayModel(bool value);
    void setCoefficients(double a, double b, double c);
    void setCorrectionFactors(double f1, double f2, double f3);
    double calculate(QString cal_ill_type, double d_illdb, double d_scatter);

    double pi = M_PI;

    // Calculate B value (radians)
    double B(unsigned int day) const {
        double m = (360.0) * (day - 81) / 364.0;
        return (m * pi) / 180.0;
    }

    // Calculate E value (minutes)
    double E(unsigned int day) const {
        double b = B(day);
        return (9.87 * sin(2 * b) - 7.53 * cos(b) - 1.5 * sin(b));
    }

    // Calculate solar time (decimal)
    double sunTime(unsigned int day, double longitude, double localMeridian, unsigned int hour, unsigned int minute) const {
        double e = E(day);
        double m1 = 4 * (localMeridian - longitude) + e + minute;
        return hour + m1 / 60.0;
    }

    // Calculate hour angle (radians)
    double timeAngle(unsigned int day, double longitude, double localMeridian, unsigned int hour, unsigned int minute) const {
        double _sunTime = sunTime(day, longitude, localMeridian, hour, minute);
        double m = 15 * (12 - _sunTime);
        return qDegreesToRadians(m);
    }

    // Calculate solar declination (radians)
    double declination(unsigned int day) const {
        double m1 = (360.0 * pi * (day - 81)) / (365.0 * 180.0);
        double m = 23.45 * sin(m1);
        return qDegreesToRadians(m);
    }

    // Calculate solar elevation angle (radians)
    double heightAngle(double latitude, double longitude, double localMeridian, unsigned int hour, unsigned int minute, unsigned int day) const {
        double _timeAngle = timeAngle(day, longitude, localMeridian, hour, minute);
        double _declination = declination(day);
        double m = qDegreesToRadians(latitude);
        return asin(cos(m) * cos(_declination) * cos(_timeAngle) + sin(m) * sin(_declination));
    }

    // Calculate solar azimuth angle (radians)
    double azimuthAngle(unsigned int day, double longitude, double localMeridian, unsigned int hour, unsigned int minute, double latitude) const {
        double _declination = declination(day);
        double _timeAngle = timeAngle(day, longitude, localMeridian, hour, minute);
        double _heightAngle = heightAngle(latitude, longitude, localMeridian, hour, minute, day);
        return asin(sin(_declination) * sin(_timeAngle) / cos(_heightAngle));
    }

    // Extraterrestrial solar irradiance
    double outerSunshine(unsigned int day) const {
        double m = (360.0 * pi * (day - 275)) / (365.0 * 180.0);
        return (1160.0 + 75.0 * sin(m));
    }

    // Calculate optical depth
    double opticalDepth(unsigned int day) const {
        double m = (360.0 * pi * (day - 100)) / (180.0 * 365.0);
        return (0.174 + 0.035 * sin(m));
    }

    // Air mass
    double airMass(double latitude, double longitude, double localMeridian, unsigned int hour, unsigned int minute, unsigned int day) const {
        double _heightAngle = heightAngle(latitude, longitude, localMeridian, hour, minute, day);
        return (1.0 / sin(_heightAngle));
    }

    // Sky scattering factor
    double scatteringFactor(unsigned int day) const {
        double m = (360.0 * pi * (day - 100)) / (365.0 * 180.0);
        return 0.095 + 0.04 * sin(m);
    }

    // IDH, Horizontal diffuse solar irradiance
    double IDH(double m_directRadiation, unsigned int day, double latitude, double longitude, double localMeridian, unsigned int hour, unsigned int minute) const {
        double _scatteringFactor = scatteringFactor(day);
        double _directRadiation = m_directRadiation;
        return _directRadiation * _scatteringFactor;
    }

    // IBH
    double IBH(double m_directRadiation, double latitude, double longitude, double localMeridian, unsigned int hour, unsigned int minute, unsigned int day) const {
        double _heightAngle = heightAngle(latitude, longitude, localMeridian, hour, minute, day);
        double _directRadiation = m_directRadiation;
        return _directRadiation * sin(_heightAngle);
    }

    // Incidence angle (radians)
    double incidentAngle(double installAngle, double latitude, double longitude, double localMeridian,
                        unsigned int hour, unsigned int minute, unsigned int day, double plateAzimuth) const {
        double _heightAngle = heightAngle(latitude, longitude, localMeridian, hour, minute, day);
        double _azimuthAngle = azimuthAngle(day, longitude, localMeridian, hour, minute, latitude);
        double _installAngle = qDegreesToRadians(installAngle);
        double _plateAzimuth = qDegreesToRadians(plateAzimuth);
        double m1 = (cos(_heightAngle)) * (cos(_azimuthAngle - _plateAzimuth)) * (sin(_installAngle));
        double m2 = (sin(_heightAngle)) * (cos(_installAngle));
        return acos(m1 + m2);
    }

    double directRadiation(double latitude, double longitude, double localMeridian, unsigned int hour, unsigned int minute, unsigned int day) {
        double _opticalDepth = opticalDepth(day);
        double _outerSunshine = outerSunshine(day);
        double _airMass = airMass(latitude, longitude, localMeridian, hour, minute, day);
        double m = (_opticalDepth) * (_airMass);
        return (_outerSunshine) / exp(m);
    }

    // Direct radiation (fixed installation) IBC1
    double directInsolation1(double m_directRadiation, double latitude, double longitude, double localMeridian, unsigned int hour, unsigned int minute, unsigned int day,
                            double installAngle, double plateAzimuth) const {
        double _directRadiation = m_directRadiation;
        double _incidentAngle = incidentAngle(installAngle, latitude, longitude, localMeridian, hour, minute, day, plateAzimuth);
        return _directRadiation * cos(_incidentAngle);
    }

    // Diffuse radiation (fixed installation), IDC1
    double scatteringIntensity1(double m_directRadiation, unsigned int day, double latitude, double longitude,
                                double localMeridian, unsigned int hour, unsigned int minute, double installAngle) const {
        double _IDH = IDH(m_directRadiation, day, latitude, longitude, localMeridian, hour, minute);
        double _installAngle = qDegreesToRadians(installAngle);
        return _IDH * ((1 + cos(_installAngle)) / 2);
    }

    // Diffuse radiation (fixed installation), IRC1
    double diffuseRadiation1(double m_directRadiation, double latitude, double longitude, double localMeridian,
                            unsigned int hour, unsigned int minute, unsigned int day, double installAngle, double reflectance) const {
        double _heightAngle = heightAngle(latitude, longitude, localMeridian, hour, minute, day);
        double _directRadiation = m_directRadiation;
        double _scatteringFactor = scatteringFactor(day);
        double _installAngle = qDegreesToRadians(installAngle);
        return reflectance * _directRadiation * (sin(_heightAngle) + _scatteringFactor) * (1 - cos(_installAngle)) / 2;
    }

    // Clear sky solar radiation intensity calculation function
    double calculateClearSkyRadiation(double I0, double K, double L, double alpha_s);

    // Cloudy sky solar radiation intensity calculation function
    double calculateCloudySkyRadiation(double It, double Cc);

    // 1.2 Calculate total irradiance on any fixed installation surface
    double fixed_irradiance(double Ib, double Ibeta, double Rb, double IH, double rho, double beta, double Id,
        double theta, double thetaz, double I0,
        double phi, double delta, double gamma, double omega, int n, bool useHayModel);

    // 1.3 Calculate total irradiance on dual-axis tracking PV array surface
    double double_axis_irradiance(double Ib, double Ibeta, double Rb, double IH, double rho, double beta, double Id,
        double theta, double thetaz, double I0,
        double phi, double delta, double gamma, double omega, int n, bool useHayModel);

    // 1.4 Calculate total irradiance on horizontal single-axis tracking PV array surface
    double horizontal_single_axis_irradiance(double Ib, double Ibeta, double Rb, double IH, double rho, double beta, double Id,
        double theta, double thetaz, double I0,
        double phi, double delta, double gamma, double omega, int n, bool useHayModel);

    // 1.5 Calculate total irradiance on tilted single-axis tracking PV array surface
    double tilted_single_axis_irradiance(double Ib, double Ibeta, double Rb, double IH, double rho, double beta, double Id,
        double theta, double thetaz, double I0,
        double phi, double delta, double gamma, double omega, int n, bool useHayModel);

    // 1.6 Calculate rear side reception of bifacial PV modules
    double calculateD1(double Al, double bif, double H, double A,
        double a, double b, double c);

public:
    // Calculation parameters
    double m_longitude;
    double m_phi;
    double m_beta;
    double m_gamma;
    double m_Hi;
    double m_azimuth;
    double m_thetaz;
    double m_costheta;
    double m_delta;
    double m_omega;
    int m_n;
    double m_rho;
    double m_bi;
    double m_IH;
    double m_A;
    bool m_useHayModel;

    // Calculation coefficients
    double m_a;
    double m_b;
    double m_c;

    // Correction factors
    double m_f1;
    double m_f2;
    double m_f3;

    // Test parameters
    double I0_test = 13;
    double K_test = 0.1;
    double L_test = 1.0;
    double alpha_s_test = 1.0;
    double Cc_test = 0.5;
    double It_test;

    // Ground average reflectance, tilt angle, sky clearness factor
    bool setModel(double p, double b, double f);
    // Calculate I0
    double calculate_I0(int n);

    // Calculate day of year
    bool isLeapYear(int year);
    int calculateDOY(int year, int month, int day);
    // Calculate solar declination angle
    double calculate_solar_declination(int n);

    // Calculate solar hour angle
    double calculateSolarHourAngle();

    // Convert degrees to radians
    double degreesToRadians(double degrees);

    double calculatetheory(QString cal_ill_type);

    double calculateComprehensiveRadiation(const QDateTime& timestamp, const QString& algorithmType);
    void setCalculationParameters(double latitude, double longitude,
                                                      double tiltAngle, double azimuthAngle,
                                                      double groundReflectance);


};

#endif // IRRADIANCECALCULATOR_H
