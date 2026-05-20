#include <GL/glut.h>
#include <cmath>
#include <string>

float rotationAngle = 0.0f;
int windowWidth = 800;
int windowHeight = 600;

float camX = 0.0f;
float camY = 2.2f;
float camZ = 5.0f;

float targetX = 0.0f;
float targetY = 0.0f;
float targetZ = 0.0f;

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
  std::string line1 = "CONTROLES DE CAMARA:";
  for (char c : line1) glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, c);

  glRasterPos2f(20.0f, windowHeight - 55.0f);
  std::string line2 = "  - Mover: Flechas o teclas A/D (horizontal), W/S (vertical)";
  for (char c : line2) glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, c);

  glRasterPos2f(20.0f, windowHeight - 75.0f);
  std::string line3 = "  - Zoom: Teclas +/- o I/O (acercar/alejar)";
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
  gluLookAt(camX, camY, camZ, targetX, targetY, targetZ, 0.0f, 1.0f, 0.0f);

  drawSceneObjects();
  drawHUD();

  glutSwapBuffers();
}

void keyboard(unsigned char key, int x, int y) {
  float dx = targetX - camX;
  float dy = targetY - camY;
  float dz = targetZ - camZ;
  float len = sqrt(dx * dx + dy * dy + dz * dz);

  switch (key) {
    case 'a':
    case 'A':
      camX -= 0.15f;
      targetX -= 0.15f;
      break;
    case 'd':
    case 'D':
      camX += 0.15f;
      targetX += 0.15f;
      break;
    case 'w':
    case 'W':
      camY += 0.15f;
      targetY += 0.15f;
      break;
    case 's':
    case 'S':
      camY -= 0.15f;
      targetY -= 0.15f;
      break;
    case 'i':
    case 'I':
    case '+':
    case '=':
      if (len > 1.0f) {
        camX += (dx / len) * 0.25f;
        camY += (dy / len) * 0.25f;
        camZ += (dz / len) * 0.25f;
      }
      break;
    case 'o':
    case 'O':
    case '-':
    case '_':
      camX -= (dx / len) * 0.25f;
      camY -= (dy / len) * 0.25f;
      camZ -= (dz / len) * 0.25f;
      break;
    case 27:
      exit(0);
      break;
  }
  glutPostRedisplay();
}

void specialKeys(int key, int x, int y) {
  switch (key) {
    case GLUT_KEY_LEFT:
      camX -= 0.15f;
      targetX -= 0.15f;
      break;
    case GLUT_KEY_RIGHT:
      camX += 0.15f;
      targetX += 0.15f;
      break;
    case GLUT_KEY_UP:
      camY += 0.15f;
      targetY += 0.15f;
      break;
    case GLUT_KEY_DOWN:
      camY -= 0.15f;
      targetY -= 0.15f;
      break;
  }
  glutPostRedisplay();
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
  glutCreateWindow("Camara Interactiva gluLookAt: Proyeccion Perspectiva");
  init();
  glutDisplayFunc(display);
  glutReshapeFunc(reshape);
  glutIdleFunc(idle);
  glutKeyboardFunc(keyboard);
  glutSpecialFunc(specialKeys);
  glutMainLoop();
  return 0;
}
