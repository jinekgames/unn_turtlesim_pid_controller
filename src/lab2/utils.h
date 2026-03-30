#pragma once

struct Coordinate {
    double x = 0;
    double y = 0;
    Coordinate() = default;
    Coordinate(double _x, double _y) : x{_x}, y{_y} {}
};
