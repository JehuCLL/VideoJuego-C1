#include "VistaJuego.hpp"
#include <algorithm>
#include <string>

namespace
{
constexpr Color fondo{13, 19, 30, 255}, colorSuelo{29, 44, 53, 255};
constexpr Color menta{74, 210, 174, 255}, dorado{255, 210, 102, 255};
constexpr Color carmesi{224, 82, 99, 255};

} // namespace

void VistaJuego::dibujarPuerta(const juego::Puerta &puerta)
{
    Color colorPuerta = puerta.abierta ? menta : carmesi;
    DrawRectangle(int(puerta.limites.x - 4), int(puerta.limites.y - 4), int(puerta.limites.w + 8),
                  int(puerta.limites.h + 8), {13, 19, 30, 220});
    DrawRectangleRec({puerta.limites.x, puerta.limites.y, puerta.limites.w, puerta.limites.h}, colorPuerta);
    if (!puerta.abierta)
    {
        for (int desplazamiento = 8; desplazamiento < int(puerta.limites.h); desplazamiento += 14)
        {
            DrawLine(int(puerta.limites.x), int(puerta.limites.y) + desplazamiento,
                     int(puerta.limites.x + puerta.limites.w), int(puerta.limites.y) + desplazamiento,
                     {35, 14, 20, 255});
        }
        DrawText("CERRADA", int(puerta.limites.x - 62), int(puerta.limites.y - 18), 11, carmesi);
    }
    else
    {
        DrawText(puerta.esSalidaFinal ? "SALIDA" : "ABIERTA", int(puerta.limites.x - 56), int(puerta.limites.y - 18),
                 11, menta);
    }
}

void VistaJuego::dibujarSala(const juego::Partida &partida)
{
    ClearBackground(fondo);
    DrawRectangle(24, 66, 752, 486, {8, 14, 22, 255});
    DrawRectangleRec({32, 72, 736, 492}, colorSuelo);
    for (int x = 32; x <= 768; x += 32)
        DrawLine(x, 72, x, 564, {35, 52, 60, 255});
    for (int y = 72; y <= 564; y += 32)
        DrawLine(32, y, 768, y, {35, 52, 60, 255});
    DrawRectangle(32, 72, 736, 3, {65, 91, 98, 255});

    if (partida.indiceSala == 1)
    {
        DrawRectangle(32, 270, 8, 88, menta);
        DrawRectangle(40, 282, 12, 64, {44, 112, 105, 255});
    }
    dibujarPuerta(partida.sala.puertaSalida);

    for (const juego::RectanguloJ &muro : partida.sala.obstaculos)
    {
        DrawRectangle(int(muro.x + 4), int(muro.y + 5), int(muro.w), int(muro.h), {13, 27, 34, 255});
        DrawRectangle(int(muro.x), int(muro.y), int(muro.w), int(muro.h), {84, 106, 113, 255});
        DrawRectangle(int(muro.x), int(muro.y), int(muro.w), 5, {126, 149, 153, 255});
        DrawRectangle(int(muro.x), int(muro.y + muro.h - 5), int(muro.w), 5, {52, 72, 81, 255});
    }

    for (const juego::RectanguloJ &bloque : partida.sala.bloquesMovibles)
    {
        DrawRectangle(int(bloque.x + 4), int(bloque.y + 5), int(bloque.w), int(bloque.h), {7, 15, 22, 255});
        DrawRectangle(int(bloque.x), int(bloque.y), int(bloque.w), int(bloque.h), {63, 80, 90, 255});
        DrawRectangle(int(bloque.x), int(bloque.y), int(bloque.w), 5, {104, 130, 139, 255});
        DrawRectangle(int(bloque.x), int(bloque.y + bloque.h - 5), int(bloque.w), 5, {40, 57, 67, 255});
        DrawRectangleLines(int(bloque.x), int(bloque.y), int(bloque.w), int(bloque.h), menta);
        DrawText("<>" , int(bloque.x + 6), int(bloque.y + 13), 10, menta);
    }

    if (partida.llavesEnSala() < partida.sala.puertaSalida.llavesNecesarias)
    {
        DrawRectangle(44, 532, 555, 22, {13, 19, 30, 190});
        DrawText(TextFormat("OBJETIVO: %d LLAVES PARA SALIR | EMPUJA LOS BLOQUES OSCUROS",
                            partida.sala.puertaSalida.llavesNecesarias),
                 52, 537, 11, {210, 230, 235, 255});
    }
}

void VistaJuego::dibujarActores(const juego::Partida &partida) const
{
    BeginScissorMode(32, 72, 736, 492);
    for (const juego::Llave &llaveActual : partida.llaves())
    {
        if (llaveActual.recogida)
            continue;
        juego::Vector2J kc = juego::centro(llaveActual.limites());
        DrawCircleV({kc.x, kc.y}, 15.0f, Fade(dorado, 0.22f));
        DrawCircleLines(int(kc.x - 3), int(kc.y), 5.0f, dorado);
        DrawRectangle(int(kc.x + 2), int(kc.y - 2), 9, 4, dorado);
        DrawRectangle(int(kc.x + 7), int(kc.y + 2), 3, 4, dorado);
        DrawText("LLAVE", int(llaveActual.posicion.x - 6), int(llaveActual.posicion.y - 14), 10, dorado);
    }

    for (const juego::Enemigo &enemigoActual : partida.enemigos())
    {
        if (!enemigoActual.vivo)
            continue;
        juego::Vector2J c = juego::centro(enemigoActual.limites());
        DrawEllipse(int(c.x), int(c.y + 17), 27, 8, {7, 22, 24, 160});
        DrawLineEx({c.x, c.y}, {c.x + enemigoActual.orientacion.x * 23, c.y + enemigoActual.orientacion.y * 23}, 2,
                   {176, 215, 91, 150});
        Color tinte =
            enemigoActual.tipo == juego::Enemigo::Tipo::Rapido ? Color{170, 220, 255, 255} : Color{220, 255, 220, 255};
        RecursosGraficos::dibujarSprite(recursos_.baba(),
                                        {enemigoActual.posicion.x - 10, enemigoActual.posicion.y - 10, 50, 45},
                                        enemigoActual.destelloImpacto > 0 ? WHITE : tinte);
        DrawRectangle(int(enemigoActual.posicion.x), int(enemigoActual.posicion.y - 9), 30, 3, {48, 66, 53, 255});
        DrawRectangle(int(enemigoActual.posicion.x), int(enemigoActual.posicion.y - 9),
                      30 * enemigoActual.vida / enemigoActual.vidaMaxima, 3, {188, 228, 73, 255});
    }
    for (const juego::Proyectil &disparoActual : partida.proyectiles)
    {
        Color color = disparoActual.enemigo ? Color{221, 124, 255, 255} : dorado;
        DrawCircleV({disparoActual.posicion.x, disparoActual.posicion.y}, disparoActual.enemigo ? 6.0f : 5.0f,
                    Fade(color, 0.22f));
        DrawCircleV({disparoActual.posicion.x, disparoActual.posicion.y}, disparoActual.enemigo ? 3.0f : 2.5f, color);
    }
    const juego::Jugador &p = partida.jugador;
    juego::Vector2J c = juego::centro(p.limites());
    DrawEllipse(int(c.x), int(c.y + 17), 20, 7, {7, 22, 24, 180});
    RecursosGraficos::dibujarSprite(recursos_.explorador(), {p.posicion.x - 17, p.posicion.y - 24, 62, 64}, WHITE);
    DrawLineEx({c.x, c.y}, {c.x + p.punteria.x * 33, c.y + p.punteria.y * 33}, 3, dorado);
    EndScissorMode();
}

void VistaJuego::dibujarEstado(const juego::Partida &partida)
{
    if (partida.estado == juego::EstadoPartida::Pausado)
    {
        DrawRectangle(0, 0, juego::Ancho, juego::Alto, {8, 14, 22, 180});
        DrawRectangle(220, 210, 360, 170, {16, 25, 38, 245});
        DrawRectangleLines(220, 210, 360, 170, menta);
        DrawText("PARTIDA EN PAUSA", 282, 240, 22, WHITE);
        DrawText("Presiona P o ESC para reanudar", 268, 285, 15, {180, 205, 212, 255});
        DrawText(TextFormat("Puntaje actual: %d", partida.puntos), 315, 320, 15, dorado);
    }
    else if (partida.estado == juego::EstadoPartida::Derrota)
    {
        DrawRectangle(0, 0, juego::Ancho, juego::Alto, {25, 8, 12, 190});
        DrawRectangle(200, 195, 400, 195, {24, 14, 20, 248});
        DrawRectangleLines(200, 195, 400, 195, carmesi);
        DrawText("DERROTA", 336, 225, 28, carmesi);
        DrawText("La vida del explorador llego a cero", 256, 270, 15, WHITE);
        DrawText(TextFormat("Puntaje obtenido: %d", partida.puntos), 305, 302, 16, dorado);
        DrawText("Presiona R o ENTER para reiniciar nivel", 238, 342, 15, menta);
    }
    else if (partida.estado == juego::EstadoPartida::Victoria)
    {
        DrawRectangle(0, 0, juego::Ancho, juego::Alto, {8, 22, 20, 190});
        DrawRectangle(200, 195, 400, 195, {14, 28, 32, 248});
        DrawRectangleLines(200, 195, 400, 195, menta);
        DrawText("VICTORIA", 330, 225, 28, menta);
        DrawText("Has reunido las llaves y cruzado la salida", 232, 270, 15, WHITE);
        DrawText(TextFormat("Puntaje final: %d", partida.puntos), 315, 302, 16, dorado);
        DrawText("Presiona R o ENTER para jugar de nuevo", 235, 342, 15, {210, 230, 235, 255});
    }
}

void VistaJuego::dibujarIndicadores(const juego::Partida &partida, bool tieneFoco, float latenciaP95Ms,
                                    unsigned muestras)
{
    DrawText("CASO 01 / EXPLORACION", 32, 18, 17, {245, 247, 250, 255});
    DrawText(partida.indiceSala == 0 ? "SALA 01/02" : "SALA 02/02", 278, 20, 15, {138, 166, 175, 255});
    DrawText(TextFormat("LLAVES %d/%d", partida.llavesEnSala(), partida.sala.puertaSalida.llavesNecesarias), 392, 19, 16, dorado);
    DrawText(TextFormat("PUNTOS %d", partida.puntos), 515, 20, 15, {220, 205, 132, 255});
    DrawText(TextFormat("VIDA %d/%d", partida.jugador.vida, partida.jugador.vidaMaxima), 640, 19, 16,
             {245, 247, 250, 255});
    DrawRectangle(640, 47, 128, 5, {59, 76, 81, 255});
    DrawRectangle(640, 47, 128 * partida.jugador.vida / partida.jugador.vidaMaxima, 5, menta);

    int vivo = 0;
    for (const auto &e : partida.enemigos())
        if (e.vivo)
            ++vivo;
    DrawText(TextFormat("ENEMIGOS ACTIVOS: %d", vivo), 32, 43, 13, {155, 187, 179, 255});
    DrawText("WASD/FLECHAS MOVER | CLIC DISPARAR | P PAUSA | R REINICIAR | F8 TAMANO", 32, 575, 12,
             {161, 187, 193, 255});
    DrawText(muestras ? TextFormat("P95 %.0fMS", latenciaP95Ms) : "P95 --", 695, 575, 12, {161, 187, 193, 255});

    juego::Vector2J raton = partida.entrada.raton;
    DrawLine(int(raton.x) - 8, int(raton.y), int(raton.x) - 3, int(raton.y), dorado);
    DrawLine(int(raton.x) + 3, int(raton.y), int(raton.x) + 8, int(raton.y), dorado);
    DrawLine(int(raton.x), int(raton.y) - 8, int(raton.x), int(raton.y) - 3, dorado);
    DrawLine(int(raton.x), int(raton.y) + 3, int(raton.x), int(raton.y) + 8, dorado);

    dibujarEstado(partida);

    if (!tieneFoco)
    {
        DrawRectangle(190, 277, 420, 48, {13, 19, 30, 235});
        DrawText("HAZ CLIC PARA CONTINUAR", 222, 292, 19, WHITE);
    }
}

void VistaJuego::cargar()
{
    lienzo_ = LoadRenderTexture(juego::Ancho, juego::Alto);
    if (lienzo_.id)
        SetTextureFilter(lienzo_.texture, TEXTURE_FILTER_POINT);
    else
        TraceLog(LOG_WARNING, "No se pudo crear el lienzo de escalado");
    recursos_.cargar();
}
void VistaJuego::liberar()
{
    recursos_.liberar();
    if (lienzo_.id)
        UnloadRenderTexture(lienzo_);
    lienzo_ = {};
}

Rectangle VistaJuego::areaVisible() const
{
    const float escala =
        std::max(0.001f, std::min(float(GetScreenWidth()) / juego::Ancho, float(GetScreenHeight()) / juego::Alto));
    const float ancho = juego::Ancho * escala, alto = juego::Alto * escala;
    return {(GetScreenWidth() - ancho) / 2.0f, (GetScreenHeight() - alto) / 2.0f, ancho, alto};
}

bool VistaJuego::dentroDelJuego(Vector2 posicionPantalla) const
{
    const Rectangle area = areaVisible();
    return posicionPantalla.x >= area.x && posicionPantalla.x < area.x + area.width && posicionPantalla.y >= area.y &&
           posicionPantalla.y < area.y + area.height;
}

juego::Vector2J VistaJuego::pantallaAMundo(Vector2 posicionPantalla) const
{
    const Rectangle area = areaVisible();
    return {std::clamp((posicionPantalla.x - area.x) * juego::Ancho / area.width, 0.0f, float(juego::Ancho)),
            std::clamp((posicionPantalla.y - area.y) * juego::Alto / area.height, 0.0f, float(juego::Alto))};
}

void VistaJuego::dibujar(const juego::Partida &partida, bool tieneFoco, float latenciaP95Ms, unsigned muestras) const
{
    if (lienzo_.id)
        BeginTextureMode(lienzo_);
    dibujarSala(partida);
    dibujarActores(partida);
    dibujarIndicadores(partida, tieneFoco, latenciaP95Ms, muestras);
    if (recursos_.faltanSprites())
    {
        DrawRectangle(160, 72, 480, 26, {72, 34, 28, 230});
        DrawText("RECURSO GRAFICO NO DISPONIBLE: FIGURAS ALTERNATIVAS", 174, 79, 12, WHITE);
    }
    if (lienzo_.id)
    {
        EndTextureMode();
        ClearBackground(BLACK);
        DrawTexturePro(lienzo_.texture, {0, 0, float(juego::Ancho), -float(juego::Alto)}, areaVisible(), {0, 0}, 0.0f,
                       WHITE);
    }
}
