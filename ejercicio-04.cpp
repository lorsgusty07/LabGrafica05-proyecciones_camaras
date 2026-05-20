#include <GL/gl.h>
#include <GL/glut.h>
#include <cmath>
#include <string>

float angulo = 0.0f;
int windowWidth = 800;
int windowHeight = 600;

const float PI = 3.14159265f;

int trackedIndex = 0;
std::string trackedName = "Sol";

float camX = 0.0f;
float camY = 35.0f;
float camZ = 55.0f;

float targetX = 0.0f;
float targetY = 0.0f;
float targetZ = 0.0f;

float offsetX = 0.0f;
float offsetY = 35.0f;
float offsetZ = 55.0f;

void init() {
  glClearColor(0.0f, 0.0f, 0.05f, 1.0f);
  glEnable(GL_DEPTH_TEST);
  glEnable(GL_LIGHTING);
  glEnable(GL_LIGHT0);

  GLfloat light_pos[] = {0.0f, 0.0f, 0.0f, 1.0f};
  glLightfv(GL_LIGHT0, GL_POSITION, light_pos);

  GLfloat ambient_light[] = {0.2f, 0.2f, 0.2f, 1.0f};
  glLightModelfv(GL_LIGHT_MODEL_AMBIENT, ambient_light);
}

void idle() {
  angulo += 0.4f;
  glutPostRedisplay();
}

void drawOrbit(float distance) {
  glDisable(GL_LIGHTING);
  glColor3f(0.2f, 0.2f, 0.3f);
  glLineWidth(1.0f);
  glBegin(GL_LINE_LOOP);
  for (int i = 0; i < 100; ++i) {
    float theta = 2.0f * PI * float(i) / 100.0f;
    glVertex3f(distance * cos(theta), 0.0f, distance * sin(theta));
  }
  glEnd();
  glEnable(GL_LIGHTING);
}

void drawSaturnRings(float radius) {
  glDisable(GL_LIGHTING);
  glColor3f(0.8f, 0.7f, 0.5f);
  glLineWidth(1.5f);
  glBegin(GL_LINE_LOOP);
  for (int i = 0; i < 50; ++i) {
    float theta = 2.0f * PI * float(i) / 50.0f;
    glVertex3f(radius * 1.5f * cos(theta), 0.0f, radius * 1.5f * sin(theta));
  }
  glEnd();
  glBegin(GL_LINE_LOOP);
  for (int i = 0; i < 50; ++i) {
    float theta = 2.0f * PI * float(i) / 50.0f;
    glVertex3f(radius * 1.8f * cos(theta), 0.0f, radius * 1.8f * sin(theta));
  }
  glEnd();
  glEnable(GL_LIGHTING);
}

void drawSceneObjects() {
  drawOrbit(7.0f);
  drawOrbit(11.0f);
  drawOrbit(15.0f);
  drawOrbit(20.0f);
  drawOrbit(26.5f);
  drawOrbit(34.0f);
  drawOrbit(40.5f);
  drawOrbit(46.5f);

  glPushMatrix();
  glRotatef(angulo, 0.0f, 1.0f, 0.0f);
  GLfloat mat_sol[] = {1.0f, 0.9f, 0.0f, 1.0f};
  glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, mat_sol);
  glDisable(GL_LIGHTING);
  glColor3f(1.0f, 0.9f, 0.0f);
  glutSolidSphere(4.0, 16, 16);
  glEnable(GL_LIGHTING);
  glPopMatrix();

  glPushMatrix();
  glRotatef(angulo * 1.6f, 0.0f, 1.0f, 0.0f);
  glTranslatef(7.0f, 0.0f, 0.0f);
  glRotatef(angulo * 2.0f, 0.0f, 1.0f, 0.0f);
  GLfloat mat_mercurio[] = {0.6f, 0.6f, 0.6f, 1.0f};
  glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, mat_mercurio);
  glutSolidSphere(0.6, 12, 12);
  glPopMatrix();

  glPushMatrix();
  glRotatef(angulo * 1.2f, 0.0f, 1.0f, 0.0f);
  glTranslatef(11.0f, 0.0f, 0.0f);
  glRotatef(angulo * 1.8f, 0.0f, 1.0f, 0.0f);
  GLfloat mat_venus[] = {0.9f, 0.7f, 0.4f, 1.0f};
  glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, mat_venus);
  glutSolidSphere(1.2, 12, 12);
  glPopMatrix();

  glPushMatrix();
  glRotatef(angulo * 1.0f, 0.0f, 1.0f, 0.0f);
  glTranslatef(15.0f, 0.0f, 0.0f);
  
  glPushMatrix();
  glRotatef(angulo * 3.0f, 0.0f, 1.0f, 0.0f);
  GLfloat mat_tierra[] = {0.2f, 0.5f, 1.0f, 1.0f};
  glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, mat_tierra);
  glutSolidSphere(1.4, 12, 12);
  glPopMatrix();

  glPushMatrix();
  glRotatef(angulo * 3.0f, 0.0f, 1.0f, 0.0f);
  glTranslatef(2.5f, 0.0f, 0.0f);
  glRotatef(angulo * 1.5f, 0.0f, 1.0f, 0.0f);
  GLfloat mat_luna[] = {0.7f, 0.7f, 0.7f, 1.0f};
  glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, mat_luna);
  glutSolidSphere(0.4, 8, 8);
  glPopMatrix();
  
  glPopMatrix();

  glPushMatrix();
  glRotatef(angulo * 0.8f, 0.0f, 1.0f, 0.0f);
  glTranslatef(20.0f, 0.0f, 0.0f);
  glRotatef(angulo * 2.0f, 0.0f, 1.0f, 0.0f);
  GLfloat mat_marte[] = {0.9f, 0.3f, 0.1f, 1.0f};
  glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, mat_marte);
  glutSolidSphere(0.9, 12, 12);
  glPopMatrix();

  glPushMatrix();
  glRotatef(angulo * 0.5f, 0.0f, 1.0f, 0.0f);
  glTranslatef(26.5f, 0.0f, 0.0f);
  glRotatef(angulo * 1.5f, 0.0f, 1.0f, 0.0f);
  GLfloat mat_jupiter[] = {0.8f, 0.6f, 0.4f, 1.0f};
  glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, mat_jupiter);
  glutSolidSphere(2.8, 16, 16);
  glPopMatrix();

  glPushMatrix();
  glRotatef(angulo * 0.35f, 0.0f, 1.0f, 0.0f);
  glTranslatef(34.0f, 0.0f, 0.0f);
  
  glPushMatrix();
  glRotatef(angulo * 1.3f, 0.0f, 1.0f, 0.0f);
  GLfloat mat_saturno[] = {0.9f, 0.8f, 0.5f, 1.0f};
  glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, mat_saturno);
  glutSolidSphere(2.2, 16, 16);
  drawSaturnRings(2.2f);
  glPopMatrix();
  
  glPopMatrix();

  glPushMatrix();
  glRotatef(angulo * 0.25f, 0.0f, 1.0f, 0.0f);
  glTranslatef(40.5f, 0.0f, 0.0f);
  glRotatef(angulo * 1.1f, 0.0f, 1.0f, 0.0f);
  GLfloat mat_urano[] = {0.5f, 0.8f, 0.9f, 1.0f};
  glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, mat_urano);
  glutSolidSphere(1.6, 12, 12);
  glPopMatrix();

  glPushMatrix();
  glRotatef(angulo * 0.15f, 0.0f, 1.0f, 0.0f);
  glTranslatef(46.5f, 0.0f, 0.0f);
  glRotatef(angulo * 1.0f, 0.0f, 1.0f, 0.0f);
  GLfloat mat_neptuno[] = {0.2f, 0.3f, 0.8f, 1.0f};
  glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, mat_neptuno);
  glutSolidSphere(1.5, 12, 12);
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
  glDisable(GL_LIGHTING);
  
  glColor3f(1.0f, 1.0f, 1.0f);
  
  glRasterPos2f(20.0f, windowHeight - 30.0f);
  std::string title = "SISTEMA SOLAR - SEGUIMIENTO DE CAMARA";
  for (char c : title) glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, c);

  glRasterPos2f(20.0f, windowHeight - 55.0f);
  std::string info = "Siguiendo a: " + trackedName;
  for (char c : info) glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, c);

  glRasterPos2f(20.0f, windowHeight - 80.0f);
  std::string controls1 = "Controles:";
  for (char c : controls1) glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, c);

  glRasterPos2f(20.0f, windowHeight - 100.0f);
  std::string controls2 = "  - N / B: Siguiente / Anterior planeta";
  for (char c : controls2) glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, c);

  glRasterPos2f(20.0f, windowHeight - 120.0f);
  std::string controls3 = "  - 0 - 9: Seleccionar cuerpo directamente";
  for (char c : controls3) glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, c);

  glRasterPos2f(20.0f, windowHeight - 140.0f);
  std::string indexHelp = "  (0: Sol, 1: Mercurio, 2: Venus, 3: Tierra, 4: Luna, 5: Marte, 6: Jupiter, 7: Saturno, 8: Urano, 9: Neptuno)";
  for (char c : indexHelp) glutBitmapCharacter(GLUT_BITMAP_HELVETICA_10, c);
  
  glEnable(GL_LIGHTING);
  glPopMatrix();
  glMatrixMode(GL_PROJECTION);
  glPopMatrix();
  glMatrixMode(GL_MODELVIEW);
}

void display() {
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

  float rad_mercury = angulo * 1.6f * PI / 180.0f;
  float px_mercury = 7.0f * cos(rad_mercury);
  float pz_mercury = -7.0f * sin(rad_mercury);

  float rad_venus = angulo * 1.2f * PI / 180.0f;
  float px_venus = 11.0f * cos(rad_venus);
  float pz_venus = -11.0f * sin(rad_venus);

  float rad_earth = angulo * 1.0f * PI / 180.0f;
  float px_earth = 15.0f * cos(rad_earth);
  float pz_earth = -15.0f * sin(rad_earth);

  float rad_moon = angulo * 3.0f * PI / 180.0f;
  float px_moon = px_earth + 2.5f * cos(rad_moon);
  float pz_moon = pz_earth - 2.5f * sin(rad_moon);

  float rad_mars = angulo * 0.8f * PI / 180.0f;
  float px_mars = 20.0f * cos(rad_mars);
  float pz_mars = -20.0f * sin(rad_mars);

  float rad_jupiter = angulo * 0.5f * PI / 180.0f;
  float px_jupiter = 26.5f * cos(rad_jupiter);
  float pz_jupiter = -26.5f * sin(rad_jupiter);

  float rad_saturn = angulo * 0.35f * PI / 180.0f;
  float px_saturn = 34.0f * cos(rad_saturn);
  float pz_saturn = -34.0f * sin(rad_saturn);

  float rad_uranus = angulo * 0.25f * PI / 180.0f;
  float px_uranus = 40.5f * cos(rad_uranus);
  float pz_uranus = -40.5f * sin(rad_uranus);

  float rad_neptune = angulo * 0.15f * PI / 180.0f;
  float px_neptune = 46.5f * cos(rad_neptune);
  float pz_neptune = -46.5f * sin(rad_neptune);

  if (trackedIndex == 0) {
    targetX = 0.0f; targetY = 0.0f; targetZ = 0.0f;
    offsetX = 0.0f; offsetY = 35.0f; offsetZ = 55.0f;
    trackedName = "Sol";
  } else if (trackedIndex == 1) {
    targetX = px_mercury; targetY = 0.0f; targetZ = pz_mercury;
    offsetX = 0.0f; offsetY = 1.5f; offsetZ = 3.5f;
    trackedName = "Mercurio";
  } else if (trackedIndex == 2) {
    targetX = px_venus; targetY = 0.0f; targetZ = pz_venus;
    offsetX = 0.0f; offsetY = 2.5f; offsetZ = 6.0f;
    trackedName = "Venus";
  } else if (trackedIndex == 3) {
    targetX = px_earth; targetY = 0.0f; targetZ = pz_earth;
    offsetX = 0.0f; offsetY = 3.0f; offsetZ = 7.0f;
    trackedName = "Tierra";
  } else if (trackedIndex == 4) {
    targetX = px_moon; targetY = 0.0f; targetZ = pz_moon;
    offsetX = 0.0f; offsetY = 1.2f; offsetZ = 3.0f;
    trackedName = "Luna";
  } else if (trackedIndex == 5) {
    targetX = px_mars; targetY = 0.0f; targetZ = pz_mars;
    offsetX = 0.0f; offsetY = 2.2f; offsetZ = 5.0f;
    trackedName = "Marte";
  } else if (trackedIndex == 6) {
    targetX = px_jupiter; targetY = 0.0f; targetZ = pz_jupiter;
    offsetX = 0.0f; offsetY = 6.0f; offsetZ = 13.0f;
    trackedName = "Jupiter";
  } else if (trackedIndex == 7) {
    targetX = px_saturn; targetY = 0.0f; targetZ = pz_saturn;
    offsetX = 0.0f; offsetY = 5.0f; offsetZ = 12.0f;
    trackedName = "Saturno";
  } else if (trackedIndex == 8) {
    targetX = px_uranus; targetY = 0.0f; targetZ = pz_uranus;
    offsetX = 0.0f; offsetY = 4.0f; offsetZ = 9.0f;
    trackedName = "Urano";
  } else if (trackedIndex == 9) {
    targetX = px_neptune; targetY = 0.0f; targetZ = pz_neptune;
    offsetX = 0.0f; offsetY = 3.8f; offsetZ = 8.5f;
    trackedName = "Neptuno";
  }

  camX = targetX + offsetX;
  camY = targetY + offsetY;
  camZ = targetZ + offsetZ;

  float aspect = (float)windowWidth / (float)windowHeight;
  glViewport(0, 0, windowWidth, windowHeight);
  glMatrixMode(GL_PROJECTION);
  glLoadIdentity();
  gluPerspective(45.0f, aspect, 1.0f, 250.0f);

  glMatrixMode(GL_MODELVIEW);
  glLoadIdentity();
  gluLookAt(camX, camY, camZ, targetX, targetY, targetZ, 0.0f, 1.0f, 0.0f);

  GLfloat light_pos[] = {0.0f, 0.0f, 0.0f, 1.0f};
  glLightfv(GL_LIGHT0, GL_POSITION, light_pos);

  drawSceneObjects();
  drawHUD();

  glutSwapBuffers();
}

void keyboard(unsigned char key, int x, int y) {
  switch (key) {
    case '0': trackedIndex = 0; break;
    case '1': trackedIndex = 1; break;
    case '2': trackedIndex = 2; break;
    case '3': trackedIndex = 3; break;
    case '4': trackedIndex = 4; break;
    case '5': trackedIndex = 5; break;
    case '6': trackedIndex = 6; break;
    case '7': trackedIndex = 7; break;
    case '8': trackedIndex = 8; break;
    case '9': trackedIndex = 9; break;
    case 'n':
    case 'N':
      trackedIndex = (trackedIndex + 1) % 10;
      break;
    case 'b':
    case 'B':
      trackedIndex = (trackedIndex - 1 + 10) % 10;
      break;
    case 27:
      exit(0);
      break;
  }
  glutPostRedisplay();
}

void reshape(int w, int h) {
  windowWidth = w;
  windowHeight = h;
}

int main(int argc, char **argv) {
  glutInit(&argc, argv);
  glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
  glutInitWindowSize(1000, 700);
  glutCreateWindow("Sistema Solar 3D con Seguimiento de Camara gluLookAt");
  init();
  glutIdleFunc(idle);
  glutDisplayFunc(display);
  glutReshapeFunc(reshape);
  glutKeyboardFunc(keyboard);
  glutMainLoop();
  return 0;
}
