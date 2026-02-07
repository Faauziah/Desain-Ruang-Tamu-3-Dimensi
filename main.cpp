#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
#include <GL/glut.h>
#include <cmath>
//teksture


#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

// Ukuran jendela
int windowWidth = 800, windowHeight = 600;

// Posisi kamera
float camX = 0.0f, camY = 1.8f, camZ = 6.5f;
float angle = 0.0f;

// Posisi cahaya
GLfloat light_position[] = { 0.0f, 4.0f, 2.0f, 1.0f };



GLuint texWall, texFloor, texTable, texTV;

GLuint loadBMP(const char* filename) {
    unsigned char header[54];
    unsigned int dataPos;
    unsigned int width, height;
    unsigned int imageSize;
    unsigned char* data;

    FILE* file = fopen(filename, "rb");
    if (!file) {
        printf("Image could not be opened: %s\n", filename);
        return 0;
    }

    if (fread(header, 1, 54, file) != 54) {
        printf("Not a correct BMP file\n");
        fclose(file);
        return 0;
    }

    if (header[0] != 'B' || header[1] != 'M') {
        printf("Not a correct BMP file\n");
        fclose(file);
        return 0;
    }

    dataPos = *(int*)&header[0x0A];
    imageSize = *(int*)&header[0x22];
    width = *(int*)&header[0x12];
    height = *(int*)&header[0x16];

    if (imageSize == 0) imageSize = width * height * 3;
    if (dataPos == 0) dataPos = 54;

    data = new unsigned char[imageSize];
    fread(data, 1, imageSize, file);
    fclose(file);

    GLuint textureID;
    glGenTextures(1, &textureID);
    glBindTexture(GL_TEXTURE_2D, textureID);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_BGR_EXT, GL_UNSIGNED_BYTE, data);
    
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    
    delete[] data;
    return textureID;
}

float roomWidth = 6.0f;  // Lebar ruangan (dari -roomWidth ke roomWidth)
float roomDepth = 6.0f;  // Kedalaman ruangan (dari -roomDepth ke roomDepth)
float roomHeight = 4.0f; // Tinggi ruangan

// Utility: menggambar kubus (centered)
void drawCube(float x, float y, float z, float w, float h, float d) {
    glPushMatrix();
    glTranslatef(x, y, z);
    glScalef(w, h, d);
    glutSolidCube(1.0f);
    glPopMatrix();
}

// Utility: menggambar silinder (untuk lampu)
void drawCylinder(float x, float y, float z, float radius, float height, int slices = 20) {
    glPushMatrix();
    glTranslatef(x, y, z);
    GLUquadric* quad = gluNewQuadric();
    gluCylinder(quad, radius, radius, height, slices, 1);
    gluDeleteQuadric(quad);
    glPopMatrix();
}

// ==================== RUANG ====================

void setNeutralLighting() {
    GLfloat ambient[] = { 0.4f, 0.4f, 0.4f, 1.0f };
    GLfloat diffuse[] = { 0.8f, 0.8f, 0.8f, 1.0f };
    GLfloat spec[]    = { 0.2f, 0.2f, 0.2f, 1.0f };
    glLightfv(GL_LIGHT0, GL_AMBIENT, ambient);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, diffuse);
    glLightfv(GL_LIGHT0, GL_SPECULAR, spec);
}



void drawFloor() {
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, texFloor);
    glColor3f(1.0f, 1.0f, 1.0f); // WAJIB PUTIH

    glBegin(GL_QUADS);
        glTexCoord2f(0, 0); glVertex3f(-roomWidth, 0, -roomDepth);
        glTexCoord2f(4, 0); glVertex3f( roomWidth, 0, -roomDepth);
        glTexCoord2f(4, 4); glVertex3f( roomWidth, 0,  roomDepth);
        glTexCoord2f(0, 4); glVertex3f(-roomWidth, 0,  roomDepth);
    glEnd();

    glDisable(GL_TEXTURE_2D);
}


void drawWalls() {
    // Dinding belakang pakai tekstur
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, texWall);
    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_QUADS);
        glTexCoord2f(0,0); glVertex3f(-roomWidth, 0, -roomDepth);
        glTexCoord2f(1,0); glVertex3f(roomWidth, 0, -roomDepth);
        glTexCoord2f(1,1); glVertex3f(roomWidth, roomHeight, -roomDepth);
        glTexCoord2f(0,1); glVertex3f(-roomWidth, roomHeight, -roomDepth);
    glEnd();
    glDisable(GL_TEXTURE_2D);

    // Dinding kiri & kanan warna solid
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, texWall);
    glColor3f(1.0f, 1.0f, 1.0f); 
    glBegin(GL_QUADS);
        // kiri
        glTexCoord2f(0,0); glVertex3f(-roomWidth, 0, roomDepth);
        glTexCoord2f(1,0); glVertex3f(-roomWidth, 0, -roomDepth);
        glTexCoord2f(1,1); glVertex3f(-roomWidth, roomHeight, -roomDepth);
        glTexCoord2f(0,1); glVertex3f(-roomWidth, roomHeight, roomDepth);
        // kanan
        glTexCoord2f(0,0); glVertex3f(roomWidth, 0, -roomDepth);
        glTexCoord2f(1,0); glVertex3f(roomWidth, 0, roomDepth);
        glTexCoord2f(1,1); glVertex3f(roomWidth, roomHeight, roomDepth);
        glTexCoord2f(0,1); glVertex3f(roomWidth, roomHeight, -roomDepth);
    glEnd();
    glDisable(GL_TEXTURE_2D);

    // Langit-langit
    glColor3f(0.60f, 0.60f, 0.60f);
    glBegin(GL_QUADS);
        glNormal3f(0, -1, 0);
        glVertex3f(-roomWidth, roomHeight, -roomDepth);
        glVertex3f(roomWidth, roomHeight, -roomDepth);
        glVertex3f(roomWidth, roomHeight, roomDepth);
        glVertex3f(-roomWidth, roomHeight, roomDepth);
    glEnd();
}



//pintu
void drawDoor() { 
    glPushMatrix();
    glTranslatef(roomWidth - 1.2f, 1.5f, -roomDepth + 0.05f);

    glColor3f(0.7f, 0.5f, 0.3f);
    drawCube(0, 0, 0, 1.0f, 3.0f, 0.1f);

    glColor3f(0.6f, 0.6f, 0.6f);
    drawCube(0.35f, 0.0f, 0.08f, 0.1f, 0.1f, 0.05f);
    glPopMatrix();
}



//tv
void drawTV() {
    glPushMatrix();
    // Posisi TV di dinding kiri
    glTranslatef(-roomWidth + 0.05f, 2.0f, 0.0f);
    glRotatef(90.0f, 0.0f, 1.0f, 0.0f);
    // Bingkai TV
    glColor3f(0.05f, 0.05f, 0.05f);
    drawCube(0.0f, 0.0f, 0.0f, 1.5f, 0.1f, 0.5f);
    // Layar TV (hitam dasar)
    glColor3f(0.60f, 0.60f, 0.60f);
    drawCube(0.0f, 0.3f, 0.0f, 1.4f, 0.8f, 0.1f);
    glColor3f(0.60f, 0.60f, 0.60f); // WAJIB putih agar tekstur tampil
    
    glPopMatrix();
}

// Meja kopi
void drawCoffeeTable() {
    glPushMatrix();
    glTranslatef(0.0f, 0.0f, -0.10f); // Posisi di depan sofa
    glColor3f(0.05f, 0.05f, 0.05f); // Warna kayu
    drawCube(0, 0.5f, 0, 2.0f, 0.1f, 1.0f); // Meja atas
    // Kaki meja
    glColor3f(0.60f, 0.60f, 0.60f);
    drawCube(-0.9f, 0.25f, -0.4f, 0.1f, 0.5f, 0.1f);
    drawCube(0.9f, 0.25f, -0.4f, 0.1f, 0.5f, 0.1f);
    drawCube(-0.9f, 0.25f, 0.4f, 0.1f, 0.5f, 0.1f);
    drawCube(0.9f, 0.25f, 0.4f, 0.1f, 0.5f, 0.1f);
    glPopMatrix();
}
// jendela
void drawWindow() {
    glPushMatrix();
    //posis jendela
    glTranslatef(0.0f, 1.5f, -roomDepth + 0.02f);
    // Bingkai jendela
    glColor3f(0.4f, 0.2f, 0.1f); // coklat kayu
    drawCube(0.0f, 0.0f, 0.0f, 2.0f, 2.0f, 0.1f);
    // Kaca jendela
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    // biru transparan
    glColor4f(0.5f, 0.8f, 1.0f, 0.5f); 
    drawCube(0.05f, 0.0f, 0.06f, 1.8f, 1.8f, 0.05f);
    glDisable(GL_BLEND);
    glPopMatrix();
}
//meja TV
void drawTvTable() {
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, texTable);
    
    glPushMatrix();
    glTranslatef(-roomWidth + 0.6f, 0.4f, 0.0f); // Posisi meja TV
    glRotatef(90.0f, 0.0f, 1.0f, 0.0f);
    
    glColor3f(1.0f, 1.0f, 1.0f); // Putih agar tekstur tampil
    drawCube(0.0f, 0.0f, 0.0f, 2.0f, 0.9f, 0.5f); // Meja atas (bertekstur)
    glDisable(GL_TEXTURE_2D); 
    glPopMatrix();
    //gagang laci
    glPushMatrix();
    glTranslatef(-roomWidth + 0.6f, 0.4f, 0.0f);
    glRotatef(90.0f, 0.0f, 1.0f, 0.0f);
    glColor3f(0.60f, 0.60f, 0.60f);
    drawCube(0.7f, 0.3f, 0.26f, 0.1f, 0.2f, 0.05f);
    drawCube(-0.7f, 0.3f, 0.26f, 0.1f, 0.2f, 0.05f);
    glPopMatrix();
}

// Sofa
void drawSofa() {
    glPushMatrix();
    glTranslatef(0.0f, 0.0f, -1.5f); //posisi di dekat dinding belakang
    // Dudukan sofa
    glColor3f(0.05f, 0.05f, 0.05f);
    drawCube(0.0f, 0.5f, 0.0f, 2.0f, 0.3f, 1.0f);
    // Sandaran sofa
    glColor3f(0.05f, 0.05f, 0.05f);
    drawCube(0.0f, 1.0f, -0.4f, 2.0f, 0.8f, 0.2f);
    // Bantal sofa
    glColor3f(0.10f, 0.15f, 0.30f);
    drawCube(0.0f, 0.7f, 0.0f, 1.8f, 0.2f, 0.8f);
    // Kaki sofa
    glColor3f(0.60f, 0.60f, 0.60f);
    drawCube(-0.9f, 0.15f, -0.4f, 0.1f, 0.3f, 0.1f);
    drawCube(0.9f, 0.15f, -0.4f, 0.1f, 0.3f, 0.1f);
    drawCube(-0.9f, 0.15f, 0.4f, 0.1f, 0.3f, 0.1f);
    drawCube(0.9f, 0.15f, 0.4f, 0.1f, 0.3f, 0.1f);
    glPopMatrix();
}
// Karpet
void drawCarpet() {
    glPushMatrix();
    glTranslatef(0.0f, 0.01f, -0.7f); // Sedikit di bawah meja kopi
    glColor3f(0.10f, 0.15f, 0.30f); 
    glBegin(GL_QUADS);
    glNormal3f(0, 1, 0);
    glVertex3f(-2.0f, 0, -2.0f);
    glVertex3f(2.0f, 0, -2.0f);
    glVertex3f(2.0f, 0, 2.0f);
    glVertex3f(-2.0f, 0, 2.0f);
    glEnd();
    glPopMatrix();
}
//lampu plafon
void drawCeilingLamp() {
    glPushMatrix();
    glTranslatef(0.0f, roomHeight - 0.2f, 0.0f); // Posisi di tengah langit-langit

    glColor3f(0.7f, 0.7f, 0.7f);
    glRotatef(-90, 1, 0, 0);
    drawCylinder(0.0f, 0.0f, 0.0f, 0.15f, 0.05f);
    glColor3f(1.0f, 1.0f, 0.8f);
    glTranslatef(0.0f, 0.0f, 0.1f);
    glutSolidSphere(0.2f, 20, 20);
    //warna lampu (orange)
    
    glPopMatrix();
}
void setupCeilingLight() {
    GLfloat ambient[] = { 0.6f, 0.5f, 0.4f, 1.0f };
    GLfloat diffuse[] = { 1.0f, 0.9f, 0.7f, 1.0f };
    GLfloat spec[]    = { 0.8f, 0.7f, 0.6f, 1.0f };
    glLightfv(GL_LIGHT0, GL_AMBIENT, ambient);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, diffuse);
    glLightfv(GL_LIGHT0, GL_SPECULAR, spec);
}



// ==================== SISTEM DISPLAY ====================

void drawScene() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    gluLookAt(camX, camY, camZ,
              camX + sin(angle), camY, camZ - cos(angle),
              0.0f, 1.0f, 0.0f);

    glLightfv(GL_LIGHT0, GL_POSITION, light_position);
    setNeutralLighting();
    drawFloor();
    drawDoor();
    drawWindow();
    drawWalls();
    drawCarpet();
    drawCoffeeTable();
    drawTV();
    drawTvTable();
    drawSofa();
    setupCeilingLight();
    drawCeilingLamp();
   

    //drawFloorLamp();
    //drawArmchair();

    glutSwapBuffers();
}

// ==================== INPUT ====================

void keyboard(unsigned char key, int x, int y) {
    float step = 0.3f;
    float sizeStep = 0.5f; // Langkah untuk mengubah ukuran ruangan
    switch (key) {
        case 27: exit(0); break;
        case 'w': camX += step * sin(angle); camZ -= step * cos(angle); break;
        case 's': camX -= step * sin(angle); camZ += step * cos(angle); break;
        case 'a': camX -= step * cos(angle); camZ -= step * sin(angle); break;
        case 'd': camX += step * cos(angle); camZ += step * sin(angle); break;
        // Kontrol untuk menggeser sudut ruangan (mengubah ukuran)
        case 'q': roomWidth += sizeStep; break; // Perbesar lebar
        case 'e': if (roomWidth > 1.0f) roomWidth -= sizeStep; break; // Perkecil lebar
        case 'r': roomDepth += sizeStep; break; // Perbesar kedalaman
        case 't': if (roomDepth > 1.0f) roomDepth -= sizeStep; break; // Perkecil kedalaman
        case 'y': roomHeight += sizeStep; break; // Perbesar tinggi
        case 'u': if (roomHeight > 1.0f) roomHeight -= sizeStep; break; // Perkecil tinggi
    }
    glutPostRedisplay();
}

void specialKeys(int key, int x, int y) {
    float rot = 0.08f;
    switch (key) {
        case GLUT_KEY_LEFT:  angle -= rot; break;
        case GLUT_KEY_RIGHT: angle += rot; break;
        case GLUT_KEY_UP:    camY += 0.1f; break;
        case GLUT_KEY_DOWN:  camY -= 0.1f; break;
    }
    glutPostRedisplay();
}

// =ww=================== WINDOW ====================

void handleResize(int w, int h) {
    if (h == 0) h = 1;
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0, (double)w / (double)h, 0.1, 100.0);
}

void initGL() {
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_LIGHT1);
    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);
    glClearColor(0.05f, 0.05f, 0.05f, 1.0f);
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_TEXTURE_2D);
    
    texFloor = loadBMP("textures/lantai.bmp");
    texWall = loadBMP("textures/dindingg.bmp");
    texTable = loadBMP("textures/tvtable.bmp");
    texTV = loadBMP("textures/TV.bmp");
}

// ==================== MAIN ====================

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(windowWidth, windowHeight);
    glutCreateWindow("Ruang Tamu 3D");

    initGL();
    glutDisplayFunc(drawScene);
    glutReshapeFunc(handleResize);
    glutKeyboardFunc(keyboard);
    glutSpecialFunc(specialKeys);

    glutMainLoop();
    return 0;
}
