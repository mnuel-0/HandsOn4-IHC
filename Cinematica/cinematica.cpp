// =====================================================================
//  Hands-on 4 - Tutorial 2: Cinematica 3D con easing y fmod (raylib / C++)
//  Movimiento Lineal, Oscilatorio y Orbital con figuras 3D
//
//  Controles:
//    [1] Lineal   [2] Oscilatorio   [3] Orbital
//    [C] Cambiar camara: Orbital automatica <-> Libre (WASD + mouse, Q/E bajar/subir)
//    [R] Reiniciar camara    [ESPACIO] Pausar    [+/-] Velocidad    [ESC] Salir
//
//  Compilar (Windows / MSYS2):
//    g++ cinematica.cpp -o cinematica.exe -lraylib -lopengl32 -lgdi32 -lwinmm
// =====================================================================
#include "raylib.h"
#include "rlgl.h"
#include <math.h>

// ---------------- Funciones de easing: reciben u en [0,1] y regresan [0,1] ----------------
static float EaseLineal(float u)    { return u; }
static float EaseInQuad(float u)    { return u * u; }                               // acelera
static float EaseOutQuad(float u)   { return 1.0f - (1.0f - u) * (1.0f - u); }      // frena
static float EaseInOutCubic(float u)                                                // acelera y frena
{
    return (u < 0.5f) ? 4.0f * u * u * u
                      : 1.0f - powf(-2.0f * u + 2.0f, 3.0f) / 2.0f;
}
static float EaseOutBounce(float u)                                                 // rebote al final
{
    const float n = 7.5625f, d = 2.75f;
    if (u < 1.0f / d)   return n * u * u;
    if (u < 2.0f / d) { u -= 1.5f / d;   return n * u * u + 0.75f; }
    if (u < 2.5f / d) { u -= 2.25f / d;  return n * u * u + 0.9375f; }
    u -= 2.625f / d;                     return n * u * u + 0.984375f;
}

static float Lerp1(float a, float b, float u) { return a + (b - a) * u; }

static Camera3D CamaraInicial()
{
    Camera3D cam = { 0 };
    cam.position = { 0.0f, 10.0f, 16.0f };
    cam.target = { 0.0f, 1.0f, 0.0f };
    cam.up = { 0.0f, 1.0f, 0.0f };
    cam.fovy = 45.0f;
    cam.projection = CAMERA_PERSPECTIVE;
    return cam;
}

int main(void)
{
    SetConfigFlags(FLAG_MSAA_4X_HINT | FLAG_WINDOW_RESIZABLE);
    InitWindow(1100, 700, "Tutorial 2 - Cinematica 3D (easing y fmod)");
    SetTargetFPS(60);

    Camera3D cam = CamaraInicial();
    bool camLibre = false;

    int escena = 1;
    float t = 0.0f;
    float vel = 1.0f;     // multiplicador de velocidad de la animacion
    bool pausa = false;

    while (!WindowShouldClose())
    {
        // ---------------- Entrada ----------------
        if (IsKeyPressed(KEY_ONE))   { escena = 1; t = 0.0f; }
        if (IsKeyPressed(KEY_TWO))   { escena = 2; t = 0.0f; }
        if (IsKeyPressed(KEY_THREE)) { escena = 3; t = 0.0f; }
        if (IsKeyPressed(KEY_SPACE)) pausa = !pausa;
        if (IsKeyPressed(KEY_EQUAL) || IsKeyPressed(KEY_KP_ADD))      vel = fminf(vel + 0.25f, 3.0f);
        if (IsKeyPressed(KEY_MINUS) || IsKeyPressed(KEY_KP_SUBTRACT)) vel = fmaxf(vel - 0.25f, 0.25f);
        if (IsKeyPressed(KEY_R))     cam = CamaraInicial();
        if (IsKeyPressed(KEY_C))
        {
            camLibre = !camLibre;
            if (camLibre) DisableCursor(); else EnableCursor();
        }

        UpdateCamera(&cam, camLibre ? CAMERA_FREE : CAMERA_ORBITAL);
        if (!pausa) t += GetFrameTime() * vel;

        // ---------------- Dibujo ----------------
        BeginDrawing();
        ClearBackground(RAYWHITE);
        BeginMode3D(cam);
        DrawGrid(24, 1.0f);

        if (escena == 1)
        {
            // ===== MOVIMIENTO LINEAL con easing =====
            // fmodf hace que el progreso u se repita en [0, 1): 0 -> 1 -> 0 -> 1 ...
            const float duracion = 2.5f;                       // segundos por recorrido
            float u = fmodf(t, duracion) / duracion;
            const float xA = -6.0f, xB = 6.0f;

            // Cada carril usa la misma u pero una curva de easing distinta
            float (*curvas[5])(float) = { EaseLineal, EaseInQuad, EaseOutQuad, EaseInOutCubic, EaseOutBounce };
            Color colores[5] = { SKYBLUE, LIME, ORANGE, PURPLE, RED };
            for (int i = 0; i < 5; i++)
            {
                float z = -4.0f + 2.0f * i;
                float x = Lerp1(xA, xB, curvas[i](u));        // P(u) = A + (B - A) * ease(u)
                DrawLine3D({ xA, 0.05f, z }, { xB, 0.05f, z }, LIGHTGRAY);   // carril
                if (i == 0)      DrawCube({ x, 0.6f, z }, 1.0f, 1.0f, 1.0f, colores[i]);
                else if (i == 1) DrawSphere({ x, 0.6f, z }, 0.55f, colores[i]);
                else if (i == 2) DrawCylinder({ x, 0.0f, z }, 0.5f, 0.5f, 1.2f, 16, colores[i]);
                else if (i == 3) DrawCylinder({ x, 0.0f, z }, 0.0f, 0.6f, 1.4f, 16, colores[i]);  // cono
                else             DrawCube({ x, 0.6f, z }, 1.2f, 0.6f, 0.6f, colores[i]);
            }
            // Meta y salida
            DrawCubeWires({ xA, 0.5f, 0.0f }, 0.1f, 1.0f, 10.0f, DARKGRAY);
            DrawCubeWires({ xB, 0.5f, 0.0f }, 0.1f, 1.0f, 10.0f, DARKGRAY);

            EndMode3D();
            DrawText("Escena 1: LINEAL   P(u) = A + (B - A) * ease(u),   u = fmod(t, T) / T", 10, 40, 22, DARKBLUE);
            DrawText(TextFormat("u = %.2f", u), 10, 70, 20, DARKGRAY);
            DrawText("Cubo azul: lineal (v constante)", 10, 95, 18, SKYBLUE);
            DrawText("Esfera verde: ease-in (acelera)", 10, 115, 18, LIME);
            DrawText("Cilindro naranja: ease-out (frena)", 10, 135, 18, ORANGE);
            DrawText("Cono morado: ease-in-out cubico", 10, 155, 18, PURPLE);
            DrawText("Barra roja: ease-out bounce (rebote)", 10, 175, 18, RED);
        }
        else if (escena == 2)
        {
            // ===== MOVIMIENTO OSCILATORIO (M.A.S.): x(t) = A * sin(w*t + phi) =====
            const float A = 2.5f;                  // amplitud
            const float w = 2.0f * PI * 0.5f;      // frecuencia angular (f = 0.5 Hz)
            float fase = fmodf(w * t, 2.0f * PI);  // angulo de fase acotado a [0, 2*pi)

            // 1) Resorte vertical: cubo que sube y baja
            float y = 3.0f + A * 0.6f * sinf(fase);
            DrawLine3D({ -5.0f, 6.0f, 0.0f }, { -5.0f, y + 0.5f, 0.0f }, DARKGRAY);   // resorte
            DrawCube({ -5.0f, y, 0.0f }, 1.0f, 1.0f, 1.0f, SKYBLUE);
            DrawCubeWires({ -5.0f, y, 0.0f }, 1.0f, 1.0f, 1.0f, DARKBLUE);

            // 2) Pendulo: theta(t) = theta0 * cos(w*t), la esfera cuelga del pivote
            const float L = 4.0f, theta0 = 35.0f * DEG2RAD;
            float theta = theta0 * cosf(fase);
            Vector3 pivote = { 0.0f, 6.0f, 0.0f };
            Vector3 bola = { pivote.x + L * sinf(theta), pivote.y - L * cosf(theta), 0.0f };
            DrawSphere(pivote, 0.15f, BLACK);
            DrawLine3D(pivote, bola, DARKGRAY);
            DrawSphere(bola, 0.6f, MAROON);

            // 3) Vaiven horizontal con amortiguamiento: x = A * e^(-k*t) * sin(w*t)
            float tc = fmodf(t, 8.0f);                       // se reinicia cada 8 s con fmod
            float xAm = A * expf(-0.35f * tc) * sinf(w * 2.0f * tc);
            DrawLine3D({ 3.0f, 0.05f, 2.0f }, { 8.0f, 0.05f, 2.0f }, LIGHTGRAY);
            DrawCylinder({ 5.5f + xAm, 0.0f, 2.0f }, 0.5f, 0.5f, 1.0f, 16, ORANGE);

            // 4) Pulso: esfera que oscila en tamano (latido)
            float r = 0.8f + 0.3f * sinf(2.0f * fase);
            DrawSphere({ 5.5f, 2.5f, -2.0f }, r, PURPLE);

            EndMode3D();
            DrawText("Escena 2: OSCILATORIO   x(t) = A * sin(w*t + phi)", 10, 40, 22, DARKPURPLE);
            DrawText(TextFormat("A = %.1f   w = %.2f rad/s   fase = fmod(w*t, 2pi) = %.2f rad", A, w, fase), 10, 70, 20, DARKGRAY);
            DrawText(TextFormat("Cubo: resorte   Esfera roja: pendulo theta = %.1f grados", theta * RAD2DEG), 10, 95, 18, DARKGRAY);
            DrawText("Cilindro: oscilacion amortiguada A*e^(-kt)*sin(wt)   Esfera morada: pulso", 10, 115, 18, DARKGRAY);
        }
        else
        {
            // ===== MOVIMIENTO ORBITAL: x = r*cos(theta), z = r*sin(theta), theta = fmod(w*t, 2pi) =====
            float thPlaneta = fmodf(0.8f * t, 2.0f * PI);
            float thLuna    = fmodf(3.0f * t, 2.0f * PI);
            float thInclin  = fmodf(1.3f * t, 2.0f * PI);

            const float rPlaneta = 6.0f, rLuna = 1.6f, rInclin = 3.5f;
            Vector3 sol = { 0.0f, 1.5f, 0.0f };

            // Sol (centro de la orbita)
            DrawSphere(sol, 1.2f, GOLD);
            DrawSphereWires(sol, 1.25f, 10, 10, ORANGE);

            // Planeta: orbita circular en el plano XZ alrededor del sol
            Vector3 planeta = { sol.x + rPlaneta * cosf(thPlaneta), sol.y, sol.z + rPlaneta * sinf(thPlaneta) };
            DrawCircle3D(sol, rPlaneta, { 1, 0, 0 }, 90.0f, LIGHTGRAY);
            DrawSphere(planeta, 0.6f, BLUE);

            // Luna: orbita alrededor del planeta (orbita anidada)
            Vector3 luna = { planeta.x + rLuna * cosf(thLuna), planeta.y, planeta.z + rLuna * sinf(thLuna) };
            DrawCircle3D(planeta, rLuna, { 1, 0, 0 }, 90.0f, LIGHTGRAY);
            DrawCube(luna, 0.4f, 0.4f, 0.4f, GRAY);

            // Satelite en orbita inclinada 30 grados (usando matriz de rlgl)
            rlPushMatrix();
                rlTranslatef(sol.x, sol.y, sol.z);
                rlRotatef(30.0f, 0.0f, 0.0f, 1.0f);                  // inclina el plano de la orbita
                DrawCircle3D({ 0, 0, 0 }, rInclin, { 1, 0, 0 }, 90.0f, PINK);
                DrawCylinder({ rInclin * cosf(thInclin), -0.4f, rInclin * sinf(thInclin) },
                             0.0f, 0.4f, 0.8f, 12, RED);            // cono como satelite
            rlPopMatrix();

            // Velocidad tangencial del planeta: v = w * r
            EndMode3D();
            DrawText("Escena 3: ORBITAL   x = r*cos(theta), z = r*sin(theta),  theta = fmod(w*t, 2pi)", 10, 40, 22, MAROON);
            DrawText(TextFormat("Planeta: r=%.1f  w=0.8 rad/s  theta=%.1f grados  v = w*r = %.2f", rPlaneta, thPlaneta * RAD2DEG, 0.8f * rPlaneta), 10, 70, 20, DARKGRAY);
            DrawText(TextFormat("Luna (orbita anidada): r=%.1f  w=3.0 rad/s  theta=%.1f grados", rLuna, thLuna * RAD2DEG), 10, 95, 18, DARKGRAY);
            DrawText("Cono rojo: orbita inclinada 30 grados (rlRotatef)", 10, 115, 18, DARKGRAY);
        }

        // ---------------- HUD ----------------
        DrawText("[1] Lineal  [2] Oscilatorio  [3] Orbital", 10, 10, 20, BLACK);
        int h = GetScreenHeight();
        DrawText(camLibre ? "Camara: LIBRE (WASD + mouse, Q/E)  [C] cambiar  [R] reiniciar"
                          : "Camara: ORBITAL  [C] camara libre  [R] reiniciar",
                 10, h - 55, 18, DARKGRAY);
        DrawText(TextFormat("%s   [+/-] Velocidad x%.2f", pausa ? "[ESPACIO] Reanudar - PAUSA -" : "[ESPACIO] Pausar", vel),
                 10, h - 30, 18, DARKGRAY);
        DrawFPS(GetScreenWidth() - 90, 10);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
