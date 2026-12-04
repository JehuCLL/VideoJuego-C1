#pragma once
#include "Entidades.hpp"
#include <vector>

namespace juego
{
/// Mapa lógico de obstáculos, zona transitable y puerta; no dibuja gráficos.
struct Sala
{
    RectanguloJ jugable{32, 72, 736, 492};
    std::vector<RectanguloJ> obstaculos;
    std::vector<RectanguloJ> bloquesMovibles;
    Puerta puertaSalida{{752, 272, 16, 56}, 2, false, false};

    /// Partida la llama al iniciar, cambiar de sala y validar enemigos.
    static Sala crear(int indice);
    /// Partida la llama para impedir movimiento y proyectiles a través de muros.
    bool puedeOcupar(RectanguloJ r, int bloqueIgnorado = -1) const;
    /// Devuelve el bloque oscuro que toca el rectángulo, o -1 si no hay ninguno.
    int indiceBloqueEn(RectanguloJ r) const;
    /// Los enemigos la llaman antes de disparar hacia el jugador.
    bool disparoDespejado(Vector2J desde, Vector2J hasta) const;
};

} // namespace juego
