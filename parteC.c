/*
 * Practica de Iluminacion - Parte C: las normales a mano
 * Ricardo Pimentel - Matricula 2023-3776 - ISW-411
 *
 * Como elegi la normal de la cara frontal:
 * la normal apunta hacia afuera de la cara. La cara frontal usa los
 * vertices que tienen z = 1, o sea que mira hacia +Z (hacia la camara).
 * Por eso su normal es (0, 0, 1). Con las otras caras es igual, cambia
 * el eje hacia donde mira cada una.
 */
#include <GL/glut.h>

float angulo = 0;

/* la misma luz de la parte B */
void initLuz() {
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_DEPTH_TEST);

    GLfloat posLuz[]    = {4, 6, 5, 1};
    GLfloat difusa[]    = {0.9, 0.9, 0.9, 1};
    GLfloat ambiente[]  = {0.2, 0.2, 0.2, 1};
    GLfloat especular[] = {1, 1, 1, 1};

    glLightfv(GL_LIGHT0, GL_POSITION, posLuz);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, difusa);
    glLightfv(GL_LIGHT0, GL_AMBIENT, ambiente);
    glLightfv(GL_LIGHT0, GL_SPECULAR, especular);

    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT, GL_AMBIENT_AND_DIFFUSE);

    glMaterialfv(GL_FRONT, GL_SPECULAR, especular);
    glMaterialf(GL_FRONT, GL_SHININESS, 50);
}

/* cada cara lleva su normal antes de sus vertices */
void piramide() {
    glBegin(GL_TRIANGLES);
        /* cara frontal, mira hacia +Z */
        glNormal3f(0, 0, 1);
        glVertex3f(0, 1, 0); glVertex3f(-1, -1, 1); glVertex3f(1, -1, 1);

        /* cara derecha, mira hacia +X */
        glNormal3f(1, 0, 0);
        glVertex3f(0, 1, 0); glVertex3f(1, -1, 1); glVertex3f(1, -1, -1);

        /* cara trasera, mira hacia -Z */
        glNormal3f(0, 0, -1);
        glVertex3f(0, 1, 0); glVertex3f(1, -1, -1); glVertex3f(-1, -1, -1);

        /* cara izquierda, mira hacia -X */
        glNormal3f(-1, 0, 0);
        glVertex3f(0, 1, 0); glVertex3f(-1, -1, -1); glVertex3f(-1, -1, 1);
    glEnd();
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();
    gluLookAt(0, 1, 6,  0, 0, 0,  0, 1, 0);

    glRotatef(angulo, 0, 1, 0);   /* gira sobre el eje Y */
    glColor3f(0.9, 0.7, 0.2);
    piramide();

    glutSwapBuffers();
}

/* cada 30 milisegundos suma 1 grado y vuelve a dibujar */
void girar(int valor) {
    angulo = angulo + 1;
    glutPostRedisplay();
    glutTimerFunc(30, girar, 0);
}

int main(int argc, char **argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(600, 600);
    glutCreateWindow("Parte C - Piramide con normales");

    glMatrixMode(GL_PROJECTION);
    gluPerspective(45, 1.0, 0.1, 100);
    glMatrixMode(GL_MODELVIEW);

    initLuz();
    glutDisplayFunc(display);
    glutTimerFunc(30, girar, 0);
    glutMainLoop();
    return 0;
}
