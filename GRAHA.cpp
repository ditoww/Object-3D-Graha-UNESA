#include <GL/glut.h>
#include <cmath>
// kamera
float camRadius = 350.0f;
float camRotX = 5.0f;
float camRotY = 180.0f;

// shadow
GLfloat groundPlane[] = { 0.0f, 1.0f, 0.0f, 20.0f };
GLfloat shadowLight[] = { 120.0f, 150.0f, 120.0f, 1.0f };
GLfloat shadowMat[16];

// mouse drag
bool isDragging = false;
int lastMouseX = 0;
int lastMouseY = 0;

void generateShadowMatrix(GLfloat mat[16], GLfloat ground[4], GLfloat light[4])
{
    GLfloat dot = ground[0] * light[0] + ground[1] * light[1] +
        ground[2] * light[2] + ground[3] * light[3];

    mat[0] = dot - light[0] * ground[0];
    mat[4] = 0.0f - light[0] * ground[1];
    mat[8] = 0.0f - light[0] * ground[2];
    mat[12] = 0.0f - light[0] * ground[3];

    mat[1] = 0.0f - light[1] * ground[0];
    mat[5] = dot - light[1] * ground[1];
    mat[9] = 0.0f - light[1] * ground[2];
    mat[13] = 0.0f - light[1] * ground[3];

    mat[2] = 0.0f - light[2] * ground[0];
    mat[6] = 0.0f - light[2] * ground[1];
    mat[10] = dot - light[2] * ground[2];
    mat[14] = 0.0f - light[2] * ground[3];

    mat[3] = 0.0f - light[3] * ground[0];
    mat[7] = 0.0f - light[3] * ground[1];
    mat[11] = 0.0f - light[3] * ground[2];
    mat[15] = dot - light[3] * ground[3];
}

void drawGround()
{
    glPushMatrix();
    glColor3f(0.76f, 0.60f, 0.42f);
    glTranslatef(0.0f, -20.0f, 0.0f);
    glScalef(1500.0f, 2.0f, 1500.0f);
    glutSolidCube(1.0f);
    glPopMatrix();
}

void drawTabungJendelaKacaDepan()
{
        glPushMatrix();
        glColor4f(0.1f, 0.7f, 0.9f, 0.55f);
        glTranslatef(0.0f, 17.5f, 5.0f);
        glRotatef(90.0f, 1.0f, 0.0f, 0.0f);

        GLdouble planeEq[] = { 0.0, -1.0, 0.0, 0.0 };
        glClipPlane(GL_CLIP_PLANE0, planeEq);
        glEnable(GL_CLIP_PLANE0);

        GLUquadric* quad = gluNewQuadric();
        gluQuadricNormals(quad, GLU_SMOOTH);

        glPushMatrix();
        glScalef(1.8f, 1.0f, 0.4f);

        float radius = 35.0f;
        float height = 100.0f;

        gluCylinder(quad, radius, radius, height, 40, 40);

        glPushMatrix();
        glRotatef(180.0f, 1.0f, 0.0f, 0.0f);
        gluDisk(quad, 0.0f, radius, 40, 1);
        glPopMatrix();

        glPushMatrix();
        glTranslatef(0.0f, 0.0f, height);
        gluDisk(quad, 0.0f, radius, 40, 1);
        glPopMatrix();

        glPopMatrix();

        gluDeleteQuadric(quad);
        glDisable(GL_CLIP_PLANE0);
        glPopMatrix();
}

void drawDepanHorizontal()
{
    {
        // atas 1
        glPushMatrix();

        glColor3f(3.0f, 3.0f, 3.0f);
        glTranslatef(0.0f, 20.0f, 0.0f);
        glRotatef(90, 1, 0, 0);

        GLdouble planeEq1[] = { 0.0, -1.0, 0.0, 0.0 };
        glClipPlane(GL_CLIP_PLANE0, planeEq1);
        glEnable(GL_CLIP_PLANE0);

        GLUquadric* quad1 = gluNewQuadric();
        gluQuadricNormals(quad1, GLU_SMOOTH);

        glPushMatrix();
        glScalef(1.8f, 1.0f, 0.1f);

        float radius1 = 35.0f;
        float height1 = 25.0f;

        gluCylinder(quad1, radius1, radius1, height1, 40, 40);

        glPushMatrix();
        glRotatef(180, 1, 0, 0);
        gluDisk(quad1, 0, radius1, 40, 1);
        glPopMatrix();

        glPushMatrix();
        glTranslatef(0, 0, height1);
        gluDisk(quad1, 0, radius1, 40, 1);
        glPopMatrix();

        glPopMatrix();

        gluDeleteQuadric(quad1);
        glDisable(GL_CLIP_PLANE0);

        glPopMatrix();
    }


    // atas 2
    {
        glPushMatrix();

        glColor3f(3.0f, 3.0f, 3.0f);

        glTranslatef(0.0f, 10.0f, 0.0f);   // hanya beda tinggi
        glRotatef(90, 1, 0, 0);

        GLdouble planeEq2[] = { 0.0, -1.0, 0.0, 0.0 };
        glClipPlane(GL_CLIP_PLANE1, planeEq2);
        glEnable(GL_CLIP_PLANE1);

        GLUquadric* quad2 = gluNewQuadric();
        gluQuadricNormals(quad2, GLU_SMOOTH);

        glPushMatrix();
        glScalef(1.8f, 1.0f, 0.1f);

        float radius2 = 35.0f;
        float height2 = 25.0f;

        gluCylinder(quad2, radius2, radius2, height2, 40, 40);

        glPushMatrix();
        glRotatef(180, 1, 0, 0);
        gluDisk(quad2, 0, radius2, 40, 1);
        glPopMatrix();

        glPushMatrix();
        glTranslatef(0, 0, height2);
        gluDisk(quad2, 0, radius2, 40, 1);
        glPopMatrix();

        glPopMatrix();

        gluDeleteQuadric(quad2);
        glDisable(GL_CLIP_PLANE1);

        glPopMatrix();
    }

    // atas 3
    {
        glPushMatrix();

        glColor3f(3.0f, 3.0f, 3.0f);

        glTranslatef(0.0f, 5.0f, 0.0f);
        glRotatef(90, 1, 0, 0);

        GLdouble planeEq3[] = { 0.0, -1.0, 0.0, 0.0 };
        glClipPlane(GL_CLIP_PLANE2, planeEq3);
        glEnable(GL_CLIP_PLANE2);

        GLUquadric* quad3 = gluNewQuadric();
        gluQuadricNormals(quad3, GLU_SMOOTH);

        glPushMatrix();
        glScalef(1.8f, 1.0f, 0.1f);

        float radius3 = 35.0f;
        float height3 = 25.0f;

        gluCylinder(quad3, radius3, radius3, height3, 40, 40);

        glPushMatrix();
        glRotatef(180, 1, 0, 0);
        gluDisk(quad3, 0, radius3, 40, 1);
        glPopMatrix();

        glPushMatrix();
        glTranslatef(0, 0, height3);
        gluDisk(quad3, 0, radius3, 40, 1);
        glPopMatrix();

        glPopMatrix();

        gluDeleteQuadric(quad3);
        glDisable(GL_CLIP_PLANE2);

        glPopMatrix();
    }
    
    // atas 4
    {
        glPushMatrix();

        glColor3f(3.0f, 3.0f, 3.0f);

        glTranslatef(0.0f, -3.0f, 0.0f);

        glRotatef(90, 1, 0, 0);

        GLdouble planeEq4[] = { 0.0, -1.0, 0.0, 0.0 };
        glClipPlane(GL_CLIP_PLANE3, planeEq4);
        glEnable(GL_CLIP_PLANE3);

        GLUquadric* quad4 = gluNewQuadric();
        gluQuadricNormals(quad4, GLU_SMOOTH);

        glPushMatrix();
        glScalef(1.8f, 1.0f, 0.1f);

        float radius4 = 35.0f;
        float height4 = 25.0f;

        gluCylinder(quad4, radius4, radius4, height4, 40, 40);

        glPushMatrix();
        glRotatef(180, 1, 0, 0);
        gluDisk(quad4, 0, radius4, 40, 1);
        glPopMatrix();

        glPushMatrix();
        glTranslatef(0, 0, height4);
        gluDisk(quad4, 0, radius4, 40, 1);
        glPopMatrix();

        glPopMatrix();

        gluDeleteQuadric(quad4);
        glDisable(GL_CLIP_PLANE3);

        glPopMatrix();
    }
    // atas 5
    {
        glPushMatrix();
        glColor3f(3.0f, 3.0f, 3.0f);
        glTranslatef(0.0f, -9.0f, 0.0f);
        glRotatef(90, 1, 0, 0);
        GLdouble planeEq5[] = { 0.0, -1.0, 0.0, 0.0 };
        glClipPlane(GL_CLIP_PLANE4, planeEq5);
        glEnable(GL_CLIP_PLANE4);
        GLUquadric* quad5 = gluNewQuadric();
        gluQuadricNormals(quad5, GLU_SMOOTH);
        glPushMatrix();
        glScalef(1.8f, 1.0f, 0.1f); // sama: jendela gepeng

        float radius5 = 35.0f;
        float height5 = 45.0f;

        gluCylinder(quad5, radius5, radius5, height5, 40, 40);

        glPushMatrix();
        glRotatef(180, 1, 0, 0);
        gluDisk(quad5, 0, radius5, 40, 1);
        glPopMatrix();

        glPushMatrix();
        glTranslatef(0, 0, height5);
        gluDisk(quad5, 0, radius5, 40, 1);
        glPopMatrix();

        glPopMatrix();

        gluDeleteQuadric(quad5);
        glDisable(GL_CLIP_PLANE4);

        glPopMatrix();
    }
    // depan 6
    {
        glPushMatrix();
        glColor3f(3.0f, 3.0f, 3.0f);
        glTranslatef(0.0f, -17.0f, 0.0f);
        glRotatef(90, 1, 0, 0);
        GLdouble planeEq6[] = { 0.0, -1.0, 0.0, 0.0 };
        glClipPlane(GL_CLIP_PLANE5, planeEq6);
        glEnable(GL_CLIP_PLANE5);
        GLUquadric* quad6 = gluNewQuadric();
        gluQuadricNormals(quad6, GLU_SMOOTH);
        glPushMatrix();
        glScalef(1.8f, 1.0f, 0.1f);

        float radius6 = 35.0f;
        float height6 = 25.0f;

        gluCylinder(quad6, radius6, radius6, height6, 40, 40);

        // tutup belakang
        glPushMatrix();
        glRotatef(180, 1, 0, 0);
        gluDisk(quad6, 0, radius6, 40, 1);
        glPopMatrix();

        // tutup depan
        glPushMatrix();
        glTranslatef(0, 0, height6);
        gluDisk(quad6, 0, radius6, 40, 1);
        glPopMatrix();

        glPopMatrix();

        gluDeleteQuadric(quad6);
        glDisable(GL_CLIP_PLANE5);

        glPopMatrix();
    }

}

void drawTabungBelakang()
{
    glPushMatrix();
    glColor3f(3.0f, 3.0f, 3.0f);
    glTranslatef(0.0f, 20.0f, 40.0f);
    glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
   
    GLdouble planeEq[] = { 0.0, 1.0, 0.0, 0.0 };
    glClipPlane(GL_CLIP_PLANE1, planeEq);
    glEnable(GL_CLIP_PLANE1);
    GLUquadric* quad = gluNewQuadric();
    gluQuadricNormals(quad, GLU_SMOOTH);
    glPushMatrix();
    glScalef(1.8f, 1.0f, 0.4f);
    float radius = 35.0f;
    float height = 100.0f;

    // badan tabung
    gluCylinder(quad, radius, radius, height, 40, 40);

    // tutup belakang
    glPushMatrix();
    glRotatef(180.0f, 1.0f, 0.0f, 0.0f);
    gluDisk(quad, 0.0f, radius, 40, 1);
    glPopMatrix();

    // tutup depan
    glPushMatrix();
    glTranslatef(0.0f, 0.0f, height);
    gluDisk(quad, 0.0f, radius, 40, 1);
    glPopMatrix();
    glPopMatrix();
    gluDeleteQuadric(quad);
    glDisable(GL_CLIP_PLANE1);
    glPopMatrix();
}

void drawText3D(const char* text, float x, float y, float z, float scale)
{
    glPushMatrix();
    glTranslatef(x, y, z);
    glScalef(scale, scale, scale);
    glLineWidth(2.5f);

    for (const char* c = text; *c; c++)
        glutStrokeCharacter(GLUT_STROKE_ROMAN, *c);

    glPopMatrix();
}

void drawLobbyDepan()
{
    // bentuk utama
    glPushMatrix();
    glColor3f(3.0f, 3.0f, 3.0f);
    glTranslatef(0.0f, 0.0f, -38.0f);
    glScalef(30.0f, 50.0f, 8.0f);
    glutSolidCube(1);
    glPopMatrix();

    // teks 3d
    glPushMatrix();
    glColor3f(1.0f, 0.9f, 0.0f);
    glRotatef(180.0f, 0.0f, 1.0f, 0.0f);
    glTranslatef(-13.0f, 25.5f, 38.0f);
    drawText3D("GRAHA UNESA", -1.5f, 0.0f, 0.0f, 0.03f);
    glPopMatrix();

    //bentuk 2
    glPushMatrix();
    glColor3f(3.0f, 3.0f, 3.0f);
    glTranslatef(0.0f, 0.0f, -43.5f);
    glScalef(10.0f, 50.0f, 3.0f);
    glutSolidCube(1);
    glPopMatrix();

    //kaca
    glPushMatrix();
    glColor4f(0.1f, 0.7f, 0.9f, 0.55f);
    glTranslatef(0.0f, 0.0f, -44.0f);
    glScalef(9.0f, 20.0f, 3.0f);
    glutSolidCube(1);
    glPopMatrix();

    //kanopi/atap
    glPushMatrix();
    glColor3f(3.0f, 3.0f, 3.0f);
    glTranslatef(0.0f, -10.0f, -43.0f);
    glScalef(30.0f, 2.0f, 70.0f);
    glutSolidCube(1);
    glPopMatrix();

    //lantai
    glPushMatrix();
    glColor3f(3.0f, 3.0f, 3.0f);
    glTranslatef(0.0f, -19.5f, -43.0f);
    glScalef(30.0f, 2.0f, 70.0f);
    glutSolidCube(1);
    glPopMatrix();

    //depan tiang
    glPushMatrix();
    glColor3f(3.0f, 3.0f, 3.0f);
    glTranslatef(7.0f, -15.0f, -77.0f);
    glScalef(2.0f, 12.0f, 2.0f);
    glutSolidCube(1);
    glPopMatrix();

    //depan tiang
    glPushMatrix();
    glColor3f(3.0f, 3.0f, 3.0f);
    glTranslatef(-7.0f, -15.0f, -77.0f);
    glScalef(2.0f, 12.0f, 2.0f);
    glutSolidCube(1);
    glPopMatrix();

    //tiang 1 kiri
    glPushMatrix();
    glColor3f(3.0f, 3.0f, 3.0f);
    glTranslatef(14.0f, -15.0f, -55.0f);
    glScalef(2.0f, 12.0f, 2.0f);
    glutSolidCube(1);
    glPopMatrix();

    //tiang 2 kiri
    glPushMatrix();
    glColor3f(3.0f, 3.0f, 3.0f);
    glTranslatef(14.0f, -15.0f, -66.0f);
    glScalef(2.0f, 12.0f, 2.0f);
    glutSolidCube(1);
    glPopMatrix();

    //tiang 3 kiri
    glPushMatrix();
    glColor3f(3.0f, 3.0f, 3.0f);
    glTranslatef(14.0f, -15.0f, -77.0f);
    glScalef(2.0f, 12.0f, 2.0f);
    glutSolidCube(1);
    glPopMatrix();

    //tiang 1 kanan
    glPushMatrix();
    glColor3f(3.0f, 3.0f, 3.0f);
    glTranslatef(-14.0f, -15.0f, -55.0f);
    glScalef(2.0f, 12.0f, 2.0f);
    glutSolidCube(1);
    glPopMatrix();

    //tiang 2 kanan
    glPushMatrix();
    glColor3f(3.0f, 3.0f, 3.0f);
    glTranslatef(-14.0f, -15.0f, -66.0f);
    glScalef(2.0f, 12.0f, 2.0f);
    glutSolidCube(1);
    glPopMatrix();

    //tiang 3 kanan
    glPushMatrix();
    glColor3f(3.0f, 3.0f, 3.0f);
    glTranslatef(-14.0f, -15.0f, -77.0f);
    glScalef(2.0f, 12.0f, 2.0f);
    glutSolidCube(1);
    glPopMatrix();
}

void drawLobbyKanan()
{
    glPushMatrix();
    glColor3f(3.0f, 3.0f, 3.0f);
    glRotatef(90.0, 0.0, 1.0, 0.0);
    glTranslatef(-20.0f, 0.0f, -65.0f);
    glScalef(20.0f, 40.0f, 20.0f);
    glutSolidCube(1);
    glPopMatrix();
}

void drawAtapSetengah()
{
    // atap besar
    glPushMatrix();
    glColor3f(3.0f, 3.0f, 3.0f);
    glTranslatef(0.0f, 20.0f, 20.0f);
    glScalef(64.0f, 25.0f, 50.0f);
    GLdouble clipEq[] = { 0.0, 1.0, 0.0, 0.0 };// menyisakan bagian atas sphere
    glClipPlane(GL_CLIP_PLANE2, clipEq);
    glEnable(GL_CLIP_PLANE2);
    GLUquadric* q = gluNewQuadric();
    gluQuadricNormals(q, GLU_SMOOTH);
    gluSphere(q, 1.0, 50, 50);
    gluDeleteQuadric(q);
    glDisable(GL_CLIP_PLANE2);
    glPopMatrix();

    // atap kecil
    glPushMatrix();
    glColor3f(3.0f, 3.0f, 3.0f);
    glTranslatef(0.0f, 30.0f, 20.0f);
    glScalef(40.0f, 20.0f, 45.0f);
    GLdouble clipSmall[] = { 0.0, 1.0, 0.0, 0.0 };
    glClipPlane(GL_CLIP_PLANE3, clipSmall);
    glEnable(GL_CLIP_PLANE3);
    GLUquadric* q2 = gluNewQuadric();
    gluQuadricNormals(q2, GLU_SMOOTH);
    gluSphere(q2, 1.0, 40, 40);
    gluDeleteQuadric(q2);
    glDisable(GL_CLIP_PLANE3);
    glPopMatrix();
}

void drawTiang()
{
    // kaca
    glPushMatrix();
    glColor4f(0.1f, 0.7f, 0.9f, 0.55f);
    glTranslatef(50.0f, 0.0f, -20.1f);
    glRotatef(50.0f, 0.0f, 1.0f, 0.0f);
    glScalef(10.0f, 30.0f, 10.5f);
    glutSolidCube(1);
    glPopMatrix();

    // tiang tengah antara kaca
    glPushMatrix();
    glColor3f(3.0f, 3.0f, 3.0f);
    glTranslatef(50.0f, 0.0f, -20.2f);
    glRotatef(50.0f, 0.0f, 1.0f, 0.0f);
    glScalef(10.0f, 50.0f, 4.0f);
    glutSolidCube(1);
    glPopMatrix();

    // tiang kiri
    glPushMatrix();
    glColor3f(3.0f, 3.0f, 3.0f);
    glTranslatef(50.0f, 0.0f, -20.0f);
    glRotatef(50.0f, 0.0f, 1.0f, 0.0f);
    glScalef(10.0f, 50.0f, 15.0f);
    glutSolidCube(1);
    glPopMatrix();
  
    // kaca
    glPushMatrix();
    glColor4f(0.1f, 0.7f, 0.9f, 0.55f);
    glTranslatef(-50.0f, 0.0f, -20.1f);
    glRotatef(-50.0f, 0.0f, 1.0f, 0.0f);
    glScalef(10.0f, 30.0f, 10.5f);
    glutSolidCube(1);
    glPopMatrix();

    // tutup tengah kaca
    glPushMatrix();
    glColor3f(3.0f, 3.0f, 3.0f);
    glTranslatef(-50.0f, 0.0f, -20.2f);
    glRotatef(-50.0f, 0.0f, 1.0f, 0.0f);
    glScalef(10.0f, 50.0f, 4.0f);
    glutSolidCube(1);
    glPopMatrix();
    
    // tiang kanan
    glPushMatrix();
    glColor3f(3.0f, 3.0f, 3.0f);
    glTranslatef(-50.0f, 0.0f, -20.0f);
    glRotatef(-50.0f, 0.0f, 1.0f, 0.0f);
    glScalef(10.0f, 50.0f, 15.0f);
    glutSolidCube(1);
    glPopMatrix();

    // tiang belakang kiri
    glPushMatrix();
    glColor3f(3.0f, 3.0f, 3.0f);
    glTranslatef(50.0f, 0.0f, 60.0f);
    glRotatef(-50.0f + 180.0f, 0.0f, 1.0f, 0.0f);
    glScalef(10.0f, 50.0f, 15.0f);
    glutSolidCube(1);
    glPopMatrix();

    //tiang belakang kanan
    glPushMatrix();
    glColor3f(3.0f, 3.0f, 3.0f);
    glTranslatef(-50.0f, 0.0f, 60.0f);
    glRotatef(50.0f + -180.0f, 0.0f, 1.0f, 0.0f);
    glScalef(10.0f, 50.0f, 15.0f);
    glutSolidCube(1);
    glPopMatrix();
    glPopMatrix();

    // tiang kuning 1 kiri
    glPushMatrix();
    glColor3f(3.0f, 3.0f, 0.0f);
    glTranslatef(22.0f, -11.0f, -30.0f);
    glScalef(2.0f, 40.0f, 2.0f);
    glRotatef(40.0, 0.0, 1.0, 0.0);
    glutSolidCube(1);
    glPopMatrix();

    // tiang kuning 2 kiri
    glPushMatrix();
    glColor3f(3.0f, 3.0f, 0.0f);
    glTranslatef(35.0f, -11.0f, -26.5f);
    glScalef(2.0f, 40.0f, 2.0f);
    glRotatef(40.0, 0.0, 1.0, 0.0);
    glutSolidCube(1);
    glPopMatrix();

    // tiang kuning 1 kanan
    glPushMatrix();
    glColor3f(3.0f, 3.0f, 0.0f);
    glTranslatef(-22.0f, -11.0f, -30.0f);
    glScalef(2.0f, 40.0f, 2.0f);
    glRotatef(40.0, 0.0, 1.0, 0.0);
    glutSolidCube(1);
    glPopMatrix();

    // tiang kuning 2 kanan
    glPushMatrix();
    glColor3f(3.0f, 3.0f, 0.0f);
    glTranslatef(-35.0f, -11.0f, -26.5f);
    glScalef(2.0f, 40.0f, 2.0f);
    glRotatef(40.0, 0.0, 1.0, 0.0);
    glutSolidCube(1);
    glPopMatrix();
}

void drawKotakDitegahTabung()
{
    float tinggi = 40.0f;
    float panjang = 40.0f;
    float lebar = 66.0f;
    float centerY = 0.0f;
    float jarak = 30.0f;

    // kotak kiri
    glPushMatrix();
    glColor3f(3.0f, 3.0f, 3.0f);
    glTranslatef(-jarak, centerY, 20.0f);
    glScalef(lebar, tinggi, panjang);
    glutSolidCube(1.0f);
    glPopMatrix();

    // kotak kanan
    glPushMatrix();
    glColor3f(3.0f, 3.0f, 3.0f);
    glTranslatef(jarak, centerY, 20.0f);
    glScalef(lebar, tinggi, panjang);
    glutSolidCube(1.0f);
    glPopMatrix();
}

void drawBangunanKiri()
{
    const float radius = 5.0f;
    const float height = 10.0f;
    const float scaleX = 2.0f, scaleY = 3.0f, scaleZ = 3.0f;

    {
        GLdouble planeEq1[] = { 0.0, -1.0, 0.0, 0.0 };
        glPushMatrix();
        glColor3f(3.0f, 3.0f, 3.0f);
        glTranslatef(73.0f, 10.0f, 15.0f);
        glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
        glClipPlane(GL_CLIP_PLANE2, planeEq1);
        glEnable(GL_CLIP_PLANE2);
        GLUquadric* quad1 = gluNewQuadric();
        gluQuadricNormals(quad1, GLU_SMOOTH);

        glPushMatrix();
        glScalef(scaleX, scaleY, scaleZ);
        gluCylinder(quad1, radius, radius, height, 40, 40);

        // tutup belakang
        glPushMatrix();
        glRotatef(180.0f, 1.0f, 0.0f, 0.0f);
        gluDisk(quad1, 0.0f, radius, 40, 1);
        glPopMatrix();

        // tutup depan
        glPushMatrix();
        glTranslatef(0.0f, 0.0f, height);
        gluDisk(quad1, 0.0f, radius, 40, 1);
        glPopMatrix();

        glPopMatrix();
        gluDeleteQuadric(quad1);
        glDisable(GL_CLIP_PLANE2);
        glPopMatrix();

        // bentuk 1
        glPushMatrix();
        glColor3f(3.0f, 3.0f, 3.0f);
        glTranslatef(91.0f, 9.0f, 7.5f);
        glScalef(38.5f, 2.0f, 15.0f);
        glutSolidCube(1.0f);
        glPopMatrix();
        glPopMatrix();

        // bentuk 2
        glPushMatrix();
        glColor3f(3.0f, 3.0f, 3.0f);
        glTranslatef(91.0f, -5.0f, 7.5f);
        glScalef(38.5f, 5.0f, 15.0f);
        glutSolidCube(1.0f);
        glPopMatrix();
        glPopMatrix();

        // bentuk 3
        glPushMatrix();
        glColor3f(3.0f, 3.0f, 3.0f);
        glTranslatef(91.0f, 4.0f, 7.5f);
        glScalef(38.5f, 5.0f, 15.0f);
        glutSolidCube(1.0f);
        glPopMatrix();
        glPopMatrix();

        // bentuk 4
        glPushMatrix();
        glColor3f(3.0f, 3.0f, 3.0f);
        glTranslatef(91.0f, -14.0f, 7.5f);
        glScalef(38.5f, 5.0f, 15.0f);
        glutSolidCube(1.0f);
        glPopMatrix();
        glPopMatrix();
    }

    {
        GLdouble planeEq2[] = { 0.0, -1.0, 0.0, 0.0 };
        glPushMatrix();
        glColor3f(3.0f, 3.0f, 3.0f);
        glTranslatef(110.0f, 10.0f, 15.0f);
        glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
        glClipPlane(GL_CLIP_PLANE3, planeEq2);
        glEnable(GL_CLIP_PLANE3);
        GLUquadric* quad2 = gluNewQuadric();
        gluQuadricNormals(quad2, GLU_SMOOTH);

        glPushMatrix();
        glScalef(scaleX, scaleY, scaleZ);
        gluCylinder(quad2, radius, radius, height, 40, 40);

        // tutup belakang
        glPushMatrix();
        glRotatef(180.0f, 1.0f, 0.0f, 0.0f);
        gluDisk(quad2, 0.0f, radius, 40, 1);
        glPopMatrix();

        // tutup depan
        glPushMatrix();
        glTranslatef(0.0f, 0.0f, height);
        gluDisk(quad2, 0.0f, radius, 40, 1);
        glPopMatrix();

        glPopMatrix();
        gluDeleteQuadric(quad2);

        glDisable(GL_CLIP_PLANE3);
        glPopMatrix();

        // bentuk 1
        glPushMatrix();
        glColor3f(3, 3, 3);
        glTranslatef(109.7f, 9.0f, 33.0f);
        glScalef(20.5f, 2.0f, 36.0f);
        glutSolidCube(1);
        glPopMatrix();

        // bentuk 2
        glPushMatrix();
        glColor3f(3, 3, 3);
        glTranslatef(109.7f, -5.0f, 33.0f);
        glScalef(20.5f, 5.0f, 36.0f);
        glutSolidCube(1);
        glPopMatrix();

        // bentuk 3
        glPushMatrix();
        glColor3f(3, 3, 3);
        glTranslatef(109.7f, 4.0f, 33.0f);
        glScalef(20.5f, 5.0f, 36.0f);
        glutSolidCube(1);
        glPopMatrix();

        // bentuk 4
        glPushMatrix();
        glColor3f(3, 3, 3);
        glTranslatef(109.7f, -14.0f, 33.0f);
        glScalef(20.5f, 5.0f, 36.0f);
        glutSolidCube(1);
        glPopMatrix();

    }

    {
        GLdouble planeEq3[] = { 0.0, -1.0, 0.0, 0.0 };
        glPushMatrix();
        glColor3f(3.0f, 3.0f, 3.0f);
        glTranslatef(73.0f, 10.0f, 50.0f);
        glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
        glRotatef(180.0f, 0.0f, 0.0f, 1.0f);
        glClipPlane(GL_CLIP_PLANE4, planeEq3);
        glEnable(GL_CLIP_PLANE4);
        GLUquadric* quad3 = gluNewQuadric();
        gluQuadricNormals(quad3, GLU_SMOOTH);

        glPushMatrix();
        glScalef(scaleX, scaleY, scaleZ);
        gluCylinder(quad3, radius, radius, height, 40, 40);

        glPushMatrix();
        glRotatef(180, 1, 0, 0);
        gluDisk(quad3, 0, radius, 40, 1);
        glPopMatrix();

        glPushMatrix();
        glTranslatef(0, 0, height);
        gluDisk(quad3, 0, radius, 40, 1);
        glPopMatrix();

        glPopMatrix();
        gluDeleteQuadric(quad3);

        glDisable(GL_CLIP_PLANE4);
        glPopMatrix();

        // bentuk 1
        glPushMatrix();
        glColor3f(3, 3, 3);
        glTranslatef(91.0f, 9.0f, 57.5f);
        glScalef(38.5f, 2.0f, 15.0f);
        glutSolidCube(1);
        glPopMatrix();

        // bentuk 2
        glPushMatrix();
        glColor3f(3, 3, 3);
        glTranslatef(91.0f, -5.0f, 57.5f);
        glScalef(38.5f, 5.0f, 15.0f);
        glutSolidCube(1);
        glPopMatrix();

        // bentuk 3
        glPushMatrix();
        glColor3f(3, 3, 3);
        glTranslatef(91.0f, 4.0f, 57.5f);
        glScalef(38.5f, 5.0f, 15.0f);
        glutSolidCube(1);
        glPopMatrix();

        // bentuk 4
        glPushMatrix();
        glColor3f(3, 3, 3);
        glTranslatef(91.0f, -14.0f, 57.5f);
        glScalef(38.5f, 5.0f, 15.0f);
        glutSolidCube(1);
        glPopMatrix();

    }

    {
        GLdouble planeEq4[] = { 0.0, -1.0, 0.0, 0.0 };
        glPushMatrix();
        glColor3f(3.0f, 3.0f, 3.0f);
        glTranslatef(110.0f, 10.0f, 50.0f);
        glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
        glRotatef(180.0f, 0.0f, 0.0f, 1.0f);
        glClipPlane(GL_CLIP_PLANE5, planeEq4);
        glEnable(GL_CLIP_PLANE5);
        GLUquadric* quad4 = gluNewQuadric();
        gluQuadricNormals(quad4, GLU_SMOOTH);

        glPushMatrix();
        glScalef(scaleX, scaleY, scaleZ);
        gluCylinder(quad4, radius, radius, height, 40, 40);

        glPushMatrix();
        glRotatef(180, 1, 0, 0);
        gluDisk(quad4, 0, radius, 40, 1);
        glPopMatrix();

        glPushMatrix();
        glTranslatef(0, 0, height);
        gluDisk(quad4, 0, radius, 40, 1);
        glPopMatrix();

        glPopMatrix();
        gluDeleteQuadric(quad4);

        glDisable(GL_CLIP_PLANE5);
        glPopMatrix();

        // bentuk 1
        glPushMatrix();
        glColor3f(3.0f, 3.0f, 3.0f);
        glTranslatef(73.3f, -5.0f, 33.0f);
        glScalef(20.5f, 30.0f, 36.0f);
        glutSolidCube(1.0f);
        glPopMatrix();
        glPopMatrix();
    }
}
void drawJalan() {
    
    glPushMatrix();
    glColor3f(0.15f, 0.15f, 0.15f);
    glTranslatef(0.0f, -19.0f, -110.0f);
    glRotatef(90.0f, 0.0f, 1.0f, 0.0f);
    glScalef(20.0f, 1.5f, 1500.0f);
    glutSolidCube(1.0f);
    glPopMatrix();

}

void drawParkiran()
{
    // parkiran
    glPushMatrix();
    glColor3f(0.45f, 0.45f, 0.45f);
    glTranslatef(140.0f, -19.2f, -30.0f);
    glRotatef(90.0f, 0.0f, 1.0f, 0.0f);
    glScalef(100.0f, 1.5f, 100.0f);
    glutSolidCube(1.0f);
    glPopMatrix();

    // jalan
    glPushMatrix();
    glColor3f(0.45f, 0.45f, 0.45f);
    glTranslatef(105.0f, -19.2f, -95.0f);
    glRotatef(90.0f, 0.0f, 1.0f, 0.0f);
    glScalef(30.0f, 1.5f, 30.0f);
    glutSolidCube(1.0f);
    glPopMatrix();
}


void renderScene()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();

    // kamera
    glTranslatef(0.0f, 0.0f, -camRadius);
    glRotatef(camRotX, 1.0f, 0.0f, 0.0f);
    glRotatef(camRotY, 0.0f, 1.0f, 0.0f);

    // posisi cahaya
    glLightfv(GL_LIGHT0, GL_POSITION, shadowLight);
    glEnable(GL_LIGHTING);
    glEnable(GL_COLOR_MATERIAL);

    drawGround();
    drawTabungJendelaKacaDepan();
    drawTabungBelakang();
    drawLobbyDepan();
    drawLobbyKanan();
    drawTiang();
    drawKotakDitegahTabung();
    drawBangunanKiri();
    drawDepanHorizontal();
    drawAtapSetengah();
    drawJalan();
    drawParkiran();

    glDisable(GL_COLOR_MATERIAL);

    // bayangan
    generateShadowMatrix(shadowMat, groundPlane, shadowLight);

    glDisable(GL_LIGHTING);
    glColor4f(0.0f, 0.0f, 0.0f, 0.35f);

    glPushMatrix();
    glMultMatrixf(shadowMat);
    drawTabungJendelaKacaDepan();
    drawTabungBelakang();
    drawLobbyDepan();
    drawLobbyKanan();
    drawTiang();
    drawKotakDitegahTabung();
    glPopMatrix();

    glutSwapBuffers();
}

void reshape(int w, int h)
{
    if (h == 0) h = 1;

    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    gluPerspective(45.0f, (float)w / h, 1.0f, 2000.0f);

    glMatrixMode(GL_MODELVIEW);
}

void keyboard(unsigned char key, int x, int y)
{
    switch (key)
    {
    case 'w': camRotX -= 3.0f; break;
    case 's': camRotX += 3.0f; break;
    case 'a': camRotY -= 3.0f; break;
    case 'd': camRotY += 3.0f; break;

    case 'e':
        camRadius -= 5.0f;
        if (camRadius < 90.0f) camRadius = 90.0f;
        break;

    case 'q':
        camRadius += 5.0f;
        if (camRadius > 600.0f) camRadius = 600.0f;
        break;

    case 'r':
        camRotX = 5.0f;
        camRotY = 180.0f;
        camRadius = 350.0f;
        break;

    case 27: exit(0);
    }

    glutPostRedisplay();
}

void specialKeys(int key, int x, int y)
{
    if (key == GLUT_KEY_UP) camRadius -= 5.0f;
    if (key == GLUT_KEY_DOWN) camRadius += 5.0f;

    if (camRadius < 90.0f) camRadius = 90.0f;
    if (camRadius > 600.0f) camRadius = 600.0f;

    glutPostRedisplay();
}

void mouseButton(int button, int state, int x, int y)
{
    if (button == GLUT_LEFT_BUTTON)
    {
        if (state == GLUT_DOWN)
        {
            isDragging = true;
            lastMouseX = x;
            lastMouseY = y;
        }
        else if (state == GLUT_UP)
        {
            isDragging = false;
        }
    }
}

void mouseDrag(int x, int y)
{
    if (isDragging)
    {
        int dx = x - lastMouseX;
        int dy = y - lastMouseY;

        camRotY += dx * 0.3f;
        camRotX += dy * 0.3f;

        if (camRotX > 89) camRotX = 89;
        if (camRotX < -89) camRotX = -89;

        lastMouseX = x;
        lastMouseY = y;

        glutPostRedisplay();
    }
}

void init()
{
    glEnable(GL_BLEND);// Transparan untuk kaca
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glClearColor(0.2f, 0.5f, 0.8f, 1.0f);
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);
    glEnable(GL_LIGHTING);// Lighting
    glEnable(GL_LIGHT0);// Material mengikuti glColor
    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);// Posisi cahaya awal (arah cahaya)
    GLfloat light_position[] = { 1.0f, 1.0f, 1.0f, 0.0f }; // directional light
    glLightfv(GL_LIGHT0, GL_POSITION, light_position);// Sedikit spekular biar mengkilap
    GLfloat whiteSpec[] = { 1.0f, 1.0f, 1.0f, 1.0f };
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, whiteSpec);
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, 50.0f);
    glEnable(GL_NORMALIZE);// Normal supaya shading konsisten meski ada scale
}

int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA | GLUT_DEPTH);
    glutInitWindowSize(1000, 600);
    glutCreateWindow("TABUNG GEPENG FIXED");
    glutInitWindowPosition(0.0, 0.0);

    init();

    glutReshapeFunc(reshape);
    glutDisplayFunc(renderScene);
    glutKeyboardFunc(keyboard);
    glutSpecialFunc(specialKeys);
    glutMouseFunc(mouseButton);
    glutMotionFunc(mouseDrag);

    glutMainLoop();
    return 0;
}
