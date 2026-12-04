#pragma once
#include "raylib.h"
/// Gestiona la vida útil de las texturas; VistaJuego usa esta clase.
class RecursosGraficos
{
  public:
    /// VistaJuego::cargar() la llama una vez al iniciar.
    void cargar();
    /// VistaJuego::liberar() la llama al cerrar.
    void liberar();
    bool faltanSprites() const
    {
        return faltanSprites_;
    }
    Texture2D explorador() const
    {
        return explorador_;
    }
    Texture2D baba() const
    {
        return baba_;
    }
    /// VistaJuego::dibujarActores() la llama; usa una figura si no hay textura.
    static void dibujarSprite(Texture2D textura, Rectangle destino, Color tinte);

  private:
    /// cargar() la llama para convertir cada PNG en una textura de raylib.
    static Texture2D cargarSprite(const char *ruta);
    Texture2D explorador_{};
    Texture2D baba_{};
    bool faltanSprites_ = false;
};
