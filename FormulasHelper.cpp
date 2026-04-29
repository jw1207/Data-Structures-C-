#include <cmath>
#include "FormulasHelper.h"
//Generic sum function that takes in a vector
float FormulasHelper::sum(const Vector<float>& extractedData)
{
    float totalSum = 0.0f;
    for(int i = 0; i < extractedData.VecCurSize(); i++)
    {
        totalSum += extractedData[i];
    }
    return totalSum;
}
//Generic mean function that takes in a vector
float FormulasHelper::mean(const Vector<float>& extractedData)
{
    if(extractedData.VecCurSize() == 0)
    {
        return 0.0f;
    }
    float total = FormulasHelper::sum(extractedData);
    return total/extractedData.VecCurSize();
}
//Generic variance function that takes in a vector
float FormulasHelper::variance(const Vector<float>& extractedData)
{
    int n = extractedData.VecCurSize();
    if(n <= 1)
    {
        return 0.0f;
    }
    float calcMean = FormulasHelper::mean(extractedData);
    float sqDiff = 0.0f;

    for(int i = 0; i < n; i++)
    {
        float diff = extractedData[i] - calcMean;
        sqDiff += diff*diff;
    }
    return sqDiff/(n-1);
}
//Generic standardDev function that takes in a vector
float FormulasHelper::standardDev(float variance)
{
    return sqrt(variance);
}
//Generic sPcc function that takes in 2 vector to calculate
float FormulasHelper::sPCC(const Vector<float>& x, const Vector<float>& y)
{
    if(x.VecCurSize() == 0 || y.VecCurSize() == 0 || x.VecCurSize() != y.VecCurSize())
    {
        return 0.0f;
    }
    float meanX = FormulasHelper::mean(x);
    float meanY = FormulasHelper::mean(y);

    float numerator = 0.0f;
    float sumSqY = 0.0f;
    float sumSqX = 0.0f;

    for(int i = 0; i < x.VecCurSize(); i++)
    {
        float xDiff = x[i] - meanX;
        float yDiff = y[i] - meanY;

        numerator += xDiff * yDiff;
        sumSqX += xDiff * xDiff;
        sumSqY += yDiff * yDiff;
    }

    float denominator = sqrt(sumSqX) * sqrt(sumSqY);
    if (denominator == 0.0f)
    {
        return 0.0f;
    }
    return numerator/denominator;
}
//Generic mad function that takes in a vector
float FormulasHelper::mad(const Vector<float>& temp)
{
    int n = temp.VecCurSize();
    if(n == 0)
    {
        return 0.0f;
    }
    float calcMean = FormulasHelper::mean(temp);
    float total = 0.0f;
    for(int i = 0; i < temp.VecCurSize(); i++)
    {
        float difference = temp[i] - calcMean;
        total += fabs(difference);
    }
    return total/n;
}
