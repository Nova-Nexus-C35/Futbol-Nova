# Fútbol Nova — investigación pública y plan FIFA-style 3D para Amistosos

**Fecha:** 2026-11-28  
**Rama:** `work/futbol-nova-completion-audit-2026-11-27`  
**Base:** `60688c7e70b14b33a77c1520371b94d3ce8d6f5c`  
**Objetivo:** llevar el amistoso offline 11v11 hacia una presentación y jugabilidad 3D de fútbol televisado, tomando FIFA/EA SPORTS FC como referencia de experiencia, sin copiar código o recursos propietarios.

## 1. Estado real del punto de partida

El runtime activo sigue siendo Android nativo: Java 17, C++17 y OpenGL ES 3.0. No se migra a Unity, Unreal, Godot ni a un motor web.

La revisión de `native_engine.cpp` confirma:
- 22 actores y dos equipos de 11; porteros, movimiento, pases, tiros, balón, goles, reinicios, marcador y reloj ya tienen una primera implementación.
- El estadio, el campo y los jugadores se dibujan con mallas procedurales.
- El jugador se compone actualmente de varias esferas escaladas; no existe todavía malla humana esquelética, skinning ni biblioteca de clips.
- El shader actual aplica color plano; todavía no hay materiales PBR, mapas de textura, sombras reales ni iluminación de estadio avanzada.
- La cámara anterior estaba pegada detrás del jugador controlado. No ofrecía el encuadre de retransmisión amplio que caracteriza a un partido de fútbol televisado.

Por tanto, la compilación previa no debe describirse como una experiencia equivalente a FIFA. Es una base de simulación 3D en evolución.

## 2. Primera mejora iniciada en esta rama

Se sustituyó la cámara cercana al hombro por una cámara lateral elevada de retransmisión:
- mira a una combinación del balón y el jugador controlado;
- se sitúa al costado del campo, elevada, con perspectiva 3D;
- interpola la posición y el punto de enfoque para evitar saltos bruscos;
- reinicia su estado al inicializar un nuevo amistoso.

La prueba estática de integración exige que el renderer use esta cámara suavizada. La cámara no reemplaza la prueba visual en un teléfono: el encuadre, el tamaño de los futbolistas y la tasa de fotogramas deben verificarse con la APK.

### Primera iteración de futbolistas articulados (2026-11-28)

Se reemplazó el dibujo de brazos y piernas como óvalos independientes por segmentos articulados entre puntos de hombro, codo, muñeca, cadera, rodilla y tobillo. Cada segmento se orienta en 3D entre sus articulaciones. El torso y los pantalones usan mallas low-poly propias con silueta diferenciada; cabeza, cuello, medias y botas completan el cuerpo. Las proporciones se ajustan con altura y atributos del jugador.

- Cada uno de los 22 futbolistas mantiene fase y mezcla de movimiento independientes.
- La velocidad se estima a partir del desplazamiento real entre fotogramas; esa velocidad controla la intensidad de la zancada.
- Las piernas alternan el paso y los brazos realizan contrabalanceo; el movimiento se detiene cuando el partido está pausado.
- Se conserva la celebración y la apariencia diferenciada de los porteros.
- La prueba estática comprueba la presencia de articulaciones y la conexión de animación con los 22 actores.

**Límite de esta iteración:** es un humanoide procedural low-poly con articulaciones y mallas de cuerpo propias; todavía no es un modelo humano de alta fidelidad con malla skinned, huesos importados, texturas ni clips mocap. El siguiente paso es añadir un pipeline glTF/GLB con un modelo humano original o con licencia verificada y animaciones de fútbol, manteniendo el fallback procedural para dispositivos de menor capacidad.

## 3. Repositorios públicos inspeccionados

| Repositorio | Código/áreas inspeccionadas | Licencia comprobada | Aprendizaje para Fútbol Nova | Decisión |
|---|---|---|---|---|
| [awest813/League-Soccer](https://github.com/awest813/League-Soccer) | `src/onthepitch/ballphysics.cpp`, `teamAIcontroller.cpp`, `referee.cpp`, `player/humanoid/humanoid.cpp`, cámara y README | Apache-2.0; también se leyó el archivo raíz LICENSE | Física del balón separada (gravedad, arrastre, fricción, rebote, viento), IA táctica de equipo, autoridad arbitral y humanoide animado por estados/transiciones | Referencia técnica principal. No se porta el motor completo ni sus dependencias de escritorio. Esta rama no copia su código. Si se reutiliza una parte en el futuro, conservar LICENSE, avisos de copyright, NOTICE y atribución Apache-2.0; revisar además las licencias individuales de datos y medios. |
| [google-research/football](https://github.com/google-research/football) | README, interfaz de juego, acciones humanas/agentes, escenarios y simulación | Repositorio público de investigación; revisar archivo de licencia y dependencias antes de reutilizar cualquier archivo | Escenarios reproducibles, acciones de jugador controlado y agentes, entrenamiento/evaluación de IA | Referencia para pruebas y experimentación de IA; no incorporar Python, TensorFlow ni entrenamiento remoto al runtime Android. |
| [modelence/open-soccer](https://github.com/modelence/open-soccer) | README, `src/client/game/engine.ts`, `render.ts`, `projection.ts`, `math.ts`, `constants.ts` | GitHub API devuelve `license: null`; sin permiso de reutilización confirmado | Cámara tipo retransmisión, seguimiento suave, pase/tiro cargados, cambio de jugador, jockey/contención y separación motor/render/UI | Solo ideas generales y análisis de comportamiento. No copiar código, datos, equipos ni recursos. Su Canvas pseudo-3D no sustituye el renderer 3D nativo. |
| [Donaure/FC (PhysicsFC)](https://github.com/Donaure/FC) | README, controlador humanoide, dribble/trap/kick, retargeting y dependencias | Metadatos `NOASSERTION`; no tratar como licencia permisiva | Control físico del cuerpo y transiciones entre habilidades: moverse, conducir, recibir y patear | No integrar: requiere Isaac Gym, CUDA, PyTorch, checkpoints externos y datos de movimiento con licencia propia. Sirve como referencia académica, no como dependencia móvil. |
| [berabera54152-cell/3D-Soccer-Game-Engine](https://github.com/berabera54152-cell/3D-Soccer-Game-Engine) | README, estructura Unity/JavaScript y módulos de física/control/IA descritos | README indica MIT; verificar archivo LICENSE exacto antes de copiar cualquier parte | Separación de física de balón, control de jugador y máquina de estados de IA | Referencia secundaria. Su tecnología y prototipo no justifican sustituir Java/C++/OpenGL ES. No se copia código en esta rama. |
| [kendrekaran/striker-3d](https://github.com/kendrekaran/striker-3d) | README y pipeline descrito para personaje GLB, rig y AnimationMixer | README atribuye el personaje a Quaternius y enlaza su licencia CC0; cada asset conserva su licencia propia | Pipeline de personaje GLB riggeado, animaciones por esqueleto y fallback procedural; el alcance 7v7 reduce el coste de IA | Referencia para diseñar el futuro pipeline de modelos. No copiar su código Three.js ni asumir que el juego completo o todos sus assets son CC0. |
| [gameplay3d/gameplay](https://github.com/gameplay3d/gameplay) | README y árbol de clases C++ (Camera, Animation, AI, geometría) | La API de GitHub no devolvió una licencia identificable en esta revisión | Cámara, animación y componentes 3D reutilizables como conceptos | No importar el framework; licencia por confirmar y superficie de integración demasiado grande. |

### Repositorios descartados o limitados

- [cheapsnack/basicfootball](https://github.com/cheapsnack/basicfootball): React Three Fiber/Rapier, además declara “All rights reserved”; solo lectura conceptual, sin copiar.
- [aliyavuzz/Godotball](https://github.com/aliyavuzz/Godotball): port Godot de GameplayFootball; no encaja con el runtime nativo elegido y no se reutiliza código sin licencia confirmada.
- [blurz17/blurz-native-football-](https://github.com/blurz17/blurz-native-football-): apareció en un resultado de búsqueda como proyecto Android/OpenGL ES, pero la API de GitHub devolvió 404 al verificar el repositorio. Se excluye hasta que pueda comprobarse su existencia, archivos y licencia.
- [Colhodm/FIFA](https://github.com/Colhodm/FIFA): referencia de simulación desacoplada y snapshots deterministas; revisar licencia y dependencias antes de reutilizar código.
- [A3zooz/football](https://github.com/A3zooz/football): ejemplo antiguo de OpenGL/penaltis, orientado a escritorio y con dependencias antiguas; no es base del juego Android.

## 4. Arquitectura objetivo del amistoso 3D

La simulación debe seguir independiente de la representación para poder probarla en host y reproducir errores:

1. **Match Simulation (C++17):** estado determinista, paso fijo, reloj, marcador, posesión, eventos y snapshots.
2. **Ball Physics:** gravedad, arrastre, fricción de césped, rebote, efecto/rotación, contactos continuos y respuesta de postes/travesaño.
3. **Player Controller:** aceleración, frenado, giro, equilibrio, velocidad, resistencia, pie dominante y control del balón.
4. **Animation System:** estados locomotores y de fútbol; blending y retargeting por esqueleto.
5. **Team AI:** forma colectiva, anchura/profundidad, cobertura, presión, repliegue, desmarques, apoyo y selección de receptor.
6. **Rules & Referee:** faltas, ventaja, tarjetas, fuera de juego, saques, penaltis, sustituciones y fases.
7. **Renderer OpenGL ES 3.0:** modelos glTF/GLB, skinning GPU con fallback CPU, materiales, texturas, iluminación, sombras escalables, redes y público.
8. **Broadcast Camera:** cámara principal televisiva, seguimiento suave del balón, encuadre de jugada, zoom contextual y cortes a balón parado/repetición.
9. **Android Input/HUD:** joystick, sprint, pase corto/largo/filtrado, tiro cargado, centro, regate, presión, entrada y cambio de jugador.

El runtime sigue offline-first y el paquete base conserva el amistoso local. La complejidad visual debe escalar según GPU, memoria y tamaño de pantalla; el teléfono no debe necesitar descargar gigabytes para iniciar un partido.

## 5. Orden de implementación

### Fase A — Cámara y legibilidad del partido
- [x] Cámara lateral elevada con seguimiento suavizado en esta rama.
- [ ] Ajustar zoom/encuadre en proporciones de pantalla reales y ambos tiempos.
- [x] Orientación individual de 22 futbolistas hacia su desplazamiento; porteros miran al balón y los ángulos cambian al invertir campos.
- [ ] Añadir presets de cámara: retransmisión, amplia y cercana.
- [ ] Validar FPS y legibilidad de jugadores en Android ARM64.

### Fase B — Jugadores humanos y animaciones
- [x] Primera estructura procedural articulada con hombro/codo/muñeca y cadera/rodilla/tobillo; fase de movimiento por futbolista.
- [x] Mallas low-poly propias para torso y pantalón, en lugar de una única silueta esférica.
- [ ] Definir esqueleto humano estándar y contrato de retargeting para modelos importados.
- [ ] Añadir cargador glTF 2.0/GLB y materiales de equipación.
- [x] Leer paletas de camiseta, ribete, pantalón, medias y portero desde el catálogo canónico de los clubes de exhibición (la camiseta local RDA conserva estado provisional).
- [ ] Skinning GPU con fallback CPU según capacidades GLES.
- [ ] Clips originales: idle, caminar, trotar, sprint, frenar, girar, primer toque, conducción, pase, tiro, cabeceo, entrada, caída, levantarse, portero y celebración.
- [ ] Sustituir progresivamente los actores de esferas por modelos humanos, manteniendo fallback procedural para errores/capacidad baja.

### Fase C — Sensación de juego
- [ ] Simulación con paso fijo y semilla reproducible.
- [ ] Física de balón con parámetros calibrables y pruebas de conservación/estabilidad.
- [ ] Control contextual: conducción, protección, primer toque, pase/tiro cargados, cambios de dirección y tackles.
- [ ] IA táctica con roles y decisiones separadas del renderer.
- [ ] Pruebas headless de partidos completos y escenarios de gol, rebote, atajada, fuera y reinicios.

### Fase D — Estadio y presentación
- [ ] Materiales/texturas de césped y líneas, iluminación diurna/nocturna y sombras escalables.
- [ ] Gradas con público de bajo coste, vallas, túnel, banquillos, redes y elementos originales de los estadios NOVA.
- [ ] HUD de retransmisión, nombres/dorsales, eventos, energía y estadísticas.
- [ ] Repeticiones y cámaras de balón parado.

### Fase E — Validación
- [x] CI C++ host + pruebas JVM + validación de datos + APK ARM64 para el estado actual de esta rama; mantener CI obligatorio después de cada cambio.
- [ ] Instalación física en Android ARM64.
- [ ] Completar un amistoso de dos tiempos con ambos equipos controlables/IA, pausa, gol, reinicios y revancha.
- [ ] Medir FPS, memoria, temperatura y consumo; documentar teléfono y versión Android.

## 6. Reglas de reutilización y derechos

- La visibilidad pública de GitHub no equivale a una licencia.
- No copiar código de repositorios con `license: null`, `NOASSERTION` o licencia no confirmada.
- La licencia de código no cubre automáticamente animaciones, texturas, uniformes, escudos, rostros, audio, fuentes de datos ni dependencias.
- No usar recursos, marcas, jugadores, comentarios, UI exacta ni código propietario de FIFA/EA SPORTS FC.
- Mantener la identidad visual y los recursos originales NOVA.
- Toda reutilización Apache-2.0 o MIT debe registrar la ruta, el copyright, licencia y avisos exigidos en el repositorio.

## 7. Criterio de éxito del primer modo

Amistosos no se declara terminado por mostrar 22 figuras o compilar la APK. Debe permitir seleccionar dos plantillas válidas, entrar a un estadio 3D reconocible, controlar futbolistas con respuesta inmediata, jugar contra una IA funcional, marcar goles, ejecutar reglas y reinicios, completar ambos tiempos y volver a jugar sin conexión en un Android real.

**Estado de esta entrega:** cámara de retransmisión y primera iteración de futbolistas procedurales articulados implementadas en código con pruebas estáticas. Aún no hay modelos humanos skinned de alta fidelidad, animaciones importadas, gráficos equivalentes a FIFA ni validación física/visual en teléfono.

## 8. Segunda mejora implementada — orientación individual y equipaciones de club

La iteración posterior de esta rama mejora la lectura del movimiento y la identidad de cada equipo:

- Cada uno de los 22 actores conserva su propio ángulo de orientación. Los futbolistas de campo giran hacia el vector real de desplazamiento, en lugar de mirar siempre hacia el mismo extremo del estadio.
- Los porteros orientan el cuerpo hacia la posición del balón.
- Al comenzar el segundo tiempo, todos los jugadores giran 180 grados junto con el cambio de campo.
- El renderer ya no fuerza un único color rojo/azul por equipo: recibe los colores de camiseta, ribetes, pantalón, medias y portero desde la ficha canónica del club.
- La equipación de Nova C35 usa su propuesta azul marino/cian y su color de portero amarillo.
- FC Río de Argenti usa el azul río/plata y su color de portero ámbar. Su camiseta local todavía toma el color azul del estadio como fallback porque el registro conserva una imagen de referencia externa pendiente de cotejo visual. Esta paleta se mantiene marcada como provisional; no se afirma que sea la equipación final aprobada.
- Se añadieron pruebas C++ independientes para orientación, movimiento cardinal y giro de medio tiempo; el workflow Android las ejecuta con `-Wall -Wextra -Werror`. La prueba estática también comprueba la conexión de kits por Java/JNI al renderer.

### Repositorios públicos adicionales evaluados

| Repositorio | Licencia comprobada | Aporte evaluado | Decisión |
|---|---|---|---|
| [the3deer/android-3D-model-viewer](https://github.com/the3deer/android-3D-model-viewer) y [the3deer/android-3D-engine](https://github.com/the3deer/android-3D-engine) | MIT en el visor y motor; el visor declara JglTF MIT | Android API 26+, OpenGL ES 2/3, loaders modulares, glTF, skinning, animación, iluminación y estructuras PBR | Referencia de arquitectura y compatibilidad móvil. No se importa el motor entero: Fútbol Nova conserva su runtime propio Java/C++/OpenGL ES y evita duplicar escena, UI y render. |
| [jkuhlmann/cgltf](https://github.com/jkuhlmann/cgltf) | MIT | Parser/writer glTF 2.0 de un solo archivo, C99; cabecera v1.15 revisada | Candidato preferido para el primer cargador GLB nativo ligero, pendiente de integrar y probar en NDK. |
| [guillaumeblanc/ozz-animation](https://github.com/guillaumeblanc/ozz-animation) | MIT (LICENSE.md revisado) | Runtime C++ de reproducción, muestreo y mezcla de animaciones esqueléticas, con conversores offline desde glTF y otros formatos | Candidato para una fase posterior si el tamaño, el tiempo de compilación y el consumo Android son aceptables; no se añade aún como dependencia. |
| [KhronosGroup/glTF-Sample-Assets](https://github.com/KhronosGroup/glTF-Sample-Assets) | Licencia definida por cada modelo; varias muestras declaran CC BY 4.0 | Modelos de prueba para validar importación, materiales y animación | Usar solo activos concretos tras comprobar el README y la licencia individual. No asumir una licencia única para todo el repositorio. |

**Siguiente bloque de trabajo visual:** integrar el parser glTF/GLB elegido, establecer el esqueleto humano NOVA y el contrato de skinning, añadir un modelo de prueba con licencia verificable y clips originales de idle/carrera/pase/tiro. Mantener el humanoide procedural como fallback mientras el pipeline no haya superado pruebas de carga, animación, memoria y FPS en Android.


## 9. Estabilidad de simulación — paso fijo

El runtime ya no integra física con un delta variable por fotograma. Se incorporó `FixedStepClock.h` para acumular tiempo y ejecutar el partido a 60 Hz, con un máximo de cuatro pasos de recuperación por fotograma. Se limita el delta de entrada a 250 ms y se descartan pasos enteros atrasados cuando el teléfono sufre una pausa larga, conservando solo el resto fraccional. Al pausar el partido se limpia el acumulador para que no se produzca un salto de simulación al reanudar.

La prueba host `tools/test_fixed_step_clock.cpp` cubre 60/30 FPS, acumulación fraccional, reset, delta negativo/no finito y límite de recuperación. El workflow ejecuta el test con warnings como errores. Esto mejora estabilidad temporal, pero todavía faltan semilla reproducible, pruebas headless de escenarios y calibración de parámetros físicos.


## 10. Reducción de llamadas de dibujo — GLES 3.0 instancing

Los componentes esféricos de los 22 jugadores (cabeza, articulaciones, brazos, piernas, manos, botas, guantes, escudo y ribete de camiseta) y el balón se acumulan como instancias con matriz y color propios. Al final del fotograma se envían en una sola llamada `glDrawArraysInstanced` sobre la malla compartida de esfera. Torso y pantalón conservan sus mallas específicas.

Esto reduce aproximadamente de cientos de envíos individuales de primitivas a una llamada instanciada para esos componentes, más las dos mallas de cuerpo por jugador y los elementos del campo/estadio. Es una optimización estructural; todavía no sustituye una medición real de FPS/GPU en Android. Se mantiene GLES 3.0, ya exigido por el renderer.

### Evidencia de compilación de esta iteración

- Commit de código probado: `037e4325fef7954fdb10f243721185fc8c76bf31`.
- CI: [run 46195466368](https://github.com/Nova-Nexus-C35/Futbol-Nova/actions/runs/46195466368), todos los jobs y pasos en PASS.
- APK ARM64: 3,956,168 bytes; SHA-256 `2e0ff6d2ba662e941d7dc756601cb4591019ab36affecb1170983ecee3b60907`.
- ZIP de artefacto: 3,536,657 bytes; SHA-256 `8af0ea4b663e488372f5e7d69fd175737b71805286c8c118013a0ed06e3a8db6`.
- El APK contiene `lib/arm64-v8a/libfutbolnova.so` (531,952 bytes).
- Sigue pendiente instalación, inspección visual y medición en teléfono real; el éxito de CI no equivale a validar jugabilidad.


## 11. Parser glTF 2.0/GLB integrado y compilado

Se incorporó `cgltf 1.15` desde `jkuhlmann/cgltf` bajo licencia MIT, conservando su aviso en `native-android/app/src/main/cpp/third_party/cgltf/LICENSE`. CMake compila la implementación dentro de `libfutbolnova.so`. `GltfAssetPipeline.h` expone inspección de datos glTF en memoria, validación y recuento de nodos, mallas, skins, animaciones y materiales. La prueba host acepta una escena glTF 2.0 mínima y rechaza contenido malformado o vacío.

**Límite importante:** ya existe el parser integrado y compilado, pero todavía no se ha creado/seleccionado un GLB humano de fútbol con licencia confirmada ni está implementado el upload de vértices, skinning GPU, retargeting, materiales PBR o reproducción de clips. Los jugadores del partido siguen usando el humanoide procedural y el renderer instanciado.

### Evidencia de esta compilación

- Commit de código: `ca06fe9d0b1b535968779a43948da7d364611703`.
- CI: [run 46196030048](https://github.com/Nova-Nexus-C35/Futbol-Nova/actions/runs/46196030048), todos los pasos en PASS, incluyendo test host de cgltf, CMake/NDK, JUnit, APK y verificación ARM64.
- Artefacto GitHub: ID `15283621965`, ZIP 3,567,897 bytes, SHA-256 `cffab2c430863c1c7d1e83d96adc2ce579129c327345c4140b3b9a101921ffdf`, vence 2026-12-12.
- APK: 4,081,632 bytes; SHA-256 `823d98a23ab455ddcd37802b7d8641622f5e2cb1c5dcb9a6639b3e2d907d8163`.
- Biblioteca ARM64: `lib/arm64-v8a/libfutbolnova.so`, 657,416 bytes.


## Acciones deportivas y animación procedural — 29-11-2026

Se amplió el sistema articulado procedural existente con un contrato de poses C++ puro y testeable (`PlayerAnimationPolicy.h`). Ahora se calculan poses diferenciadas para:
- locomoción idle/carrera con balanceo contralateral;
- pase y tiro con extensión de la pierna de golpeo, elevación de rodilla y compensación del tronco/brazos;
- regate con toques alternos;
- entrada deslizante/entrada de tackle con extensión y desplazamiento del cuerpo;
- estirada del portero con brazos abiertos y caída lateral;
- celebración con elevación de brazos y salto.

El runtime registra la acción y su temporizador por jugador. Los eventos de pase/tiro de IA, pase/tiro del usuario, regate y estirada del portero activan la pose correspondiente; el temporizador vuelve automáticamente a locomoción. La pose de entrada/tackle queda definida y probada en la política, pero todavía no se activa desde una resolución real de entradas porque esa mecánica no está integrada. El cálculo no depende de Android ni de OpenGL y queda cubierto por una prueba C++ host ejecutada antes de compilar la APK.

**Límite:** sigue siendo animación procedural de articulaciones dibujadas por el renderer; no equivale a un modelo skinned importado ni a captura de movimiento. El siguiente bloque visual continúa siendo conectar el cargador GLB, skinning, clips de fútbol y un modelo con licencia confirmada. El fallback procedural se conserva.


## Pipeline glTF/GLB de futbolista esquelético — 29-11-2026

Se amplió `GltfAssetPipeline.h`: ya no es solo un inspector de metadatos. El cargador extrae mallas trianguladas, posiciones, normales/UV opcionales, índices, cuatro influencias JOINTS_0/WEIGHTS_0 por vértice, jerarquía de articulaciones, matrices inverse-bind y clips de animación dirigidos a translation/rotation/scale. Los pesos se validan y normalizan; los índices de hueso y de vértice se comprueban antes de aceptar el recurso.

El evaluador calcula transformaciones jerárquicas y matrices finales de skin, con soporte STEP, LINEAR (interpolación normalizada de cuaterniones) y CUBICSPLINE (Hermite). Se incluye una ruta de skinning CPU para dispositivos o pruebas que no utilicen todavía el shader GPU.

**Pruebas:** el fixture glTF de CI contiene un triángulo esquelético, un hueso, pesos, inverse-bind y una animación embebida. La prueba verifica extracción, interpolación, matrices jerárquicas y deformación CPU; también comprueba interpolación CUBICSPLINE. La CI de esta revisión debe completar antes de declarar el pipeline validado.

**Límites actuales, explícitos:** el loader trabaja con un mesh node skinned y una skin por archivo; acepta buffers GLB embebidos y data URIs, no resuelve todavía archivos externos .bin/texturas; requiere primitivas trianguladas con POSITION/JOINTS_0/WEIGHTS_0; morph targets, Draco/meshopt y extensiones no están implementados. La extracción/evaluación ya existe, pero todavía falta conectar el asset al renderer GLES, añadir shader GPU skinning/materiales y suministrar un modelo humano con licencia de cada recurso verificada. El jugador procedural actual sigue siendo el fallback activo.


## Renderer de personajes GLB — conexión OpenGL ES 3.0 (29-11-2026)

La importación ahora está conectada al partido, no solo al parser:

- El renderer crea un programa GLES 3.0 de skinning con atributos POSITION, JOINTS_0 y WEIGHTS_0 y un Uniform Buffer Object con hasta 128 matrices de hueso.
- Las mallas e índices del GLB se cargan a VAO/VBO/EBO en el hilo/contexto OpenGL.
- Para cada futbolista, se elige un clip por nombre y estado (idle, walk/run/sprint, pass, shot, dribble, tackle, dive/save, celebration); si no existe coincidencia se usa el primer clip.
- Se evalúan las matrices por jugador y se actualiza el UBO antes de dibujar cada primitive.
- Java busca el recurso opcional `app/src/main/assets/players/nova_humanoid.glb` y lo entrega por JNI. El tamaño se limita a 40 MiB.
- Si no existe, falla la validación, o el shader no está disponible, el jugador procedural continúa como fallback.

Se añadió `native-android/app/src/main/assets/players/README.md` con el contrato de importación y las condiciones de licencia.

**Importante:** todavía no se ha añadido un modelo humano GLB a los assets, por lo que la APK actual seguirá mostrando los jugadores procedurales hasta incorporar un modelo con licencia comprobada. El shader dibuja el kit con color sólido; texturas PBR, normales iluminadas, materiales y varios skins siguen pendientes. No se afirma que ya se vea un futbolista humano importado hasta probar un asset real en Android.


### Comparación adicional de renderizadores y licencias — 29-11-2026

| Proyecto público | Licencia verificada | Aporte útil | Decisión |
|---|---|---|---|
| [mikikg/AndroidJgltfViewer](https://github.com/mikikg/AndroidJgltfViewer) | MIT (`LICENSE` revisado) | Visor Android Java con OpenGL ES 3.0, glTF 2.0, animación, morphing, texturas y PBR; integración con GLSurfaceView | Alternativa válida, pero es un visor completo basado en jgltf y su propio renderer. Se mantiene cgltf MIT + renderer propio para evitar duplicar contexto, UI y pipeline de Fútbol Nova. Puede servir de referencia para contrastar cobertura glTF/PBR. |
| [McNopper/OpenGL](https://github.com/McNopper/OpenGL) | MIT (`LICENSE` revisado) | Ejemplo de animación de nodos TRS y skinning esquelético glTF; incluye interpolación STEP/LINEAR/CUBICSPLINE | Referencia matemática para el evaluador. Los ejemplos de skinning destacados apuntan a OpenGL 4.6 y no se copian al runtime GLES 3.0. |
| [Snehasis-Das/Skeletal_Animation_Engine](https://github.com/Snehasis-Das/Skeletal_Animation_Engine) | No se verificó archivo LICENSE independiente | Ejemplo didáctico C++ de skeleton, inverse-bind y GPU skinning | No reutilizar código hasta confirmar una licencia explícita. Solo comparar conceptos. |

La especificación glTF 2.0 define canales de animación para transformaciones de nodos y morph weights, y recomienda que clips como Walk y Run sean acciones autocontenidas. La selección de clips del runtime se basa en esa separación; los detalles de mezcla entre clips aún deben desarrollarse. <https://registry.khronos.org/glTF/specs/2.0/glTF-2.0.html>


## Seguimiento de CI de la importación GLB — 29-11-2026

- Run `46296258966` (#350) detectó que el inspector anterior `inspectGltfMemory` se había perdido durante la ampliación del header. Se restauró la función.
- Run `46296461033` (#364): todas las pruebas C++ host, incluida la fixture esquelética GLTF, pasaron. La prueba estática de integración falló únicamente porque el README del asset describía el fallback procedural sin incluir literalmente la palabra `fallback`; se aclaró el texto.
- Run `46296627625` (#372) corresponde a la revisión que incluye la corrección del contrato de fallback, los shaders GLES y las comprobaciones estáticas adicionales. Estado consultado: pendiente; aún no se declara APK validada.


## Ajuste de capacidad y empaquetado de assets — 29-11-2026

- Se amplió el límite de la skin a 128 huesos. El UBO de matrices ocupa 8 KiB (128 × 64 bytes), dentro del mínimo de 16 KiB de uniform block size de GLES 3.0.
- Se añadió una fixture binaria GLB con cabecera y chunk JSON, además de la fixture glTF con data URI.
- La primera compilación Android llegó a mergeDebugAssets y detectó un nombre duplicado: `players/README.md` ya existía desde `data/players/README.md`. Se renombró el documento de modelo a `players/NOVA_HUMANOID_MODEL_GUIDE.md`, conservando su contenido, y se actualizó la prueba estática.
- Run #372 pasó C++ host, validación de datos, integración estática y JUnit; falló al combinar assets por ese nombre duplicado.
- Run #378 pasó todas las pruebas C++ host, incluida la fixture GLB binaria; al momento de esta nota continuaba con la instalación del SDK. El run todavía corresponde al commit anterior al renombrado y no valida el APK corregido.


## Optimización de skinning por frame — 29-11-2026

Se añadió un scratch reutilizable para las poses esqueléticas, matrices mundiales y estados de visita. Los 22 futbolistas ya no crean cada uno los mismos vectores temporales en cada frame; el renderer reutiliza el almacenamiento de matrices y el bloque uniforme de huesos. También se preservan nodos de articulación que estén definidos mediante matriz local en vez de TRS, siempre que no reciban canales animados incompatibles.


## Candidato de personaje y clips CC0 — KinemIQ (29-11-2026)

Se verificó el repositorio público [Kinemiq/free-game-animations](https://github.com/Kinemiq/free-game-animations): su `LICENSE` contiene CC0 1.0 Universal; el README declara un maniquí humanoide y 35 clips GLB/FBX en un rig común de 66 huesos. La lista incluye idle, walk, run, sprint, jump, fall, get-up y kick/punch-like actions; no incluye un conjunto completo de fútbol (pase, conducción, tackle, cabezazo y portero).

**Decisión:** candidato apto como maniquí/rig base temporal y para locomoción, no como modelo final de futbolista. El renderer ya admite 128 huesos. No se ha importado el ZIP de Release ni se ha copiado ningún binario; antes de integrarlo se debe adquirir el GLB, comprobar el contenido real, validar los nombres de clips y registrar SHA-256/licencia dentro de assets. El pack no debe confundirse con las 460 animaciones adicionales, algunas de las cuales son CC-BY y requieren atribución.


## Candidato de futbolista específico — Vinish.dev (29-11-2026)

Se localizó un modelo humano de fútbol que encaja mejor que el maniquí genérico: [Footballer de Vinish.dev](https://vinish.dev/free-3d-models/athletes). La ficha publica 13,880 triángulos, 705 KB, altura 1.80 m, rig de 17 huesos y clips Idle/Walk/Run; está en GLB y CC BY 4.0. La atribución exigida por la ficha es: `"Footballer" by vinish.dev (https://vinish.dev/free-3d-models/), CC BY 4.0`.

**Decisión:** primera opción para validar la ruta GLB con un futbolista real y sustituir el jugador procedural, siempre que el archivo descargado pase inspección de atributos, skin, materiales y clips. Aún no se ha añadido al repositorio: la página expone el visor y el botón de descarga, pero el binario no quedó disponible en el flujo de herramientas de esta sesión. No se ha inventado una URL directa ni se ha incorporado una imagen de vista previa como sustituto del modelo. La ruta opcional de assets queda lista para recibirlo.


## CI verde del renderer GLES y skinning reutilizable — 29-11-2026

Run #399 (`46297054985`) terminó **success** en todas las etapas: pruebas host C++, validación estática, Java unit tests, build APK Android debug ARM64, verificación de la biblioteca nativa y subida del artefacto. Esta revisión incluye el UBO de 128 huesos, renderer GLB opcional y scratch reutilizable por frame.

Después se añadió la conservación del campo `asset.copyright` y `asset.generator` de glTF para no perder la atribución del modelo. Run #406 (`46297278655`) está validando esa última mejora; las pruebas C++ host ya pasaron y el build Android está en curso.


## Artefacto Android validado — 29-11-2026

Run #406 (`46297278655`) terminó **success** en todas las etapas, incluida compilación, verificación de `libfutbolnova.so` ARM64 y subida del artefacto.

- Artefacto ZIP: `futbol-nova-native-android-arm64` (ID `15324637448`).
- APK extraída y verificada: `app-debug.apk`, 4,332,681 bytes.
- SHA-256: `516350fdfb34b77d9c62355df48f8dad750d6dbf7909b6aaf58eefe2c1cb51a3`.
- Contenido: `lib/arm64-v8a/libfutbolnova.so` presente; prueba ZIP/APK sin errores.

Esta APK contiene el renderer GLES de GLB opcional, pero no un modelo humano importado: como aún no se incorporó `players/nova_humanoid.glb`, la ejecución continúa con el jugador procedural. Tampoco se ha probado visualmente en un teléfono físico.


## Continuidad 30-11-2026
Se inicia implementación y pruebas de fuera de juego con tiro libre indirecto como siguiente regla determinista. La descarga de APK ARM64 del run #412 pasó todas las etapas; queda pendiente probarla en dispositivo.


## Fuera de juego y tiro libre indirecto — 30-11-2026

- Se incorporó `isOffsideAtPass`: evalúa al receptor en la mitad rival, por delante del balón y por delante del segundo último adversario en el instante del pase.
- Se aplica a pases elegidos por la IA y al pase del usuario. La detección respeta la orientación de ataque de cada mitad.
- La infracción concede un tiro libre indirecto al rival y el HUD identifica el reinicio.
- Se registra el ejecutor del tiro libre indirecto y no se permite validar un gol directo: si entra directamente en portería rival se concede saque de meta; si entra en propia portería se concede córner al rival.
- Se añadieron pruebas C++ host para fuera de juego en ambas orientaciones, posiciones legales, balón más adelantado, fuera de la mitad rival y consecuencias de gol directo.
- Pendiente: ejecutar CI completa de esta revisión y probar los reinicios en un dispositivo Android. No equivale a una implementación completa de todas las leyes (VAR, árbitro visual, faltas, tarjetas, penaltis y sustituciones siguen pendientes).


## Modelo humano CC0 integrado y fuera de juego refinado — 30-11-2026

### Personaje humano real
- Se incorporó `native-android/app/src/main/assets/players/nova_humanoid.glb`, extraído de `kendrekaran/striker-3d/assets/player.glb` en commit `57847f87ff3d924712a1bb37df9dae391aedc315`.
- El README de origen identifica el recurso como Quaternius "Animated Men"; `assets/LICENSE-quaternius.txt` declara CC0 1.0. No se copió el código del juego de origen.
- El GLB verificado es glTF 2.0, con una malla, una skin, 31 articulaciones, 9 materiales y 11 clips, incluidos Idle, Walk y Run.
- El parser extrae nombres y colores base de materiales. El renderer aplica los colores de camiseta, panel secundario, pantalón y medias de cada club, conservando los colores base de piel, cabello, ojos y calzado. Las texturas PBR todavía no se dibujan.
- El test host se amplió para cargar el archivo GLB real mediante el parser de producción y verificar skin, geometría, materiales y clips.
- Se documentó el origen/licencia en `players/THIRD_PARTY_ASSET_CREDITS.md`.

### Fuera de juego
- Se evalúa la posición del receptor en el instante del pase, con la orientación de ataque y el segundo último adversario.
- La infracción se señala cuando el receptor marcado interviene tocando el balón; si otro jugador interviene primero, se cancela la marca. Esto evita sancionar automáticamente a un jugador adelantado que no participa.
- El tiro libre indirecto mantiene la regla de segundo toque: un gol directo se convierte en saque de meta; un gol en propia puerta se convierte en córner.
- Clips deportivos ausentes (pase/tiro/entrada) usan ahora Idle/Walk/Run como fallback en vez de reproducir por error el primer clip del modelo.

**Pendiente de verificación:** CI Android de esta revisión, instalación y prueba visual en un teléfono ARM64. También faltan texturas PBR, animaciones específicas de fútbol, faltas/tarjetas/penaltis, árbitro visual, sustituciones y validación de un amistoso completo en dispositivo.


## CI final de esta iteración y APK con modelo humano — 30-11-2026

- Run #470: `46329130609`, commit `436a88ce38bb5772857c6007fae3c052430a5148` — **success**.
- Pasaron todos los pasos: pruebas C++ de reinicios/fuera de juego/estadísticas/animación/reloj, prueba del parser glTF con el modelo humano real, validación de datos, integración estática, JUnit, build Android debug, verificación de APK y biblioteca ARM64, y publicación del artefacto.
- Artefacto: `futbol-nova-native-android-arm64`, ID `15337226965`, 3,816,386 bytes, expira 2026-12-14.
- APK extraída y verificada: 4,543,360 bytes; SHA-256 `92db8a948e9560987949d0ab9871fd1a10166f2a9ea4cbb517aa638042275b44`.
- La APK contiene `assets/players/nova_humanoid.glb` (498,212 bytes) y `lib/arm64-v8a/libfutbolnova.so` (941,936 bytes).
- La resolución de JUnit quedó estabilizada con un espejo Maven Central alojado por Google, manteniendo Maven Central como respaldo.

**No significa que el juego esté terminado:** falta la prueba física de instalación y un amistoso completo en Android. También siguen pendientes texturas PBR, animaciones futbolísticas específicas, tackles/faltas/tarjetas/penaltis completos, árbitro visual, sustituciones, porteros avanzados y pulido de rendimiento/controles.
