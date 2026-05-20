#include <GL/glut.h>
#include <cmath>
#include <string>

float rotationAngle = 0.0f;
int windowWidth = 800;
int windowHeight = 600;

float radius = 8.0f;
float polarAngle = 1.0f;
float azimuthAngle = 0.5f;

bool isDragging = false;
int lastMouseX = 0;
int lastMouseY = 0;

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

void drawGizmo() {
  glLineWidth(3.0f);
  glBegin(GL_LINES);
  glColor3f(1.0f, 0.0f, 0.0f);
  glVertex3f(0.0f, 0.0f, 0.0f);
  glVertex3f(2.0f, 0.0f, 0.0f);
  glColor3f(0.0f, 1.0f, 0.0f);
  glVertex3f(0.0f, 0.0f, 0.0f);
  glVertex3f(0.0f, 2.0f, 0.0f);
  glColor3f(0.0f, 0.0f, 1.0f);
  glVertex3f(0.0f, 0.0f, 0.0f);
  glVertex3f(0.0f, 0.0f, 2.0f);
  glEnd();
}

void drawSceneObjects() {
  drawGrid();
  drawGizmo();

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

void drawHUD() {
  glMatrixMode(GL_PROJECTION);
  glPushMatrix();
  glLoadIdentity();
  glOrtho(0, windowWidth, 0, windowHeight, -1, 1);
  glMatrixMode(GL_MODELVIEW);
  glPushMatrix();
  glLoadIdentity();
  
  glColor3f(1.0f, 1.0f, 1.0f);
  
  glRasterPos2f(20.0f, windowHeight - 30.0f);
  std::string line1 = "CONTROLES DE CAMARA TRACKBALL:";
  for (char c : line1) glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, c);

  glRasterPos2f(20.0f, windowHeight - 55.0f);
  std::string line2 = "  - Rotar: Mantener presionado el boton izquierdo del mouse";
  for (char c : line2) glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, c);

  glRasterPos2f(20.0f, windowHeight - 75.0f);
  std::string line3 = "  - Zoom: Rueda del mouse (Scroll)";
  for (char c : line3) glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, c);
  
  glPopMatrix();
  glMatrixMode(GL_PROJECTION);
  glPopMatrix();
  glMatrixMode(GL_MODELVIEW);
}

void display() {
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

  float aspect = (float)windowWidth / (float)windowHeight;

  glViewport(0, 0, windowWidth, windowHeight);
  glMatrixMode(GL_PROJECTION);
  glLoadIdentity();
  gluPerspective(60.0f, aspect, 0.1f, 100.0f);

  glMatrixMode(GL_MODELVIEW);
  glLoadIdentity();
  
  float camX = radius * sin(polarAngle) * cos(azimuthAngle);
  float camY = radius * cos(polarAngle);
  float camZ = radius * sin(polarAngle) * sin(azimuthAngle);

  gluLookAt(camX, camY, camZ, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f);

  drawSceneObjects();
  drawHUD();

  glutSwapBuffers();
}

void mouseCallback(int button, int state, int x, int y) {
  if (button == GLUT_LEFT_BUTTON) {
    if (state == GLUT_DOWN) {
      isDragging = true;
      lastMouseX = x;
      lastMouseY = y;
    } else if (state == GLUT_UP) {
      isDragging = false;
    }
  } else if (button == 3) {
    radius -= 0.5f;
    if (radius < 1.0f) radius = 1.0f;
    glutPostRedisplay();
  } else if (button == 4) {
    radius += 0.5f;
    glutPostRedisplay();
  }
}

void motionCallback(int x, int y) {
  if (isDragging) {
    int deltaX = x - lastMouseX;
    int deltaY = y - lastMouseY;

    azimuthAngle -= deltaX * 0.01f;
    polarAngle -= deltaY * 0.01f;

    if (polarAngle < 0.01f) polarAngle = 0.01f;
    if (polarAngle > 3.14f) polarAngle = 3.14f;

    lastMouseX = x;
    lastMouseY = y;
    glutPostRedisplay();
  }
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
  glutInitWindowSize(800, 600);
  glutCreateWindow("Camara Trackball");
  init();
  glutDisplayFunc(display);
  glutReshapeFunc(reshape);
  glutIdleFunc(idle);
  glutMouseFunc(mouseCallback);
  glutMotionFunc(motionCallback);
  glutMainLoop();
  return 0;
}
