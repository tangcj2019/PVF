#include "sunriseset.h"

/*static int monthList[12] =
{
    31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31
};

static int leapList[12] =
{
    31, 29, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31
};

double SunRiseSet::dRadToDeg(double dAngleRad)
{
    return (180 * dAngleRad / PI);
}

double SunRiseSet::dDegToRad(double dAngleDeg)
{
    return (PI * dAngleDeg / 180);
}

double SunRiseSet::CalcGamma(int iJulianDay)
{
    return (2 * PI / 365) * (iJulianDay - 1);
}

double SunRiseSet::CalcGamma2(int iJulianDay, int iHour)
{
    return (2 * PI / 365) * (iJulianDay - 1 + (iHour/24));
}

double SunRiseSet::CalcEqofTime(double dGamma)
{
    return (229.18 * (0.000075 + 0.001868 * cos(dGamma) - 0.032077 * sin(dGamma) - 0.014615 * cos(2 * dGamma) - 0.040849 *  sin(2 * dGamma)));
}

double SunRiseSet::CalcSolarDec(double dGamma)
{
    return (0.006918 - 0.399912 * cos(dGamma) + 0.070257 * sin(dGamma) - 0.006758 * cos(2 * dGamma) + 0.000907 *  sin(2 * dGamma));
}

int SunRiseSet::CalcDayLength(double dHourAngle)
{
    // Return the length of the day in minutes.
    return (int)((2 * std::abs((int)dRadToDeg(dHourAngle))) / 15);
}*/

int SunRiseSet::CalcJulianDay(int iMonth, int iDay, bool bLeapYr)
{
    int iJulDay = 0;

    if (bLeapYr)
    {
        for (int i = 0; i < iMonth - 1; i++)
            iJulDay += leapList[i];
    }
    else
    {
        for (int i = 0; i < iMonth - 1; i++)
            iJulDay += monthList[i];
    }

    iJulDay += iDay;

    return iJulDay;
}

double SunRiseSet::CalcHourAngle(double dLat, double dSolarDec, bool bTime)
{
    double dLatRad = dDegToRad(dLat);
    if (bTime)  // Sunrise
    {
        return (acos(cos(dDegToRad(90.833))/(cos(dLatRad)*cos(dSolarDec)) - tan(dLatRad) * tan(dSolarDec)));
    }
    else
    {
        return -(acos(cos(dDegToRad(90.833))/(cos(dLatRad)*cos(dSolarDec)) - tan(dLatRad) * tan(dSolarDec)));
    }
}

double SunRiseSet::calcSunsetGMT(int iJulDay, double dLatitude, double dLongitude)
{
    // First calculates sunrise and approx length of day
    double dGamma = CalcGamma(iJulDay + 1);
    double eqTime = CalcEqofTime(dGamma);
    double solarDec = CalcSolarDec(dGamma);
    double hourAngle = CalcHourAngle(dLatitude, solarDec, false);
    double delta = dLongitude - dRadToDeg(hourAngle);
    double timeDiff = 4 * delta;
    double setTimeGMT = 720 + timeDiff - eqTime;

    // first pass used to include fractional day in gamma calc
    double gamma_sunset = CalcGamma2(iJulDay, (int)setTimeGMT/60);
    eqTime = CalcEqofTime(gamma_sunset);
    solarDec = CalcSolarDec(gamma_sunset);
    hourAngle = CalcHourAngle(dLatitude, solarDec, false);
    delta = dLongitude - dRadToDeg(hourAngle);
    timeDiff = 4 * delta;
    setTimeGMT = 720 + timeDiff - eqTime; // in minutes

    return setTimeGMT;
}

double SunRiseSet::calcSunriseGMT(int iJulDay, double dLatitude, double dLongitude)
{
    // *** First pass to approximate sunrise
    double gamma = CalcGamma(iJulDay);
    double eqTime = CalcEqofTime(gamma);
    double solarDec = CalcSolarDec(gamma);
    double hourAngle = CalcHourAngle(dLatitude, solarDec, true);
    double delta = dLongitude - dRadToDeg(hourAngle);
    double timeDiff = 4 * delta;
    double timeGMT = 720 + timeDiff - eqTime;

    // *** Second pass includes fractional jday in gamma calc
    double gamma_sunrise = CalcGamma2(iJulDay, (int)timeGMT/60);
    eqTime = CalcEqofTime(gamma_sunrise);
    solarDec = CalcSolarDec(gamma_sunrise);
    hourAngle = CalcHourAngle(dLatitude, solarDec, true);
    delta = dLongitude - dRadToDeg(hourAngle);
    timeDiff = 4 * delta;
    timeGMT = 720 + timeDiff - eqTime; // in minutes

    return timeGMT;
}

double SunRiseSet::calcSolNoonGMT(int iJulDay, double dLongitude)
{
    // Adds approximate fractional day to julday before calc gamma
    double gamma_solnoon = CalcGamma2(iJulDay, 12 + (int)(dLongitude/15));
    double eqTime = CalcEqofTime(gamma_solnoon);
    double solarNoonDec = CalcSolarDec(gamma_solnoon);
    double solNoonGMT = 720 + (dLongitude * 4) - eqTime; // min

    return solNoonGMT;
}

QDateTime SunRiseSet::GetSunset(double dLat, double dLon, const QDateTime& time)
{
    bool bLeap = IsLeapYear(time.date().year());
    int iJulianDay = CalcJulianDay(time.date().month(), time.date().day(), bLeap);
    double timeGMT = calcSunsetGMT(iJulianDay, dLat, dLon);

    // if Northern hemisphere and spring or summer, use last sunrise and next sunset
    if ((dLat > 66.4) && (iJulianDay > 79) && (iJulianDay < 267))
        timeGMT = findRecentSunset(iJulianDay, dLat, dLon);
    // if Northern hemisphere and fall or winter, use next sunrise and last sunset
    else if ((dLat > 66.4) && ((iJulianDay < 83) || (iJulianDay > 263)))
        timeGMT = findNextSunset(iJulianDay, dLat, dLon);
    // if Southern hemisphere and fall or winter, use last sunrise and next sunset
    else if ((dLat < -66.4) && ((iJulianDay < 83) || (iJulianDay > 263)))
        timeGMT = findRecentSunset(iJulianDay, dLat, dLon);
    // if Southern hemisphere and spring or summer, use next sunrise and last sunset
    else if ((dLat < -66.4) && (iJulianDay > 79) && (iJulianDay < 267))
        timeGMT = findNextSunset(iJulianDay, dLat, dLon);

    timeGMT += (120 - dLon)/360.0 * 48 * 60; // 校准为东8区120E上的日出日落时间

    double dHour = timeGMT / 60;
    int iHour = (int)dHour;
    double dMinute = 60 * (dHour - iHour);
    int iMinute = (int)dMinute;
    double dSecond = 60 * (dMinute - iMinute);
    int iSecond = (int)dSecond;

    QDateTime ret = time;
    ret.setTime(QTime(iHour - 8, iMinute, iSecond)); // 8 for BJ time
    return ret;
}

QDateTime SunRiseSet::GetSunrise(double dLat, double dLon, const QDateTime& time)
{
    bool bLeap = IsLeapYear(time.date().year());
    int iJulianDay = CalcJulianDay(time.date().month(), time.date().day(), bLeap);
    double timeGMT = calcSunriseGMT(iJulianDay, dLat, dLon);

    // if Northern hemisphere and spring or summer, use last sunrise and next sunset
    if ((dLat > 66.4) && (iJulianDay > 79) && (iJulianDay < 267))
        timeGMT = findRecentSunrise(iJulianDay, dLat, dLon);
    // if Northern hemisphere and fall or winter, use next sunrise and last sunset
    else if ((dLat > 66.4) && ((iJulianDay < 83) || (iJulianDay > 263)))
        timeGMT = findNextSunrise(iJulianDay, dLat, dLon);
    // if Southern hemisphere and fall or winter, use last sunrise and next sunset
    else if ((dLat < -66.4) && ((iJulianDay < 83) || (iJulianDay > 263)))
        timeGMT = findRecentSunrise(iJulianDay, dLat, dLon);
    // if Southern hemisphere and spring or summer, use next sunrise and last sunset
    else if ((dLat < -66.4) && (iJulianDay > 79) && (iJulianDay < 267))
        timeGMT = findNextSunrise(iJulianDay, dLat, dLon);

    timeGMT += (120 - dLon)/360.0 * 48 * 60; // 校准为东8区120E上的日出日落时间

    double dHour = timeGMT / 60;
    int iHour = (int)dHour;
    double dMinute = 60 * (dHour - iHour);
    int iMinute = (int)dMinute;
    double dSecond = 60 * (dMinute - iMinute);
    int iSecond = (int)dSecond;

    QDateTime ret = time;
    ret.setTime(QTime(iHour - 8, iMinute, iSecond)); // 8 for BJ time
    return ret;
}

double SunRiseSet::findRecentSunrise(int iJulDay, double dLatitude, double dLongitude)
{
    int jday = iJulDay;
    double dTime = calcSunriseGMT(jday, dLatitude, dLongitude);

    while (!IsInteger(dTime))
    {
        jday--;
        if (jday < 1)
            jday = 365;
        dTime = calcSunriseGMT(jday, dLatitude, dLongitude);
    }

    return jday;
}

bool SunRiseSet::IsInteger(double dValue)
{
    int iTemp = (int)dValue;
    double dTemp = dValue - iTemp;
    return (dTemp == 0);
}

double SunRiseSet::findRecentSunset(int iJulDay, double dLatitude, double dLongitude)
{
    int jday = iJulDay;
    double dTime = calcSunsetGMT(jday, dLatitude, dLongitude);

    while (!IsInteger(dTime))
    {
        jday--;
        if (jday < 1)
            jday = 365;
        dTime = calcSunsetGMT(jday, dLatitude, dLongitude);
    }

    return jday;
}

double SunRiseSet::findNextSunrise(int iJulDay, double dLatitude, double dLongitude)
{
    int jday = iJulDay;
    double dTime = calcSunriseGMT(jday, dLatitude, dLongitude);

    while (!IsInteger(dTime))
    {
        jday++;
        if (jday > 366)
            jday = 1;
        dTime = calcSunriseGMT(jday, dLatitude, dLongitude);
    }

    return jday;
}

double SunRiseSet::findNextSunset(int iJulDay, double dLatitude, double dLongitude)
{
    int jday = iJulDay;
    double dTime = calcSunsetGMT(jday, dLatitude, dLongitude);

    while (!IsInteger(dTime))
    {
        jday++;
        if (jday > 366)
            jday = 1;
        dTime = calcSunsetGMT(jday, dLatitude, dLongitude);
    }

    return jday;
}

/*bool SunRiseSet::IsLeapYear(int iYear)
{
    return ((iYear % 4 == 0 && iYear % 100 != 0) || iYear % 400 == 0);
}*/
