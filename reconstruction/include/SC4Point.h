#ifndef SC4_SC4POINT_H
#define SC4_SC4POINT_H
// SC4Point: a cell or a point of the map, or a point of a response curve (0x005F4760, cSC4ResponseCurve::GetResponseCurveData). Name:
// gzcom-dll and the Mac build.

template <class T> struct SC4Point
{
	SC4Point() {}
	SC4Point(T newX, T newY) : x(newX), y(newY) {}
	SC4Point(const SC4Point &other) : x(other.x), y(other.y) {}

	T x, y;
};

#endif
