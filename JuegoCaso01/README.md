# Caso 1 — Exploración y combate 2D

Juego de escritorio en C++20 con raylib 6.2.0. La solución de Visual Studio contiene un solo proyecto.

## Abrir y ejecutar

Abre `JuegoCaso01.slnx` en Visual Studio con la carga de trabajo **Desarrollo para el escritorio con C++**. En el Explorador de soluciones verás los filtros `Modelo`, `Vista`, `Controlador`, `Sonido`, `Inicio` y `Assets`, que agrupan los archivos según su función. Las carpetas físicas están bajo `src` y `assets`. Selecciona `JuegoCaso01` como proyecto de inicio, usa `Debug | x64` y presiona **F5** o **Ctrl+F5**. Si Visual Studio solicita restaurar NuGet, acepta la restauración del paquete `raylib` 6.2.0. El archivo `packages.config` registra la dependencia y la compilación copia los sprites al directorio del ejecutable.

También se puede compilar con MSBuild: `MSBuild JuegoCaso01.slnx /p:Configuration=Debug /p:Platform=x64`.

**Controles:** WASD o flechas para mover y empujar los bloques oscuros al caminar contra ellos, mouse para apuntar, clic izquierdo para disparar, P o Esc para pausar y reanudar, R para reiniciar, F8 para alternar 800×600, 1280×720 y 1920×1080, y R o Enter tras victoria o derrota para empezar de nuevo. Cierra la ventana con su botón X. El paso verde conecta las dos salas. Al cambiar de sala se conservan la vida, los bloques desplazados y los enemigos ya derrotados.

## Alcance actual

La base del Sprint 1 incluye movimiento, colisiones con paredes y cajas, apuntado, vida y dos salas. El combate incluye **RF-05, RF-06, RF-07, RF-09, RF-10, RF-11, RF-12 y RF-17**: disparos, impactos, daño al jugador y a enemigos, aparición válida de enemigos y puntuación. Hay dos variantes de slime con distintos valores de vida, velocidad, frecuencia de disparo y puntos. El puntaje y los enemigos derrotados se conservan al cambiar de sala; R los restablece.

Las dos salas forman laberintos con muros grises, pasillos alternos y tramos horizontales. Cada sala tiene tres piezas de pared un poco más oscuras, marcadas con `<>`, que se pueden empujar. Hay dos llaves por sala; el contador vuelve a `0/2` al entrar en la segunda y cada puerta se abre con las dos llaves de su propia sala. Los bloques no pueden atravesar paredes, otros bloques, enemigos, llaves ni puertas.

La vista muestra un P95 de latencia entre lectura de entrada y final del fotograma dibujado. Es una medición interna para RNF-02; la aceptación de tiempo desde la acción física hasta el primer cambio visible debe comprobarse en el equipo de prueba.

La presentación utiliza dos sprites pixel art derivados de las referencias proporcionadas para el explorador y el slime. Las texturas tienen fondo transparente y filtro de punto (`TEXTURE_FILTER_POINT`) para mantener bordes nítidos.

## Estructura MVC

```text
JuegoCaso01/
├─ src/
│  ├─ Modelo/Geometria.hpp             Vectores y colisiones
│  ├─ Modelo/Entidades.hpp             Jugador, enemigos, proyectiles, llaves y puerta
│  ├─ Modelo/Sala.hpp/.cpp             Diseño y reglas de cada sala
│  ├─ Modelo/Partida.hpp/.cpp          Estado y reglas de la partida
│  ├─ Vista/RecursosGraficos.hpp/.cpp  Sprites y recursos gráficos
│  ├─ Vista/VistaJuego.hpp/.cpp        Escenario, personajes y HUD
│  ├─ Sonido/AudioJuego.hpp/.cpp       Efectos de sonido
│  ├─ Controlador/ControladorJuego.hpp/.cpp  Entrada y ciclo principal
│  ├─ Controlador/MedidorSesion.hpp/.cpp    FPS y memoria de una sesión
│  └─ main.cpp                         Punto de entrada
├─ assets/                             Sprites PNG
├─ JuegoCaso01.slnx                    Solución de Visual Studio
└─ README.md
```

`ControladorJuego` recibe la entrada y actualiza `juego::Partida`. `VistaJuego` recibe la partida como `const` y solo la dibuja. `AudioJuego` reproduce los eventos generados por el modelo. El modelo no incluye raylib, de modo que sus reglas siguen independientes de la ventana. El MD técnico de `VU2` describe qué llama a cada función.

## Instalación y solución de problemas

Instala Visual Studio con **Desarrollo para el escritorio con C++** y abre `JuegoCaso01.slnx`. Restaura el paquete NuGet `raylib` 6.2.0 si Visual Studio lo solicita; después compila `Release | x64` o `Debug | x64`. Inicia `JuegoCaso01` con Ctrl+F5. El ejecutable necesita `raylib.dll` y la carpeta `assets` en el directorio de salida; la compilación del proyecto copia los sprites. El objetivo es reunir las dos llaves de la primera sala, pasar a la segunda, reunir otras dos y cruzar la salida final.

Si falta un sprite o el PNG es inválido, el juego muestra un aviso y dibuja una figura alternativa. Si no hay dispositivo de audio disponible, sigue funcionando en silencio. Los efectos de disparo, impacto, llave, puerta, victoria y derrota se generan en memoria y no requieren archivos de audio externos. Los problemas de carga se registran con `TraceLog`. Para comprobar RNF-06 se necesita una sesión real de 60 minutos.

## Sprint 04: resolución y mediciones

La vista dibuja en un lienzo interno de 800×600 y lo escala sin deformarlo. En ventanas 16:9 quedan bandas laterales: F8 alterna 800×600, 1280×720 y 1920×1080. El mouse se convierte al espacio interno del juego; hacer clic en las bandas no genera un disparo.

Al cerrar normalmente la ventana se crea `sprint04_medicion.txt` junto al ejecutable, por ejemplo en `x64/Release/`. Incluye duración, FPS promedio de los primeros cinco minutos, pausas mayores de 100 ms, fotograma más largo, memoria inicial, pico, muestra a los 30 minutos, memoria final y muestras por minuto. La medición de memoria usa el *working set* del proceso en Windows. Para aceptar RNF-01 se requiere una sesión real de al menos cinco minutos con enemigos y proyectiles; para RNF-05, una de treinta minutos con cambios de sala y revisión de la tendencia. Una compilación o una sesión corta no validan esos umbrales.

## Pruebas

La carpeta de pruebas automatizadas se retiró del proyecto a solicitud del usuario. La documentación técnica y de validación se conserva por separado en la carpeta académica `VU2`. La guía vigente del código es `GUIA_CODIGO_Y_LLAMADAS_JUEGOCASO01.md`; explica cada clase, función y recorrido de llamadas. Los demás MD describen etapas anteriores y pueden conservar nombres históricos.
