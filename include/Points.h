#pragma once

struct Points {
    double x;
    double y;
    int id;
};

struct BoundingBox {
    double x_min, y_min;
    double x_max, y_max;
    bool contains(const Points &p) const {
        return p.x >= x_min && p.x < x_max && p.y >= y_min && p.y < y_max;
    }
    bool intersects(const BoundingBox &others) const {
        return !(others.x_min >= x_max || others.x_max <= x_min || 
                 others.y_min >= y_max || others.y_max <= y_min);
    }
};