#ifndef TR_POINT
#define TR_POINT

#include <stdexcept>
#include <string>

namespace TrRouting
{
  
  class Point {
  
  public:
    
    /**
     * @param _latitude The latitude in WGS84 degrees, within [-90, 90]
     * @param _longitude The longitude in WGS84 degrees, within [-180, 180]
     * @throws std::invalid_argument If a coordinate is out of its range or is NaN
     */
    Point(double _latitude, double _longitude) : latitude(_latitude), longitude(_longitude) {
      if (!isValid()) {
        throw std::invalid_argument("The coordinates are out of the WGS84 range");
      }
    }
    /** @return double The latitude in WGS84 degrees */
    double getLatitude() const { return latitude; }
    /** @return double The longitude in WGS84 degrees */
    double getLongitude() const { return longitude; }
    std::string asWKT() { return "POINT(" + std::to_string(longitude) + " " + std::to_string(latitude) + ")"; }

  private:
    double latitude;
    double longitude;
    static constexpr double MAX_ABSOLUTE_LATITUDE = 90.0;
    static constexpr double MAX_ABSOLUTE_LONGITUDE = 180.0;

    /**
     * Check that the coordinates are within the range of the WGS84 degrees.
     * NaN coordinates are invalid, since any comparison with NaN is false.
     *
     * @return bool True if the latitude and the longitude are within their range
     */
    bool isValid() const {
      return latitude >= -MAX_ABSOLUTE_LATITUDE && latitude <= MAX_ABSOLUTE_LATITUDE
        && longitude >= -MAX_ABSOLUTE_LONGITUDE && longitude <= MAX_ABSOLUTE_LONGITUDE;
    }
    
  };
  
}

#endif // TR_POINT
