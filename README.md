# ToneLens 0.4.0

Detector de tonalidad global mayor y menor para Ableton Live en macOS. El VST3 analiza la señal recibida desde RESET. El puente de Live permite enviar la nota y el modo a Waves Tune Real-Time.

## Compilación

Con las herramientas de desarrollo de Xcode, ejecuta `bash BuildMac.sh` desde la raíz. El resultado universal para Apple Silicon e Intel queda en `local/ToneLens.vst3`. La firma local no incluye notarización. GitHub Actions empaqueta el VST3 junto con el puente.

## Uso

Cierra Live y copia el VST3 en la carpeta de plugins VST3 que usas. Copia `release/ToneLensBridge` en `Remote Scripts` dentro de la biblioteca de usuario de Live. Selecciona ToneLensBridge como superficie de control con entrada y salida en None.

Inserta ToneLens en una mezcla con contenido armónico. Pulsa RESET al cambiar de canción. ESTIMATE indica una lectura provisional. El objetivo es ofrecer una lectura en 15 segundos si la señal lo permite. HOLD pausa el análisis. AUTO puede tardar más y debe activarse en una sola instancia. Usa Configure para exponer Root y Scale en Waves. Prueba primero en una copia del proyecto porque el puente puede modificar varias instancias.

## Pruebas

Ejecuta `bash test.sh` con un compilador C++17. Las pruebas usan señales sintéticas y simulan parámetros del host. La integración con Live y Waves requiere una prueba en Mac.

## Motor 0.4.0

El detector combina perfiles de clases de altura, correlación de Krumhansl-Schmuckler, registro grave y cadencias. Estima la desviación de afinación y descarta ventanas de ruido de banda ancha. CONF LOW, MED y HIGH resumen el margen entre las dos primeras candidatas y la estabilidad. Son indicaciones heurísticas, sin calibración estadística. La actualización mantiene la ruta de audio directa y requiere más cálculo que 0.3.6.

Stress.cpp comprueba 48 señales de 15 segundos a 48 kHz con desviaciones de ±31 cents y ráfagas de ruido. El resultado sintético no predice la precisión en mezclas reales.
