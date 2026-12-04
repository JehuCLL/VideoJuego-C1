#include "Partida.hpp"

namespace juego
{
Partida::Partida()
{
    reiniciar();
}

std::vector<Enemigo> &Partida::enemigos()
{
    return enemigosPorSala[indiceSala];
}

const std::vector<Enemigo> &Partida::enemigos() const
{
    return enemigosPorSala[indiceSala];
}

std::vector<Llave> &Partida::llaves()
{
    return llavesPorSala[indiceSala];
}

const std::vector<Llave> &Partida::llaves() const
{
    return llavesPorSala[indiceSala];
}

int Partida::llavesEnSala() const
{
    return static_cast<int>(std::count_if(llaves().begin(), llaves().end(),
                                          [](const Llave &llave) { return llave.recogida; }));
}

void Partida::reiniciar()
{
    jugador = Jugador{};
    indiceSala = 0;
    sala = Sala::crear(0);
    for (int i = 0; i < 2; ++i)
        bloquesPorSala[i] = Sala::crear(i).bloquesMovibles;
    entrada = Entrada{};
    estado = EstadoPartida::Jugando;
    puntos = 0;
    generarEnemigos();
    generarLlaves();
    actualizarPuerta();
    proyectiles.clear();
    eventos.clear();
}

void Partida::alternarPausa()
{
    if (estado == EstadoPartida::Jugando)
        estado = EstadoPartida::Pausado;
    else if (estado == EstadoPartida::Pausado)
        estado = EstadoPartida::Jugando;
}

void Partida::entrarSala(int indice)
{
    if (indice < 0 || indice >= static_cast<int>(enemigosPorSala.size()))
        return;
    bloquesPorSala[indiceSala] = sala.bloquesMovibles;
    indiceSala = indice;
    sala = Sala::crear(indice);
    sala.bloquesMovibles = bloquesPorSala[indice];
    jugador.posicion = indice == 0 ? Vector2J{Ancho - 84.0f, 286.0f} : Vector2J{48.0f, 286.0f};
    actualizarPuerta();
    proyectiles.clear();
}

void Partida::dispararJugador()
{
    Vector2J origen = centro(jugador.limites());
    proyectiles.push_back({{origen.x + jugador.punteria.x * 20, origen.y + jugador.punteria.y * 20},
                           {jugador.punteria.x * 440, jugador.punteria.y * 440},
                           2.0f,
                           false,
                           true,
                           1});
    eventos.push_back(EventoSonido::Disparo);
}

void Partida::actualizar(float deltaTiempo)
{
    if (entrada.pausaPulsada)
    {
        alternarPausa();
        entrada.pausaPulsada = false;
    }
    if ((estado == EstadoPartida::Derrota || estado == EstadoPartida::Victoria) && entrada.reinicioPulsado)
    {
        reiniciar();
        return;
    }
    entrada.reinicioPulsado = false;

    if (estado != EstadoPartida::Jugando)
    {
        entrada.disparoPulsado = false;
        return;
    }

    deltaTiempo = std::clamp(deltaTiempo, 0.0f, 0.05f);
    jugador.punteria = direccion(centro(jugador.limites()), entrada.raton);
    moverJugador(deltaTiempo);
    revisarLlaves();
    actualizarPuerta();
    revisarTransicion();

    if (entrada.disparoPulsado)
        dispararJugador();
    entrada.disparoPulsado = false;

    actualizarEnemigos(deltaTiempo);
    actualizarProyectiles(deltaTiempo);

    if (jugador.vida <= 0 && estado == EstadoPartida::Jugando)
    {
        estado = EstadoPartida::Derrota;
        entrada.limpiarTeclas();
        eventos.push_back(EventoSonido::Derrota);
    }
}

Enemigo Partida::crearEnemigo(Vector2J posicion, Enemigo::Tipo tipo)
{
    Enemigo e;
    e.posicion = posicion;
    e.tipo = tipo;
    if (tipo == Enemigo::Tipo::Rapido)
    {
        e.vida = e.vidaMaxima = 2;
        e.puntosOtorgados = 150;
        e.velocidad = 105;
        e.intervaloAtaque = 1.0f;
        e.velocidadProyectil = 265;
    }
    return e;
}

void Partida::generarEnemigos()
{
    const std::vector<std::pair<Vector2J, Enemigo::Tipo>> distribuciones[2] = {
        {{Vector2J{290, 185}, Enemigo::Tipo::Baba},
         {Vector2J{470, 385}, Enemigo::Tipo::Rapido},
         {Vector2J{650, 170}, Enemigo::Tipo::Baba}},
        {{Vector2J{270, 380}, Enemigo::Tipo::Rapido},
         {Vector2J{660, 365}, Enemigo::Tipo::Baba},
         {Vector2J{465, 195}, Enemigo::Tipo::Rapido}}};
    for (int indice = 0; indice < 2; ++indice)
    {
        enemigosPorSala[indice].clear();
        Sala salaAparicion = Sala::crear(indice);
        for (const auto &[posicion, tipo] : distribuciones[indice])
        {
            Enemigo e = crearEnemigo(posicion, tipo);
            bool valido =
                salaAparicion.puedeOcupar(e.limites()) && !(indice == 0 && seSuperponen(e.limites(), jugador.limites()));
            for (const Enemigo &otro : enemigosPorSala[indice])
                if (seSuperponen(e.limites(), otro.limites()))
                    valido = false;
            if (valido)
                enemigosPorSala[indice].push_back(e);
        }
    }
}

void Partida::generarLlaves()
{
    llavesPorSala[0] = {{Vector2J{310, 480}, false}, {Vector2J{690, 135}, false}};
    llavesPorSala[1] = {{Vector2J{285, 140}, false}, {Vector2J{680, 490}, false}};
}

void Partida::actualizarPuerta()
{
    bool estabaAbierta = sala.puertaSalida.abierta;
    sala.puertaSalida.abierta = (llavesEnSala() >= sala.puertaSalida.llavesNecesarias);
    if (!estabaAbierta && sala.puertaSalida.abierta)
        eventos.push_back(EventoSonido::AbrirPuerta);
}

void Partida::revisarLlaves()
{
    for (Llave &k : llaves())
    {
        if (!k.recogida && seSuperponen(jugador.limites(), k.limites()))
        {
            k.recogida = true;
            eventos.push_back(EventoSonido::RecogerLlave);
        }
    }
}

void Partida::revisarTransicion()
{
    if (sala.puertaSalida.abierta && seSuperponen(jugador.limites(), sala.puertaSalida.limites))
    {
        if (sala.puertaSalida.esSalidaFinal)
        {
            estado = EstadoPartida::Victoria;
            entrada.limpiarTeclas();
            eventos.push_back(EventoSonido::Victoria);
        }
        else if (indiceSala == 0)
        {
            entrarSala(1);
        }
    }
}

void Partida::moverJugador(float deltaTiempo)
{
    float dx = float(entrada.derecha) - float(entrada.izquierda), dy = float(entrada.abajo) - float(entrada.arriba);
    if (dx != 0 && dy != 0)
        dy = 0;
    float restante = VelocidadJugador * deltaTiempo;
    while (restante > 0)
    {
        float paso = std::min(restante, 2.0f);
        restante -= paso;
        if (dx != 0)
        {
            RectanguloJ candidato = jugador.limites();
            candidato.x += dx * paso;
            if (!intentarPaso(dx * paso, 0) && indiceSala == 1 && dx < 0 && candidato.x < sala.jugable.x && jugador.posicion.y >= 270 &&
                     jugador.posicion.y <= 330)
            {
                entrarSala(0);
            }
        }
        if (dy != 0)
        {
            intentarPaso(0, dy * paso);
        }
    }
}

bool Partida::intentarPaso(float dx, float dy)
{
    RectanguloJ candidato = jugador.limites();
    candidato.x += dx;
    candidato.y += dy;
    int indiceBloque = sala.indiceBloqueEn(candidato);
    if (indiceBloque >= 0)
    {
        RectanguloJ destino = sala.bloquesMovibles[indiceBloque];
        destino.x += dx;
        destino.y += dy;
        if (!sala.puedeOcupar(destino, indiceBloque) ||
            seSuperponen(destino, sala.puertaSalida.limites))
            return false;
        for (const Llave &llave : llaves())
            if (!llave.recogida && seSuperponen(destino, llave.limites()))
                return false;
        for (const Enemigo &enemigo : enemigos())
            if (enemigo.vivo && seSuperponen(destino, enemigo.limites()))
                return false;
        sala.bloquesMovibles[indiceBloque] = destino;
    }
    if (!sala.puedeOcupar(candidato))
        return false;
    jugador.posicion.x = candidato.x;
    jugador.posicion.y = candidato.y;
    return true;
}

void Partida::actualizarEnemigos(float deltaTiempo)
{
    for (Enemigo &enemigoActual : enemigos())
    {
        if (!enemigoActual.vivo)
            continue;
        enemigoActual.destelloImpacto = std::max(0.0f, enemigoActual.destelloImpacto - deltaTiempo);
        Vector2J objetivo = centro(jugador.limites()), desde = centro(enemigoActual.limites());
        enemigoActual.orientacion = direccion(desde, objetivo);
        float separacion = distancia(desde, objetivo);
        if (separacion > 72 && separacion < 360)
        {
            float paso = enemigoActual.velocidad * deltaTiempo;
            RectanguloJ candidato = enemigoActual.limites();
            candidato.x += enemigoActual.orientacion.x * paso;
            if (sala.puedeOcupar(candidato) && !seSuperponen(candidato, jugador.limites()))
                enemigoActual.posicion.x = candidato.x;
            candidato = enemigoActual.limites();
            candidato.y += enemigoActual.orientacion.y * paso;
            if (sala.puedeOcupar(candidato) && !seSuperponen(candidato, jugador.limites()))
                enemigoActual.posicion.y = candidato.y;
        }
        enemigoActual.temporizadorDisparo -= deltaTiempo;
        desde = centro(enemigoActual.limites());
        if (enemigoActual.temporizadorDisparo <= 0 && separacion < 410 && sala.disparoDespejado(desde, objetivo))
        {
            enemigoActual.orientacion = direccion(desde, objetivo);
            proyectiles.push_back(
                {{desde.x + enemigoActual.orientacion.x * 22, desde.y + enemigoActual.orientacion.y * 22},
                 {enemigoActual.orientacion.x * enemigoActual.velocidadProyectil,
                  enemigoActual.orientacion.y * enemigoActual.velocidadProyectil},
                 2.5f,
                 true,
                 true,
                 10});
            enemigoActual.temporizadorDisparo = enemigoActual.intervaloAtaque;
        }
    }
}

void Partida::actualizarProyectiles(float deltaTiempo)
{
    for (Proyectil &disparoActual : proyectiles)
    {
        disparoActual.duracion -= deltaTiempo;
        if (disparoActual.duracion <= 0)
        {
            disparoActual.activo = false;
            continue;
        }
        float recorrido = distancia(
            {0, 0}, {disparoActual.velocidadVector.x * deltaTiempo, disparoActual.velocidadVector.y * deltaTiempo});
        int pasos = std::max(1, int(std::ceil(recorrido / 3.0f)));
        for (int i = 0; i < pasos && disparoActual.activo; ++i)
        {
            disparoActual.posicion.x += disparoActual.velocidadVector.x * deltaTiempo / pasos;
            disparoActual.posicion.y += disparoActual.velocidadVector.y * deltaTiempo / pasos;
            RectanguloJ b = disparoActual.limites();
            if (!sala.puedeOcupar(b))
            {
                disparoActual.activo = false;
                break;
            }
            if (disparoActual.enemigo)
            {
                if (seSuperponen(b, jugador.limites()))
                {
                    jugador.fijarVida(jugador.vida - disparoActual.dano);
                    disparoActual.activo = false;
                    eventos.push_back(EventoSonido::Impacto);
                    break;
                }
            }
            else
            {
                for (Enemigo &enemigoActual : enemigos())
                {
                    if (enemigoActual.vivo && seSuperponen(b, enemigoActual.limites()))
                    {
                        enemigoActual.vida -= disparoActual.dano;
                        enemigoActual.destelloImpacto = 0.14f;
                        disparoActual.activo = false;
                        eventos.push_back(EventoSonido::Impacto);
                        if (enemigoActual.vida <= 0)
                        {
                            enemigoActual.vivo = false;
                            puntos += enemigoActual.puntosOtorgados;
                        }
                        break;
                    }
                }
            }
        }
    }
    proyectiles.erase(
        std::remove_if(proyectiles.begin(), proyectiles.end(), [](const Proyectil &p) { return !p.activo; }),
        proyectiles.end());
}
} // namespace juego
