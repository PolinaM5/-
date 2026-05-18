#include "min_circle.h"

const double EPS = 1e-9;

double distanceSquared(const Point2D& p1, const Point2D& p2) {
    double dx = p1.x - p2.x;
    double dy = p1.y - p2.y;
    return dx * dx + dy * dy;
}

double distance(const Point2D& p1, const Point2D& p2) {
    return std::sqrt(distanceSquared(p1, p2));
}

Point2D findMidPoint(const LineSegment& segment) {
    Point2D mid;
    mid.x = (segment.start.x + segment.end.x) / 2.0;
    mid.y = (segment.start.y + segment.end.y) / 2.0;
    return mid;
}

Circle circleFromDiameter(const Point2D& p1, const Point2D& p2) {
    Circle c;
    c.center.x = (p1.x + p2.x) / 2.0;
    c.center.y = (p1.y + p2.y) / 2.0;
    c.radius = distance(p1, p2) / 2.0;
    return c;
}

static bool areCollinear(const Point2D& p1, const Point2D& p2, const Point2D& p3) {
    double area = (p2.x - p1.x) * (p3.y - p1.y) - (p2.y - p1.y) * (p3.x - p1.x);
    return std::abs(area) < EPS;
}

Circle circleFrom3Points(const Point2D& p1, const Point2D& p2, const Point2D& p3) {
    if (areCollinear(p1, p2, p3)) {
        double d12 = distanceSquared(p1, p2);
        double d13 = distanceSquared(p1, p3);
        double d23 = distanceSquared(p2, p3);
        
        if (d12 >= d13 && d12 >= d23)
            return circleFromDiameter(p1, p2);
        else if (d13 >= d12 && d13 >= d23)
            return circleFromDiameter(p1, p3);
        else
            return circleFromDiameter(p2, p3);
    }
    
    double d = 2.0 * (p1.x * (p2.y - p3.y) + p2.x * (p3.y - p1.y) + p3.x * (p1.y - p2.y));
    
    double ux = ((p1.x * p1.x + p1.y * p1.y) * (p2.y - p3.y) +
                 (p2.x * p2.x + p2.y * p2.y) * (p3.y - p1.y) +
                 (p3.x * p3.x + p3.y * p3.y) * (p1.y - p2.y)) / d;
    
    double uy = ((p1.x * p1.x + p1.y * p1.y) * (p3.x - p2.x) +
                 (p2.x * p2.x + p2.y * p2.y) * (p1.x - p3.x) +
                 (p3.x * p3.x + p3.y * p3.y) * (p2.x - p1.x)) / d;
    
    Circle c;
    c.center.x = ux;
    c.center.y = uy;
    c.radius = distance(c.center, p1);
    return c;
}

static bool getIntersectionPoint(const LineSegment& s1, const LineSegment& s2, Point2D& inter) {
    double x1 = s1.start.x, y1 = s1.start.y;
    double x2 = s1.end.x, y2 = s1.end.y;
    double x3 = s2.start.x, y3 = s2.start.y;
    double x4 = s2.end.x, y4 = s2.end.y;
    
    double denom = (x1 - x2) * (y3 - y4) - (y1 - y2) * (x3 - x4);
    if (std::abs(denom) < EPS) return false;
    
    double t = ((x1 - x3) * (y3 - y4) - (y1 - y3) * (x3 - x4)) / denom;
    double u = -((x1 - x2) * (y1 - y3) - (y1 - y2) * (x1 - x3)) / denom;
    
    if (t >= -EPS && t <= 1.0 + EPS && u >= -EPS && u <= 1.0 + EPS) {
        inter.x = x1 + t * (x2 - x1);
        inter.y = y1 + t * (y2 - y1);
        return true;
    }
    return false;
}

std::vector<Point2D> extractPointsFromSegments(const std::vector<LineSegment>& segments) {
    std::vector<Point2D> points;
    
    for (size_t i = 0; i < segments.size(); ++i) {
        points.push_back(segments[i].start);
        points.push_back(segments[i].end);
        points.push_back(findMidPoint(segments[i]));
    }
    
    for (size_t i = 0; i < segments.size(); ++i) {
        for (size_t j = i + 1; j < segments.size(); ++j) {
            Point2D inter;
            if (getIntersectionPoint(segments[i], segments[j], inter)) {
                points.push_back(inter);
            }
        }
    }
    for (size_t i = 0; i < points.size(); ++i) {
        for (size_t j = i + 1; j < points.size(); ++j) {
            if (std::abs(points[i].x - points[j].x) < EPS && 
                std::abs(points[i].y - points[j].y) < EPS) {
                points.erase(points.begin() + j);
                --j;
            }
        }
    }
    
    return points;
}

Circle minCircleHelper(std::vector<Point2D>& points, std::vector<Point2D> boundary, size_t n) {
    if (n == 0 || boundary.size() == 3) {
        if (boundary.empty()) {
            Circle c;
            c.center = {0, 0};
	    c.radius = -1;
            return c;
        }
        if (boundary.size() == 1) {
            Circle c;
            c.center = boundary[0];
            c.radius = 0;
            return c;
        }
        if (boundary.size() == 2) {
            return circleFromDiameter(boundary[0], boundary[1]);
        }
        if (boundary.size() == 3) {
            return circleFrom3Points(boundary[0], boundary[1], boundary[2]);
        }
    }
    
    size_t idx = rand() % n;
    Point2D p = points[idx];
    std::swap(points[idx], points[n - 1]);
    
    Circle c = minCircleHelper(points, boundary, n - 1);
    
    if (c.isValid() && c.contains(p)) {
        return c;
    }
    
    boundary.push_back(p);
    return minCircleHelper(points, boundary, n - 1);
}

Circle minCircle(std::vector<Point2D> points) {
    if (points.empty()) {
        Circle c;
        c.center = {0, 0};
        c.radius = -1;
        return c;
    }
    for (size_t i = 0; i < points.size(); ++i) {
        size_t j = rand() % points.size();
        std::swap(points[i], points[j]);
    }
    
    return minCircleHelper(points, std::vector<Point2D>(), points.size());
}

Circle MinimumEnclosingCircleForSegments(const std::vector<LineSegment>& segments) {
    if (segments.empty()) {
        Circle c;
        c.center = {0, 0};
        c.radius = -1;
        return c;
    }
    
    if (segments.size() == 1) {
        Point2D mid = findMidPoint(segments[0]);
        Circle c;
        c.center = mid;
        c.radius = distance(segments[0].start, segments[0].end) / 2.0;
        return c;
    }
    
    std::vector<Point2D> points = extractPointsFromSegments(segments);
    return minCircle(points);
}
