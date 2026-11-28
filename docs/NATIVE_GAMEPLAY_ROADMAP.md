# Hoja de ruta técnica — Fútbol Nova nativo

Este documento convierte la auditoría de 2026-11-27 en tareas verificables. El runtime oficial es Java 17 + C++17 + OpenGL ES 3.0. Unity y Godot no se utilizarán como motores de ejecución.

## Convenciones de estado

- `implemented`: existe código conectado y una prueba lo verifica.
- `prototype`: existe una primera implementación, aún incompleta.
- `planned`: no existe implementación funcional.
- `blocked`: depende de una decisión, recurso o sistema anterior.

No cambiar el estado a `implemented` por crear una pantalla, un JSON o una descripción.

## P0 — Base estable

- [x] Integrar perfiles personalizados por ID estable y `club_id`, conservando las preferencias confirmadas. Anier (`NOVA-PLAYER-0035`) pertenece a Albor Madrid (`FN-ESP-REAL-MADRID`) y Máximo (`NOVA-PLAYER-0036`) a Litoral Barcelona (`FN-ESP-BARCELONA`); ambos tienen preferencia nacional CUB y afiliación histórica de exhibición Nova C35. `validate_native_data.py` verifica ID, club activo, nombre canónico, club original y preferencia; `CanonicalDataRepository` aplica perfiles por ID. No asignarlos por nombre/nacionalidad/preferencia solamente.
- [x] Configurar el amistoso predeterminado como Nova C35 (`FN-NOVA-C35`) vs FC Río de Argenti (`FN-NOVA-RDA`): ambos rosters de exhibición contienen 22 jugadores y están habilitados en el runtime nativo. La pareja Albor Madrid vs Litoral Barcelona queda pendiente como trabajo separado hasta completar sus plantillas españolas de 22 jugadores; no sustituirla silenciosamente ni alterar los clubes activos de Anier y Máximo.
- [x] Definir el contrato de atributos entre JSON, Java y C++ y comprobar las seis estadísticas de portero. `data/native_runtime_manifest.json` declara las claves y el orden JNI; Java resuelve por `attribute_keys` y C++ aplica los seis valores al comportamiento del portero.
- [x] Mantener los catálogos de habilidades/técnicas claramente identificados como no integrados en la UI; el botón `REGATE BÁSICO` ejecuta solo un empuje genérico de balón y no activa IDs del catálogo. La integración de habilidades individuales sigue pendiente.



- [ ] Validación estricta de todos los catálogos canónicos.
- [x] Selector Android filtra el equipo ya elegido en el lado contrario y aplica el ID estable del candidato seleccionado; verificación estática en `tools/test_native_match_integration.py`.
- [x] Pruebas JVM JUnit de selección de dos equipos distintos en TeamSelectionPolicyTest.
- [x] Verificación estática de atributos y perfiles personalizados por ID estable mediante `tools/validate_native_data.py` y `tools/test_native_match_integration.py`.
- [ ] Prueba instrumentada que compruebe los valores de perfil en el runtime nativo durante un partido.
- [ ] Pruebas de reloj, pausa, descanso y segundo tiempo.
- [ ] Pruebas de gol, reinicio y cambio de lado.
- [ ] Pruebas de colisión con jugadores, porteros, postes y larguero.
- [x] Pausa del simulador y del refresco del marcador al salir de primer plano; reanudación solo durante los tiempos activos, nunca durante descanso/final ni cuando el usuario pausó manualmente. `MatchLifecyclePolicy` y JUnit cubren los cuatro estados.
- [x] Pruebas JVM JUnit para primer tiempo, descanso, segundo tiempo, final y pausa manual.
- [ ] Prueba instrumentada Android de pausa/resume y recuperación de contexto OpenGL.
- [x] Compilación CI ARM64 y registro del artefacto; run #46135038332 pasó y publicó `futbol-nova-native-android-arm64` (3,521,833 bytes).

## P1 — Reglas del fútbol

- [x] Reinicios básicos por salida: saque de banda, córner y saque de meta; se determina el equipo beneficiado según el último toque, se detiene el reloj durante la preparación y el marcador identifica el reinicio.
- [ ] Completar saque inicial formal, tiros libres, barrera, penaltis y reinicios con control manual.
- [ ] Fuera de juego con posición, participación e interferencia.
- [ ] Faltas y ventaja.
- [ ] Tarjetas amarilla/roja y expulsiones.
- [ ] Árbitro con posicionamiento y señales.
- [ ] Sustituciones y banquillo.
- [ ] Estadísticas de partido y por futbolista.

## P1 — Simulación e IA

- [ ] Formaciones configurables.
- [ ] Roles y responsabilidades por posición.
- [ ] Fases: posesión, transición ofensiva, transición defensiva y defensa organizada.
- [ ] Presión, cobertura, marcaje, desmarque y apoyo.
- [ ] Decisión contextual de pase, conducción, tiro y despeje.
- [ ] Dificultad sin bonificaciones injustas.
- [ ] Fatiga, resistencia y sustitución por rendimiento.
- [ ] Portero con anticipación, blocaje, rechace y despeje contextual.

## P2 — Animación y presentación

- [ ] Esqueleto y modelos humanos originales.
- [ ] Equipaciones y variación visual por equipo.
- [ ] Animaciones locomotoras y deportivas.
- [ ] Transiciones de animación y prevención de deslizamiento.
- [ ] Estadios y elementos de ambiente.
- [ ] Cámaras seleccionables.
- [ ] Audio ambiental y efectos.
- [ ] Presets gráficos y medición de FPS/memoria.

## P3 — Guardado y modos

- [x] Historial offline de los últimos 50 amistosos finalizados, con IDs de clubes, marcador, estadio, duración y fecha; se guarda al finalizar y aparece en Inicio (`MatchHistoryStore`).
- [ ] Guardado local versionado de estado de partido/carrera y recuperación tras cerrar la aplicación.
- [ ] Carga y validación de partidas.
- [ ] Calendario y clasificación.
- [ ] Ligas y copas.
- [ ] Manager: plantilla, fichajes, economía, contratos, entrenamiento y temporadas.
- [ ] Leyenda: carrera individual y progreso.
- [ ] Migraciones de datos guardados entre versiones.

## P4 — Online

- [ ] Definir protocolo y autoridad de simulación.
- [ ] Salas y emparejamiento.
- [ ] Sincronización y tolerancia a latencia.
- [ ] Reconexión y abandono.
- [ ] Seguridad y validación de acciones.
- [ ] Pruebas multijugador antes de publicar el módulo.

## Reglas de integración en GitHub

1. Todo cambio se realiza en una rama de trabajo descriptiva.
2. Antes de editar un archivo existente, leer su versión actual y conservar su SHA.
3. Guardar cada dato en su ubicación canónica:
   - Datos deportivos y manifiestos: `data/`.
   - Código Android Java: `native-android/app/src/main/java/`.
   - Código C++/OpenGL/JNI: `native-android/app/src/main/cpp/`.
   - Pruebas y validadores: `tools/` o la carpeta de pruebas correspondiente.
   - Documentación técnica y decisiones: `docs/`.
   - Compilación y automatización: `.github/workflows/`.
4. No duplicar datos canónicos en assets o catálogos alternativos; el empaquetado debe consumir `data/`.
5. No sobrescribir ni borrar la referencia histórica; cualquier depuración requiere verificar dependencias y conservar trazabilidad.
6. Cada cambio debe tener un commit con mensaje que describa la función o corrección.
7. Ejecutar validación de datos y compilación CI después de cambios de código/datos.
8. No declarar una función terminada hasta tener pruebas y evidencia.
9. No afirmar que una APK fue probada en teléfono si solo se compiló en GitHub Actions.
10. Mantener README, manifiesto y esta hoja de ruta sincronizados con el estado real.

## Fuente de verdad

- Código y datos: este repositorio GitHub.
- Contrato del runtime: `data/native_runtime_manifest.json`.
- Estado y tareas: este documento y `docs/REFERENCE_COMPLETION_AUDIT.md`.
- Compilación: `.github/workflows/futbol-nova-native-android.yml`.


## Integración nativa — 2026-11-28

- [x] Amistoso rápido Nova C35 vs FC Río de Argenti, con dos rosters de 22 jugadores únicos cargados en los slots nativos 0–10 y 11–21.
- [x] Al cambiar el equipo local, el estadio se obtiene de la ficha canónica del club; Nova C35 selecciona Estadio del Fénix (`nova_c35`).
- [x] La paleta de gradas, cubierta y acentos del estadio local se envía por JNI y se aplica al render OpenGL ES 3.0.
- [x] Añadir verificación estática de integración para los dos rosters, estadio, conexión de controles táctiles, IA básica y transiciones de gol/tiempo.
- [ ] Ejecutar una prueba completa en teléfono Android ARM64; CI y verificación estática no sustituyen esta prueba.
- [ ] Completar reglas: saques, banda, córner, saque de meta, faltas, ventaja, tarjetas, penaltis, fuera de juego y árbitro.
- [ ] Ampliar IA táctica y porteros más allá de las heurísticas actuales.
- [ ] Completar modelos, equipaciones originales, animaciones, estadios con activos finales y cámaras.

La comprobación `tools/test_native_match_integration.py` es un contrato estático de conexiones del código; no simula un partido ni acredita que todas las reglas estén implementadas.

## Contrato de perfiles y porteros — 2026-11-28

- La fuente de atributos es `attribute_keys` de los rosters canónicos; Java resuelve cada valor por nombre de clave y valida que todos los archivos compartan el mismo orden.
- Los perfiles personalizados se buscan por ID estable. La afiliación activa usa `club_id`; la afiliación histórica usa `original_club_id`; la preferencia nacional permanece como metadato.
- El manifiesto define las seis claves de portero: `dive`, `hand`, `kick`, `ref`, `gkspd`, `gkpos`.
- JNI transmite los seis valores a C++ junto con el perfil general.
- El motor usa reflejos para la ventana de reacción, salto para alcance/duración, velocidad y posicionamiento para el desplazamiento, blocaje para suavizar el rebote y saque para la potencia de despeje.
- Validación CI #46135038332: PASS en datos canónicos, contrato estático, JUnit, build Android y verificación ARM64. Pendiente la prueba instrumentada en dispositivo.

### Catálogos de habilidades — estado explícito

El catálogo se muestra como `habilidades catalogadas (no integradas)` y `técnicas catalogadas (no integradas)`. El control se etiqueta `REGATE BÁSICO` y solo realiza un empuje genérico; no se presenta como una habilidad del catálogo. La conexión de habilidades individuales a acciones reales sigue pendiente.



### Historial offline de amistosos — 2026-11-28

- `MatchHistoryStore` persiste en `SharedPreferences` los resultados finalizados; mantiene como máximo 50 registros y conserva IDs estables de clubes/estadio, nombres de presentación, marcador, minutos por tiempo y marca temporal.
- `MainActivity` guarda una sola vez al mostrar el final del partido y muestra los cinco resultados más recientes en Inicio.
- La validación estática de integración comprueba el almacenamiento, límite, escritura al final y lectura de historial.
- Esto no sustituye un guardado completo de partido/carrera ni permite reanudar una partida interrumpida.


### Reinicios básicos de balón fuera — 2026-11-28

- El motor registra el último equipo que tocó el balón.
- Una salida por banda asigna saque al equipo contrario.
- Una salida por línea de meta distingue córner (último toque del defensor) y saque de meta (último toque del atacante), teniendo en cuenta qué portería defiende cada equipo tras el descanso.
- El reloj de partido se detiene mientras se prepara el reinicio. El equipo local recupera el control del jugador más cercano; el equipo visitante ejecuta una salida automática básica.
- El marcador muestra `SAQUE DE BANDA`, `CÓRNER` o `SAQUE DE META` durante la preparación.
- La prueba estática `tools/test_native_match_integration.py`, JUnit, test host C++ (`tools/test_match_restart_policy.cpp`), build Android y verificación ARM64 pasaron en CI run `46186939814` (commit `6ae22cee178fbca41d6cf72b5e48723fcabae959`); artefacto ARM64 de 3.525.990 bytes. Faltan pruebas instrumentadas de trayectorias y decisión arbitral en dispositivo.


## Estadísticas iniciales del amistoso — 2026-11-28

- Se incorpora un acumulador C++ determinista por equipo para tiros, tiros a puerta, goles, paradas de portero y pases intentados.
- Los contadores se reinician al iniciar un nuevo amistoso, registran eventos de tiro/pase/contacto con portero y se consultan desde Java por JNI.
- El descanso y el final muestran el resumen estadístico del encuentro.
- La suite host `tools/test_match_statistics.cpp` comprueba aislamiento entre equipos, reinicio, tiros a puerta/fuera, goles, paradas y pases intentados.
- Alcance parcial: todavía no se cuentan pases completados, posesión, faltas, tarjetas, entradas, distancia ni estadísticas individuales. Las paradas se registran cuando un tiro marcado a puerta colisiona con el portero; requiere prueba física en Android.
- No se declara validado hasta que el workflow termine y el APK se pruebe en dispositivo.

- Los cinco contadores iniciales también se guardan dentro de cada resultado final del historial offline y se muestran en la lista de amistosos recientes.


## Mejoras de presentación 3D del amistoso — 2026-11-28

- [x] Cámara lateral elevada de retransmisión con seguimiento suavizado.
- [x] Primer humanoide procedural articulado para 22 futbolistas, con mallas low-poly propias de torso y pantalón.
- [x] Orientación individual: futbolistas de campo miran hacia su desplazamiento; los porteros miran al balón.
- [x] Rotación de 180 grados de la orientación de todos los jugadores al cambiar de campo en el segundo tiempo.
- [x] Paletas de camiseta, ribete, pantalón, medias y portero conectadas desde las fichas canónicas de los dos clubes originales.
- [x] Pruebas host C++ de dirección, quietud y giro de medio tiempo; ejecución integrada en el workflow Android.
- [x] Prueba estática de conexión de kits por Java/JNI y render nativo.
- [ ] La camiseta local de FC Río de Argenti requiere cotejo visual con la referencia del propietario antes de marcar su paleta como definitiva.
- [ ] Cargador glTF/GLB, skinning, esqueleto y clips deportivos.
- [ ] Materiales, texturas, sombras, iluminación y crowd de estadio.
- [ ] Validación visual, FPS, memoria, temperatura y partido completo en Android físico.

Referencias públicas revisadas: `the3deer/android-3D-model-viewer` y `the3deer/android-3D-engine` (MIT), `jkuhlmann/cgltf` (MIT), `guillaumeblanc/ozz-animation` (MIT) y `KhronosGroup/glTF-Sample-Assets` (licencias por modelo). La documentación `docs/FIFA_STYLE_FRIENDLY_3D_RESEARCH_2026-11-28.md` registra los hallazgos y las decisiones de integración.


### Paso fijo del partido — 2026-11-28

- [x] El motor usa un acumulador de paso fijo de 1/60 s; no integra con delta variable de render.
- [x] Limita la recuperación a cuatro pasos por fotograma y recorta acumulación después de una pausa prolongada para evitar espiral de carga.
- [x] Al pausar, limpia el acumulador y evita saltos de tiempo al reanudar.
- [x] Test host C++ para 60/30 FPS, tiempo fraccional, reset, delta inválido y límite de recuperación.
- [ ] Semilla reproducible, escenarios headless, pruebas de colisiones y calibración en dispositivo.


### Render instanciado de futbolistas — 2026-11-28

- [x] Cola de instancias con matriz de transformación y color por pieza.
- [x] Una llamada `glDrawArraysInstanced` para articulaciones, extremidades, cabeza, manos, botas, guantes, detalles de camiseta y balón.
- [x] Torso y pantalón siguen usando mallas dedicadas; se mantiene el fallback procedural y no se introduce un motor externo completo.
- [ ] Medir draw calls, FPS, memoria GPU y temperatura en el dispositivo Android objetivo.


### Parser glTF/GLB — 2026-11-28

- [x] Integrar cgltf 1.15 (MIT) en CMake/NDK y conservar el aviso de licencia.
- [x] Añadir `GltfAssetPipeline.h` para parseo y validación de memoria, con resumen de nodos/mallas/skins/animaciones/materiales.
- [x] Test host para escena glTF 2.0 válida, datos malformados y entrada vacía.
- [x] CI completo exitoso, incluida compilación Android ARM64 en run `46196030048`.
- [ ] Aún falta un modelo humano skinned, importación de buffers, subida de mallas a GLES, skinning, retargeting y clips de fútbol.
