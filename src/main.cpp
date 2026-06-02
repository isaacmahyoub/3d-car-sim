#include <GL/glut.h>
#include <cmath>
#include <string>
#include <vector>
#include <windows.h>
#include <cstdlib> 

// ===================================================
// Movement mode toggle configuration
// ===================================================
// const bool MOVE_CAR_INSTEAD_OF_SCENERY = true; 
const bool MOVE_CAR_INSTEAD_OF_SCENERY = false; 

// ===================================================
// 1. Global Variables for Controls, Motion & Physics
// ===================================================
bool isMoving = true;
float speed = 0.18f;        // Current speed of the player car
float initialSpeed = 0.18f; // Reference speed used for recovery
float roadOffset = 0.0f;     
float carZ = 0.0f;           
float carX = 0.0f;           
float wheelRotation = 0.0f;  
bool isColliding = false;   // Flag to track collision state

struct TrafficCar {
    float x;           // X coordinate (lane assignment)
    float z;           // Z coordinate (depth on road)
    float baseSpeed;   // Fixed movement speed of this car
    float r, g, b;     // Color values using RGB model
};
std::vector<TrafficCar> trafficCars;

// ===================================================
// 2. Environment Initialization and Lights Setup
// ===================================================
void init() {
    glClearColor(0.06f, 0.06f, 0.1f, 1.0f); // Set dark night background color
    glEnable(GL_DEPTH_TEST);                // Enable Z-buffer depth testing
    glShadeModel(GL_SMOOTH);                // Enable smooth shading
    
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA); // Enable alpha blending for transparency

    // Define light components
    GLfloat ambient[] = { 0.4f, 0.4f, 0.45f, 1.0f };
    GLfloat diffuse[] = { 0.85f, 0.85f, 0.9f, 1.0f };
    GLfloat specular[] = { 1.0f, 1.0f, 1.0f, 1.0f };

    glLightfv(GL_LIGHT0, GL_AMBIENT, ambient);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, diffuse);
    glLightfv(GL_LIGHT0, GL_SPECULAR, specular);

    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT, GL_AMBIENT_AND_DIFFUSE);
    glEnable(GL_NORMALIZE); 

    // Initialize traffic cars with distinct lanes, positions, and colors
    trafficCars.push_back({ -1.6f, -25.0f, 0.05f, 0.9f, 0.1f, 0.1f }); // Red car (Left lane)
    trafficCars.push_back({  1.6f, -45.0f, 0.04f, 0.1f, 0.7f, 0.2f }); // Green car (Right lane)
    trafficCars.push_back({ -1.6f, -65.0f, 0.06f, 0.9f, 0.6f, 0.1f }); // Orange car (Left lane)
}

// ===================================================
// 3. Text and UI Rendering Function
// ===================================================
void renderText(float x, float y, std::string text, float r = 1.0f, float g = 1.0f, float b = 1.0f) {
    glMatrixMode(GL_PROJECTION);
    glPushMatrix(); 
    glLoadIdentity(); 
    gluOrtho2D(0, 800, 0, 600); // Switch to 2D view for UI text overlay
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix(); 
    glLoadIdentity();
    glDisable(GL_LIGHTING); // Disable lighting to ensure clear text color
    glColor3f(r, g, b); 
    glRasterPos2i(x, y);
    for (char c : text) glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, c);
    glEnable(GL_LIGHTING);
    glMatrixMode(GL_PROJECTION); glPopMatrix();
    glMatrixMode(GL_MODELVIEW); glPopMatrix();
}

// ===================================================
// 4. Scenery and Environment Rendering Functions
// ===================================================
void drawCinemaBackground(float camZ) {
    glDisable(GL_LIGHTING);
    glPushMatrix();
    glTranslatef(0.0f, 0.0f, camZ); 
    
    // Draw sky horizon
    glBegin(GL_QUADS);
    glColor3f(0.04f, 0.02f, 0.08f); glVertex3f(-40.0f, 20.0f, -80.0f);
    glVertex3f(40.0f, 20.0f, -80.0f);
    glColor3f(0.75f, 0.25f, 0.08f); glVertex3f(40.0f, 1.2f, -80.0f);
    glVertex3f(-40.0f, 1.2f, -80.0f);
    glEnd();

    // Draw mountains outline
    glBegin(GL_TRIANGLES);
    glColor3f(0.08f, 0.02f, 0.1f); glVertex3f(-25.0f, 1.2f, -78.0f);
    glColor3f(0.0f, 0.0f, 0.02f);   glVertex3f(-10.0f, 7.5f, -78.0f);
    glColor3f(0.08f, 0.02f, 0.1f); glVertex3f(5.0f, 1.2f, -78.0f);
    glEnd();
    glPopMatrix();
    glEnable(GL_LIGHTING);
}

void drawStreetLamp(float x, float z) {
    glPushMatrix();
    glTranslatef(x, -1.0f, z);
    glColor3f(0.2f, 0.22f, 0.25f);
    // Main vertical post (Cube)
    glPushMatrix(); glScalef(0.06f, 4.0f, 0.06f); glTranslatef(0.0f, 0.5f, 0.0f); glutSolidCube(1.0); glPopMatrix();
    // Horizontal support bar (Cube)
    glPushMatrix(); glTranslatef(x > 0 ? -0.4f : 0.4f, 4.0f, 0.0f); glScalef(0.8f, 0.06f, 0.06f); glutSolidCube(1.0); glPopMatrix();
    // Light bulb (Sphere)
    glPushMatrix(); glTranslatef(x > 0 ? -0.8f : 0.8f, 3.85f, 0.0f); glColor3f(1.0f, 0.85f, 0.3f); glutSolidSphere(0.1f, 16, 16); glPopMatrix();
    glPopMatrix();
}

// ===================================================
// 5. 3D Car Hierarchy Rendering Function
// ===================================================
void drawCar(float x, float z, float r, float g, float b) {
    glPushMatrix();
    glTranslatef(x, -0.15f, z); 

    float bodyColor[3] = { r, g, b };  
    float windowColor[3] = { 0.12f, 0.18f, 0.28f };
    float plasticColor[3] = { 0.10f, 0.10f, 0.12f };

    // Lower chassis (Cube scaling)
    glColor3fv(bodyColor);
    glPushMatrix(); glScalef(1.30f, 0.30f, 3.0f); glutSolidCube(1.0); glPopMatrix();
    // Front hood structure
    glPushMatrix(); glTranslatef(0.0f, 0.08f, -1.0f); glRotatef(-7.0f, 1.0f, 0.0f, 0.0f); glScalef(1.28f, 0.22f, 1.0f); glutSolidCube(1.0); glPopMatrix();
    // Rear trunk structure
    glPushMatrix(); glTranslatef(0.0f, 0.06f, 1.05f); glRotatef(4.0f, 1.0f, 0.0f, 0.0f); glScalef(1.28f, 0.24f, 0.90f); glutSolidCube(1.0); glPopMatrix();

    // Roof panel
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 1.0f, 0.0f);
    glVertex3f(-0.50f, 0.60f, -0.50f); glVertex3f( 0.50f, 0.60f, -0.50f);
    glVertex3f( 0.50f, 0.60f,  0.60f); glVertex3f(-0.50f, 0.60f,  0.60f);
    glEnd();

    // Front windshield
    glBegin(GL_QUADS); glNormal3f(0.0f, 0.6f, 0.8f); glColor3fv(windowColor);
    glVertex3f(-0.50f, 0.60f,  0.60f); glVertex3f( 0.50f, 0.60f,  0.60f);
    glVertex3f( 0.62f, 0.15f,  1.10f); glVertex3f(-0.62f, 0.15f,  1.10f);
    glEnd();

    // Rear windshield
    glBegin(GL_QUADS); glNormal3f(0.0f, 0.6f, -0.8f);
    glVertex3f(-0.62f, 0.15f, -1.00f); glVertex3f( 0.62f, 0.15f, -1.00f);
    glVertex3f( 0.50f, 0.60f, -0.50f); glVertex3f(-0.50f, 0.60f, -0.50f);
    glEnd();

    // Side windows
    glColor3fv(bodyColor);
    glBegin(GL_QUADS);
    glNormal3f(1.0f, 0.1f, 0.0f); glVertex3f( 0.64f, 0.15f, -0.90f); glVertex3f( 0.50f, 0.60f, -0.50f); glVertex3f( 0.50f, 0.60f,  0.60f); glVertex3f( 0.64f, 0.15f,  1.00f);
    glNormal3f(-1.0f, 0.1f, 0.0f); glVertex3f(-0.64f, 0.15f,  1.00f); glVertex3f(-0.50f, 0.60f,  0.60f); glVertex3f(-0.50f, 0.60f, -0.50f); glVertex3f(-0.64f, 0.15f, -0.90f);
    glEnd();

    // Details: Side mirrors and break lights
    glColor3fv(plasticColor);
    glPushMatrix(); glTranslatef( 0.68f, 0.22f, -0.40f); glutSolidCube(0.10); glPopMatrix();
    glPushMatrix(); glTranslatef(-0.68f, 0.22f, -0.40f); glutSolidCube(0.10); glPopMatrix();
    glColor3f(0.90f, 0.0f, 0.0f);
    glPushMatrix(); glTranslatef( 0.46f, 0.08f, 1.51f); glScalef(0.24f, 0.10f, 0.04f); glutSolidCube(1.0); glPopMatrix();
    glPushMatrix(); glTranslatef(-0.46f, 0.08f, 1.51f); glScalef(0.24f, 0.10f, 0.04f); glutSolidCube(1.0); glPopMatrix();

    // Render 4 rotating wheels (Torus + Sphere)
    float wheelX[4] = { 0.62f, -0.62f, 0.62f, -0.62f }; 
    float wheelZ[4] = { 0.92f, 0.92f, -0.92f, -0.92f }; 
    for (int i = 0; i < 4; i++) {
        glPushMatrix();
        glTranslatef(wheelX[i], -0.28f, wheelZ[i]); 
        glRotatef(90.0f, 0.0f, 1.0f, 0.0f);
        glRotatef(wheelRotation, 0.0f, 0.0f, 1.0f); // Wheel rolling animation
        glColor3fv(plasticColor); glutSolidTorus(0.08f, 0.24f, 16, 16);
        glColor3f(0.85f, 0.85f, 0.85f);
        glPushMatrix(); glScalef(1.0f, 1.0f, 0.15f); glutSolidSphere(0.16f, 16, 16); glPopMatrix();
        glPopMatrix();
    }
    glPopMatrix();
}

// ===================================================
// 6. Display Function and Endless Road Pipeline
// ===================================================
void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();

    // Camera following calculation
    float camZ = MOVE_CAR_INSTEAD_OF_SCENERY ? (carZ + 5.5f) : 5.5f;
    float lookZ = MOVE_CAR_INSTEAD_OF_SCENERY ? (carZ - 2.0f) : -2.0f;
    gluLookAt(0.0, 1.6, camZ,  0.0, 0.2, lookZ,  0.0, 1.0, 0.0);

    // Light source following camera positions
    GLfloat light_position[] = { 1.5f, 4.0f, camZ + 1.0f, 1.0f }; 
    glLightfv(GL_LIGHT0, GL_POSITION, light_position);

    drawCinemaBackground(camZ);

    float referenceZ = MOVE_CAR_INSTEAD_OF_SCENERY ? carZ : 0.0f;
    float offset = MOVE_CAR_INSTEAD_OF_SCENERY ? 0.0f : roadOffset;

    // Draw green grass fields
    glColor3f(0.08f, 0.24f, 0.12f);
    glBegin(GL_QUADS); 
    glVertex3f(-40.0f, -1.0f, referenceZ - 80.0f); glVertex3f(40.0f, -1.0f, referenceZ - 80.0f); 
    glVertex3f(40.0f, -1.0f, referenceZ + 20.0f);  glVertex3f(-40.0f, -1.0f, referenceZ + 20.0f); 
    glEnd();

    // Draw dark asphalt road
    glColor3f(0.13f, 0.13f, 0.15f);
    glBegin(GL_QUADS); 
    glVertex3f(-4.5f, -0.98f, referenceZ - 80.0f); glVertex3f(4.5f, -0.98f, referenceZ - 80.0f); 
    glVertex3f(4.5f, -0.98f, referenceZ + 20.0f);  glVertex3f(-4.5f, -0.98f, referenceZ + 20.0f); 
    glEnd();

    // Render endless dashed yellow lane lines
    glDisable(GL_LIGHTING);
    glColor3f(0.9f, 0.6f, 0.0f); 
    float startLinesZ = floor(referenceZ / 8.0f) * 8.0f - 80.0f + offset;
    for (float z = startLinesZ; z < referenceZ + 20.0f; z += 8.0f) {
        glBegin(GL_QUADS);
        glVertex3f(-0.10f, -0.96f, z); glVertex3f(0.10f, -0.96f, z);
        glVertex3f(0.10f, -0.96f, z + 3.5f); glVertex3f(-0.10f, -0.96f, z + 3.5f);
        glEnd();
    }
    glEnable(GL_LIGHTING);

    // Render continuous street lamps
    float startLampsZ = floor(referenceZ / 12.0f) * 12.0f - 80.0f + offset;
    for (float z = startLampsZ; z < referenceZ + 20.0f; z += 12.0f) {
        drawStreetLamp(-5.0f, z);
        drawStreetLamp( 5.0f, z);
    }

    // 1. Draw Player silver car
    float playerRenderZ = MOVE_CAR_INSTEAD_OF_SCENERY ? carZ : 0.0f;
    drawCar(carX, playerRenderZ, 0.73f, 0.75f, 0.80f);

    // 2. Draw surrounding traffic cars
    for (const auto& tCar : trafficCars) {
        drawCar(tCar.x, tCar.z, tCar.r, tCar.g, tCar.b);
    }

    // UI Overlay Text Information
    renderText(25, 560, "STUDENT NAME: Isaac & Muayad");
    renderText(25, 540, "PROJECT: 3D Car Simulation");
    renderText(25, 520, "CONTROLS: [Space] Pause/Play | [W] Accelerate | [S] Brake | [A/D] Steer");
    
    // Status warning text changes dynamically on collision state
    if (isColliding) {
        renderText(25, 500, "STATUS: COLLISION - BLOCKED BY NPC CAR!", 1.0f, 0.2f, 0.2f); 
    } else {
        renderText(25, 500, "STATUS: DRIVING - Smoothly cruising through highway...", 0.3f, 1.0f, 0.3f); 
    }

    // Engine motion mode debug texts
    std::string engineMode = MOVE_CAR_INSTEAD_OF_SCENERY ? "ABSOLUTE (Car Moving)" : "RELATIVE (Scenery Moving)";
    renderText(25, 475, "ENGINE MODE: " + engineMode, 0.9f, 0.9f, 0.2f);
    renderText(25, 455, "INTERNAL CAR POSITION Z: " + std::to_string(playerRenderZ), 0.2f, 0.8f, 1.0f);

    glutSwapBuffers();
}

// ===================================================
// Window Resize Viewport Calculation
// ===================================================
void reshape(int w, int h) {
    if (h == 0) h = 1;
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION); glLoadIdentity();
    gluPerspective(45.0, (float)w / (float)h, 1.0, 150.0); 
    glMatrixMode(GL_MODELVIEW);
}

// ===================================================
// Keyboard Input Management
// ===================================================
void keyboard(unsigned char key, int x, int y) {
    switch (key) {
    case ' ': isMoving = !isMoving; break; // Pause or resume game state
    case 'w': case 'W': 
        initialSpeed = (initialSpeed < 0.50f) ? initialSpeed + 0.02f : 0.50f; 
        if (!isColliding) speed = initialSpeed;
        break; 
    case 's': case 'S': 
        initialSpeed = (initialSpeed > 0.04f) ? initialSpeed - 0.02f : 0.04f; 
        if (!isColliding) speed = initialSpeed;
        break; 
    case 'a': case 'A': if (carX > -3.3f) carX -= 0.25f; break; // Move left
    case 'd': case 'D': if (carX < 3.3f) carX += 0.25f; break;  // Move right
    case 27: exit(0); break; // Exit program on Escape key
    }
    glutPostRedisplay();
}

// ===================================================
// 7. Timer Function for Physics and Collision Detection
// ===================================================
void timer(int value) {
    if (isMoving) {
        wheelRotation += (speed * 260.0f); 
        
        bool collisionThisFrame = false; 

        // Mode A: Absolute World Space Movement Logic
        if (MOVE_CAR_INSTEAD_OF_SCENERY) {
            carZ -= speed; 
            for (auto& tCar : trafficCars) {
                tCar.z -= tCar.baseSpeed; 
                
                // Axis-Aligned bounding box intersection logic
                if (std::abs(carX - tCar.x) < 1.2f && std::abs(carZ - tCar.z) < 3.0f) {
                    collisionThisFrame = true;
                    carZ = tCar.z + 3.0f; // Fix vehicle position behind traffic bumper
                    speed = tCar.baseSpeed; // Enforce speed safety lock
                }

                // Recycle traffic cars forward when out of camera range
                if (tCar.z > carZ + 6.0f) {
                    tCar.z = carZ - 75.0f; 
                    tCar.x = (rand() % 2 == 0) ? -1.6f : 1.6f; 
                }
            }
        } 
        // Mode B: Relative Screen Space Movement Logic
        else {
            roadOffset += speed;
            if (roadOffset >= 8.0f) roadOffset = 0.0f;
            carZ = 0.0f;
            
            for (auto& tCar : trafficCars) {
                float relativeMovement = speed - tCar.baseSpeed;
                if (relativeMovement < 0.03f) relativeMovement = 0.03f;
                tCar.z += relativeMovement;
                
                // Relative collision detection logic
                if (std::abs(carX - tCar.x) < 1.2f && std::abs(0.0f - tCar.z) < 3.0f) {
                    collisionThisFrame = true;
                    tCar.z = -3.0f; 
                    speed = tCar.baseSpeed; 
                }
                
                // Recycle traffic cars backward when passing player
                if (tCar.z > 6.0f) {
                    tCar.z = -75.0f;
                    tCar.x = (rand() % 2 == 0) ? -1.6f : 1.6f;
                }
            }
        }

        isColliding = collisionThisFrame;

        // Restore reference speed if clear of obstacles
        if (!isColliding) {
            speed = initialSpeed;
        }
    }
    glutPostRedisplay();
    glutTimerFunc(16, timer, 0); // Re-trigger timer after 16ms (~60 FPS)
}

// ===================================================
// Main Application Execution Entry
// ===================================================
int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(800, 600);
    glutCreateWindow("OpenGL 3D Physics-Based Car Overtaking Simulation");
    init();
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutTimerFunc(16, timer, 0);
    glutMainLoop();
    return 0;
}