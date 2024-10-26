#ifndef __geom_h
#define __geom_h

#include <vector>

using namespace std;

struct point {
  int x;
  int y;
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

// compute the convex hull
void graham_scan(vector<point>& pts, vector<point>& hull);

bool is_visible(vector<point>& poly, point g, point& p);

bool is_reflex(vector<point>& poly,
               vector<reference_wrapper<point>> visible_points, point& p);

bool is_in(vector<reference_wrapper<point>> visible_points, point& p);

point* seg_seg_intersect(point a, point b, point c, point d);

point* line_seg_intersect(point a, point b, point c, point d);

#endif
