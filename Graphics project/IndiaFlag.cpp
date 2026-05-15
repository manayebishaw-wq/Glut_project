#include <GL/glut.h>
#include <cmath>

const float PI = 3.1415926535f;

// ── Animation state ───────────────────────────────────────────────────────────
float animTime    = 0.0f;   // global timer
float chakraAngle = 0.0f;   // Ashoka chakra rotation (degrees)
float flagWave    = 0.0f;   // flag wave phase
float jsScale     = 1.0f;   // JS logo pulse scale
float jsPulseDir  = 1.0f;   // 1 = grow, -1 = shrink

// ── Timer: updates animation state ~60fps ─────────────────────────────────────
void timer(int v) {
    animTime    += 0.025f;
    flagWave     = animTime * 2.5f;          // wave phase advances each frame
    chakraAngle += 0.8f;                     // spin speed (degrees/frame)
    if (chakraAngle >= 360.0f) chakraAngle -= 360.0f;
    jsScale     += jsPulseDir * 0.004f;      // gentle pulse
    if (jsScale >= 1.10f) jsPulseDir = -1.0f;
    if (jsScale <= 0.90f) jsPulseDir =  1.0f;
    glutPostRedisplay();
    glutTimerFunc(16, timer, 0);
}

// =============================================================================
// YOUR ORIGINAL DRAW HELPERS — unchanged
// =============================================================================

void drawRectangle(float x1, float y1, float x2, float y2) {
    glBegin(GL_QUADS);
    glVertex2f(x1, y2);
    glVertex2f(x2, y2);
    glVertex2f(x2, y1);
    glVertex2f(x1, y1);
    glEnd();
}

void drawRoundedRectangle(float x1, float y1, float x2, float y2, float rx, float ry) {
    int numSegments = 30;
    glBegin(GL_POLYGON);
    for (int i = 0; i <= numSegments; i++) {
        float theta = (float)i / (float)numSegments * (PI / 2.0f);
        glVertex2f(x2 - rx + rx * cos(theta), y2 - ry + ry * sin(theta));
    }
    for (int i = 0; i <= numSegments; i++) {
        float theta = (float)i / (float)numSegments * (PI / 2.0f) + (PI / 2.0f);
        glVertex2f(x1 + rx + rx * cos(theta), y2 - ry + ry * sin(theta));
    }
    for (int i = 0; i <= numSegments; i++) {
        float theta = (float)i / (float)numSegments * (PI / 2.0f) + PI;
        glVertex2f(x1 + rx + rx * cos(theta), y1 + ry + ry * sin(theta));
    }
    for (int i = 0; i <= numSegments; i++) {
        float theta = (float)i / (float)numSegments * (PI / 2.0f) + (3.0f * PI / 2.0f);
        glVertex2f(x2 - rx + rx * cos(theta), y1 + ry + ry * sin(theta));
    }
    glEnd();
}

void drawArc(float cx, float cy, float r_in, float r_out,
             float start_angle, float end_angle) {
    int segments = 50;
    glBegin(GL_QUAD_STRIP);
    for (int i = 0; i <= segments; i++) {
        float theta  = start_angle + (end_angle - start_angle) * i / segments;
        float rx_in  = r_in,        ry_in  = r_in  * 2.5f;
        float rx_out = r_out,       ry_out = r_out * 2.5f;
        glVertex2f(cx + rx_in  * cos(theta), cy + ry_in  * sin(theta));
        glVertex2f(cx + rx_out * cos(theta), cy + ry_out * sin(theta));
    }
    glEnd();
}

// =============================================================================
// ANIMATED FLAG STRIPE — replaces plain drawRectangle for flag stripes
// Adds a sine-wave ripple that grows toward the free (right) end
// =============================================================================
void drawWavyStripe(float y1, float y2,
                    float r, float g, float b,
                    float amp, float phase) {
    int   N    = 100;
    float xL   = -1.0f, xR = 0.2f;
    glColor3f(r, g, b);
    glBegin(GL_QUAD_STRIP);
    for (int i = 0; i <= N; i++) {
        float t  = (float)i / N;
        float x  = xL + t * (xR - xL);
        // wave amplitude grows from 0 at the pole to full at the free end
        float dy = amp * sinf(2.0f * PI * t * 1.5f + phase) * t;
        glVertex2f(x, y1 + dy);
        glVertex2f(x, y2 + dy);
    }
    glEnd();
}

// =============================================================================
// DISPLAY
// =============================================================================
void display() {
    glClear(GL_COLOR_BUFFER_BIT);

    // =========================================================================
    // LEFT SECTION: INDIAN FLAG
    // =========================================================================

    // ── Three animated wavy stripes ──────────────────────────────────────────
    drawWavyStripe( 0.333333f,  1.0f,
                   255.0f/255.0f, 153.0f/255.0f, 51.0f/255.0f,  // saffron
                   0.04f, flagWave);

    drawWavyStripe(-0.333333f,  0.333333f,
                   1.0f, 1.0f, 1.0f,                              // white
                   0.04f, flagWave + 0.3f);

    drawWavyStripe(-1.0f, -0.333333f,
                   19.0f/255.0f, 136.0f/255.0f, 8.0f/255.0f,    // green
                   0.04f, flagWave + 0.6f);

    // ── Flag pole ─────────────────────────────────────────────────────────────
    glColor3f(0.45f, 0.30f, 0.08f);
    drawRectangle(-1.0f, -1.0f, -0.96f, 1.0f);

    // ── Ashoka Chakra — SPINNING ──────────────────────────────────────────────
    float cx = -0.4f, cy = 0.0f;
    float rx  = 0.12f, ry = 0.30f;
    float ar  = chakraAngle * PI / 180.0f;   // rotation in radians

    glColor3f(0.0f, 0.0f, 128.0f / 255.0f);

    // Outer ring (same triangle method as your original, + rotation offset ar)
    glBegin(GL_TRIANGLES);
    for (int i = 0; i < 100; i++) {
        float t1 = 2.0f * PI * i       / 100.0f + ar;
        float t2 = 2.0f * PI * (i + 1) / 100.0f + ar;
        float rx_out = rx,        ry_out = ry;
        float rx_in  = rx * 0.85f, ry_in = ry * 0.85f;

        glVertex2f(cx + rx_in  * cos(t1), cy + ry_in  * sin(t1));
        glVertex2f(cx + rx_out * cos(t1), cy + ry_out * sin(t1));
        glVertex2f(cx + rx_out * cos(t2), cy + ry_out * sin(t2));

        glVertex2f(cx + rx_in  * cos(t1), cy + ry_in  * sin(t1));
        glVertex2f(cx + rx_out * cos(t2), cy + ry_out * sin(t2));
        glVertex2f(cx + rx_in  * cos(t2), cy + ry_in  * sin(t2));
    }
    glEnd();

    // Centre dot
    glBegin(GL_POLYGON);
    for (int i = 0; i < 30; i++) {
        float theta = 2.0f * PI * i / 30.0f;
        glVertex2f(cx + rx * 0.15f * cos(theta), cy + ry * 0.15f * sin(theta));
    }
    glEnd();

    // 24 spokes (rotated by ar)
    glLineWidth(2.0f);
    glBegin(GL_LINES);
    for (int i = 0; i < 24; i++) {
        float theta = 2.0f * PI * i / 24.0f + ar;
        glVertex2f(cx, cy);
        glVertex2f(cx + rx * 0.85f * cos(theta), cy + ry * 0.85f * sin(theta));
    }
    glEnd();

    // =========================================================================
    // RIGHT SECTION: JAVASCRIPT LOGO — PULSING SCALE
    // =========================================================================
    glColor3f(0.0f, 0.0f, 0.0f);
    drawRectangle(0.2f, -1.0f, 1.0f, 1.0f);

    glColor3f(1.0f, 1.0f, 1.0f);

    // JS logo centre point
    float js_cx = 0.620f;   // midpoint of j_cx(0.510) and s_cx(0.730)
    float js_cy = -0.39f;    // vertical centre of letters

    // Apply pulse scale using glPushMatrix / glPopMatrix
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
        glTranslatef(js_cx, js_cy, 0.0f);
        glScalef(jsScale, jsScale, 1.0f);
        glTranslatef(-js_cx, -js_cy, 0.0f);

        float text_r_in  = 0.03f;
        float text_r_out = 0.09f;

        // ── YOUR ORIGINAL J and S code — completely unchanged ────────────────
        float j_cx   = 0.510f;   // shifted to re-centre the pair
        float s_cx   = 0.730f;   // gap = 0.22 — close but clearly readable
        float cy_top = -0.165f;
        float cy_bot = -0.615f;

        // --- Letter 'J' ---
        drawArc(j_cx, cy_bot, text_r_in, text_r_out, PI, 2.0f * PI);
        drawRectangle(j_cx + text_r_in, cy_bot, j_cx + text_r_out, cy_top + 0.225f);
        drawRectangle(j_cx - text_r_out, cy_bot, j_cx - text_r_in, cy_bot + 0.15f);

        // --- Letter 'S' ---
        drawArc(s_cx, cy_top, text_r_in, text_r_out, 0.0f, 5.0f * PI / 4.0f);
        drawRectangle(s_cx + text_r_in, cy_top - 0.12f, s_cx + text_r_out, cy_top);

        glBegin(GL_QUADS);
        glVertex2f(s_cx + text_r_out * cos(5.0f*PI/4.0f), cy_top + text_r_out * 2.5f * sin(5.0f*PI/4.0f));
        glVertex2f(s_cx + text_r_in  * cos(5.0f*PI/4.0f), cy_top + text_r_in  * 2.5f * sin(5.0f*PI/4.0f));
        glVertex2f(s_cx + text_r_out * cos(PI/4.0f),       cy_bot + text_r_out * 2.5f * sin(PI/4.0f));
        glVertex2f(s_cx + text_r_in  * cos(PI/4.0f),       cy_bot + text_r_in  * 2.5f * sin(PI/4.0f));
        glEnd();

        drawArc(s_cx, cy_bot, text_r_in, text_r_out, -PI, PI / 4.0f);
        drawRectangle(s_cx - text_r_out, cy_bot, s_cx - text_r_in, cy_bot + 0.12f);

    glPopMatrix();

    glutSwapBuffers();   // double buffer — smooth animation
}

// =============================================================================
// RESHAPE — fixed (removed stray 'a' from original)
// =============================================================================
void reshape(int w, int h) {
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(-1.0, 1.0, -1.0, 1.0);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

// =============================================================================
// MAIN — changed GLUT_SINGLE → GLUT_DOUBLE for smooth animation
// =============================================================================
int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);   // DOUBLE buffer required
    glutInitWindowSize(1000, 400);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("Indian Flag & JS Logo — Animated");

    glClearColor(1.0f, 1.0f, 1.0f, 1.0f);

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutTimerFunc(16, timer, 0);   // start animation loop ~60fps

    glutMainLoop();
    return 0;
}
