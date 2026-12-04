#pragma once
#include <algorithm>
#include <cmath>
#include <utility>

namespace juego
{
constexpr int Ancho = 800, Alto = 600;
constexpr float TamanoJugador = 28.0f, TamanoEnemigo = 30.0f;
constexpr float VelocidadJugador = 230.0f;

enum class EstadoPartida
{
    Jugando,
    Pausado,
    Derrota,
    Victoria
};
enum class EventoSonido
{
    Ninguno,
    Disparo,
    Impacto,
    RecogerLlave,
    AbrirPuerta,
    Victoria,
    Derrota
};

struct Vector2J
{
    float x = 0, y = 0;
};
struct RectanguloJ
{
    float x, y, w, h;
};
inline Vector2J centro(RectanguloJ r)
{
    return {r.x + r.w / 2, r.y + r.h / 2};
}
inline float distancia(Vector2J a, Vector2J b)
{
    float x = a.x - b.x, y = a.y - b.y;
    return std::sqrt(x * x + y * y);
}
inline Vector2J direccion(Vector2J desde, Vector2J hasta)
{
    float d = distancia(desde, hasta);
    return d > 0.001f ? Vector2J{(hasta.x - desde.x) / d, (hasta.y - desde.y) / d} : Vector2J{1, 0};
}
inline bool seSuperponen(RectanguloJ a, RectanguloJ b)
{
    return a.x < b.x + b.w && a.x + a.w > b.x && a.y < b.y + b.h && a.y + a.h > b.y;
}

// Comprueba si un segmento cruza un rectángulo para impedir disparos a través de muros.
inline bool segmentoInterseca(RectanguloJ r, Vector2J a, Vector2J b)
{
    float tmin = 0, tmax = 1;
    auto eje = [&](float inicio, float desplazamientoEje, float minimo, float maximo) {
        if (std::abs(desplazamientoEje) < 0.0001f)
            return inicio >= minimo && inicio <= maximo;
        float t1 = (minimo - inicio) / desplazamientoEje, t2 = (maximo - inicio) / desplazamientoEje;
        if (t1 > t2)
            std::swap(t1, t2);
        tmin = std::max(tmin, t1);
        tmax = std::min(tmax, t2);
        return tmin <= tmax;
    };
    return eje(a.x, b.x - a.x, r.x, r.x + r.w) && eje(a.y, b.y - a.y, r.y, r.y + r.h);
}

} // namespace juego
