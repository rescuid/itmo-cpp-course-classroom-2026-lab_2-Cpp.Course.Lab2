
#include "lab2/series/series.hpp"

#include <cmath>
#include <iostream>

using namespace lab2::series;

int failed_tests = 0;

void check(bool condition, const char* test_name)
{
    if (condition)
    {
        std::cout << "[OK] " << test_name << '\n';
    }
    else
    {
        std::cout << "[FAILED] " << test_name << '\n';
        failed_tests++;
    }
}

bool near(double first, double second)
{
    return std::fabs(first - second) < 0.0001;
}

void test_create()
{
    MeasurementSeries series;

    check(create(series, 3), "create: create array");
    check(series.data != nullptr, "create: pointer is not null");
    check(series.size == 3, "create: correct size");

    destroy(series);

    check(series.data == nullptr, "create: pointer cleared after destroy");
    check(series.size == 0, "create: size cleared after destroy");

    check(!create(series, 0), "create: zero size");

    destroy(series);
}

void test_destroy()
{
    MeasurementSeries series;

    create(series, 2);

    destroy(series);

    check(series.data == nullptr, "destroy: pointer is null");
    check(series.size == 0, "destroy: size is zero");

    destroy(series);

    check(series.data == nullptr, "destroy: repeated destroy");
}

void test_minimum()
{
    MeasurementSeries series;
    create(series, 4);

    series.data[0] = 5;
    series.data[1] = -2;
    series.data[2] = 8;
    series.data[3] = 3;

    double result = 0;

    check(minimum(series, result), "minimum: function returns true");
    check(near(result, -2), "minimum: correct result");

    check(near(series.data[0], 5), "minimum: data not changed");

    destroy(series);
}

void test_maximum()
{
    MeasurementSeries series;
    create(series, 4);

    series.data[0] = 5;
    series.data[1] = -2;
    series.data[2] = 8;
    series.data[3] = 3;

    double result = 0;

    check(maximum(series, result), "maximum: function returns true");
    check(near(result, 8), "maximum: correct result");

    check(near(series.data[2], 8), "maximum: data not changed");

    destroy(series);
}

void test_mean()
{
    MeasurementSeries series;
    create(series, 4);

    series.data[0] = 1;
    series.data[1] = 2;
    series.data[2] = 3;
    series.data[3] = 4;

    double result = 0;

    check(mean(series, result), "mean: function returns true");
    check(near(result, 2.5), "mean: correct result");

    check(near(series.data[0], 1), "mean: data not changed");

    destroy(series);
}

void test_count_greater()
{
    MeasurementSeries series;
    create(series, 5);

    series.data[0] = 1;
    series.data[1] = 5;
    series.data[2] = 7;
    series.data[3] = 2;
    series.data[4] = 9;

    check(count_greater(series, 5) == 2, "count_greater: two elements greater than five");

    check(count_greater(series, 9) == 0, "count_greater: no elements greater than nine");

    check(count_greater(series, 0) == 5, "count_greater: all elements greater than zero");

    destroy(series);
}

void test_shift()
{
    MeasurementSeries series;
    create(series, 3);

    series.data[0] = 1;
    series.data[1] = 2;
    series.data[2] = 3;

    shift(series, 5);

    check(near(series.data[0], 6), "shift: first element");
    check(near(series.data[1], 7), "shift: second element");
    check(near(series.data[2], 8), "shift: third element");

    destroy(series);
}

void test_normalize()
{
    MeasurementSeries series;
    create(series, 3);

    series.data[0] = 1;
    series.data[1] = 2;
    series.data[2] = 3;

    check(normalize(series), "normalize: function returns true");

    check(near(series.data[0], -1.22474487), "normalize: first element");

    check(near(series.data[1], 0), "normalize: second element");

    check(near(series.data[2], 1.22474487), "normalize: third element");

    destroy(series);
}

void test_filter()
{
    MeasurementSeries source;
    MeasurementSeries result;

    create(source, 5);

    source.data[0] = 1;
    source.data[1] = 2;
    source.data[2] = 3;
    source.data[3] = 4;
    source.data[4] = 5;

    check(filter(source, 3, result), "filter: function returns true");

    check(result.size == 2, "filter: correct result size");

    check(near(result.data[0], 4), "filter: first element");
    check(near(result.data[1], 5), "filter: second element");

    destroy(result);

    MeasurementSeries empty_result;

    check(filter(source, 10, empty_result), "filter: no matching elements");

    check(empty_result.size == 0, "filter: empty result size");

    check(empty_result.data == nullptr, "filter: empty result pointer");

    destroy(source);
    destroy(empty_result);
}

void test_empty_series()
{
    MeasurementSeries series;

    double result = 0;

    check(!minimum(series, result), "empty: minimum returns false");

    check(!maximum(series, result), "empty: maximum returns false");

    check(!mean(series, result), "empty: mean returns false");

    check(count_greater(series, 5) == 0, "empty: count is zero");

    check(!normalize(series), "empty: normalize returns false");

    destroy(series);
}

void test_constant_series()
{
    MeasurementSeries series;
    create(series, 3);

    series.data[0] = 5;
    series.data[1] = 5;
    series.data[2] = 5;

    check(!normalize(series), "normalize: constant values");

    destroy(series);
}

int main()
{
    test_create();
    test_destroy();
    test_minimum();
    test_maximum();
    test_mean();
    test_count_greater();
    test_shift();
    test_normalize();
    test_filter();
    test_empty_series();
    test_constant_series();

    std::cout << "\nFailed tests: " << failed_tests << '\n';

    if (failed_tests == 0)
    {
        std::cout << "All tests passed!\n";
        return 0;
    }

    return 1;
}
