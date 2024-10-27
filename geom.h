#ifndef __geom_h
#define __geom_h

#include <vector>

using namespace std;

struct point {
  double x;
  double y;
};

struct intersection_result {
  int is_parallel;
  point intersection;
  double ua;
  double ub;
};

/* returns 2 times the signed area of triangle abc. The area is
   positive if c is to the left of ab, 0 if a,b,c are collinear and
   negative if c is to the right of ab
 */
int signed_area2D(point a, point b, point c);

/* return 1 if p,q,r collinear, and 0 otherwise */
int collinear(point p, point q, point r);

/* return 1 if c is  strictly left of ab; 0 otherwise */
int left_strictly(point a, point b, point c);

/* return 1 if c is left of ab or on ab; 0 otherwise */
int left_on(point a, point b, point c);

intersection_result seg_seg_intersect_helper(point a, point b, point c,
                                             point d);

point get_offset_point(point a, point b, double offset);

intersection_result* ray_seg_intersect(point a, point b, point c, point d);

int seg_seg_proper_intersect(point a, point b, point c, point d);

point get_first_intersection(vector<point>& poly, point a, point b);

int is_point_in_polygon(point p, vector<point> polygon);

int is_polygon_simple(vector<point> polygon);

#endif
