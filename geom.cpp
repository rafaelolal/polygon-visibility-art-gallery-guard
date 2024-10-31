#include "geom.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

#include <cmath>
#include <vector>

using namespace std;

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

  int x = (int)round(a.x + ua * (b.x - a.x));
  int y = (int)round(a.y + ua * (b.y - a.y));
  result.intersection = point{x, y};

  return result;
}

intersection_result* ray_seg_intersect(point a, point b, point c, point d) {
  fflush(stdout);

  intersection_result result = seg_seg_intersect_helper(a, b, c, d);

  if (result.is_parallel) {
    return nullptr;
  }

  // ensures intersections after the segment ab are allowed
  if (result.ua < 0 || result.ub < 0 || result.ub > 1) {
    return nullptr;
  }

  intersection_result* result_ptr = new intersection_result(result);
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

int seg_seg_intersect(point a, point b, point c, point d) {
  intersection_result result = seg_seg_intersect_helper(a, b, c, d);

  if (result.is_parallel) {
    return 1;
  }

  if (result.ua < 0 || result.ua > 1 || result.ub < 0 || result.ub > 1) {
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
  double dx = b.x - a.x;
  double dy = b.y - a.y;

  int x = (int)(b.x - offset * dy);
  int y = (int)ceil(b.y + offset * dx);

  return point{x, y};
}

point get_first_intersection(vector<point> gallery, point guard, point b) {
  vector<point> intersections;

  // look for intersections ray guard-b with each edge of the gallery
  for (int i = 0; i < gallery.size(); i++) {
    int j = (i + 1) % gallery.size();
    intersection_result* result =
        ray_seg_intersect(guard, b, gallery[i], gallery[j]);
    if (result != nullptr) {
      intersections.push_back(result->intersection);
    }
  }

  // sort intersections by distance from guard
  sort(intersections.begin(), intersections.end(), [guard](point p1, point p2) {
    // calculate squared distances to avoid square root
    int dist1 = pow((p1.x - guard.x), 2) + pow((p1.y - guard.y), 2);
    int dist2 = pow((p2.x - guard.x), 2) + pow((p2.y - guard.y), 2);
    return dist1 < dist2;
  });

  return intersections[0];
}

int is_point_in_polygon(point p, vector<point> polygon) {
  if (polygon.size() < 3)
    return 0;

  int crossings = 0;
  // used to create a ray from p to the left
  point adjacent = {p.x - 1, p.y};

  // check each edge of the polygon
  for (size_t i = 0; i < polygon.size(); i++) {
    size_t j = (i + 1) % polygon.size();

    // Create edge from polygon[i] to polygon[j]
    if (ray_seg_intersect(adjacent, p, polygon[i], polygon[j]) != nullptr) {
      crossings++;
    }
  }

  // odd number of crossings means point is inside
  return (crossings % 2) == 1;
}
