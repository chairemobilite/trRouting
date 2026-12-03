#include <limits>
#include <stdexcept>
#include <utility>

#include "gtest/gtest.h"
#include "point.hpp"

// The parameters are the latitude and the longitude
class PointValidCoordinatesTests : public ::testing::TestWithParam<std::pair<double, double>>
{
};

TEST_P(PointValidCoordinatesTests, ConstructorAcceptsCoordinates)
{
    auto [latitude, longitude] = GetParam();
    TrRouting::Point point(latitude, longitude);
    EXPECT_EQ(latitude, point.getLatitude());
    EXPECT_EQ(longitude, point.getLongitude());
}

INSTANTIATE_TEST_SUITE_P(Coordinates, PointValidCoordinatesTests, ::testing::Values(
    std::make_pair(45.5269, -73.58912),
    std::make_pair(90.0, 180.0),
    std::make_pair(-90.0, -180.0)
));

// The parameters are the latitude and the longitude
class PointInvalidCoordinatesTests : public ::testing::TestWithParam<std::pair<double, double>>
{
};

TEST_P(PointInvalidCoordinatesTests, ConstructorThrows)
{
    auto [latitude, longitude] = GetParam();
    EXPECT_THROW(TrRouting::Point(latitude, longitude), std::invalid_argument);
}

INSTANTIATE_TEST_SUITE_P(Coordinates, PointInvalidCoordinatesTests, ::testing::Values(
    std::make_pair(90.000001, 0.0),
    std::make_pair(-90.000001, 0.0),
    std::make_pair(0.0, 180.000001),
    std::make_pair(0.0, -180.000001),
    std::make_pair(std::numeric_limits<double>::quiet_NaN(), 0.0),
    std::make_pair(0.0, std::numeric_limits<double>::infinity())
));
