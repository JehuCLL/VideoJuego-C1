#include "RecursosGraficos.hpp"
#include <string>

Texture2D RecursosGraficos::cargarSprite(const char *ruta)
{
    Image imagen = LoadImage(ruta);
    if (!IsImageValid(imagen))
        return {};
    ImageAlphaCrop(&imagen, 0.10f);
    Texture2D textura = LoadTextureFromImage(imagen);
    UnloadImage(imagen);
    if (textura.id)
        SetTextureFilter(textura, TEXTURE_FILTER_POINT);
    return textura;
}

void RecursosGraficos::dibujarSprite(Texture2D textura, Rectangle destino, Color tinte)
{
    if (textura.id)
    {
        DrawTexturePro(textura, {0, 0, float(textura.width), float(textura.height)}, destino, {0, 0}, 0, tinte);
    }
    else
    {
        DrawRectangleRec(destino, tinte);
    }
}

void RecursosGraficos::cargar()
{
    const std::string raiz = std::string(GetApplicationDirectory()) + "/assets/";
    explorador_ = cargarSprite((raiz + "explorador.png").c_str());
    baba_ = cargarSprite((raiz + "slime.png").c_str());
    faltanSprites_ = !explorador_.id || !baba_.id;
    if (faltanSprites_)
        TraceLog(LOG_WARNING, "Sprite ausente o invalido: se usa figura alternativa");
}
void RecursosGraficos::liberar()
{
    if (explorador_.id)
        UnloadTexture(explorador_);
    if (baba_.id)
        UnloadTexture(baba_);
    explorador_ = {};
    baba_ = {};
    faltanSprites_ = false;
}
