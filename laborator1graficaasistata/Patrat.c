/*
Programul afiseaza un patrat pe care il translateaza 
pe axa x la apasarea sagetilor stanga, dreapta
*/
#include "glos.h"

#include <GL/gl.h>
#include <GL/glu.h>
#include <glaux.h>

#include <math.h>

void myinit(void);
void CALLBACK display(void);
void CALLBACK myReshape(GLsizei w, GLsizei h);
void CALLBACK MutaStanga(void);
void CALLBACK MutaDreapta(void);
void CALLBACK MutaSus(void);
void CALLBACK MutaJos(void);
void CALLBACK rot_z_up(void);
void CALLBACK rot_z_down(void);


static GLfloat x = 0;
static GLfloat y = 0;
static GLfloat alfa = 0;

void myinit(void) {
    glClearColor(1.0, 1.0, 1.0, 1.0);
}


void CALLBACK MutaStanga(void)
{
    x = x - 10;
}

void CALLBACK MutaDreapta(void)
{
    x = x + 10;
}

void CALLBACK MutaSus(void)
{
    y = y + 10;
}
void CALLBACK MutaJos(void)
{
    y = y - 10;
}
void CALLBACK rot_z_up(void) {
    alfa = alfa + 10;
}
void CALLBACK rot_z_down(void) {
    alfa = alfa - 10;
}
void desenareCilindru(float raza, float inaltime)
{
    float x, z, tetha;
    float pi = 3.14;
    glColor3f(0.0, 0.0, 0.0);
    glBegin(GL_QUAD_STRIP);
    for (int i = 0; i <= 360; i += 10)
    {
        tetha = i * pi / 180.0;
        x = raza * cos(tetha);
        z = raza * sin(tetha);
        glVertex3f(x, -inaltime / 2, z);
        glVertex3f(x, inaltime / 2, z);
    }
    glEnd();
}
void desenareSfera(float raza, int x)
{
    GLUquadric* sfera;
    sfera = gluNewQuadric();
    gluQuadricDrawStyle(sfera, GLU_LINE);
    glColor3f(0.0, 0.5, 1.0);
    gluSphere(sfera, raza, x, x);
    gluDeleteQuadric(sfera);
}

void CALLBACK display(void)
{
    glClear(GL_COLOR_BUFFER_BIT);

    glLoadIdentity();
    glTranslatef(x, y, 0.0);
    glRotatef(alfa, 1, 0, 0);

    GLUquadric* z;
    z = gluNewQuadric();

    gluQuadricDrawStyle(z, GLU_LINE);
    glColor3f(0.0, 0.0, 0.0);
    glPushMatrix();
    gluSphere(z, 40, 20, 20);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(-100, 0, 0);
    glRotatef(90, 1, 0, 0);
    gluCylinder(z, 40, 40, 80, 20, 10);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(200, 0, 0);
    gluDisk(z, 0, 40, 20, 5);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(100.0f, 0.0f, 0.0f);
    gluPartialDisk(z, 10, 40, 20, 5, 0, 120);
    glPopMatrix(); 

    glPushMatrix();
    glTranslatef(-200, 0, 0);
    glRotatef(-90, 1, 0, 0);
    gluCylinder(z, 40, 0.0, 80.0, 20, 10);
    glPopMatrix();

    gluDeleteQuadric(z);


    // glRotatef(30, 1, 0, 0);
    // desenareCilindru(50.0, 100.0);
   // desenareSfera(100.0, 35);
    /*glBegin(GL_QUADS); patrat

        glColor3f (1.0, 0.0, 0.0);
        glVertex2f(0.0,0.0);
        glColor3f (1.0, 1.0, 0.0);
        glVertex2f(50.0,0.0);
        glColor3f (0.0, 0.0, 1.0);
        glVertex2f(50.0,50.0);
        glColor3f (0.0, 1.0, 0.0);
        glVertex2f(0.0,50.0);
    glEnd();*/

    /* glBegin(GL_POINTS);cerc
     glColor3f(0.0, 0.0, 0.0);
     for (int i = 0; i < 360; i++) {
         float z = i * 3.14 / 180.0;
         glVertex2f(50 * cos(z), 50 * sin(z));
     }
     glEnd();*/

    glFlush();
    

}

//x=raza*cos i ;x
void CALLBACK myReshape(GLsizei w, GLsizei h)
{
    if (!h) return;

    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    if (w <= h)
        glOrtho(0.0, 320.0,
            0.0, 320.0 * (GLfloat)h / (GLfloat)w,
            -100.0, 100.0);
    else
        glOrtho(0.0, 320.0 * (GLfloat)w / (GLfloat)h,
            0.0, 320.0,
            -100.0, 100.0);

    glMatrixMode(GL_MODELVIEW);
}
/*void CALLBACK myReshape(GLsizei w, GLsizei h)
{
    if (!h) return;			//transformare anizotropica, forma se modifica functie de forma(dimens) viewportului
    glViewport(0, 0, w, h);	//daca w>h stabilim ca baza inaltime, si stab unit logica de dimens in fct de h(h/320, 320 lungime lat patrat)
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho (-160.0, 160.0, -160.0,
        160.0, -10.0, 10.0);
    glMatrixMode(GL_MODELVIEW);
}
*/
/*void CALLBACK myReshape(GLsizei w, GLsizei h)
{
    if (!h) return;
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    if (w <= h)
    glOrtho (-160.0, 160.0, 160.0*(GLfloat)h/(GLfloat)w,
        -160.0*(GLfloat)h/(GLfloat)w, -10.0, 10.0);
    else
    glOrtho (-160.0*(GLfloat)w/(GLfloat)h,
        160.0*(GLfloat)w/(GLfloat)h, -160.0, 160.0, -10.0, 10.0);
    glMatrixMode(GL_MODELVIEW);
}*/

int main(int argc, char** argv)
{
    auxInitDisplayMode(AUX_SINGLE | AUX_RGB);
    auxInitPosition(500, 200, 300, 200);
    auxInitWindow("Un patrat care se translateaza pe axa x");
    myinit();
    auxKeyFunc(AUX_LEFT, MutaStanga);
    auxKeyFunc(AUX_RIGHT, MutaDreapta);
    auxKeyFunc(AUX_UP, MutaSus);
    auxKeyFunc(AUX_DOWN, MutaJos);
    auxMouseFunc(AUX_LEFTBUTTON, AUX_MOUSEDOWN, rot_z_up);
    auxMouseFunc(AUX_RIGHTBUTTON, AUX_MOUSEDOWN, rot_z_down);

    auxReshapeFunc(myReshape);
    auxMainLoop(display);
    return(0);
}
