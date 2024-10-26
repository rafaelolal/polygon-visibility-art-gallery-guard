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

#include <vector>

using namespace std;

GLfloat red[3] = {1.0, 0.0, 0.0};
GLfloat green[3] = {0.0, 1.0, 0.0};
GLfloat blue[3] = {0.0, 0.0, 1.0};
GLfloat black[3] = {0.0, 0.0, 0.0};
GLfloat white[3] = {1.0, 1.0, 1.0};
GLfloat gray[3] = {0.5, 0.5, 0.5};
GLfloat yellow[3] = {1.0, 1.0, 0.0};
GLfloat magenta[3] = {1.0, 0.0, 1.0};
GLfloat cyan[3] = {0.0, 1.0, 1.0};

/* global variables */
const int WINDOWSIZE = 750;

// the current polygon
vector<point> poly;
vector<reference_wrapper<point>> visible_points;
vector<point> visible_poly;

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

void initialize_polygon();
void print_polygon(vector<point>& poly);

/* ****************************** */
int main(int argc, char** argv) {

  initialize_polygon();
  print_polygon(poly);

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
  // glutIdleFunc(timer_func); //register this if you want it called at every
  // frame

  /* init GL */
  /* set background color black*/
  glClearColor(0, 0, 0, 0);

  /* give control to event handler */
  glutMainLoop();
  return 0;
}

/* ****************************** */
/* initialize  polygon stored in global variable poly
   The points are in our local coordinate system (0,WINSIZE) x (0, WINSIZE)
   with the origin in the lower left corner.
*/
void initialize_polygon() {

  // clear the vector, in case something was in it
  poly.clear();

  double rad = 100;
  point p;
  for (double a = 0; a < 2 * M_PI; a += .5) {
    p.x = WINDOWSIZE / 2 + rad * cos(a);
    p.y = WINDOWSIZE / 2 + rad * sin(a);
    poly.push_back(p);
  }
}

void get_visible_points() {
  printf("visible ran\n");

  // clear the vector, in case something was in it
  visible_points.clear();

  point guard;
  guard.x = X;
  guard.y = Y;

  for (int i = 0; i < poly.size(); i++) {
    point& p = poly[(i + 1) % poly.size()];
    if (is_visible(poly, guard, p)) {
      visible_points.push_back(ref(p));
    }
  }

  printf("visible ran %lu times\n", visible_points.size());
}

void get_boundary_points(vector<reference_wrapper<point>>& reflex_vertices,
                         vector<point>& boundary_points, point& guard) {
  for (point& p : reflex_vertices) {
    vector<point*> intersected;
    for (int i = 0; i < poly.size(); i++) {
      point& a = poly[i];
      point& b = poly[(i + 1) % poly.size()];

      if (line_seg_intersect(guard, p, a, b) != nullptr) {
        intersected.push_back(line_seg_intersect(guard, p, a, b));
      }
    }

    if (intersected.size() >= 3) {
      // Sort intersected points by distance from guard using lambda
      sort(intersected.begin(), intersected.end(),
           [&guard](point* p1, point* p2) {
             // Calculate squared distances to avoid square root
             int dist1 = (p1->x - guard.x) * (p1->x - guard.x) +
                         (p1->y - guard.y) * (p1->y - guard.y);
             int dist2 = (p2->x - guard.x) * (p2->x - guard.x) +
                         (p2->y - guard.y) * (p2->y - guard.y);
             return dist1 < dist2;
           });

      boundary_points.push_back(*intersected[2]);
    }
  }
}

void get_visible_poly() {
  vector<reference_wrapper<point>> reflex_vertices;

  for (point& p : visible_points) {
    if (is_reflex(poly, visible_points, p)) {
      reflex_vertices.push_back(ref(p));
    }
  }

  vector<point> boundary_points;
  point guard;
  guard.x = X;
  guard.y = Y;
  get_boundary_points(reflex_vertices, boundary_points, guard);

  // Create combined vector
  vector<point*> combined_points;

  // Add visible points
  for (auto& p_ref : visible_points) {
    combined_points.push_back(&p_ref.get());
  }

  // Add boundary points
  for (auto& p : boundary_points) {
    combined_points.push_back(&p);
  }

  // Sort by radial angle counterclockwise
  sort(combined_points.begin(), combined_points.end(),
       [&guard](const point* p1, const point* p2) {
         double angle1 = atan2(p1->y - guard.y, p1->x - guard.x);
         double angle2 = atan2(p2->y - guard.y, p2->x - guard.x);
         return angle1 < angle2;
       });

  // Store result in visible_poly
  visible_poly.clear();
  for (point* p : combined_points) {
    visible_poly.push_back(ref(*p));
  }
}

/* ****************************** */
/* draw the polygon */
void draw_polygon(vector<point>& poly, GLfloat color[3], int fill) {
  if (poly.size() == 0)
    return;

  // draw the filled polygon
  if (fill) {
    glColor3fv(color);
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    glBegin(GL_POLYGON);
    for (int i = 0; i < poly.size(); i++) {
      glVertex2f(poly[i].x, poly[i].y);
    }
    glEnd();
  }

  // draw the outline of the polygon
  // set color  and polygon mode
  glColor3fv(color);
  glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
  for (int i = 0; i < poly.size() - 1; i++) {
    // draw a line from point i to i+1
    glBegin(GL_LINES);
    glVertex2f(poly[i].x, poly[i].y);
    glVertex2f(poly[i + 1].x, poly[i + 1].y);
    glEnd();
  }

  // draw a line from the last point to the first
  int last = poly.size() - 1;
  glBegin(GL_LINES);
  glVertex2f(poly[last].x, poly[last].y);
  glVertex2f(poly[0].x, poly[0].y);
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

/* ******************************** */
void print_polygon(vector<point>& poly) {
  printf("polygon:");
  for (unsigned int i = 0; i < poly.size() - 1; i++) {
    printf("\tedge %d: [(%d,%d), (%d,%d)]\n", i, poly[i].x, poly[i].y,
           poly[i + 1].x, poly[i + 1].y);
  }
  // print last edge from last point to first point
  int last = poly.size() - 1;
  printf("\tedge %d: [(%d,%d), (%d,%d)]\n", last, poly[last].x, poly[last].y,
         poly[0].x, poly[0].y);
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
  draw_polygon(poly, yellow, 0);
  draw_polygon(visible_poly, red, 1);

  // draw a circle where the mouse was last clicked. Note that this
  // point is stored in global variables X, Y, which are
  // updated by the mouse handler function
  if (!POLY_INIT_MODE) {
    draw_point(X, Y, blue);

    for (point& p : visible_points) {
      draw_point(p.x, p.y, red);
    }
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
    if (!POLY_INIT_MODE) {
      poly.clear();
    }
    POLY_INIT_MODE = !POLY_INIT_MODE;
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
    X = x;
    Y = (WINDOWSIZE - y);
    printf("mouse pressed at (%d,%d)\n", X, Y);

    // if polygon mode is on,  add this point to poly
    if (POLY_INIT_MODE == 1) {
      // add this point to poly
      point p = {X, Y};
      poly.push_back(p);
    } else {
      get_visible_points();
      get_visible_poly();
    }
  }

  glutPostRedisplay();
}

// this function is called every frame. Use for animations
void timer_func() {

  printf("timer_func: \n");

  // if you want the window to be re-drawn, call this
  //  glutPostRedisplay();
}
