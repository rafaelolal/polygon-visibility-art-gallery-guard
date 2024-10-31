#ifndef __geom_h
#define __geom_h

#include <vector>

using namespace std;

struct point {
  int x;
  int y;
};

struct intersection_result {
  int is_parallel;
  point intersection;
  double ua;
  double ub;
};

/**
 * uses the parametric form of a line to determine if two line segments
 * intersect
 * Returns information about the intersection
 *
 * used by ray_seg_intersect, seg_seg_proper_intersect, and seg_seg_intersect
 */
intersection_result seg_seg_intersect_helper(point a, point b, point c,
                                             point d);

/**
 * determines if a ray from a and passes through b intersects with the line cd
 * returns the point of intersection
 *
 * used by get_first_intersection
 */
intersection_result* ray_seg_intersect(point a, point b, point c, point d);

/**
 * determines if two line segments intersect, but not at the endpoints
 * returns 1 if they do, 0 if they don't
 *
 * used by is_polygon_simple
 */
int seg_seg_proper_intersect(point a, point b, point c, point d);

/**
 * determines if two lines intersect including at the endpoints
 * returns 1 if they do, 0 if they don't
 *
 * used by the animate function to ensure the guards don't leave the polygon
 */
int seg_seg_intersect(point a, point b, point c, point d);

/**
 * slightly offsets point b from line ab by computing a perpendicular line and
 * then scaling by the offset
 * returns the point offset by offset
 *
 * used by get_visible_poly to help find what the guard can see around corners
 */
point get_offset_point(point a, point b, double offset);

/**
 * finds all the intersections between a ray from a and b and the polygon
 * returns the first intersection
 *
 * used by get_visible_poly to find the first "wall" the guard can see
 */
point get_first_intersection(vector<point> poly, point a, point b);

/**
 * determines if a point is inside a polygon by counting the number of times a
 * ray from the polygon to the outside intersects with the polygon
 * returns 1 if it is, 0 if it isn't
 *
 * used by mouse_press to ensure the user is clicking inside the polygon
 */
int is_point_in_polygon(point p, vector<point> polygon);

/**
 * determines if a polygon is simple by ensuring no edge intersects another
 * edge except at the endpoints
 *
 * used by mouse_press to ensure the user is drawing a simple polygon
 */
int is_polygon_simple(vector<point> polygon);

#endif
