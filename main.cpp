#include "min_circle.h"
#include <iostream>
#include <iomanip>

int main() {
    std::cout << std::fixed << std::setprecision(6);

    std::cout << "1: один отрезок [0,0] - [4,0]" << std::endl;
    LineSegment s1 = {{0, 0}, {4, 0}};
    Circle c1 = MinimumEnclosingCircleForSegments({s1});
    std::cout << "Центер: (" << c1.center.x << ", " << c1.center.y << ")" << std::endl;
    std::cout << "Радиус: " << c1.radius << std::endl << std::endl;
    

    std::cout << "2: Два отрезка [0,0]-[4,0] и [2,0]-[2,3]" << std::endl;
    LineSegment s2 = {{0, 0}, {4, 0}};
    LineSegment s3 = {{2, 0}, {2, 3}};
    Circle c2 = MinimumEnclosingCircleForSegments({s2, s3});
    std::cout << "Центер: (" << c2.center.x << ", " << c2.center.y << ")" << std::endl;
    std::cout << "Радиус: " << c2.radius << std::endl << std::endl;
    
    std::cout << "3: Треугольник" << std::endl;
    LineSegment t1 = {{0, 0}, {4, 0}};
    LineSegment t2 = {{4, 0}, {2, 3}};
    LineSegment t3 = {{2, 3}, {0, 0}};
    Circle c3 = MinimumEnclosingCircleForSegments({t1, t2, t3});
    std::cout << "Центер: (" << c3.center.x << ", " << c3.center.y << ")" << std::endl;
    std::cout << "Радиус: " << c3.radius << std::endl << std::endl;
   
    std::cout << "4: Квадрат" << std::endl;
    LineSegment sq1 = {{0, 0}, {2, 0}};
    LineSegment sq2 = {{2, 0}, {2, 2}};
    LineSegment sq3 = {{2, 2}, {0, 2}};
    LineSegment sq4 = {{0, 2}, {0, 0}};
    Circle c4 = MinimumEnclosingCircleForSegments({sq1, sq2, sq3, sq4});
    std::cout << "Центер: (" << c4.center.x << ", " << c4.center.y << ")" << std::endl;
    std::cout << "Радиус: " << c4.radius << std::endl << std::endl;
    
    std::cout << "5: Пустой вектор" << std::endl;
    Circle c5 = MinimumEnclosingCircleForSegments({});
    std::cout << "Радиус: " << c5.radius << " (invalid circle)" << std::endl;
    
    return 0;
}

