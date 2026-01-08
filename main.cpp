#include <GL/glew.h>
#include <GL/glut.h>
#include <FreeImage.h>
#include <iostream>
#include <cmath>

using namespace std;

GLuint texture_Earth_ID;
GLuint texture_Moon_ID;
float rotationAngle = 0.0;
float rotationMoon = 0.0;
float moonOrbitAngle = 0.0;

GLuint loadTexture(const char *path) {
    GLuint textureID;
    
    FREE_IMAGE_FORMAT format = FreeImage_GetFIFFromFilename(path);
    if (format == FIF_UNKNOWN) {
        printf("Format file tidak dikenali: %s\n", path);
        return 0;
    }

    FIBITMAP *bitmap = FreeImage_Load(format, path, 0);
    if (!bitmap) {
        printf("Gagal membuka file: %s\n", path);
        return 0;
    }

    FIBITMAP *bitmapRGB = FreeImage_ConvertTo24Bits(bitmap);
    
    int width = FreeImage_GetWidth(bitmapRGB);
    int height = FreeImage_GetHeight(bitmapRGB);
    void *data = FreeImage_GetBits(bitmapRGB);

    glGenTextures(1, &textureID);
    glBindTexture(GL_TEXTURE_2D, textureID);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT); 
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_BGR, GL_UNSIGNED_BYTE, data);

    printf("Sukses Load Texture: %s (%dx%d)\n", path, width, height);

    FreeImage_Unload(bitmapRGB);
    FreeImage_Unload(bitmap);

    return textureID;
}

void drawTexturedSphere(GLuint textureID, float radius) {
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, textureID);

    glColor3f(1.0, 1.0, 1.0); 

    GLUquadric *obj = gluNewQuadric();
    gluQuadricTexture(obj, GL_TRUE);
    gluQuadricNormals(obj, GLU_SMOOTH);
    gluSphere(obj, radius, 50, 50);
    
    gluDeleteQuadric(obj);
    
    glDisable(GL_TEXTURE_2D);
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();

    // Kamera melihat dari sudut pandang yang bagus
    gluLookAt(15.0, 10.0, 20.0,
              0.0, 0.0, 0.0,
              0.0, 1.0, 0.0);
    
    // Rotasi global untuk seluruh scene (opsional)
    glRotatef(rotationAngle, 0.0, 1.0, 0.0);
    
    // Gambar Bumi dengan rotasi sumbu Y
    glPushMatrix();
        // Rotasi bumi pada poros Y (sumbu vertikal)
        glRotatef(rotationAngle, 0.0, 1.0, 0.0);
        
        // Jika ingin bumi sedikit miring seperti aslinya (23.5 derajat)
        glRotatef(23.5, 1.0, 0.0, 0.0);
        
        drawTexturedSphere(texture_Earth_ID, 4.0);
    glPopMatrix();
    
    // Gambar Bulan yang mengorbit bumi dengan rotasi sumbu Y juga
    glPushMatrix();
        // Posisi bulan mengorbit bumi pada bidang XZ (horizontal)
        float orbitRadius = 8.0f;
        float moonX = orbitRadius * cos(moonOrbitAngle);
        float moonZ = orbitRadius * sin(moonOrbitAngle);
        
        glTranslatef(moonX, 0.0, moonZ);
        
        // Rotasi bulan pada poros Y (sumbu vertikal)
        glRotatef(rotationMoon, 0.0, 1.0, 0.0);
        
        drawTexturedSphere(texture_Moon_ID, 1.5f); // Bulan lebih kecil dari bumi
    glPopMatrix();

    // Update sudut rotasi
    rotationAngle += 0.5f;        // Rotasi bumi pada sumbu Y
    rotationMoon += 1.0f;         // Rotasi bulan pada sumbu Y
    moonOrbitAngle += 0.02f;      // Bulan mengorbit bumi
    
    glutSwapBuffers();
}

void timer(int value) {
    glutPostRedisplay();
    glutTimerFunc(16, timer, 0); // ~60 FPS
}

void init() {
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_COLOR_MATERIAL);
    glClearColor(0.0, 0.0, 0.0, 1.0); // Warna biru gelap untuk latar seperti luar angkasa

    // Setup cahaya
    GLfloat lightPos[] = {10.0, 10.0, 10.0, 1.0};
    GLfloat lightColor[] = {1.0, 1.0, 1.0, 1.0};
    GLfloat ambientLight[] = {0.2, 0.2, 0.2, 1.0};
    
    glLightfv(GL_LIGHT0, GL_POSITION, lightPos);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, lightColor);
    glLightfv(GL_LIGHT0, GL_AMBIENT, ambientLight);

    // Inisialisasi Semua Texture Disini
    texture_Earth_ID = loadTexture("Textures/bumi.png"); 
    texture_Moon_ID = loadTexture("Textures/moon.jpg");
    
    if (texture_Earth_ID == 0 || texture_Moon_ID == 0) {
        cout << "Gagal memuat texture. Pastikan file ada di folder Textures/" << endl;
        exit(1);
    }
}

void reshape(int w, int h) {
    if (h == 0) h = 1;
    float ratio = (float)w / h;
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0, ratio, 1.0, 100.0);
    glMatrixMode(GL_MODELVIEW);
}

int main(int argc, char **argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA | GLUT_DEPTH);
    glutInitWindowSize(800, 600);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("Bumi dan Bulan - Rotasi Sumbu Y");
    
    init();

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutTimerFunc(0, timer, 0);
    glutMainLoop();
    return 0;
}
