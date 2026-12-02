#ifdef _WIN32
#include <windows.h>
#endif

#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif

#include <cctype>
#include <cstdlib>

const float initialDegreeX = 25.0f;
const float initialDegreeY = -35.0f;
const float rotationStep = 2.5f;
const float translationStep = 0.25f;
const float zoomStep = 0.10f;
const float minZoom = 0.40f;
const float maxZoom = 1.50f;

float degreeX = initialDegreeX;
float degreeY = initialDegreeY;
float degreeZ = 0.0f;
float positionX = 0.0f;
float positionY = 0.0f;
float positionZ = 0.0f;
float zoom = 1.0f;

static void resize(int width, int height)
{
    if (width < 1)
        width = 1;
    if (height < 1)
        height = 1;

    const float aspect = static_cast<float>(width) / height;
    const float horizontal = (aspect >= 1.0f) ? aspect : 1.0f;
    const float vertical = (aspect >= 1.0f) ? 1.0f : 1.0f / aspect;

    glViewport(0, 0, width, height);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glFrustum(-horizontal, horizontal, -vertical, vertical, 2.0, 100.0);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

void cube(int x, int y, int z)
{
    const float h = 0.47f;
    const GLfloat dark[] = {0.05f, 0.05f, 0.06f};
    const GLfloat green[] = {0.02f, 0.65f, 0.26f};
    const GLfloat blue[] = {0.04f, 0.32f, 0.86f};
    const GLfloat red[] = {0.88f, 0.06f, 0.12f};
    const GLfloat orange[] = {1.0f, 0.41f, 0.04f};
    const GLfloat white[] = {1.0f, 1.0f, 1.0f};
    const GLfloat yellow[] = {1.0f, 0.85f, 0.05f};

    glBegin(GL_QUADS);

    // Front (+Z)
    glColor3fv(z == 1 ? green : dark);
    glVertex3f(-h, -h, h);
    glVertex3f(h, -h, h);
    glVertex3f(h, h, h);
    glVertex3f(-h, h, h);

    // Back (-Z)
    glColor3fv(z == -1 ? blue : dark);
    glVertex3f(h, -h, -h);
    glVertex3f(-h, -h, -h);
    glVertex3f(-h, h, -h);
    glVertex3f(h, h, -h);

    // Right (+X)
    glColor3fv(x == 1 ? red : dark);
    glVertex3f(h, -h, h);
    glVertex3f(h, -h, -h);
    glVertex3f(h, h, -h);
    glVertex3f(h, h, h);

    // Left (-X)
    glColor3fv(x == -1 ? orange : dark);
    glVertex3f(-h, -h, -h);
    glVertex3f(-h, -h, h);
    glVertex3f(-h, h, h);
    glVertex3f(-h, h, -h);

    // Top (+Y)
    glColor3fv(y == 1 ? white : dark);
    glVertex3f(-h, h, h);
    glVertex3f(h, h, h);
    glVertex3f(h, h, -h);
    glVertex3f(-h, h, -h);

    // Bottom (-Y)
    glColor3fv(y == -1 ? yellow : dark);
    glVertex3f(-h, -h, -h);
    glVertex3f(h, -h, -h);
    glVertex3f(h, -h, h);
    glVertex3f(-h, -h, h);

    glEnd();
}

void rubiksCube()
{
    // A 1.0-unit spacing leaves a small gap between the 0.94-unit cubes.
    for (int x = -1; x <= 1; ++x)
    {
        for (int y = -1; y <= 1; ++y)
        {
            for (int z = -1; z <= 1; ++z)
            {
                glPushMatrix();
                glTranslatef(x, y, z);
                cube(x, y, z);
                glPopMatrix();
            }
        }
    }
}

static void display()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    glPushMatrix();

    glTranslatef(positionX, positionY, positionZ - 8.5f);
    glRotatef(degreeX, 1, 0, 0);
    glRotatef(degreeY, 0, 1, 0);
    glRotatef(degreeZ, 0, 0, 1);
    glScalef(zoom, zoom, zoom);

    rubiksCube();

    glPopMatrix();
    glutSwapBuffers();
}

static void key(unsigned char pressedKey, int, int)
{
    switch (std::tolower(pressedKey))
    {
        case 'a':
            degreeX += rotationStep;
            break;
        case 'b':
            degreeX -= rotationStep;
            break;
        case 'c':
            degreeY += rotationStep;
            break;
        case 'd':
            degreeY -= rotationStep;
            break;
        case 'e':
            degreeZ += rotationStep;
            break;
        case 'f':
            degreeZ -= rotationStep;
            break;
        case 'g':
            positionX += translationStep;
            break;
        case 'h':
            positionX -= translationStep;
            break;
        case 'i':
            positionY += translationStep;
            break;
        case 'j':
            positionY -= translationStep;
            break;
        case 'k':
            positionZ += translationStep;
            break;
        case 'l':
            positionZ -= translationStep;
            break;
        case '+':
        case '=':
            zoom += zoomStep;
            if (zoom > maxZoom)
                zoom = maxZoom;
            break;
        case '-':
        case '_':
            zoom -= zoomStep;
            if (zoom < minZoom)
                zoom = minZoom;
            break;
        case 'r':
            degreeX = initialDegreeX;
            degreeY = initialDegreeY;
            degreeZ = 0.0f;
            positionX = positionY = positionZ = 0.0f;
            zoom = 1.0f;
            break;
        case 27:
        case 'q':
            std::exit(EXIT_SUCCESS);
        default:
            return;
    }

    glutPostRedisplay();
}

int main(int argc, char *argv[])
{
    glutInit(&argc, argv);
    glutInitWindowSize(640, 480);
    glutInitDisplayMode(GLUT_RGB | GLUT_DOUBLE | GLUT_DEPTH);
    glutCreateWindow("Rubik's Cube");

    glClearColor(0.76f, 0.80f, 0.87f, 1.0f);
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);

    glutReshapeFunc(resize);
    glutDisplayFunc(display);
    glutKeyboardFunc(key);

    glutMainLoop();
    return EXIT_SUCCESS;
}
