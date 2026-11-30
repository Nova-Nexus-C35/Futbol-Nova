# Modelos humanos de Fútbol Nova

El renderer ya incluye un modelo humano esquelético en:

`players/nova_humanoid.glb`

Debe ser un archivo glTF 2.0/GLB con:
- Una malla triangular vinculada a una única skin.
- Hasta 128 articulaciones para el presupuesto mínimo de uniform buffers GLES 3.0.
- Atributos POSITION, JOINTS_0 y WEIGHTS_0; NORMAL y TEXCOORD_0 son opcionales.
- Clips de animación con canales translation, rotation o scale.
- Buffers embebidos en GLB o data URIs.

Los nombres de clips se usan para seleccionar acciones. El modelo incluido trae 31 articulaciones y clips Idle, Walk, Run, Jump, Death y otras acciones genéricas. Convenciones recomendadas: `Idle`, `Walk`, `Run`, `Sprint`, `Pass`, `Shot`, `Dribble`, `Tackle`, `Dive`, `Celebration`. Si no hay coincidencia se reproduce el primer clip disponible.

La importación se realiza al crear el contexto OpenGL. Si el archivo no existe o falla la validación, el partido conserva automáticamente el fallback procedural actual.

**Derechos:** incluir únicamente modelos originales NOVA o recursos cuya licencia y atribución de ese archivo concreto se hayan verificado. No asumir que todo un repositorio público o un pack completo tiene una licencia uniforme. Registrar la procedencia, licencia, autor y avisos del modelo añadido.


## Candidato preferido para primera prueba

**Footballer — Vinish.dev**  
Ficha: https://vinish.dev/free-3d-models/athletes

- GLB de 705 KB, 13,880 triángulos, altura aproximada 1.80 m.
- Rig de 17 huesos; clips `Idle`, `Walk`, `Run`.
- Convención de la ficha: Y arriba, +Z hacia delante, pies en el origen.
- Licencia CC BY 4.0. Incluir esta atribución en los créditos del juego:  
  `"Footballer" by vinish.dev (https://vinish.dev/free-3d-models/), CC BY 4.0`

Este modelo CC0 ya está empaquetado en `nova_humanoid.glb`. El test host carga el binario real mediante el parser de producción y valida la skin, geometría y clips Idle/Walk/Run. El renderer aplica el color de camiseta del equipo, pero todavía no conserva texturas/PBR del archivo. La procedencia y el crédito voluntario se documentan en `THIRD_PARTY_ASSET_CREDITS.md`.
