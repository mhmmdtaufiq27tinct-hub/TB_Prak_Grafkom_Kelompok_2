#include <GL/glew.h>
#include <GL/glut.h>
#include <GL/FreeImage.h>
#include <iostream>

using namespace std;

GLuint texture_Earth_ID;
GLuint texture_Moon_ID; // kalo nambah gambar texture baru. jangan lupa di deklarasi
float rotationAngle = 0.0;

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
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();

    gluLookAt(10.0, 15.0, 25.0,
              0.0, 0.0, 0.0,
              0.0, 1.0, 0.0);
              
    glRotatef(rotationAngle, 0.0, 1.0, 0.0);

    glPushMatrix();
        glRotatef(-90, 1.0, 0.0, 0.0);
        drawTexturedSphere(texture_Earth_ID, 4.0);
    glPopMatrix();


    rotationAngle += 0.005f;
    
    glutSwapBuffers();
    glutPostRedisplay();
}

void init() {
    glEnable(GL_DEPTH_TEST);
    glClearColor(0.1, 0.1, 0.1, 1.0);

    // Inisialisasi Semua Texture Disini
    texture_Earth_ID = loadTexture("Directory Gambar Kalian"); 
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
    glutCreateWindow("Texture");

    glewInit();
    init();

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutMainLoop();
    return 0;
}
