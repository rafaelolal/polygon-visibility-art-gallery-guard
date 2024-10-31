#ifndef __guard_h
#define __guard_h

#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif

void display(void);
void keypress(unsigned char key, int x, int y);
void mouse_press(int button, int state, int x, int y);
void animate();

void draw_point(int x, int y, GLfloat color[3]);
void draw_art_gallery(GLfloat color[3], GLfloat coord_color[3],
                      int show_coords);
void draw_visible_polygon(int guard_index, int show_coords);
void get_visible_poly(int guard_index);

#endif
