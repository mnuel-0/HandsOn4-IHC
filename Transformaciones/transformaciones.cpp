// =====================================================================
//  Hands-on 4 - Tutorial 1: Transformaciones 3D (raylib / C++)
//  Traslacion, Rotacion y Escalamiento con figuras 3D
//
//  Controles:
//    [1] Traslacion   [2] Rotacion   [3] Escalamiento   [4] Combinada (T*R*S)
//    [C] Cambiar camara: Orbital automatica <-> Libre (WASD + mouse, Q/E bajar/subir)
//    [R] Reiniciar camara    [ESPACIO] Pausar animacion    [ESC] Salir
//
//  Compilar (Windows / MSYS2):
//    g++ transformaciones.cpp -o transformaciones.exe -lraylib -lopengl32 -lgdi32 -lwinmm
// =====================================================================
#include "raylib.h"
#include "rlgl.h"
#include <math.h>

// Dibuja los ejes X (rojo), Y (verde), Z (azul) del sistema de referencia local
static void DibujarEjes(float largo)
{
    DrawLine3D({ 0, 0, 0 }, { largo, 0, 0 }, RED);
    DrawLine3D({ 0, 0, 0 }, { 0, largo, 0 }, GREEN);
    DrawLine3D({ 0, 0, 0 }, { 0, 0, largo }, BLUE);
}

static Camera3D CamaraInicial()
{
    Camera3D cam = { 0 };
    cam.position = { 10.0f, 8.0f, 12.0f };
    cam.target = { 0.0f, 1.0f, 0.0f };
    cam.up = { 0.0f, 1.0f, 0.0f };
    cam.fovy = 45.0f;
    cam.projection = CAMERA_PERSPECTIVE;
    return cam;
}

int main(void)
{
    SetConfigFlags(FLAG_MSAA_4X_HINT | FLAG_WINDOW_RESIZABLE);
    InitWindow(1100, 700, "Tutorial 1 - Transformaciones 3D");
    SetTargetFPS(60);

    Camera3D cam = CamaraInicial();
    bool camLibre = false;

    int escena = 1;
    float t = 0.0f;
    bool pausa = false;

    while (!WindowShouldClose())
    {
        // ---------------- Entrada ----------------
        if (IsKeyPressed(KEY_ONE))   { escena = 1; t = 0.0f; }
        if (IsKeyPressed(KEY_TWO))   { escena = 2; t = 0.0f; }
        if (IsKeyPressed(KEY_THREE)) { escena = 3; t = 0.0f; }
        if (IsKeyPressed(KEY_FOUR))  { escena = 4; t = 0.0f; }
        if (IsKeyPressed(KEY_SPACE)) pausa = !pausa;
        if (IsKeyPressed(KEY_R))     cam = CamaraInicial();
        if (IsKeyPressed(KEY_C))
        {
            camLibre = !camLibre;
            if (camLibre) DisableCursor(); else EnableCursor();
        }

        UpdateCamera(&cam, camLibre ? CAMERA_FREE : CAMERA_ORBITAL);
        if (!pausa) t += GetFrameTime();

        // ---------------- Dibujo ----------------
        BeginDrawing();
        ClearBackground(RAYWHITE);
        BeginMode3D(cam);

        DrawGrid(20, 1.0f);
        DibujarEjes(3.0f);   // ejes del mundo

        if (escena == 1)
        {
            // ===== TRASLACION: P' = P + T =====
            // Vector de traslacion que cambia con el tiempo
            float tx = 4.0f * sinf(t);
            float ty = 1.5f + 1.0f * sinf(2.0f * t);
            float tz = 3.0f * cosf(t);

            // Posicion original (fantasma en alambre)
            DrawCubeWires({ 0, 1, 0 }, 1.5f, 1.5f, 1.5f, LIGHTGRAY);
            // Vector T desde el origen hasta la nueva posicion
            DrawLine3D({ 0, 1, 0 }, { tx, ty, tz }, ORANGE);

            rlPushMatrix();
                rlTranslatef(tx, ty, tz);              // aplica T = (tx, ty, tz)
                DrawCube({ 0, 0, 0 }, 1.5f, 1.5f, 1.5f, SKYBLUE);
                DrawCubeWires({ 0, 0, 0 }, 1.5f, 1.5f, 1.5f, DARKBLUE);
                DibujarEjes(1.5f);                     // los ejes locales viajan con el cubo
            rlPopMatrix();

            // Segunda figura: esfera que se traslada solo en el eje X (ida y vuelta)
            float sx = 5.0f * sinf(1.5f * t);
            rlPushMatrix();
                rlTranslatef(sx, 0.6f, -4.0f);
                DrawSphere({ 0, 0, 0 }, 0.6f, MAROON);
            rlPopMatrix();

            // Tercera figura: cilindro que se traslada solo en Y (sube y baja)
            float cy = 1.5f + 1.5f * sinf(2.0f * t);
            rlPushMatrix();
                rlTranslatef(-5.0f, cy, 3.0f);
                DrawCylinder({ 0, 0, 0 }, 0.5f, 0.5f, 1.2f, 16, LIME);
                DrawCylinderWires({ 0, 0, 0 }, 0.5f, 0.5f, 1.2f, 16, DARKGREEN);
            rlPopMatrix();

            EndMode3D();
            DrawText("Escena 1: TRASLACION   P' = P + T", 10, 40, 22, DARKBLUE);
            DrawText(TextFormat("T cubo = (%.2f, %.2f, %.2f)", tx, ty, tz), 10, 70, 20, DARKGRAY);
            DrawText(TextFormat("Esfera: T = (%.2f, 0, 0)   Cilindro: T = (0, %.2f, 0)", sx, cy), 10, 95, 20, DARKGRAY);
        }
        else if (escena == 2)
        {
            // ===== ROTACION: P' = R(theta) * P =====
            float angulo = fmodf(t * 60.0f, 360.0f);   // grados, siempre en [0, 360)

            // Cubo: rota sobre el eje X
            rlPushMatrix();
                rlTranslatef(-4.0f, 1.5f, 0.0f);
                rlRotatef(angulo, 1.0f, 0.0f, 0.0f);
                DrawCube({ 0, 0, 0 }, 1.5f, 1.5f, 1.5f, RED);
                DrawCubeWires({ 0, 0, 0 }, 1.5f, 1.5f, 1.5f, MAROON);
                DibujarEjes(1.5f);
            rlPopMatrix();

            // Cono: rota sobre el eje Y
            rlPushMatrix();
                rlTranslatef(0.0f, 0.5f, 0.0f);
                rlRotatef(angulo, 0.0f, 1.0f, 0.0f);
                DrawCylinder({ 0, 0, 0 }, 0.0f, 1.0f, 2.0f, 4, GREEN);   // piramide (cono de 4 lados)
                DrawCylinderWires({ 0, 0, 0 }, 0.0f, 1.0f, 2.0f, 4, DARKGREEN);
                DibujarEjes(1.5f);
            rlPopMatrix();

            // Prisma: rota sobre el eje Z
            rlPushMatrix();
                rlTranslatef(4.0f, 1.5f, 0.0f);
                rlRotatef(angulo, 0.0f, 0.0f, 1.0f);
                DrawCube({ 0, 0, 0 }, 2.5f, 0.6f, 0.6f, BLUE);
                DrawCubeWires({ 0, 0, 0 }, 2.5f, 0.6f, 0.6f, DARKBLUE);
                DibujarEjes(1.5f);
            rlPopMatrix();

            // Rotacion sobre un eje arbitrario (1,1,0)
            rlPushMatrix();
                rlTranslatef(0.0f, 1.5f, -4.0f);
                rlRotatef(angulo, 1.0f, 1.0f, 0.0f);
                DrawCube({ 0, 0, 0 }, 1.2f, 1.2f, 1.2f, GOLD);
                DrawCubeWires({ 0, 0, 0 }, 1.2f, 1.2f, 1.2f, ORANGE);
            rlPopMatrix();
            DrawLine3D({ -1.5f, 0.0f, -4.0f }, { 1.5f, 3.0f, -4.0f }, PURPLE); // eje (1,1,0)

            EndMode3D();
            DrawText("Escena 2: ROTACION   P' = R(theta) * P", 10, 40, 22, MAROON);
            DrawText(TextFormat("theta = %.1f grados  (%.3f rad)", angulo, angulo * DEG2RAD), 10, 70, 20, DARKGRAY);
            DrawText("Rojo: eje X   Verde: eje Y   Azul: eje Z   Dorado: eje (1,1,0)", 10, 95, 20, DARKGRAY);
        }
        else if (escena == 3)
        {
            // ===== ESCALAMIENTO: P' = S * P =====
            float s = 1.0f + 0.5f * sinf(2.0f * t);   // factor uniforme entre 0.5 y 1.5
            float sx = 1.0f + 0.6f * sinf(2.0f * t);
            float sy = 1.0f + 0.6f * sinf(2.0f * t + 2.1f);
            float sz = 1.0f + 0.6f * sinf(2.0f * t + 4.2f);

            // Esfera: escalamiento UNIFORME (misma s en x, y, z)
            DrawSphereWires({ -4.0f, 1.5f, 0.0f }, 1.0f, 10, 10, LIGHTGRAY);   // tamano original
            rlPushMatrix();
                rlTranslatef(-4.0f, 1.5f, 0.0f);
                rlScalef(s, s, s);
                DrawSphere({ 0, 0, 0 }, 1.0f, PURPLE);
            rlPopMatrix();

            // Cubo: escalamiento NO UNIFORME (sx, sy, sz distintos)
            DrawCubeWires({ 0.0f, 1.5f, 0.0f }, 1.5f, 1.5f, 1.5f, LIGHTGRAY);
            rlPushMatrix();
                rlTranslatef(0.0f, 1.5f, 0.0f);
                rlScalef(sx, sy, sz);
                DrawCube({ 0, 0, 0 }, 1.5f, 1.5f, 1.5f, ORANGE);
                DrawCubeWires({ 0, 0, 0 }, 1.5f, 1.5f, 1.5f, BROWN);
            rlPopMatrix();

            // Cilindro: escalamiento solo en Y (se estira y se aplasta)
            rlPushMatrix();
                rlTranslatef(4.0f, 0.0f, 0.0f);
                rlScalef(1.0f, s * 1.5f, 1.0f);
                DrawCylinder({ 0, 0, 0 }, 0.7f, 0.7f, 2.0f, 20, SKYBLUE);
                DrawCylinderWires({ 0, 0, 0 }, 0.7f, 0.7f, 2.0f, 20, DARKBLUE);
            rlPopMatrix();

            EndMode3D();
            DrawText("Escena 3: ESCALAMIENTO   P' = S * P", 10, 40, 22, DARKPURPLE);
            DrawText(TextFormat("Esfera (uniforme): s = %.2f", s), 10, 70, 20, DARKGRAY);
            DrawText(TextFormat("Cubo (no uniforme): sx=%.2f  sy=%.2f  sz=%.2f", sx, sy, sz), 10, 95, 20, DARKGRAY);
            DrawText(TextFormat("Cilindro (solo Y): sy = %.2f", s * 1.5f), 10, 120, 20, DARKGRAY);
        }
        else
        {
            // ===== COMBINADA: M = T * R * S =====
            // En rlgl la ULTIMA transformacion escrita es la PRIMERA aplicada al objeto:
            // primero escala, luego rota y al final traslada.
            float angulo = fmodf(t * 45.0f, 360.0f);
            float s = 1.0f + 0.3f * sinf(3.0f * t);
            float tx = 3.0f * cosf(t * 0.8f);
            float tz = 3.0f * sinf(t * 0.8f);

            rlPushMatrix();
                rlTranslatef(tx, 1.5f, tz);           // T
                rlRotatef(angulo, 0.0f, 1.0f, 0.0f);  // R
                rlScalef(s, s, s);                    // S
                DrawCube({ 0, 0, 0 }, 1.5f, 1.5f, 1.5f, SKYBLUE);
                DrawCubeWires({ 0, 0, 0 }, 1.5f, 1.5f, 1.5f, DARKBLUE);
                DibujarEjes(1.5f);
            rlPopMatrix();

            // Mismo objeto con orden R * T: ahora el cubo "orbita" porque rota DESPUES de trasladar
            rlPushMatrix();
                rlRotatef(angulo, 0.0f, 1.0f, 0.0f);  // R
                rlTranslatef(5.5f, 1.0f, 0.0f);       // T
                DrawSphere({ 0, 0, 0 }, 0.6f, RED);
            rlPopMatrix();

            EndMode3D();
            DrawText("Escena 4: COMBINADA   M = T * R * S  (el orden importa)", 10, 40, 22, DARKGREEN);
            DrawText(TextFormat("T=(%.2f, 1.50, %.2f)  theta=%.1f  s=%.2f", tx, tz, angulo, s), 10, 70, 20, DARKGRAY);
            DrawText("Esfera roja: R * T  -> gira alrededor del origen", 10, 95, 20, DARKGRAY);
        }

        // ---------------- HUD ----------------
        DrawText("[1] Traslacion  [2] Rotacion  [3] Escalamiento  [4] Combinada", 10, 10, 20, BLACK);
        int h = GetScreenHeight();
        DrawText(camLibre ? "Camara: LIBRE (WASD + mouse, Q/E)  [C] cambiar  [R] reiniciar"
                          : "Camara: ORBITAL  [C] camara libre  [R] reiniciar",
                 10, h - 55, 18, DARKGRAY);
        DrawText(pausa ? "[ESPACIO] Reanudar  - PAUSA -" : "[ESPACIO] Pausar", 10, h - 30, 18, DARKGRAY);
        DrawFPS(GetScreenWidth() - 90, 10);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
