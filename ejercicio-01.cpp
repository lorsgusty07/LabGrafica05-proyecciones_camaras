#include <GL/glut.h>
#include <cmath>
#include <string>

float rotationAngle = 0.0f;
int windowWidth = 800;
int windowHeight = 400;

void drawGrid() {
  glDisable(GL_LIGHTING);
  glLineWidth(1.0f);
  glColor3f(0.7f, 0.7f, 0.7f);
  glBegin(GL_LINES);
  for (float i = -4.0f; i <= 4.0f; i += 1.0f) {
    glVertex3f(i, -1.2f, -4.0f);
    glVertex3f(i, -1.2f, 4.0f);
    glVertex3f(-4.0f, -1.2f, i);
    glVertex3f(4.0f, -1.2f, i);
  }
  glEnd();
  glEnable(GL_LIGHTING);
}

void drawAxes() {
  glDisable(GL_LIGHTING);
  glLineWidth(2.0f);
  glBegin(GL_LINES);
  glColor3f(1.0f, 0.3f, 0.3f);
  glVertex3f(-5.0f, -1.2f, 0.0f);
  glVertex3f(5.0f, -1.2f, 0.0f);
  glColor3f(0.3f, 1.0f, 0.3f);
  glVertex3f(0.0f, -1.2f, 0.0f);
  glVertex3f(0.0f, 3.0f, 0.0f);
  glColor3f(0.3f, 0.3f, 1.0f);
  glVertex3f(0.0f, -1.2f, -5.0f);
  glVertex3f(0.0f, -1.2f, 5.0f);
  glEnd();
  glEnable(GL_LIGHTING);
}

void drawSceneObjects() {
  drawGrid();
  drawAxes();

  glPushMatrix();
  glRotatef(rotationAngle, 0.0f, 1.0f, 0.0f);
  glColor3f(0.3f, 0.8f, 1.0f);
  glutSolidTeapot(1.0f);
  glPopMatrix();

  glColor3f(0.9f, 0.3f, 0.3f);
  glPushMatrix();
  glTranslatef(-2.2f, -0.7f, -2.5f);
  glutSolidCube(1.0f);
  glPopMatrix();

  glPushMatrix();
  glTranslatef(2.2f, -0.7f, -2.5f);
  glutSolidCube(1.0f);
  glPopMatrix();

  glColor3f(0.3f, 0.9f, 0.3f);
  glPushMatrix();
  glTranslatef(-2.2f, -0.7f, 2.5f);
  glutSolidCube(1.0f);
  glPopMatrix();

  glPushMatrix();
  glTranslatef(2.2f, -0.7f, 2.5f);
  glutSolidCube(1.0f);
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
  glDisable(GL_LIGHTING);
  glColor3f(1.0f, 1.0f, 1.0f);
  glRasterPos2f(20.0f, h - 35.0f);
  for (char c : title) {
    glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, c);
  }
  glEnable(GL_LIGHTING);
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
  glClearColor(0.08f, 0.08f, 0.1f, 1.0f);
  glShadeModel(GL_SMOOTH);
  glEnable(GL_DEPTH_TEST);
  glEnable(GL_LIGHTING);
  glEnable(GL_LIGHT0);
  GLfloat light_pos[] = {0.0f, 5.0f, 10.0f, 1.0f};
  glLightfv(GL_LIGHT0, GL_POSITION, light_pos);
  glEnable(GL_COLOR_MATERIAL);
  glColorMaterial(GL_FRONT, GL_AMBIENT_AND_DIFFUSE);
}

int main(int argc, char **argv) {
  glutInit(&argc, argv);
  glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
  glutInitWindowSize(1000, 500);
  glutCreateWindow("Visualizacion: glOrtho vs gluPerspective");
  init();
  glutDisplayFunc(display);
  glutReshapeFunc(reshape);
  glutIdleFunc(idle);
  glutMainLoop();
  return 0;
}
