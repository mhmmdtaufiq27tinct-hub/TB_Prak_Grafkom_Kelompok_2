#include <GL/glew.h> 
#include <GL/glut.h> 
#include <FreeImage.h> 
#include <stdio.h> 
#include <math.h>

using namespace std; 
 
// Menyimpan ID texture 
GLuint texture_Earth_ID; 
GLuint texture_Moon_ID;
GLuint texture_Sun_ID;
GLuint texture_Mercury_ID;
GLuint texture_Venus_ID;

//variabel
float X

// Variabel buat rotasi
float rotasiBumi = 0.0f;
float rotasiBulan = 0.0f;
float rotasiMatahari = 0.0f;
float rotasiMerkurius = 0.0f;
float rotasiVenus = 0.0f;

// Variabel untuk toggle fullscreen
bool fullscreen = false;
int originalWidth = 1800;
int originalHeight = 1100;
int originalPosX = 100;
int originalPosY = -50;
 
// Fungsi Quadric untuk membuat object Sphere dengan UV mapping texture 
void createObject() { 
    GLUquadric* object = gluNewQuadric(); 
    gluQuadricTexture(object, GL_TRUE); 
    gluQuadricNormals(object, GLU_SMOOTH); 
    gluSphere(object, 5, 50, 50); 
} 
 
// Render Scene 
void display() { 
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	
    glPushMatrix(); 
    glRotatef(-90.0, 1.0, 0.0, 0.0);
	glRotatef(rotasiMatahari, 0.0, 1.0, 0.0); 
    glBindTexture(GL_TEXTURE_2D, texture_Sun_ID);
	createObject();
	glPopMatrix();

	glPushMatrix();
	glRotatef(-90.0, 1.0, 0.0, 0.0);
	glRotatef(rotasiMerkurius, 0.0, 0.0, 1.0);
	glTranslatef(7.5, 7.5, 0.0);
	glScalef(0.175 / 3, 0.175 / 3, 0.175 / 3);
	glRotatef(rotasiMerkurius, 0.0, 1.0, 0.0);
    glBindTexture(GL_TEXTURE_2D, texture_Mercury_ID);
    createObject(); 
    glPopMatrix();
    
	glPushMatrix();
	glRotatef(-90.0, 1.0, 0.0, 0.0);
	glRotatef(rotasiVenus, 0.0, 0.0, 1.0);
	glTranslatef(0.0, 14.0, 0.0);
	glScalef(0.180, 0.180, 0.180);
	glRotatef(rotasiVenus, 0.0, 1.0, 0.0);
    glBindTexture(GL_TEXTURE_2D, texture_Venus_ID);
    createObject(); 
    glPopMatrix();
	
	glPushMatrix();
	glRotatef(-90.0, 1.0, 0.0, 0.0);
	glRotatef(rotasiBumi, 0.0, 0.0, 1.0);
	glTranslatef(0.0, 18.0, 0.0);
	glScalef(0.175, 0.175, 0.175);
	glRotatef(rotasiBumi, 0.0, 1.0, 0.0);
    glBindTexture(GL_TEXTURE_2D, texture_Earth_ID);
    createObject(); 
    glPopMatrix();
	
	glPushMatrix();
	glRotatef(-90.0, 1.0, 0.0, 0.0);
	glRotatef(rotasiBulan, 0.0, 0.0, 1.0);
	glTranslatef(0.0, 20.0, 0.0);
	glScalef(0.175, 0.175, 0.175);
	glRotatef(rotasiBulan, 0.0, 0.0, 1.0);
	glTranslatef(0.0, 10.0, 0.0);
	glScalef(0.25 , 0.25 , 0.25 );
	glRotatef(rotasiBulan, 0.0, 1.0, 0.0);
    glBindTexture(GL_TEXTURE_2D, texture_Moon_ID);
    createObject(); 
    glPopMatrix(); 
     
    rotasiBumi += 0.075f;
    rotasiBulan += 0.075f;
	rotasiMatahari += 0.005f;
	rotasiMerkurius += 0.05f;
	rotasiVenus += 0.008f;
	
    glutSwapBuffers(); 
    glutPostRedisplay(); 
} 

// Fungsi untuk resize window
void reshape(int width, int height) {
    glViewport(0, 0, width, height);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0, (float)width / (float)height, 1.0, 100.0);
    gluLookAt(20.0, 20.0, 20.0, 
              0.0, 0.0, 0.0, 
              0.0, 1.0, 0.0);
    glMatrixMode(GL_MODELVIEW);
}

// Fungsi untuk toggle fullscreen
void toggleFullscreen() {
    if (fullscreen) {
        // Kembali ke windowed mode
        glutReshapeWindow(originalWidth, originalHeight);
        glutPositionWindow(originalPosX, originalPosY);
        fullscreen = false;
    } else {
        // Masuk ke fullscreen mode
        originalWidth = glutGet(GLUT_WINDOW_WIDTH);
        originalHeight = glutGet(GLUT_WINDOW_HEIGHT);
        originalPosX = glutGet(GLUT_WINDOW_X);
        originalPosY = glutGet(GLUT_WINDOW_Y);
        
        glutFullScreen();
        fullscreen = true;
    }
}

// Fungsi untuk menangani input keyboard
void keyboard(unsigned char key, int x, int y) {
    switch(key) {
        case 'f':
        case 'F':
            toggleFullscreen();
            break;
        case 27: // ESC key
            if (fullscreen) {
                toggleFullscreen();
            } else {
                exit(0);
            }
            break;
        case 'q':
        case 'Q':
            exit(0);
            break;
    }
}

// Variabel global untuk ID texture loader 
GLuint textureID = 0; 
 
// Fungsi untuk memuat texture 
int loadTexture(const char* path) { 
    glGenTextures(1, &textureID); 
 
    void* imgData; 
    int imgWidth, imgHeight; 
 
    FREE_IMAGE_FORMAT format = FreeImage_GetFIFFromFilename(path); 
    if (format == FIF_UNKNOWN) { 
        printf("Unknown file type for texture image file %s\n", path); 
        return -1; 
    } 
 
    FIBITMAP* bitmap = FreeImage_Load(format, path, 0); 
    if (!bitmap) { 
        printf("Failed to load image %s\n", path); 
        return -1; 
    } 
 
    FIBITMAP* bitmap2 = FreeImage_ConvertTo24Bits(bitmap); 
    FreeImage_Unload(bitmap); 
 
    imgData = FreeImage_GetBits(bitmap2); 
    imgWidth = FreeImage_GetWidth(bitmap2); 
    imgHeight = FreeImage_GetHeight(bitmap2); 
 
    if (imgData) { 
        printf("Texture image loaded from file %s, size %dx%d\n", 
            path, imgWidth, imgHeight); 
 
        int formatColor = (FI_RGBA_RED == 0) ? GL_RGB : GL_BGR; 
 
        glBindTexture(GL_TEXTURE_2D, textureID); 
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, imgWidth, imgHeight, 0, 
                     formatColor, GL_UNSIGNED_BYTE, imgData); 
 
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR); 
 
        textureID++; 
        return textureID - 1; 
    } 
    else { 
        printf("Failed to get texture data from %s\n", path); 
    } 
 
    return -1; 
} 
 
// Setup kamera & projection 
void initProjection() { 
    glEnable(GL_DEPTH_TEST); 
    glEnable(GL_POLYGON_SMOOTH); 
    glShadeModel(GL_SMOOTH); 
 
    // Enable texture 
    glEnable(GL_TEXTURE_2D); 
 
    // Texture matrix mode 
    glMatrixMode(GL_TEXTURE); 
 
    glMatrixMode(GL_PROJECTION); 
    glLoadIdentity(); 
 
    gluPerspective(45.0, 1800.0 / 900.0, 1.0, 100.0); 
    gluLookAt(20.0, 20.0, 20.0, 
              0.0, 0.0, 0.0, 
              0.0, 1.0, 0.0); 
 
    glMatrixMode(GL_MODELVIEW); 
 
    // Load textures 
    texture_Sun_ID = loadTexture("textures/sun.webp"); 
    texture_Earth_ID = loadTexture("textures/bumi.png"); 
    texture_Moon_ID = loadTexture("textures/moon.jpg");
    texture_Mercury_ID = loadTexture("textures/mercury.jpg");
    texture_Venus_ID = loadTexture("textures/Venus.webp");
} 
 
// Main Program 
int main(int argc, char** argv) { 
    glutInit(&argc, argv); 
    glewInit(); 
 
    // Catatan: RGBA karena texture membutuhkan Alpha saat render 
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA | GLUT_DEPTH); 
    glutInitWindowSize(originalWidth, originalHeight); 
    glutInitWindowPosition(originalPosX, originalPosY); 
    glutCreateWindow("Tata Surya - Tekan F untuk Fullscreen, ESC untuk keluar"); 
 
    initProjection(); 
    
    // Register callback functions
    glutDisplayFunc(display); 
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    
    // Untuk auto-start fullscreen (opsional)
    toggleFullscreen(); // Uncomment baris ini jika ingin langsung fullscreen saat start
    
    glutMainLoop(); 
 
    return 0; 
}
