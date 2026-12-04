# Caso 1 — Exploración y combate 2D

Juego de escritorio en C++20 con raylib 6.2.0. La solución de Visual Studio contiene un solo proyecto; el código de pruebas está en `Tests/`.

## Abrir y ejecutar

Abre `JuegoCaso01.slnx` en Visual Studio con la carga de trabajo **Desarrollo para el escritorio con C++**. En el Explorador de soluciones verás los filtros `Model`, `View`, `Controller`, `Inicio` y `Assets`, que agrupan los archivos según su función. Las carpetas físicas están bajo `src`, `Tests` y `assets`. Selecciona `JuegoCaso01` como proyecto de inicio, usa `Debug | x64` y presiona **F5** o **Ctrl+F5**. Si Visual Studio solicita restaurar NuGet, acepta la restauración del paquete `raylib` 6.2.0. El archivo `packages.config` registra la dependencia y la compilación copia los sprites al directorio del ejecutable.

También se puede compilar con MSBuild: `MSBuild JuegoCaso01.slnx /p:Configuration=Debug /p:Platform=x64`.

**Controles:** WASD o flechas para mover, mouse para apuntar, clic izquierdo para disparar, R para reiniciar y Esc para cerrar. El paso verde conecta las dos salas. Al cambiar de sala se conservan la vida y los enemigos ya derrotados.

## Alcance actual

La base del Sprint 1 incluye movimiento, colisiones con paredes y cajas, apuntado, vida y dos salas. El combate incluye **RF-05, RF-06, RF-07, RF-09, RF-10, RF-11, RF-12 y RF-17**: disparos, impactos, daño al jugador y a enemigos, aparición válida de enemigos y puntuación. Hay dos variantes de slime con distintos valores de vida, velocidad, frecuencia de disparo y puntos. El puntaje y los enemigos derrotados se conservan al cambiar de sala; R los restablece.

La vista muestra un P95 de latencia entre lectura de entrada y final del fotograma dibujado. Es una medición interna para RNF-02; la aceptación de tiempo desde la acción física hasta el primer cambio visible debe comprobarse en el equipo de prueba.

La presentación utiliza dos sprites pixel art derivados de las referencias proporcionadas para el explorador y el slime. Las texturas tienen fondo transparente y filtro de punto (`TEXTURE_FILTER_POINT`) para mantener bordes nítidos.

## Estructura MVC

```text
JuegoCaso01/
├─ src/
│  ├─ Model/GameModel.hpp             Estado, entidades y reglas del juego
│  ├─ View/GameView.hpp/.cpp           Dibujo, HUD y sprites con raylib
│  ├─ Controller/GameController.hpp/.cpp  Entrada y ciclo del juego
│  └─ main.cpp                         Punto de entrada
├─ Tests/GameLogicTests.cpp            Pruebas de reglas sin ventana
├─ assets/                             Sprites PNG
├─ JuegoCaso01.slnx                    Solución de Visual Studio
└─ README.md
```

`GameController` recibe la entrada y actualiza `game::Game`. `GameView` recibe el modelo como `const` y solo lo dibuja. El modelo no incluye raylib, por lo que sus colisiones y reglas pueden probarse sin interfaz. Los filtros del Explorador de soluciones muestran esta división; `Inicio` agrupa `src/main.cpp`.

## Pruebas

Para ejecutar las pruebas, abre una Developer Command Prompt de Visual Studio en esta carpeta y usa `cl /std:c++20 /EHsc /W4 /Fo:x64\Debug\GameLogicTests.obj /Fe:x64\Debug\GameLogicTests.exe Tests\GameLogicTests.cpp && x64\Debug\GameLogicTests.exe`. Las pruebas del modelo cubren movimiento, colisiones, disparos, daño, aparición de enemigos, puntuación y variantes sin abrir la ventana (RNF-15). La documentación técnica y de validación del proyecto se conserva por separado en la carpeta académica `VU2`.

## Sprint 04: rendimiento, escalado y memoria

Pulsa **F8** para alternar entre 800×600, 1280×720 y 1920×1080. El juego conserva un lienzo lógico de 800×600, centra la imagen con bandas cuando hace falta y transforma la posición del mouse al mismo espacio lógico. Así se mantienen las proporciones del escenario, el HUD y las colisiones.

Al cerrar el juego se genera `sprint04_medicion.txt` junto al ejecutable. Incluye duración, promedio de FPS de los primeros cinco minutos, pausas mayores de 100 ms, fotograma más largo, pico de memoria del proceso y memoria al llegar a 30 minutos. Para evaluar RNF-01 juega al menos cinco minutos; para RNF-05, 30 minutos con varios cambios de sala. Una sesión más corta deja incompleta la aceptación de esos requisitos. La medición de memoria usa el *working set* de Windows.
