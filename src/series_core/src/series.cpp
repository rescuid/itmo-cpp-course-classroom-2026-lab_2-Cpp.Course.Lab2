
#include "lab2/series/series.hpp"

#include <cmath>
#include <new>

namespace lab2::series
{

bool create(MeasurementSeries& series, std::size_t size)
{
    if (size == 0 || series.data != nullptr)
    {
        return false;
    }

    double* new_data = new (std::nothrow) double[size];

    if (new_data == nullptr)
    {
        return false;
    }

    series.data = new_data;

    series.size = size;

    return true;
}

void destroy(MeasurementSeries& series)
{
    delete[] series.data;

    series.data = nullptr;
    series.size = 0;
}

bool minimum(const MeasurementSeries& series, double& result)
{
    if (series.data == nullptr || series.size == 0)
    {
        return false;
    }

    result = series.data[0];

    for (std::size_t i = 1; i < series.size; ++i)
    {
        if (series.data[i] < result)
        {
            result = series.data[i];
        }
    }

    return true;
}

bool maximum(const MeasurementSeries& series, double& result)
{
    if (series.data == nullptr || series.size == 0)
    {
        return false;
    }

    result = series.data[0];

    for (std::size_t i = 1; i < series.size; ++i)
    {
        if (series.data[i] > result)
        {
            result = series.data[i];
        }
    }

    return true;
}

bool mean(const MeasurementSeries& series, double& result)
{
    if (series.data == nullptr || series.size == 0)
    {
        return false;
    }

    double sum = 0.0;

    for (std::size_t i = 0; i < series.size; ++i)
    {
        sum = sum + series.data[i];
    }

    result = sum / static_cast<double>(series.size);

    return true;
}

std::size_t count_greater(const MeasurementSeries& series, double threshold)
{
    if (series.data == nullptr || series.size == 0)
    {
        return 0;
    }

    std::size_t count = 0;

    for (std::size_t i = 0; i < series.size; ++i)
    {
        if (series.data[i] > threshold)
        {
            count = count + 1;
        }
    }

    return count;
}

void shift(MeasurementSeries& series, double delta)
{
    if (series.data == nullptr)
    {
        return;
    }

    for (std::size_t i = 0; i < series.size; ++i)
    {
        series.data[i] = series.data[i] + delta;
    }
}

bool normalize(MeasurementSeries& series)
{
    double average = 0.0;

    if (!mean(series, average))
    {
        return false;
    }

    double variance = 0.0;

    for (std::size_t i = 0; i < series.size; ++i)
    {
        double difference = series.data[i] - average;

        variance = variance + difference * difference;
    }

    variance = variance / static_cast<double>(series.size);

    double standard_deviation = std::sqrt(variance);

    if (standard_deviation == 0.0)
    {
        return false;
    }

    for (std::size_t i = 0; i < series.size; ++i)
    {
        series.data[i] = (series.data[i] - average) / standard_deviation;
    }

    return true;
}

bool filter(const MeasurementSeries& source, double threshold, MeasurementSeries& result)
{
    if (source.data == nullptr || source.size == 0 || result.data != nullptr)
    {
        return false;
    }

    std::size_t new_size = count_greater(source, threshold);

    if (new_size == 0)
    {
        return true;
    }

    if (!create(result, new_size))
    {
        return false;
    }

    std::size_t index = 0;

    for (std::size_t i = 0; i < source.size; ++i)
    {
        if (source.data[i] > threshold)
        {
            result.data[index] = source.data[i];
            index = index + 1;
        }
    }

    return true;
}

} // namespace lab2::series
