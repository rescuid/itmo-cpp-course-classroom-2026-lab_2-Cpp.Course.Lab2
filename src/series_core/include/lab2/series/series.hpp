
#pragma once

#include <cstddef>

namespace lab2::series
{

struct MeasurementSeries
{
    double* data = nullptr;
    std::size_t size = 0;
};

bool create(MeasurementSeries& series, std::size_t size);

void destroy(MeasurementSeries& series);

bool minimum(const MeasurementSeries& series, double& result);

bool maximum(const MeasurementSeries& series, double& result);

bool mean(const MeasurementSeries& series, double& result);

std::size_t count_greater(const MeasurementSeries& series, double threshold);

void shift(MeasurementSeries& series, double delta);

bool normalize(MeasurementSeries& series);

bool filter(const MeasurementSeries& source, double threshold, MeasurementSeries& result);

} // namespace lab2::series
