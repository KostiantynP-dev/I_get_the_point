

#include <iostream>
#include <cmath>
class Point {
public:
	Point(double x = 0.0, double y = 0.0) : x{ x }, y{ y } {}

	double getX() const {
		return x;
	}

	double getY() const {
		return y;
	}

	double operator - (const Point& other) const
	{
		double dx = x - other.x;
		double dy = y - other.y;
		return std::sqrt(dx * dx + dy * dy);
	}

	bool operator == (const Point& other) const
	{
		return x == other.x && y == other.y;
	}

	bool operator != (const Point& other) const
	{
		return !(*this == other);
	}

	Point operator / (const Point& other) const
	{
		double mx = (x + other.x) / 2;
		double my = (y + other.y) / 2;
		return Point(mx, my);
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

	// Distance
	double d = p1 - p2;          // calls operator-
	std::cout << "Distance: " << d << "\n";

	// Equality / inequality
	std::cout << std::boolalpha;
	std::cout << "p1 == p2? " << (p1 == p2) << "\n";
	std::cout << "p1 != p2? " << (p1 != p2) << "\n";

	// Midpoint
	Point mid = p1 / p2;         // calls operator/
	std::cout << "Midpoint: " << mid << "\n";

	// Streaming a point directly
	std::cout << "p1: " << p1 << "\n";
	std::cout << "p2: " << p2 << "\n";

	return 0;
}
