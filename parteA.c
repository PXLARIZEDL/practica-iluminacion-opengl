/*
 * Practica de Iluminacion - Parte A: ubica cada elemento
 * Ricardo Pimentel - Matricula 2023-3776 - ISW-411
 *
 * 1. Cuales lineas van en initLuz() y cuales en display()?
 *    En initLuz() van las que solo se configuran una vez: los glEnable
 *    (LIGHTING, LIGHT0, DEPTH_TEST, COLOR_MATERIAL) y los glLightfv
 *    (posicion y color de la luz).
 *    En display() van las que se repiten en cada frame: glClear, gluLookAt,
 *    glColor3f y glutSolidSphere.
 *
 * 2. Por que glEnable(GL_LIGHTING) va antes de dibujar?
 *    Porque OpenGL trabaja por estados. La esfera se dibuja con lo que este
 *    activado en ese momento, si la luz se enciende despues sale plana.
 *
 * 3. Que pasa si quitas glEnable(GL_DEPTH_TEST)?
 *    No se compara la profundidad, entonces las caras de atras se pueden
 *    pintar encima de las de adelante y el objeto se ve mal.
 *
 * 4. Que componente de la luz controla el punto de brillo?
 *    La especular (GL_SPECULAR). El material tambien tiene que tener
 *    brillo especular para que se vea.
 */
#include <GL/glut.h>

/* se ejecuta una sola vez */
void initLuz() {
    GLfloat posLuz[] = {4, 6, 5, 1};          /* el 1 del final = luz posicional */
    GLfloat difusa[] = {0.9, 0.9, 0.9, 1};    /* color de la luz */

    glEnable(GL_DEPTH_TEST);                  /* lo de atras no tapa lo de adelante */
    glEnable(GL_LIGHTING);                    /* activa la iluminacion */
    glEnable(GL_LIGHT0);                      /* enciende la luz numero 0 */
    glLightfv(GL_LIGHT0, GL_POSITION, posLuz); /* donde esta la luz */
    glLightfv(GL_LIGHT0, GL_DIFFUSE, difusa);  /* de que color es */
    glEnable(GL_COLOR_MATERIAL);              /* glColor3f pinta el material */
}

/* se ejecuta en cada frame */
void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT); /* borra la pantalla y la profundidad */
    glLoadIdentity();
    gluLookAt(0, 2, 7,  0, 0, 0,  0, 1, 0);             /* la camara */
    glColor3f(0.8, 0.3, 0.2);                           /* color de la esfera */
    glutSolidSphere(1.0, 30, 30);                       /* la esfera ya trae sus normales */
    glutSwapBuffers();
}

int main(int argc, char **argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(600, 600);
    glutCreateWindow("Parte A - Esfera iluminada");

    /* la perspectiva de la camara */
    glMatrixMode(GL_PROJECTION);
    gluPerspective(45, 1.0, 0.1, 100);
    glMatrixMode(GL_MODELVIEW);

    initLuz();
    glutDisplayFunc(display);
    glutMainLoop();
    return 0;
}
