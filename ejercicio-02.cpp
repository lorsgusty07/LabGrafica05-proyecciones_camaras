#include <GL/glut.h>
#include <cmath>
#include <string>

float rotationAngle = 0.0f;
int windowWidth = 800;
int windowHeight = 400;

void drawGrid() {
  glLineWidth(1.0f);
  glColor3f(0.7f, 0.7f, 0.7f);
  glBegin(GL_LINES);
  for (float i = -5.0f; i <= 5.0f; i += 1.0f) {
    glVertex3f(i, -1.5f, -5.0f);
    glVertex3f(i, -1.5f, 5.0f);
    glVertex3f(-5.0f, -1.5f, i);
    glVertex3f(5.0f, -1.5f, i);
  }
  glEnd();
}

void drawAxes() {
  glLineWidth(2.0f);
  glBegin(GL_LINES);
  glColor3f(1.0f, 0.3f, 0.3f);
  glVertex3f(-6.0f, -1.5f, 0.0f);
  glVertex3f(6.0f, -1.5f, 0.0f);
  glColor3f(0.3f, 1.0f, 0.3f);
  glVertex3f(0.0f, -1.5f, 0.0f);
  glVertex3f(0.0f, 3.0f, 0.0f);
  glColor3f(0.3f, 0.3f, 1.0f);
  glVertex3f(0.0f, -1.5f, -6.0f);
  glVertex3f(0.0f, -1.5f, 6.0f);
  glEnd();
}

void drawSceneObjects() {
  drawGrid();
  drawAxes();

  glPushMatrix();
  glTranslatef(-2.2f, 0.0f, -2.5f);
  glRotatef(rotationAngle, 0.0f, 1.0f, 0.0f);
  glRotatef(45.0f, 1.0f, 0.0f, 0.0f);
  glColor3f(0.2f, 1.0f, 0.2f);
  glutWireSphere(0.5, 10, 10);
  glPopMatrix();

  glPushMatrix();
  glTranslatef(0.0f, 0.0f, 0.0f);
  glRotatef(rotationAngle, 0.0f, 1.0f, 0.0f);
  glColor3f(0.0f, 0.8f, 1.0f);
  glutWireTeapot(1.0);
  glPopMatrix();

  glPushMatrix();
  glTranslatef(2.2f, 0.0f, 2.5f);
  glRotatef(rotationAngle, 0.0f, 1.0f, 0.0f);
  glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
  glColor3f(1.0f, 0.2f, 0.8f);
  glutWireTorus(0.5, 1.5, 10, 10);
  glPopMatrix();
}

void drawHUD(const std::string &title, int w, int h) {
  glMatrixMode(GL_PROJECTION);
  glPushMatrix();
  glLoadIdentity();
  glOrtho(0, w, 0, h, -1, 1);
  glMatrixMode(GL_MODELVIEW);
  glPushMatrix();
  glLoadIdentity();
  glColor3f(1.0f, 1.0f, 1.0f);
  glRasterPos2f(20.0f, h - 35.0f);
  for (char c : title) {
    glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, c);
  }
  glPopMatrix();
  glMatrixMode(GL_PROJECTION);
  glPopMatrix();
  glMatrixMode(GL_MODELVIEW);
}

void display() {
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

  int halfWidth = windowWidth / 2;
  float aspect = (float)halfWidth / (float)windowHeight;

  glViewport(0, 0, halfWidth, windowHeight);
  glMatrixMode(GL_PROJECTION);
  glLoadIdentity();
  if (aspect >= 1.0f) {
    glOrtho(-3.5f * aspect, 3.5f * aspect, -3.5f, 3.5f, 0.1f, 100.0f);
  } else {
    glOrtho(-3.5f, 3.5f, -3.5f / aspect, 3.5f / aspect, 0.1f, 100.0f);
  }
  glMatrixMode(GL_MODELVIEW);
  glLoadIdentity();
  gluLookAt(0.0f, 2.2f, 5.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f);
  drawSceneObjects();
  drawHUD("PROYECCION ORTOGRAFICA (glOrtho)", halfWidth, windowHeight);

  glViewport(halfWidth, 0, halfWidth, windowHeight);
  glMatrixMode(GL_PROJECTION);
  glLoadIdentity();
  gluPerspective(65.0f, aspect, 0.1f, 100.0f);
  glMatrixMode(GL_MODELVIEW);
  glLoadIdentity();
  gluLookAt(0.0f, 2.2f, 5.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f);
  drawSceneObjects();
  drawHUD("PROYECCION PERSPECTIVA (gluPerspective)", halfWidth, windowHeight);

  glutSwapBuffers();
}

void idle() {
  rotationAngle += 0.5f;
  if (rotationAngle > 360.0f) {
    rotationAngle -= 360.0f;
  }
  glutPostRedisplay();
}

void reshape(int w, int h) {
  windowWidth = w;
  windowHeight = h;
}

void init() {
  glClearColor(0.05f, 0.05f, 0.07f, 1.0f);
  glShadeModel(GL_SMOOTH);
  glEnable(GL_DEPTH_TEST);
}

int main(int argc, char **argv) {
  glutInit(&argc, argv);
  glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
  glutInitWindowSize(1000, 500);
  glutCreateWindow("Visualizacion 3D: glOrtho vs gluPerspective");
  init();
  glutDisplayFunc(display);
  glutReshapeFunc(reshape);
  glutIdleFunc(idle);
  glutMainLoop();
  return 0;
}
