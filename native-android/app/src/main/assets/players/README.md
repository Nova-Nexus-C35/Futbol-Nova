# Modelos humanos de Fútbol Nova

El renderer admite un modelo humano esquelético opcional en:

`players/nova_humanoid.glb`

Debe ser un archivo glTF 2.0/GLB con:
- Una malla triangular vinculada a una única skin.
- Hasta 64 articulaciones para el presupuesto mínimo de uniform buffers GLES 3.0.
- Atributos POSITION, JOINTS_0 y WEIGHTS_0; NORMAL y TEXCOORD_0 son opcionales.
- Clips de animación con canales translation, rotation o scale.
- Buffers embebidos en GLB o data URIs.

Los nombres de clips se usan para seleccionar acciones. Convenciones recomendadas: `Idle`, `Walk`, `Run`, `Sprint`, `Pass`, `Shot`, `Dribble`, `Tackle`, `Dive`, `Celebration`. Si no hay coincidencia se reproduce el primer clip disponible.

La importación se realiza al crear el contexto OpenGL. Si el archivo no existe o falla la validación, el partido conserva automáticamente el futbolista procedural actual.

**Derechos:** incluir únicamente modelos originales NOVA o recursos cuya licencia y atribución de ese archivo concreto se hayan verificado. No asumir que todo un repositorio público o un pack completo tiene una licencia uniforme. Registrar la procedencia, licencia, autor y avisos del modelo añadido.
