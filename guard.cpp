/*

Startup code for the art gallery project
Computational Geometry
Laura Toma

*/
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

const int MAX_GUARDS = 7;

GLfloat white[3] = {1.0, 1.0, 1.0};

GLfloat colors[MAX_GUARDS][3] = {
    {1.0, 0.0, 0.0},  // red
    {0.0, 1.0, 0.0},  // green
    {0.0, 0.0, 1.0},  // blue
    {1.0, 0.0, 1.0},  // magenta
    {1.0, 1.0, 0.0},  // yellow
    {0.0, 1.0, 1.0},  // cyan
    {1.0, 0.65, 0.0}, // orange
};

/* global variables */
const int WINDOWSIZE = 1000;

// the museum
vector<point> poly;
vector<point> guards;
vector<vector<point>> guard_polygons;
vector<array<int, 2>> guard_directions;

// coordinates of the last mouse click
int POLY_INIT_MODE = 0;
int X = -10;
int Y = -10; // initialized to a point outside the
             // window

/* forward declarations of functions */
void display(void);
void keypress(unsigned char key, int x, int y);
void mouse_press(int button, int state, int x, int y);
void timer_func();

void draw_point(double x, double y, GLfloat color[3]);
void draw_polygon(GLfloat color[3], GLfloat coord_color[3], int show_coords);
void get_visible_poly(int guard_index);

/* ****************************** */
int main(int argc, char** argv) {
  /* initialize GLUT  */
  glutInit(&argc, argv);
  glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
  glutInitWindowSize(WINDOWSIZE, WINDOWSIZE);
  glutInitWindowPosition(100, 100);
  glutCreateWindow(argv[0]);

  /* register callback functions */
  glutDisplayFunc(display);
  glutKeyboardFunc(keypress);
  glutMouseFunc(mouse_press);
  glutIdleFunc(timer_func); // register this if you want it called at every
                            // frame

  // Enable blending
  glEnable(GL_BLEND);
  // Set the blending function
  glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

  /* init GL */
  /* set background color black*/
  glClearColor(0, 0, 0, 0);

  /* give control to event handler */
  glutMainLoop();
  return 0;
}

/* ****************************** */
/* draw the polygon */
void draw_polygon(GLfloat color[3], GLfloat coord_color[3], int show_coords) {
  if (poly.size() == 0)
    return;

  glColor3fv(color);
  glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
  glBegin(GL_LINE_LOOP);

  for (const auto& p : poly) {
    glVertex2f(p.x, p.y);
  }

  if (show_coords) {
    for (const auto& p : poly) {
      draw_point(p.x, p.y, coord_color);
    }
  }

  glEnd();
}

void draw_visible_polygon(int guard_index, int show_coords) {
  vector<point>& poly = guard_polygons[guard_index];
  point guard = guards[guard_index];
  GLfloat* color = colors[guard_index];

  printf("my color is %f %f %f\n", color[0], color[1], color[2]);

  if (poly.size() == 0)
    return;

  glColor4f(color[0], color[1], color[2], 0.3);
  glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
  glBegin(GL_TRIANGLE_FAN);

  // start with center point
  glVertex2f(guard.x, guard.y);
  for (const auto& p : poly) {
    glVertex2f(p.x, p.y);
  }
  // close the fan
  glVertex2f(poly[0].x, poly[0].y);
  glEnd();

  if (show_coords) {
    for (const auto& p : poly) {
      draw_point(p.x, p.y, color);
    }
  }

  glEnd();
}

/* draw a circle with center at (x,y) of radius r
   Our coordinate system is (0,WINSIZE) x (0, WINSIZE)
   with the origin in the lower left corner.
*/
void draw_point(double x, double y, GLfloat color[3]) {
  glColor3fv(color);
  glPointSize(6);

  glBegin(GL_POINTS);
  glVertex2f(x, y);
  glEnd();

  glRasterPos2f(x + 1, y + 1);
  // converted to int because it is less cluttered than having the decimals
  string coord = "(" + to_string((int)x) + "," + to_string((int)y) + ")";
  for (char c : coord) {
    glutBitmapCharacter(GLUT_BITMAP_HELVETICA_10, c);
  }
}

/* ****************************** */
/*  This is the function that renders the window. We registered this
   function as the "displayFunc". It will be called by GL every time
   the window needs to be rendered.
 */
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
  glScalef(2.0 / WINDOWSIZE, 2.0 / WINDOWSIZE, 1.0);
  // first translate the points to [-WINDOWSIZE/2, WINDOWSIZE/2]
  glTranslatef(-WINDOWSIZE / 2, -WINDOWSIZE / 2, 0);

  // draw the polygon stored in the global variable "poly"
  draw_polygon(white, white, 0);

  for (int i = 0; i < guards.size(); i++) {
    draw_visible_polygon(i, 0);
  }

  for (int i = 0; i < guards.size(); i++) {
    draw_point(guards[i].x, guards[i].y, colors[i]);
  }

  /* execute the drawing commands */
  glFlush();
}

/* ****************************** */
void keypress(unsigned char key, int x, int y) {
  switch (key) {
  case 'q':
    exit(0);
    break;
  case 's':
    POLY_INIT_MODE = !POLY_INIT_MODE;

    if (POLY_INIT_MODE) {
      poly.clear();
      guards.clear();
      for (vector<point>& poly : guard_polygons) {
        poly.clear();
      }
    } else {
      if (!is_polygon_simple(poly)) {
        printf("polygon must be simple, try again\n");
        poly.clear();
        POLY_INIT_MODE = 1;
      }
    }

    break;
  }

  glutPostRedisplay();
}

/*
void glutMouseFunc(void (*func)(int button, int state, int x, int y));

glutMouseFunc sets the mouse callback for the current window. When a
user presses and releases mouse buttons in the window, each press and
each release generates a mouse callback. The button parameter is one
of GLUT_LEFT_BUTTON, GLUT_MIDDLE_BUTTON, or GLUT_RIGHT_BUTTON. For
systems with only two mouse buttons, it may not be possible to
generate GLUT_MIDDLE_BUTTON callback. For systems with a single mouse
button, it may be possible to generate only a GLUT_LEFT_BUTTON
callback. The state parameter is either GLUT_UP or GLUT_DOWN
indicating whether the callback was due to a release or press
respectively. The x and y callback parameters indicate the window
relative coordinates when the mouse button state changed. If a
GLUT_DOWN callback for a specific button is triggered, the program can
assume a GLUT_UP callback for the same button will be generated
(assuming the window still has a mouse callback registered) when the
mouse button is released even if the mouse has moved outside the
window.
*/
void mouse_press(int button, int state, int x, int y) {
  if (state == GLUT_DOWN) { // mouse click detected
    //(x,y) are in window coordinates, where the origin is in the upper
    // left corner; our reference system has the origin in lower left
    // corner, this means we have to reflect y
    X = (int)x;
    Y = (int)(WINDOWSIZE - y);
    printf("mouse pressed at (%d,%d)\n", X, Y);

    if (POLY_INIT_MODE == 1) {
      // add to poly
      point p = {(double)X, (double)Y};
      poly.push_back(p);
    } else {
      if (guards.size() == MAX_GUARDS) {
        printf("all guards are placed\n");
        return;
      }

      // create a guard
      point guard = {(double)X, (double)Y};
      if (!is_point_in_polygon(guard, poly)) {
        printf("guard is not in polygon\n");
        return;
      }

      guards.push_back(guard);
      guard_polygons.push_back(vector<point>());

      int random_x = rand() % 3 - 1;
      int random_y = random_x ? rand() % 3 - 1 : 1;
      guard_directions.push_back({random_x * 2, random_y * 2});
      get_visible_poly(guards.size() - 1);
    }
  }

  glutPostRedisplay();
}

// this function is called every frame. Use for animations
void timer_func() {
  printf("timer_func: \n");

  // randomly move guards by a small amount
  for (int i = 0; i < guards.size(); i++) {
    point& guard = guards[i];
    guards[i].x += guard_directions[i][0];
    guards[i].y += guard_directions[i][1];

    if (!is_point_in_polygon(guard, poly)) {
      guards[i].x -= guard_directions[i][0];
      guards[i].y -= guard_directions[i][1];
      int random_x = rand() % 3 - 1;
      int random_y = random_x ? rand() % 3 - 1 : 1;
      guard_directions[i][0] = random_x * 2;
      guard_directions[i][1] = random_y * 2;
    } else {
      get_visible_poly(i);
    }
  }

  glutPostRedisplay();
}

void get_visible_poly(int guard_index) {
  vector<point>& visible_poly = guard_polygons[guard_index];
  visible_poly.clear();

  point guard = guards[guard_index];

  for (point& p : poly) {
    point p_intersection = get_first_intersection(poly, guard, p);
    if (p_intersection.x != 0 && p_intersection.y != 0) {
      visible_poly.push_back(p_intersection);
    }

    point p_left = get_offset_point(guard, p, -1);
    point p_left_intersection = get_first_intersection(poly, guard, p_left);
    if (p_left_intersection.x != 0 && p_left_intersection.y != 0) {
      visible_poly.push_back(p_left_intersection);
    }

    point p_right = get_offset_point(guard, p, 1);
    point p_right_intersection = get_first_intersection(poly, guard, p_right);
    if (p_right_intersection.x != 0 && p_right_intersection.y != 0) {
      visible_poly.push_back(p_right_intersection);
    }
  }

  // sort by radial angle counterclockwise
  sort(visible_poly.begin(), visible_poly.end(), [guard](point p1, point p2) {
    double angle1 = atan2(p1.y - guard.y, p1.x - guard.x);
    double angle2 = atan2(p2.y - guard.y, p2.x - guard.x);
    return angle1 < angle2;
  });
}
