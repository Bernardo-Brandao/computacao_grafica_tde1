// to usando GLUT pq a glaux nao roda no mac, chat me ajudou com essa inf

#ifdef __APPLE__
  #include <GLUT/glut.h>
#else
  #include <GL/glut.h>
#endif

#include <cmath>
#include <cstdlib>

const float VARIACAO_ANGULO = 45.0f; // 45 graus no total
float tempo = 0.0f;
float anguloBoneco = 0.0f;

GLUquadric* quadric = nullptr;

// neve
const int NUM_FLOCOS = 400;
float flocos[NUM_FLOCOS][3];

float aleatorio(float min, float max) {
    return min + (max - min) * (rand() / (float)RAND_MAX);
}

// cilindro em pe, base no y=0
void cilindroSolido(float raio, float altura) {
    glPushMatrix();
        glRotatef(-90.0f, 1.0f, 0.0f, 0.0f); // o gluCylinder cresce no z, entao giro pra ficar no y
        gluCylinder(quadric, raio, raio, altura, 20, 4);
        gluDisk(quadric, 0.0, raio, 20, 1);
        glTranslatef(0.0f, 0.0f, altura);
        gluDisk(quadric, 0.0, raio, 20, 1); // tampa
    glPopMatrix();
}

// mesma ideia do cilindro
void coneSolido(float raio, float altura) {
    glPushMatrix();
        glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
        glutSolidCone(raio, altura, 24, 8);
    glPopMatrix();
}

// arvore recebendo posicao e escala (x,y,z)
void desenhaArvore(float px, float py, float pz,
                   float sx, float sy, float sz) {
    glPushMatrix();
        glTranslatef(px, py, pz);
        glScalef(sx, sy, sz);

        // tronco
        glColor3f(1.0f, 0.45f, 0.05f);
        cilindroSolido(0.15f, 1.2f);

        // folhas, 2 cones um em cima do outro
        glColor3f(0.1f, 0.75f, 0.1f);
        glPushMatrix();
            glTranslatef(0.0f, 1.0f, 0.0f);
            coneSolido(0.9f, 1.6f);
        glPopMatrix();

        glPushMatrix();
            glTranslatef(0.0f, 1.9f, 0.0f);
            coneSolido(0.7f, 1.4f);
        glPopMatrix();
    glPopMatrix();
}

void desenhaBonecoNeve(float px, float py, float pz, float angulo) {
    glPushMatrix();
        glTranslatef(px, py, pz);
        glRotatef(angulo, 0.0f, 0.0f, 1.0f); // gira pela base pra balançar

        // corpo
        glColor3f(1.0f, 1.0f, 1.0f);
        glPushMatrix();
            glTranslatef(0.0f, 0.5f, 0.0f);
            glutSolidSphere(0.5, 30, 30);
        glPopMatrix();

        // cabeca
        glPushMatrix();
            glTranslatef(0.0f, 1.22f, 0.0f);
            glutSolidSphere(0.3, 30, 30);

            // olhos
            glColor3f(0.0f, 0.0f, 0.0f);
            glPushMatrix();
                glTranslatef(-0.1f, 0.08f, 0.26f);
                glutSolidSphere(0.04, 10, 10);
            glPopMatrix();
            glPushMatrix();
                glTranslatef(0.1f, 0.08f, 0.26f);
                glutSolidSphere(0.04, 10, 10);
            glPopMatrix();

            // nariz de cenoura
            glColor3f(1.0f, 0.5f, 0.0f);
            glPushMatrix();
                glTranslatef(0.0f, 0.0f, 0.28f);
                glutSolidCone(0.05, 0.2, 10, 4);
            glPopMatrix();

            // chapeu
            glColor3f(0.2f, 0.2f, 0.9f);
            glPushMatrix();
                glTranslatef(0.0f, 0.24f, 0.0f);
                cilindroSolido(0.3f, 0.03f);
                cilindroSolido(0.18f, 0.3f);
            glPopMatrix();
        glPopMatrix();

        // botoes
        glColor3f(0.9f, 0.0f, 0.0f);
        glPushMatrix();
            glTranslatef(0.0f, 0.75f, 0.42f);
            glutSolidSphere(0.045, 10, 10);
        glPopMatrix();
        glPushMatrix();
            glTranslatef(0.0f, 0.58f, 0.48f);
            glutSolidSphere(0.045, 10, 10);
        glPopMatrix();
    glPopMatrix();
}

void desenhaChao() {
    glDisable(GL_LIGHTING); // sem luz senao fica escuro
    glNormal3f(0.0f, 1.0f, 0.0f);
    glBegin(GL_QUADS);
        glColor3f(1.0f, 0.75f, 0.9f);  glVertex3f(-30.0f, 0.0f, -30.0f);
        glColor3f(1.0f, 0.75f, 0.9f);  glVertex3f(-30.0f, 0.0f,  10.0f);
        glColor3f(1.0f, 0.95f, 0.98f); glVertex3f( 30.0f, 0.0f,  10.0f);
        glColor3f(1.0f, 0.95f, 0.98f); glVertex3f( 30.0f, 0.0f, -30.0f);
    glEnd();
    glEnable(GL_LIGHTING);
}

void iniciaFlocos() {
    for (int i = 0; i < NUM_FLOCOS; i++) {
        flocos[i][0] = aleatorio(-15.0f, 15.0f);
        flocos[i][1] = aleatorio(0.0f, 10.0f);
        flocos[i][2] = aleatorio(-20.0f, 6.0f);
    }
}

void desenhaFlocos() {
    glDisable(GL_LIGHTING);
    glPointSize(2.0f);
    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_POINTS);
    for (int i = 0; i < NUM_FLOCOS; i++)
        glVertex3fv(flocos[i]);
    glEnd();
    glEnable(GL_LIGHTING);
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();
    gluLookAt(0.0, 1.8, 7.0,
              0.5, 1.3, 0.0,
              0.0, 1.0, 0.0);

    // luz depois da camera pra ficar parada
    GLfloat posLuz[] = { 3.0f, 8.0f, 6.0f, 1.0f };
    glLightfv(GL_LIGHT0, GL_POSITION, posLuz);

    desenhaChao();

    desenhaArvore(-2.3f, 0.0f,  2.0f, 1.2f, 1.5f, 1.2f);
    desenhaArvore(-4.0f, 0.0f, -3.0f, 1.8f, 1.8f, 1.8f);
    desenhaArvore(-0.5f, 0.0f, -5.0f, 2.0f, 1.8f, 2.0f);
    desenhaArvore( 3.0f, 0.0f, -7.0f, 2.2f, 2.0f, 2.2f);
    desenhaArvore( 6.5f, 0.0f, -5.0f, 1.8f, 1.8f, 1.8f);
    desenhaArvore(-7.0f, 0.0f, -8.0f, 2.2f, 2.0f, 2.2f);

    desenhaBonecoNeve(1.6f, 0.0f, 2.5f, anguloBoneco);

    desenhaFlocos();

    glutSwapBuffers();
}

void timer(int) {
    tempo += 0.03f;

    // vai de -22.5 ate 22.5
    anguloBoneco = (VARIACAO_ANGULO / 2.0f) * sinf(tempo * 2.0f);

    // neve caindo, quando chega no chao volta pra cima
    for (int i = 0; i < NUM_FLOCOS; i++) {
        flocos[i][1] -= 0.02f;
        if (flocos[i][1] < 0.0f) flocos[i][1] = 10.0f;
    }

    glutPostRedisplay();
    glutTimerFunc(16, timer, 0);
}

void reshape(int w, int h) {
    if (h == 0) h = 1;
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(60.0, (double)w / h, 0.1, 100.0);
    glMatrixMode(GL_MODELVIEW);
}

void teclado(unsigned char tecla, int, int) {
    if (tecla == 27) exit(0); // esc
}

void inicializa() {
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glEnable(GL_DEPTH_TEST);
    glShadeModel(GL_SMOOTH);

    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    GLfloat ambiente[] = { 0.35f, 0.35f, 0.35f, 1.0f };
    GLfloat difusa[]   = { 0.85f, 0.85f, 0.85f, 1.0f };
    glLightfv(GL_LIGHT0, GL_AMBIENT, ambiente);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, difusa);

    // pro glColor funcionar com a luz ligada
    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);
    glEnable(GL_NORMALIZE); // por causa do glScalef

    quadric = gluNewQuadric();
    gluQuadricNormals(quadric, GLU_SMOOTH);

    iniciaFlocos();
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(800, 600);
    glutCreateWindow("Exercicio 1 - Boneco de Neve");

    inicializa();

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(teclado);
    glutTimerFunc(16, timer, 0);

    glutMainLoop();
    return 0;
}
