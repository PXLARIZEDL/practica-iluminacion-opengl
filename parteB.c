/*
 * Practica de Iluminacion - Parte B: completa la configuracion de la luz
 * Ricardo Pimentel - Matricula 2023-3776 - ISW-411
 */
#include <GL/glut.h>

void initLuz() {
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);                          /* (a) encender la luz 0 */
    glEnable(GL_DEPTH_TEST);                      /* (b) activar el z-buffer */

    GLfloat posLuz[]    = {4, 6, 5, 1};
    GLfloat difusa[]    = {0.9, 0.9, 0.9, 1};
    GLfloat ambiente[]  = {0.2, 0.2, 0.2, 1};
    GLfloat especular[] = {1, 1, 1, 1};

    glLightfv(GL_LIGHT0, GL_POSITION, posLuz);    /* (c) posicion de la luz */
    glLightfv(GL_LIGHT0, GL_DIFFUSE, difusa);     /* (d) color difuso, el principal */
    glLightfv(GL_LIGHT0, GL_AMBIENT, ambiente);   /* (e) ambiente, la sombra no queda negra */
    glLightfv(GL_LIGHT0, GL_SPECULAR, especular); /* (f) especular, el brillo */

    /* (g) glColor3f define el color del material */
    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT, GL_AMBIENT_AND_DIFFUSE);

    /* el material tambien necesita brillo, si no el punto blanco no sale */
    glMaterialfv(GL_FRONT, GL_SPECULAR, especular);
    glMaterialf(GL_FRONT, GL_SHININESS, 50);      /* mas alto = punto mas pequeno */
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();
    gluLookAt(0, 1, 7,  0, 0, 0,  0, 1, 0);

    /* esfera roja */
    glColor3f(0.8, 0.3, 0.2);
    glutSolidSphere(1.3, 40, 40);

    /* cubo azul movido a la derecha */
    glColor3f(0.2, 0.5, 0.8);
    glPushMatrix();
        glTranslatef(3, 0, 0);
        glutSolidCube(1.3);
    glPopMatrix();

    glutSwapBuffers();
}

int main(int argc, char **argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(900, 600);
    glutCreateWindow("Parte B - Esfera y cubo");

    /* perspectiva, 1.5 porque la ventana es 900x600 */
    glMatrixMode(GL_PROJECTION);
    gluPerspective(45, 1.5, 0.1, 100);
    glMatrixMode(GL_MODELVIEW);

    initLuz();
    glutDisplayFunc(display);
    glutMainLoop();
    return 0;
}
