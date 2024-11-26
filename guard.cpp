#include "guard.h"
#include "geom.h"

#include <assert.h>
#include <functional>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif

#include <array>
#include <vector>

using namespace std;

const int WINDOW_SIZE = 750;

GLfloat WHITE[3] = {1.0, 1.0, 1.0};
const int MAX_GUARDS = 7;
GLfloat COLORS[MAX_GUARDS][3] = {
    {1.0, 0.0, 0.0},  // red
    {0.0, 1.0, 0.0},  // green
    {0.0, 0.0, 1.0},  // blue
    {1.0, 0.0, 1.0},  // magenta
    {1.0, 1.0, 0.0},  // yellow
    {0.0, 1.0, 1.0},  // cyan
    {1.0, 0.65, 0.0}, // orange
};

vector<point> ART_GALLERY;
vector<vector<point>> GUARD_POLYGONS;
vector<point> GUARDS;
vector<array<int, 2>> GUARD_DIRECTIONS;

int IS_DRAWING_ART_GALLERY = 1;
int MOUSE_X = -10;
int MOUSE_Y = -10;

int main(int argc, char** argv) {
  /* initialize GLUT  */
  glutInit(&argc, argv);
  glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
  glutInitWindowSize(WINDOW_SIZE, WINDOW_SIZE);
  glutInitWindowPosition(100, 100);
  glutCreateWindow(argv[0]);

  /* register callback functions */
  glutDisplayFunc(display);
  glutKeyboardFunc(keypress);
  glutMouseFunc(mouse_press);
  glutIdleFunc(animate); // register this if you want it called at every
                         // frame

  // enable blending
  glEnable(GL_BLEND);
  // set the blending function
  glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

  /* init GL */
  /* set background color black*/
  glClearColor(0, 0, 0, 0);

  /* give control to event handler */
  glutMainLoop();

  return 0;
}

void get_visible_poly(int guard_index) {
  vector<point>& visible_poly = GUARD_POLYGONS[guard_index];
  visible_poly.clear();

  point guard = GUARDS[guard_index];

  for (point& p : ART_GALLERY) {
    // send ray from guard to p
    point p_intersection = get_first_intersection(ART_GALLERY, guard, p);
    visible_poly.push_back(p_intersection);

    // send ray from guard to slightly left of p
    point p_left = get_offset_point(guard, p, -0.1);
    point p_left_intersection =
        get_first_intersection(ART_GALLERY, guard, p_left);
    visible_poly.push_back(p_left_intersection);

    // send ray from guard to slightly right of p
    point p_right = get_offset_point(guard, p, 0.1);
    point p_right_intersection =
        get_first_intersection(ART_GALLERY, guard, p_right);
    visible_poly.push_back(p_right_intersection);
  }

  // sort by radial angle counterclockwise
  sort(visible_poly.begin(), visible_poly.end(), [guard](point p1, point p2) {
    double angle1 = atan2(p1.y - guard.y, p1.x - guard.x);
    double angle2 = atan2(p2.y - guard.y, p2.x - guard.x);
    return angle1 < angle2;
  });
}

void draw_visible_polygon(int guard_index, int show_coords) {
  vector<point>& visible_poly = GUARD_POLYGONS[guard_index];
  point guard = GUARDS[guard_index];
  GLfloat* color = COLORS[guard_index];

  if (visible_poly.size() == 0)
    return;

  glColor4f(color[0], color[1], color[2], 0.3);
  glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
  glBegin(GL_TRIANGLE_FAN);

  // drawing the polygon as a triangulation to ensure correct drawing
  // of concave polygons
  // start with center point
  glVertex2f(guard.x, guard.y);
  for (const auto& p : visible_poly) {
    glVertex2f(p.x, p.y);
  }
  // close the fan
  glVertex2f(visible_poly[0].x, visible_poly[0].y);
  glEnd();

  if (show_coords) {
    for (const auto& p : visible_poly) {
      draw_point(p.x, p.y, color);
    }
  }

  glEnd();
}

void draw_art_gallery(GLfloat color[3], GLfloat coord_color[3],
                      int show_coords) {
  if (ART_GALLERY.size() == 0)
    return;

  glColor3fv(color);
  glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
  glBegin(GL_LINE_LOOP);

  for (const auto& p : ART_GALLERY) {
    glVertex2f(p.x, p.y);
  }

  if (show_coords) {
    for (const auto& p : ART_GALLERY) {
      draw_point(p.x, p.y, coord_color);
    }
  }

  glEnd();
}

void draw_point(int x, int y, GLfloat color[3]) {
  glColor3fv(color);
  glPointSize(6);

  glBegin(GL_POINTS);
  glVertex2f(x, y);
  glEnd();

  // glRasterPos2f(x + 1, y + 1);
  // string coord = "(" + to_string(x) + "," + to_string(y) + ")";
  // for (char c : coord) {
  //   glutBitmapCharacter(GLUT_BITMAP_HELVETICA_10, c);
  // }
}

void display(void) {
  glClear(GL_COLOR_BUFFER_BIT);
  // clear all modeling transformations
  glMatrixMode(GL_MODELVIEW);
  glLoadIdentity();

  /* The default GL window is [-1,1]x[-1,1]x[-1,1] with the origin in
     the center. The camera is at (0,0,0) looking down negative
     z-axis.

     The points are in the range [0, WINSIZE] x [0, WINSIZE] so they
     need to be mapped to [-1,1]x [-1,1] */

  // scale the points to [0,2]x[0,2]
  glScalef(2.0 / WINDOW_SIZE, 2.0 / WINDOW_SIZE, 1.0);
  // first translate the points to [-WINDOW_SIZE/2, WINDOW_SIZE/2]
  glTranslatef(-WINDOW_SIZE / 2, -WINDOW_SIZE / 2, 0);

  // drawings
  draw_art_gallery(WHITE, WHITE, 0);

  for (int i = 0; i < GUARDS.size(); i++) {
    draw_visible_polygon(i, 0);
  }

  for (int i = 0; i < GUARDS.size(); i++) {
    draw_point(GUARDS[i].x, GUARDS[i].y, COLORS[i]);
  }

  /* execute the drawing commands */
  glFlush();
}

void keypress(unsigned char key, int x, int y) {
  switch (key) {
  case 'q':
    exit(0);
    break;
  case 's':
    IS_DRAWING_ART_GALLERY = !IS_DRAWING_ART_GALLERY;

    if (IS_DRAWING_ART_GALLERY) {
      ART_GALLERY.clear();
      GUARDS.clear();
      // clear all guard polygons
      for (vector<point>& visible_poly : GUARD_POLYGONS) {
        visible_poly.clear();
      }
    } else {
      if (!is_polygon_simple(ART_GALLERY)) {
        printf("polygon must be simple, try again\n");
        ART_GALLERY.clear();
        IS_DRAWING_ART_GALLERY = 1;
      }
    }

    printf("mouse mode is: %s\n",
           IS_DRAWING_ART_GALLERY ? "drawing gallery" : "placing guards");

    break;
  }

  glutPostRedisplay();
}

void mouse_press(int button, int state, int x, int y) {
  if (state == GLUT_DOWN) {
    // (x,y) are in window coordinates, where the origin is in the upper left
    // corner
    // our reference system has the origin in lower left corner, this means we
    // have to reflect y
    MOUSE_X = (int)x;
    MOUSE_Y = (int)(WINDOW_SIZE - y);

    printf("mouse pressed at (%d, %d)\n", MOUSE_X, MOUSE_Y);

    if (IS_DRAWING_ART_GALLERY == 1) {
      // add to ART_GALLERY
      point p = {MOUSE_X, MOUSE_Y};
      ART_GALLERY.push_back(p);
    } else {
      // add to GUARDS
      if (GUARDS.size() == MAX_GUARDS) {
        printf("all guards are placed\n");
        return;
      }

      point guard = {MOUSE_X, MOUSE_Y};
      if (!is_point_in_polygon(guard, ART_GALLERY)) {
        printf("guard is not in polygon\n");
        return;
      }

      GUARDS.push_back(guard);
      GUARD_POLYGONS.push_back(vector<point>());
      get_visible_poly(GUARDS.size() - 1);

      // add random direction to GUARD_DIRECTIONS
      int random_x = rand() % 3 - 1;
      // ensures the guard doesn't stay still
      int left_or_right = rand() % 2 ? -1 : 1;
      int random_y = random_x ? rand() % 3 - 1 : left_or_right;
      GUARD_DIRECTIONS.push_back({random_x, random_y});
    }
  }

  glutPostRedisplay();
}

void animate() {
  for (int i = 0; i < GUARDS.size(); i++) {
    point& guard = GUARDS[i];

    // overshoot so the guard stops before the edge of the polygon
    point next_pos = {guard.x + GUARD_DIRECTIONS[i][0] * 4,
                      guard.y + GUARD_DIRECTIONS[i][1] * 4};

    // check if movement path intersects any polygon edge
    bool will_intersect = false;
    for (int j = 0; j < ART_GALLERY.size(); j++) {
      int k = (j + 1) % ART_GALLERY.size();
      if (seg_seg_intersect(guard, next_pos, ART_GALLERY[j], ART_GALLERY[k])) {
        will_intersect = true;
        break;
      }
    }

    if (!will_intersect) {
      // move guard
      GUARDS[i].x += GUARD_DIRECTIONS[i][0];
      GUARDS[i].y += GUARD_DIRECTIONS[i][1];
      get_visible_poly(i);
    } else {
      // change direction
      int random_x = rand() % 3 - 1;
      int left_or_right = rand() % 2 ? -1 : 1;
      int random_y = random_x ? rand() % 3 - 1 : left_or_right;
      GUARD_DIRECTIONS[i][0] = random_x;
      GUARD_DIRECTIONS[i][1] = random_y;
    }

    glutPostRedisplay();
  }
}