#include "geom.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

#include <vector>

using namespace std;

int signed_area2D(point a, point b, point c) {
  int Ax = b.x - a.x;
  int Ay = b.y - a.y;
  int Bx = c.x - a.x;
  int By = c.y - a.y;

  return Ax * By - Ay * Bx;
}

/* **************************************** */
/* return 1 if p,q,r collinear, and 0 otherwise */
int collinear(point p, point q, point r) { return signed_area2D(p, q, r) == 0; }

/* **************************************** */
/* return 1 if c is  strictly left of ab; 0 otherwise */
int left_strictly(point a, point b, point c) {
  return signed_area2D(a, b, c) > 0;
}

/* return 1 if c is left of ab or on ab; 0 otherwise */
int left_on(point a, point b, point c) { return signed_area2D(a, b, c) >= 0; }

// compute the convex hull
void graham_scan(vector<point>& pts, vector<point>& hull) {

  printf("hull2d (graham scan): start\n");
  hull.clear(); // should be empty, but clear it to be safe

  // just for fun: at the moment the hull is the bounding box of pts!
  // erase this and insert your code instead
  int x1, x2, y1, y2;
  if (pts.size() > 0) {
    x1 = x2 = pts[0].x;
    y1 = y2 = pts[0].y;

    for (int i = 1; i < pts.size(); i++) {
      if (pts[i].x < x1)
        x1 = pts[i].x;
      if (pts[i].x > x2)
        x2 = pts[i].x;
      if (pts[i].y < y1)
        y1 = pts[i].y;
      if (pts[i].y > y2)
        y2 = pts[i].y;
    }
    point p1 = {x1, y1}, p2 = {x2, y1}, p3 = {x2, y2}, p4 = {x1, y2};
    hull.push_back(p1);
    hull.push_back(p2);
    hull.push_back(p3);
    hull.push_back(p4);
  }

  printf("hull2d (graham scan): end\n");
  return;
}

bool is_visible(vector<point>& poly, point g, point& p) {
  printf("my p is %d, %d\n", p.x, p.y);
  for (int i = 0; i < poly.size(); i++) {
    // TODO: might have to check if it intersects twice
    // because p is part of poly and it will intersect itself
    point& a = poly[i];
    point& b = poly[(i + 1) % poly.size()];

    printf("a: %d, %d\n", a.x, a.y);
    printf("b: %d, %d\n", b.x, b.y);
    if ((&p == &a) || (&p == &b)) {
      printf("a or b is p\n");
      continue;
    }

    if (seg_seg_intersect(g, p, a, b) != nullptr) {
      printf("my false\n");
      return false;
    }
  }

  printf("my true\n");
  return true;
}

bool is_reflex(vector<point>& poly,
               vector<reference_wrapper<point>> visible_points, point& p) {
  for (int i = 0; i < poly.size(); i++) {
    point& b = poly[i];
    if (&p != &b) {
      continue;
    }

    // point a is one before p and point c is one after p
    point& a = poly[(i - 1 + poly.size()) % poly.size()];
    point& c = poly[(i + 1) % poly.size()];

    // right strictly
    // the third point is strictly right of a and b(p)
    if (!left_on(a, b, c) &&
        !(is_in(visible_points, a) && is_in(visible_points, c))) {
      return true;
    }

    return false;
  }
  printf("my something went wrong\n");
  return false;
}

bool is_in(vector<reference_wrapper<point>> visible_points, point& p) {
  for (point& p2 : visible_points) {
    if (&p == &p2) {
      return true;
    }
  }
  return false;
}

point* seg_seg_intersect(point a, point b, point c, point d) {
  double denominator = (d.y - c.y) * (b.x - a.x) - (d.x - c.x) * (b.y - a.y);

  if (denominator == 0) {
    return nullptr;
  }

  double ua =
      ((d.x - c.x) * (a.y - c.y) - (d.y - c.y) * (a.x - c.x)) / denominator;
  double ub =
      ((b.x - a.x) * (a.y - c.y) - (b.y - a.y) * (a.x - c.x)) / denominator;

  if (ua < 0 || ua > 1 || ub < 0 || ub > 1) {
    return nullptr;
  }

  point* intersection = new point;
  intersection->x = a.x + ua * (b.x - a.x);
  intersection->y = a.y + ua * (b.y - a.y);

  return intersection;
}

point* line_seg_intersect(point a, point b, point c, point d) {
  double denominator = (d.y - c.y) * (b.x - a.x) - (d.x - c.x) * (b.y - a.y);

  if (denominator == 0) {
    return nullptr;
  }

  double ua =
      ((d.x - c.x) * (a.y - c.y) - (d.y - c.y) * (a.x - c.x)) / denominator;
  double ub =
      ((b.x - a.x) * (a.y - c.y) - (b.y - a.y) * (a.x - c.x)) / denominator;

  if (ua < 0 || ub < 0 || ub > 1) {
    return nullptr;
  }

  point* intersection = new point;
  intersection->x = a.x + ub * (b.x - a.x);
  intersection->y = a.y + ub * (b.y - a.y);

  return intersection;
}