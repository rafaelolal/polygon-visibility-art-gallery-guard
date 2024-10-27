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

intersection_result seg_seg_intersect_helper(point a, point b, point c,
                                             point d) {
  intersection_result result = {}; // Zero-initialize all members

  double denominator = (d.y - c.y) * (b.x - a.x) - (d.x - c.x) * (b.y - a.y);

  // parallel lines
  if (denominator == 0) {
    result.is_parallel = 1;
    return result;
  }

  double ua =
      ((d.x - c.x) * (a.y - c.y) - (d.y - c.y) * (a.x - c.x)) / denominator;
  double ub =
      ((b.x - a.x) * (a.y - c.y) - (b.y - a.y) * (a.x - c.x)) / denominator;

  result.ua = ua;
  result.ub = ub;

  double x = (a.x + ua * (b.x - a.x));
  double y = (a.y + ua * (b.y - a.y));
  result.intersection = point{x, y};

  return result;
}

intersection_result* ray_seg_intersect(point a, point b, point c, point d) {
  printf("my ray_seg_intersect started\n");
  fflush(stdout);

  intersection_result result = seg_seg_intersect_helper(a, b, c, d);

  if (result.is_parallel) {
    return nullptr;
  }

  if (result.ua < 0 || result.ub < 0 || result.ub > 1) {
    return nullptr;
  }

  intersection_result* result_ptr = new intersection_result(result);

  printf("my ray_seg_intersect ended\n");
  fflush(stdout);
  return result_ptr;
}

int seg_seg_proper_intersect(point a, point b, point c, point d) {
  intersection_result result = seg_seg_intersect_helper(a, b, c, d);

  if (result.is_parallel) {
    return 0;
  }

  if (result.ua <= 0 || result.ua >= 1 || result.ub <= 0 || result.ub >= 1) {
    return 0;
  }

  return 1;
}

int is_polygon_simple(vector<point> poly) {
  if (poly.size() < 3) {
    return 0;
  }

  for (int i = 0; i < poly.size() + 1; i++) {
    point a = poly[i];
    point b = poly[(i + 1) % poly.size()];

    for (int j = i + 2; j < poly.size(); j++) {
      point c = poly[j];
      point d = poly[(j + 1) % poly.size()];
      if (seg_seg_proper_intersect(a, b, c, d)) {
        return 0;
      }
    }
  }

  return 1;
}

point get_offset_point(point a, point b, double offset) {
  printf("my get_offset started\n");
  fflush(stdout);

  double dx = b.x - a.x;
  double dy = b.y - a.y;

  double x = b.x - offset * dy;
  double y = b.y + offset * dx;

  printf("my get_offset ended\n");
  fflush(stdout);

  return point{x, y};
}

point get_first_intersection(vector<point>& poly, point guard, point b) {
  printf("my get_first_intersection started\n");
  fflush(stdout);

  vector<point> intersections;

  for (int i = 0; i < poly.size(); i++) {
    point& c = poly[i];
    point& d = poly[(i + 1) % poly.size()];

    intersection_result* result = ray_seg_intersect(guard, b, c, d);
    if (result != nullptr) {
      intersections.push_back(result->intersection);
    }
    // delete result;
  }

  sort(intersections.begin(), intersections.end(), [guard](point p1, point p2) {
    // Calculate squared distances to avoid square root
    int dist1 = pow((p1.x - guard.x), 2) + pow((p1.y - guard.y), 2);
    int dist2 = pow((p2.x - guard.x), 2) + pow((p2.y - guard.y), 2);
    return dist1 < dist2;
  });

  printf("my get_first_intersection ended\n");
  fflush(stdout);

  printf("my intersections size: %zu\n", intersections.size());

  // printf all points
  printf("point guard x, y: %f, %f\n", guard.x, guard.y);
  printf("point b x, y: %f, %f\n", b.x, b.y);

  fflush(stdout);

  if (intersections.empty()) {
    return point{0, 0};
  }

  return intersections[0];
}

int is_point_in_polygon(point p, vector<point> polygon) {
  if (polygon.size() < 3)
    return 0;

  int crossings = 0;
  point outside = {-1.0, p.y}; // point guaranteed to be outside

  // Check each edge of the polygon
  for (size_t i = 0; i < polygon.size(); i++) {
    size_t j = (i + 1) % polygon.size();

    // Create edge from polygon[i] to polygon[j]
    intersection_result result =
        seg_seg_intersect_helper(outside, p, polygon[i], polygon[j]);

    if (!result.is_parallel) {
      if (result.ua > 0 && result.ua < 1 && result.ub > 0 && result.ub < 1) {
        crossings++;
      }
    }
  }

  // Odd number of crossings means point is inside
  return (crossings % 2) == 1;
}
