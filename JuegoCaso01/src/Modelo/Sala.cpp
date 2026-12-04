#include "Sala.hpp"

namespace juego
{
Sala Sala::crear(int indice)
{
    Sala r;
    if (indice == 0)
    {
        // Tabiques alternos con pasos amplios; las cuatro regiones permanecen conectadas.
        r.obstaculos = {{210, 72, 28, 150}, {210, 360, 28, 204},
                        {390, 72, 28, 265}, {390, 435, 28, 129},
                        {570, 72, 28, 150}, {570, 360, 28, 204},
                        {32, 410, 130, 24}, {285, 135, 105, 24},
                        {418, 480, 110, 24}, {635, 400, 105, 24}};
        // Las piezas móviles continúan el mismo tabique vertical.
        r.bloquesMovibles = {{210, 222, 28, 36}, {390, 337, 28, 36}, {570, 222, 28, 36}};
    }
    else
    {
        r.obstaculos = {{185, 72, 28, 225}, {185, 395, 28, 169},
                        {365, 72, 28, 145}, {365, 350, 28, 214},
                        {545, 72, 28, 225}, {545, 395, 28, 169},
                        {75, 420, 85, 22}, {260, 470, 105, 22},
                        {420, 145, 100, 22}, {625, 420, 105, 22}};
        r.bloquesMovibles = {{185, 297, 28, 36}, {365, 217, 28, 36}, {545, 297, 28, 36}};
        r.puertaSalida = {{752, 272, 16, 56}, 2, true, false};
    }
    return r;
}

bool Sala::puedeOcupar(RectanguloJ r, int bloqueIgnorado) const
{
    if (r.x < jugable.x || r.y < jugable.y || r.x + r.w > jugable.x + jugable.w || r.y + r.h > jugable.y + jugable.h)
        return false;
    for (const RectanguloJ &o : obstaculos)
        if (seSuperponen(r, o))
            return false;
    for (int i = 0; i < static_cast<int>(bloquesMovibles.size()); ++i)
        if (i != bloqueIgnorado && seSuperponen(r, bloquesMovibles[i]))
            return false;
    return true;
}

int Sala::indiceBloqueEn(RectanguloJ r) const
{
    for (int i = 0; i < static_cast<int>(bloquesMovibles.size()); ++i)
        if (seSuperponen(r, bloquesMovibles[i]))
            return i;
    return -1;
}

bool Sala::disparoDespejado(Vector2J desde, Vector2J hasta) const
{
    for (const RectanguloJ &o : obstaculos)
        if (segmentoInterseca(o, desde, hasta))
            return false;
    for (const RectanguloJ &b : bloquesMovibles)
        if (segmentoInterseca(b, desde, hasta))
            return false;
    return true;
}
} // namespace juego
