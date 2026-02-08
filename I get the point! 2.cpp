#include <iostream>
#include <cmath>

class Point {
public:
    Point(double x = 0.0, double y = 0.0) : x{ x }, y{ y } {}

    double getX() const { return x; }
    double getY() const { return y; }

    double operator-(const Point& other) const {
        double dx = x - other.x;
        double dy = y - other.y;
        return std::sqrt(dx * dx + dy * dy);
    }

    bool operator==(const Point& other) const {
        return x == other.x && y == other.y;
    }

    bool operator!=(const Point& other) const {
        return !(*this == other);
    }

    Point operator/(const Point& other) const {
        double mx = (x + other.x) / 2;
        double my = (y + other.y) / 2;
        return Point(mx, my);
    }

    // ++point (prefix) increments x
    Point& operator++() {
        ++x;
        return *this;
    }

    // point++ (postfix) increments y
    Point operator++(int) {
        Point temp = *this;
        ++y;
        return temp;
    }

    // --point (prefix) decrements x
    Point& operator--() {
        --x;
        return *this;
    }

    // point-- (postfix) decrements y
    Point operator--(int) {
        Point temp = *this;
        --y;
        return temp;
    }

    // point[0] -> x, point[1] -> y (no exceptions)
    double& operator[](int index) {
        if (index == 0)      return x;
        else if (index == 1) return y;

        // simple fallback: print error and return x by default
        std::cerr << "Index error: Point index must be 0 (x) or 1 (y)\n";
        return x;
    }

    const double& operator[](int index) const {
        if (index == 0)      return x;
        else if (index == 1) return y;

        std::cerr << "Index error: Point index must be 0 (x) or 1 (y)\n";
        return x;
    }

    // input: (x, y)
    friend std::istream& operator>>(std::istream& is, Point& p) {
        char ch1, ch2, ch3;
        double xx, yy;

        if (is >> ch1 >> xx >> ch2 >> yy >> ch3) {
            if (ch1 == '(' && ch2 == ',' && ch3 == ')') {
                p.x = xx;
                p.y = yy;
            }
            else {
                is.setstate(std::ios::failbit);
            }
        }
        return is;
    }

private:
    double x;
    double y;
};

std::ostream& operator<<(std::ostream& os, const Point& p) {
    os << "(" << p.getX() << ", " << p.getY() << ")";
    return os;
}

int main() {
    Point p1(1.0, 2.0);
    Point p2(4.0, 6.0);

    double d = p1 - p2;
    std::cout << "Distance: " << d << "\n";

    std::cout << std::boolalpha;
    std::cout << "p1 == p2? " << (p1 == p2) << "\n";
    std::cout << "p1 != p2? " << (p1 != p2) << "\n";

    Point mid = p1 / p2;
    std::cout << "Midpoint: " << mid << "\n";

    std::cout << "p1: " << p1 << "\n";
    std::cout << "p2: " << p2 << "\n";

    Point p(1.0, 2.0);
    ++p;
    p++;
    --p;
    p--;

    p[0] = 10;
    p[1] = 20;
    std::cout << "p after indexing: " << p << "\n";

    Point q;
    std::cout << "Enter point in format (x, y): ";
    std::cin >> q;
    if (std::cin) {
        std::cout << "You entered: " << q << "\n";
    }
    else {
        std::cout << "Invalid format!\n";
    }

    return 0;
}