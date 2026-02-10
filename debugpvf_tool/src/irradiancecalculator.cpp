#include "irradiancecalculator.h"
#include <QDebug>
#include <QTimeZone>
#include <cmath>
#include "sunriseset.h"

//const double PI = 3.14159265358979323846;
// Convert degrees to radians
double degreesToRadians(double degrees) {
    return degrees * PI / 180.0;
}

IrradianceCalculator::IrradianceCalculator(QObject *parent)
    : QObject(parent),
        m_phi(30.0),
        m_beta(30.0),
        m_gamma(0.0),
        m_Hi(45.0),
        m_azimuth(30.0),
        m_thetaz(45.0),
        m_costheta(20.0),
        m_delta(10.0),
        m_omega(30.0),
        m_n(180),
        m_rho(0.2),
        m_bi(0.7),
        m_IH(1.5),
        m_A(5.0),
        m_a(1.0),
        m_b(1.0),
        m_c(1.0),
        m_f1(1.0),
        m_f2(1.0),
        m_f3(1.0),
        m_useHayModel(true),
        // Initialize missing member variables
        m_directRadiation(0.0),
        m_longitude_val(0.0),
        m_latitude_val(0.0),
        m_localMeridian(0.0),
        m_day(0),
        m_hour(0),
        m_minute(0),
        m_padType(0),
        m_installAngle(0.0),
        m_reflectance(0.0),
        m_plateAzimuth(0.0)
{
}

IrradianceCalculator::~IrradianceCalculator()
{
}

void IrradianceCalculator::setLatitude(double value)
{
    m_phi = value;
}

void IrradianceCalculator::setLongitude(double value)
{
    m_longitude = value;
}

void IrradianceCalculator::setPVModuleTilt(double value)
{
    m_beta = value;
}

void IrradianceCalculator::setPVModuleAzimuth(double value)
{
    m_gamma = value;
}

void IrradianceCalculator::setHeight(double value)
{
    m_Hi = value;
}

void IrradianceCalculator::setAzimuth(double value)
{
    m_azimuth = value;
}

void IrradianceCalculator::setZenithAngle(double value)
{
    m_thetaz = value;
}

void IrradianceCalculator::setIncidenceAngle(double value)
{
    m_costheta = value;
}

void IrradianceCalculator::setDeclination(double value)
{
    m_delta = value;
}

void IrradianceCalculator::setHourAngle(double value)
{
    m_omega = value;
}

void IrradianceCalculator::setDayOfYear(int value)
{
    m_n = value;
}

void IrradianceCalculator::setAlbedo(double value)
{
    m_rho = value;
}

void IrradianceCalculator::setBifacialFactor(double value)
{
    m_bi = value;
}

void IrradianceCalculator::setIrradiance(double value)
{
    m_IH = value;
}

void IrradianceCalculator::setArea(double value)
{
    m_A = value;
}

void IrradianceCalculator::setCoefficients(double a, double b, double c)
{
    m_a = a;
    m_b = b;
    m_c = c;
}

void IrradianceCalculator::setCorrectionFactors(double f1, double f2, double f3)
{
    m_f1 = f1;
    m_f2 = f2;
    m_f3 = f3;
}

void IrradianceCalculator::useHayModel(bool value)
{
    m_useHayModel = value;
}

// Clear sky solar radiation intensity calculation
double IrradianceCalculator::calculateClearSkyRadiation(double I0, double K, double L, double alpha_s)
{
    double sin_alpha = std::sin(alpha_s);
    if (sin_alpha == 0)
    {
        return 0;
    }
    double exponent = - (K * L) / sin_alpha;
    return I0 * std::exp(exponent);
}

// Cloudy sky solar radiation intensity calculation after cloud cover correction
double IrradianceCalculator::calculateCloudySkyRadiation(double It, double Cc) {
    return It * Cc;
}

// Implement the missing functions that are used in calculatetheory
double IrradianceCalculator::IDH(unsigned int day, double latitude, double longitude, double localMeridian, unsigned int hour, unsigned int minute)
{
    double _scatteringFactor = scatteringFactor(day);
    double _directRadiation = directRadiation(latitude, longitude, localMeridian, hour, minute, day);
    return _directRadiation * _scatteringFactor;
}

double IrradianceCalculator::IBH(double latitude, double longitude, double localMeridian, unsigned int hour, unsigned int minute, unsigned int day)
{
    double _heightAngle = heightAngle(latitude, longitude, localMeridian, hour, minute, day);
    double _directRadiation = directRadiation(latitude, longitude, localMeridian, hour, minute, day);
    return _directRadiation * sin(_heightAngle);
}

double IrradianceCalculator::directInsolation1(double latitude, double longitude, double localMeridian, unsigned int hour, unsigned int minute, unsigned int day,
                            double installAngle, double plateAzimuth)
{
    double _directRadiation = directRadiation(latitude, longitude, localMeridian, hour, minute, day);
    double _incidentAngle = incidentAngle(installAngle, latitude, longitude, localMeridian, hour, minute, day, plateAzimuth);
    return _directRadiation * cos(_incidentAngle);
}

double IrradianceCalculator::scatteringIntensity1(unsigned int day, double latitude, double longitude,
                              double localMeridian, unsigned int hour, unsigned int minute, double installAngle)
{
    double _IDH = IDH(day, latitude, longitude, localMeridian, hour, minute);
    double _installAngle = (installAngle * pi) / 180;
    return _IDH * ((1 + cos(_installAngle)) / 2);
}

double IrradianceCalculator::diffuseRadiation1(double latitude, double longitude, double localMeridian,
                           unsigned int hour, unsigned int minute, unsigned int day, double installAngle, double reflectance)
{
    double _heightAngle = heightAngle(latitude, longitude, localMeridian, hour, minute, day);
    double _directRadiation = directRadiation(latitude, longitude, localMeridian, hour, minute, day);
    double _scatteringFactor = scatteringFactor(day);
    double _installAngle = (installAngle * pi) / 180;
    return reflectance * _directRadiation * (sin(_heightAngle) + _scatteringFactor) * (1 - cos(_installAngle)) / 2;
}

double IrradianceCalculator::scatteringIntensity2(double latitude, double longitude, double localMeridian, unsigned int hour,
                              unsigned int minute, unsigned int day)
{
    double _scatteringFactor = scatteringFactor(day);
    double _directRadiation = directRadiation(latitude, longitude, localMeridian, hour, minute, day);
    double _heightAngle = heightAngle(latitude, longitude, localMeridian, hour, minute, day);
    return _directRadiation * _scatteringFactor * (1 + cos((pi / 2) - _heightAngle)) / 2;
}

double IrradianceCalculator::diffuseRadiation2(double reflectance, unsigned int day, double latitude, double longitude,
                           double localMeridian, unsigned int hour, unsigned int minute)
{
    double _IBH = IBH(latitude, longitude, localMeridian, hour, minute, day);
    double _IDH = IDH(day, latitude, longitude, localMeridian, hour, minute);
    double _heightAngle = heightAngle(latitude, longitude, localMeridian, hour, minute, day);
    return reflectance * (_IBH + _IDH) * (1 - cos((pi / 2) - _heightAngle)) / 2;
}

double IrradianceCalculator::directInsolation3(double latitude, double longitude, double localMeridian,
                            unsigned int hour, unsigned int minute, unsigned int day)
{
    double _directRadiation = directRadiation(latitude, longitude, localMeridian, hour, minute, day);
    double _declination = declination(day);
    return _directRadiation * cos(_declination);
}

double IrradianceCalculator::scatteringIntensity3(double latitude, double longitude, double localMeridian, unsigned int hour,
                              unsigned int minute, unsigned int day)
{
    double _scatteringFactor = scatteringFactor(day);
    double _directRadiation = directRadiation(latitude, longitude, localMeridian, hour, minute, day);
    double _heightAngle = heightAngle(latitude, longitude, localMeridian, hour, minute, day);
    double _declination = declination(day);
    return _directRadiation * _scatteringFactor * (1 + cos((pi / 2) - _heightAngle + _declination)) / 2;
}

double IrradianceCalculator::diffuseRadiation3(double reflectance, unsigned int day, double latitude, double longitude,
                           double localMeridian, unsigned int hour, unsigned int minute)
{
    double _IBH = IBH(latitude, longitude, localMeridian, hour, minute, day);
    double _IDH = IDH(day, latitude, longitude, localMeridian, hour, minute);
    double _heightAngle = heightAngle(latitude, longitude, localMeridian, hour, minute, day);
    double _declination = declination(day);
    return reflectance * (_IBH + _IDH) * (1 - cos((pi / 2) - _heightAngle + _declination)) / 2;
}

double IrradianceCalculator::calculatetheory(QString cal_ill_type)
{
    QString currentTime = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss.zzz");

    double IBC1 = directInsolation1(m_latitude_val, m_longitude_val, m_localMeridian, m_hour, m_minute, m_day, m_installAngle, m_plateAzimuth);
    double IDC1 = scatteringIntensity1(m_day, m_latitude_val, m_longitude_val, m_localMeridian, m_hour, m_minute, m_installAngle);
    double IRC1 = diffuseRadiation1(m_latitude_val, m_longitude_val, m_localMeridian, m_hour, m_minute, m_day, m_installAngle, m_reflectance);

    double IBC2 = m_directRadiation;
    double IDC2 = scatteringIntensity2(m_latitude_val, m_longitude_val, m_localMeridian, m_hour, m_minute, m_day);
    double IRC2 = diffuseRadiation2(m_reflectance, m_day, m_latitude_val, m_longitude_val, m_localMeridian, m_hour, m_minute);

    double IBC3 = directInsolation3(m_latitude_val, m_longitude_val, m_localMeridian, m_hour, m_minute, m_day);
    double IDC3 = scatteringIntensity3(m_latitude_val, m_longitude_val, m_localMeridian, m_hour, m_minute, m_day);
    double IRC3 = diffuseRadiation3(m_reflectance, m_day, m_latitude_val, m_longitude_val, m_localMeridian, m_hour, m_minute);

    QDate currentDate = QDate::currentDate();
    QDateTime currentDatetime = QDateTime::currentDateTime();

    SunRiseSet sunRiseSet;
    m_sunrisedatetime = sunRiseSet.GetSunrise(m_latitude_val, m_longitude_val, currentDatetime);
    m_sunsetdatetime = sunRiseSet.GetSunset(m_latitude_val, m_longitude_val, currentDatetime);

    int m_sunriseh = m_sunrisedatetime.time().hour();
    int m_sunrisem = m_sunrisedatetime.time().minute();
    int m_sunseth = m_sunsetdatetime.time().hour();
    int m_sunsetm = m_sunsetdatetime.time().minute();

    QTime calTime(m_hour, m_minute, 0);
    QDateTime calDataTime(currentDate, calTime);

    double IC;
    if (calDataTime >= m_sunrisedatetime && calDataTime <= m_sunsetdatetime)
    {
        if (m_padType == 1)
        {
            IC = IBC1 + IDC1 + IRC1;
        }
        else if (m_padType == 2)
        {
            IC = IBC2 + IDC2 + IRC2;
        }
        else
        {
            IC = IBC3 + IDC3 + IRC3;
        }
        if (IC < 0)
        {
            IC = 0;
        }
        return IC;
    }
    else
    {
        return 0;
    }
}

double IrradianceCalculator::calculate(QString cal_ill_type, double d_illdb, double d_scatter)
{
    InputParams m_inputparams;
    m_inputparams.Ib = d_illdb;
    m_inputparams.Ibeta = d_illdb;
    m_inputparams.Rb = 1.0;
    m_inputparams.IH = d_illdb;
    m_inputparams.Id = d_scatter;

    m_inputparams.rho = m_rho;
    m_inputparams.beta = m_beta;
    m_inputparams.theta = m_costheta;
    m_inputparams.thetaz = m_thetaz;
    m_inputparams.phi = m_phi;
    m_inputparams.gamma = m_gamma;

    QDate currentDate = QDate::currentDate();
    int year = currentDate.year();
    int month = currentDate.month();
    int day = currentDate.day();

    m_inputparams.n = calculateDOY(year, month, day);
    m_inputparams.I0 = calculate_I0(m_inputparams.n);
    m_inputparams.omega = calculateSolarHourAngle();

    double totalIrradiance = 0.0;
    try {
        if (cal_ill_type == "1")
        {
            totalIrradiance = fixed_irradiance(m_inputparams.Ib, m_inputparams.Ibeta, m_inputparams.Rb, m_inputparams.IH, m_inputparams.rho, m_inputparams.beta, m_inputparams.Id,
                m_inputparams.theta, m_inputparams.thetaz, m_inputparams.I0,
                m_inputparams.phi, m_delta, m_inputparams.gamma, m_inputparams.omega, m_inputparams.n, m_useHayModel);
        }
        else if (cal_ill_type == "2")
        {
            totalIrradiance = double_axis_irradiance(m_inputparams.Ib, m_inputparams.Ibeta, m_inputparams.Rb, m_inputparams.IH, m_inputparams.rho, m_inputparams.beta, m_inputparams.Id,
                m_inputparams.theta, m_inputparams.thetaz, m_inputparams.I0,
                m_inputparams.phi, m_delta, m_inputparams.gamma, m_inputparams.omega, m_inputparams.n, m_useHayModel);
        }
        else if (cal_ill_type == "3")
        {
            totalIrradiance = horizontal_single_axis_irradiance(m_inputparams.Ib, m_inputparams.Ibeta, m_inputparams.Rb, m_inputparams.IH, m_inputparams.rho, m_inputparams.beta, m_inputparams.Id,
                m_inputparams.theta, m_inputparams.thetaz, m_inputparams.I0,
                m_inputparams.phi, m_delta, m_inputparams.gamma, m_inputparams.omega, m_inputparams.n, m_useHayModel);
        }
        else if (cal_ill_type == "4")
        {
            totalIrradiance = tilted_single_axis_irradiance(m_inputparams.Ib, m_inputparams.Ibeta, m_inputparams.Rb, m_inputparams.IH, m_inputparams.rho, m_inputparams.beta, m_inputparams.Id,
                m_inputparams.theta, m_inputparams.thetaz, m_inputparams.I0,
                m_inputparams.phi, m_delta, m_inputparams.gamma, m_inputparams.omega, m_inputparams.n, m_useHayModel);
        }
        else if (cal_ill_type == "5")
        {
            totalIrradiance = calculateD1(m_rho, m_bi, m_IH, m_A, m_a, m_b, m_c);
        }

        return totalIrradiance;
    }
    catch (const std::exception& e)
    {
        qDebug() << "Exception in IrradianceCalculator::calculate " << e.what();
        return 0.0;
    }
    catch (...)
    {
        qDebug() << "Unknown exception in IrradianceCalculator::calculate";
        return 0.0;
    }
}

// Convert degrees to radians
double IrradianceCalculator::degreesToRadians(double degrees) {
    return degrees * PI / 180.0;
}

//1.2 Calculate total irradiance on any fixed installation surface
double IrradianceCalculator::fixed_irradiance(double Ib, double Ibeta, double Rb, double IH, double rho, double beta, double Id,
    double theta, double thetaz, double I0,
    double phi, double delta, double gamma, double omega, int n, bool useHayModel)
{
    CalculationResults results;
    results.delta = 23.34 * sin(degreesToRadians(360.0 * ((284 + n) / 365.0)));
    results.thetaz = cos(degreesToRadians(results.delta)) * cos(degreesToRadians(phi)) * cos(degreesToRadians(omega)) + sin(degreesToRadians(results.delta)) * sin(degreesToRadians(phi));
    results.costheta = sin(degreesToRadians(phi)) * (sin(results.delta) * cos(degreesToRadians(beta)) + cos(results.delta) * cos(degreesToRadians(gamma)) * cos(degreesToRadians(omega)) * sin(degreesToRadians(beta)))
        + cos(degreesToRadians(phi)) * (cos(results.delta) * cos(degreesToRadians(omega)) * cos(degreesToRadians(beta)) - sin(degreesToRadians(results.delta)) * cos(degreesToRadians(gamma)) * sin(degreesToRadians(beta)))
        + cos(degreesToRadians(results.delta)) * sin(degreesToRadians(gamma)) * sin(degreesToRadians(beta)) * sin(degreesToRadians(omega));

    results.Rb = cos(degreesToRadians(theta)) / cos(degreesToRadians(thetaz));
    results.fHer = (IH - Id) / I0;
    useHayModel = setModel(rho, beta, results.fHer);
    if (useHayModel)
    {
        results.Hay = Ib * results.Rb
            + IH * rho * ((1 - cos(degreesToRadians(beta))) * 0.5)
            + Id * (results.fHer * results.Rb + ((1 + cos(degreesToRadians(beta))) * 0.5) * (1 - results.fHer));
        return results.Hay;
    }
    else
    {
        results.LiuJordan = Ib * results.Rb
            + IH * rho * ((1 - cos(degreesToRadians(beta))) * 0.5)
            + Id * ((1 + cos(degreesToRadians(beta))) * 0.5);
        return results.LiuJordan;
    }
}

// 1.3 Calculate total irradiance on dual-axis tracking PV array surface
double IrradianceCalculator::double_axis_irradiance(double Ib, double Ibeta, double Rb, double IH, double rho, double beta, double Id,
    double theta, double thetaz, double I0,
    double phi, double delta, double gamma, double omega, int n, bool useHayModel)
{
    CalculationResults results;
    results.cosbeta = cos(degreesToRadians(delta)) * cos(degreesToRadians(phi)) * cos(degreesToRadians(omega)) + sin(degreesToRadians(delta)) * sin(degreesToRadians(phi));
    results.Rb = 1 / results.cosbeta;

    if (!useHayModel)
    {
        results.LiuJordan = Ib / (cos(degreesToRadians(delta)) * cos(degreesToRadians(phi)) * cos(degreesToRadians(omega)) + sin(degreesToRadians(delta)) * sin(degreesToRadians(phi)))
            + IH * rho * ((1 - cos(degreesToRadians(delta)) * cos(degreesToRadians(phi)) * cos(degreesToRadians(omega)) + sin(degreesToRadians(delta)) * sin(degreesToRadians(phi))) / 2)
            + Id * ((1 + cos(degreesToRadians(delta)) * cos(degreesToRadians(phi)) * cos(degreesToRadians(omega)) + sin(degreesToRadians(delta)) * sin(degreesToRadians(phi))) / 2);
        return results.LiuJordan;
    }
    else
    {
        results.Hay = Ib / (cos(degreesToRadians(delta)) * cos(degreesToRadians(phi)) * cos(degreesToRadians(omega)) + sin(degreesToRadians(delta)) * sin(degreesToRadians(phi)))
            + IH * rho * ((1 - cos(degreesToRadians(delta)) * cos(degreesToRadians(phi)) * cos(degreesToRadians(omega)) + sin(degreesToRadians(delta)) * sin(degreesToRadians(phi))) / 2)
            + Id * (Ib / (I0 * (cos(degreesToRadians(delta)) * cos(degreesToRadians(phi)) * cos(degreesToRadians(omega)) + sin(degreesToRadians(delta)) * sin(degreesToRadians(phi))))) + ((1 + (cos(degreesToRadians(delta)) * cos(degreesToRadians(phi)) * cos(degreesToRadians(omega)) + sin(degreesToRadians(delta)) * sin(degreesToRadians(phi))) * 0.5) * (1 - Ib / I0));
        return results.Hay;
    }
}

// 1.4 Calculate total irradiance on horizontal single-axis tracking PV array surface
double IrradianceCalculator::horizontal_single_axis_irradiance(double Ib, double Ibeta, double Rb, double IH, double rho, double beta, double Id,
    double theta, double thetaz, double I0,
    double phi, double delta, double gamma, double omega, int n, bool useHayModel)
{
    CalculationResults results;
    double z = 0.0;

    if (!useHayModel)
    {
        results.LiuJordan = Ib * (cos(degreesToRadians(phi - delta)) / (cos(degreesToRadians(delta)) * cos(degreesToRadians(phi)) * cos(degreesToRadians(omega)) + sin(degreesToRadians(delta)) * sin(degreesToRadians(phi))))
            + IH * rho * ((1 - cos(degreesToRadians(omega))) / 2) + Id * ((1 + cos(degreesToRadians(omega))) / 2);
        return results.LiuJordan;
    }
    else
    {
        results.Hay = Ib * (cos(degreesToRadians(phi - delta)) / (cos(degreesToRadians(delta)) * cos(degreesToRadians(phi)) * cos(degreesToRadians(omega)) + sin(degreesToRadians(delta)) * sin(degreesToRadians(phi))))
            + IH * rho * ((1 - cos(degreesToRadians(omega))) / 2)
            + Id * ((Ib / IH) * (cos(degreesToRadians(phi - delta)) / (cos(degreesToRadians(delta)) * cos(degreesToRadians(phi)) * cos(degreesToRadians(omega)) + sin(degreesToRadians(delta)) * sin(degreesToRadians(phi)))) +
                ((1 + cos(degreesToRadians(omega))) / 2) * (1 - (Ib / IH)));
        return results.Hay;
    }
}

// 1.5 Calculate total irradiance on tilted single-axis tracking PV array surface
double IrradianceCalculator::tilted_single_axis_irradiance(double Ib, double Ibeta, double Rb, double IH, double rho, double beta, double Id,
    double theta, double thetaz, double I0,
    double phi, double delta, double gamma, double omega, int n, bool useHayModel)
{
    CalculationResults results;
    double z = 0.0;

    if (!useHayModel)
    {
        results.LiuJordan = Ib * (cos(degreesToRadians(phi - z - delta)) / (cos(degreesToRadians(delta)) * cos(degreesToRadians(phi)) * cos(degreesToRadians(omega)) + sin(degreesToRadians(delta)) * sin(degreesToRadians(phi))))
            + IH * rho * ((1 - cos(degreesToRadians(z)) * cos(degreesToRadians(omega))) / 2)
            + Id * ((1 + cos(degreesToRadians(z)) * cos(degreesToRadians(omega))) / 2);
        return results.LiuJordan;
    }
    else
    {
        results.Hay = Ib * (cos(degreesToRadians(phi - z - delta)) / (cos(degreesToRadians(delta)) * cos(degreesToRadians(phi)) * cos(degreesToRadians(omega)) + sin(degreesToRadians(delta)) * sin(degreesToRadians(phi))))
            + IH * rho * ((1 - cos(degreesToRadians(z)) * cos(degreesToRadians(omega))) / 2)
            + Id * ((Ib / I0) * (cos(degreesToRadians(phi - z - delta)) / (cos(degreesToRadians(delta)) * cos(degreesToRadians(phi)) * cos(degreesToRadians(omega)) + sin(degreesToRadians(delta)) * sin(degreesToRadians(phi))))
                + ((1 + cos(degreesToRadians(omega)) * cos(degreesToRadians(z))) / 2) * (1 - Ib / I0));
        return results.Hay;
    }
}

// 1.6 Calculate solar radiation increase rate received by rear side of bifacial PV modules
double IrradianceCalculator::calculateD1(double Al, double bif, double H, double A,
    double a, double b, double c)
{
    double term1 = H * (a - 1.0 / sqrt(A)) * (1 - exp(-(b + H) / A));
    double term2 = c * (1 - 1.0 / pow(A, 4));
    return Al * bif * (term1 + term2);
}

bool IrradianceCalculator::setModel(double p, double b, double f)
{
    if (p > 0.6 || b > 20.0 || f > 0.5)
    {
        return true;
    }
    return false;
}

double IrradianceCalculator::calculate_I0(int n)
{
    return 1366.1 * (1.0 + 0.033 * cos(degreesToRadians(360 * n / 365.0)));
}

bool IrradianceCalculator::isLeapYear(int year)
{
    return (year % 400 == 0) || ((year % 100 != 0) && (year % 4 == 0));
}

// Calculate day of year
int IrradianceCalculator::calculateDOY(int year, int month, int day)
{
    const int daysInMonth[] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
    int doy = day;

    for (int i = 0; i < month - 1; ++i) {
        doy += daysInMonth[i];
    }

    if (month > 2 && isLeapYear(year)) {
        doy += 1;
    }

    return doy;
}

double IrradianceCalculator::calculate_solar_declination(int n)
{
    return 23.45 * sin(degreesToRadians(360 * (284 + n) / 365));
}

double IrradianceCalculator::calculateSolarHourAngle()
{
    QDateTime utcTime = QDateTime::currentDateTimeUtc();
    QTimeZone localTimeZone = QTimeZone::systemTimeZone();
    int utcOffset = localTimeZone.offsetFromUtc(utcTime);

    QTime localTime = utcTime.time().addSecs(utcOffset);
    double localHour = localTime.hour() +
        localTime.minute() / 60.0 +
        localTime.second() / 3600.0;

    double longitudeCorrection = (m_longitude / 15.0);
    double localStandardTime = localHour + longitudeCorrection;
    localStandardTime = fmod(localStandardTime, 24.0);
    if (localStandardTime < 0) localStandardTime += 24.0;

    double omega = 0.0;
    double lc = 4 * (m_longitude - 120) / 60;
    omega = localStandardTime + lc + m_phi;
    return omega;
}

// Add helper methods to IrradianceCalculator for better integration
void IrradianceCalculator::setCalculationParameters(double latitude, double longitude,
                                                  double tiltAngle, double azimuthAngle,
                                                  double groundReflectance)
{
    setLatitude(latitude);
    setLongitude(longitude);
    setPVModuleTilt(tiltAngle);
    setPVModuleAzimuth(azimuthAngle);
    setAlbedo(groundReflectance);
}

double IrradianceCalculator::calculateComprehensiveRadiation(const QDateTime& timestamp,
                                                           const QString& algorithmType)
{
    QDate currentDate = timestamp.date();
    int dayOfYear = currentDate.dayOfYear();
    int hour = timestamp.time().hour();
    int minute = timestamp.time().minute();

    setDayOfYear(dayOfYear);

    // Set time parameters for calculation
    m_hour = hour;
    m_minute = minute;
    m_day = dayOfYear;

    // Calculate based on algorithm type
    if (algorithmType == "Fixed Mount PV Array") {
        return calculatetheory("1");
    } else if (algorithmType == "Dual-Axis Tracking PV Array") {
        return calculatetheory("2");
    } else if (algorithmType == "Horizontal Single-Axis Tracking PV Array") {
        return calculatetheory("3");
    } else if (algorithmType == "Tilted Single-Axis Tracking PV Array") {
        return calculatetheory("4");
    } else {
        return calculatetheory("1"); // Default to fixed mount
    }
}

