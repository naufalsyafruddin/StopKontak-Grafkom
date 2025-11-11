#include <GL/glut.h>
#include <stdio.h>
#include <stdlib.h> // Diperlukan untuk exit() jika diperlukan

// --- Variabel Global untuk Rotasi dan Interaksi Mouse ---
float rotate_x = 0.0f; // Sudut rotasi sumbu X
float rotate_y = 0.0f; // Sudut rotasi sumbu Y

int last_x, last_y; // Posisi mouse terakhir
int button_down = 0; // Status tombol mouse (1 = kiri ditekan)

// --- Konstanta Pemodelan ---
const float CASING_SIZE = 3.0f;
const float CASING_DEPTH = 0.2f;
const float RECESS_RADIUS = 1.0f;
const float CONTACT_RADIUS = 0.1f;
const float CONTACT_SEP = 0.4f;

// --- Fungsi Pemodelan Objek 3D ---

/**
 * @brief Mengatur material dan warna untuk objek.
 * @param r, g, b : Komponen warna RGB.
 */
void setMaterial(float r, float g, float b) {
    GLfloat ambient[] = { r * 0.5f, g * 0.5f, b * 0.5f, 1.0f };
    GLfloat diffuse[] = { r, g, b, 1.0f };
    GLfloat specular[] = { 1.0f, 1.0f, 1.0f, 1.0f };
    GLfloat shininess[] = { 50.0f };

    glMaterialfv(GL_FRONT, GL_AMBIENT, ambient);
    glMaterialfv(GL_FRONT, GL_DIFFUSE, diffuse);
    glMaterialfv(GL_FRONT, GL_SPECULAR, specular);
    glMaterialfv(GL_FRONT, GL_SHININESS, shininess);
}


/**
 * @brief Menggambar model 3D stop kontak.
 */
void drawSocket() {
    // 1. Kotak Luar (Casing)
    glPushMatrix();
        setMaterial(1.0f, 1.0f, 1.0f); // Warna Putih
        glScalef(CASING_SIZE, CASING_SIZE, CASING_DEPTH);
        glutSolidCube(1.0f);
    glPopMatrix();
    
    // Pindahkan pusat koordinat ke permukaan depan casing
    glTranslatef(0.0f, 0.0f, CASING_DEPTH / 2.0f); 

    // 2. Cekungan Tengah (Recess)
    glPushMatrix();
        setMaterial(0.8f, 0.8f, 0.8f); // Warna Abu-abu muda
        // Torus (cincin) untuk simulasi tepi melingkar cekungan
        glutSolidTorus(0.1f, RECESS_RADIUS, 10, 50); 
    glPopMatrix();

    // 3. Detail Lubang Kontak dan Grounding (Masuk sedikit ke dalam)
    
    // Lubang Fasa/Netral
    setMaterial(0.0f, 0.0f, 0.0f); // Warna Hitam untuk lubang

    // Lubang Kiri
    glPushMatrix();
        glTranslatef(-CONTACT_SEP, 0.0f, 0.01f);
        glutSolidCylinder(CONTACT_RADIUS, CASING_DEPTH * 0.5f, 15, 1);
    glPopMatrix();
    
    // Lubang Kanan
    glPushMatrix();
        glTranslatef(CONTACT_SEP, 0.0f, 0.01f);
        glutSolidCylinder(CONTACT_RADIUS, CASING_DEPTH * 0.5f, 15, 1);
    glPopMatrix();
    
    // Klip Grounding (Atas dan Bawah)
    setMaterial(0.9f, 0.8f, 0.0f); // Warna Kuningan (Emas)

    // Klip Atas
    glPushMatrix();
        glTranslatef(0.0f, RECESS_RADIUS - 0.15f, 0.01f);
        glScalef(0.5f, 0.1f, CASING_DEPTH * 0.5f);
        glutSolidCube(1.0f);
    glPopMatrix();

    // Klip Bawah
    glPushMatrix();
        glTranslatef(0.0f, -(RECESS_RADIUS - 0.15f), 0.01f);
        glScalef(0.5f, 0.1f, CASING_DEPTH * 0.5f);
        glutSolidCube(1.0f);
    glPopMatrix();
    
    // Sekrup (Contoh sekrup kiri)
    setMaterial(0.5f, 0.5f, 0.5f); // Warna Abu-abu
    // Sekrup kiri (diukur dari pusat objek)
    glPushMatrix();
        glTranslatef(-(CASING_SIZE/2.0f) + 0.3f, 0.0f, 0.01f);
        glutSolidSphere(0.08f, 10, 10);
    glPopMatrix();
     // Sekrup Kanan
    glPushMatrix();
        glTranslatef((CASING_SIZE/2.0f) - 0.3f, 0.0f, 0.01f);
        glutSolidSphere(0.08f, 10, 10);
    glPopMatrix();
}

// --- Fungsi Callback OpenGL ---

void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();

    // Posisikan kamera/objek
    glTranslatef(0.0f, 0.0f, -8.0f); 

    // Terapkan rotasi berdasarkan input mouse
    glRotatef(rotate_x, 1.0f, 0.0f, 0.0f); // Rotasi X
    glRotatef(rotate_y, 0.0f, 1.0f, 0.0f); // Rotasi Y

    drawSocket();

    glutSwapBuffers();
}

void reshape(int w, int h) {
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    // Gunakan gluPerspective untuk perspektif 3D
    gluPerspective(45.0, (double)w / (double)h, 1.0, 200.0);
    glMatrixMode(GL_MODELVIEW);
}

// --- Fungsi Interaksi Mouse ---

void mouseButton(int button, int state, int x, int y) {
    // Tangani Tombol Kiri
    if (button == GLUT_LEFT_BUTTON) {
        if (state == GLUT_DOWN) {
            button_down = 1;
            last_x = x;
            last_y = y;
        } else {
            button_down = 0;
        }
    }
}

void mouseMotion(int x, int y) {
    if (button_down == 1) {
        // Hitung perbedaan pergerakan
        int diff_x = x - last_x;
        int diff_y = y - last_y;

        // Perbarui sudut rotasi
        rotate_y += (float)diff_x * 0.5f; 
        rotate_x += (float)diff_y * 0.5f; 

        // Simpan posisi mouse saat ini
        last_x = x;
        last_y = y;

        // Minta gambar ulang (animasi putaran)
        glutPostRedisplay();
    }
}

// --- Fungsi Inisialisasi dan Pencahayaan ---

void init_gl() {
    // Aktifkan Depth Test untuk 3D yang benar (objek yang lebih dekat menutupi objek yang lebih jauh)
    glEnable(GL_DEPTH_TEST); 
    
    // Warna latar belakang
    glClearColor(0.2f, 0.2f, 0.2f, 1.0f); 

    // --- Pengaturan Pencahayaan ---
    glEnable(GL_LIGHTING); // Aktifkan sistem pencahayaan
    glEnable(GL_LIGHT0);   // Aktifkan lampu 0

    // Posisi lampu (W=0 berarti lampu direksional, seperti matahari)
    GLfloat light_pos[] = { 5.0f, 5.0f, 5.0f, 0.0f }; 
    glLightfv(GL_LIGHT0, GL_POSITION, light_pos);

    // Warna komponen lampu
    GLfloat white_light[] = { 1.0f, 1.0f, 1.0f, 1.0f };
    glLightfv(GL_LIGHT0, GL_DIFFUSE, white_light);
    glLightfv(GL_LIGHT0, GL_SPECULAR, white_light);
    
    // Cahaya sekitar global (Ambient)
    GLfloat global_ambient[] = { 0.2f, 0.2f, 0.2f, 1.0f };
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT, global_ambient);
}


// --- Fungsi Utama ---

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    // GLUT_DOUBLE untuk smooth animation, GLUT_RGB untuk warna, GLUT_DEPTH untuk 3D
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(800, 600);
    glutCreateWindow("3D Socket Model with Mouse Rotation (C)");

    init_gl(); // Panggil inisialisasi OpenGL dan Lighting

    // Daftarkan fungsi callback
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutMouseFunc(mouseButton);  // Untuk klik mouse
    glutMotionFunc(mouseMotion); // Untuk drag mouse

    printf("Program OpenGL 3D Socket\n");
    printf("Klik dan tahan tombol mouse kiri, lalu geser untuk memutar objek.\n");
    
    glutMainLoop();
    return 0;
}
