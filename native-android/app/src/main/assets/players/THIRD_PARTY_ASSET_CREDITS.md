# Créditos de modelos 3D — Fútbol Nova

## Personaje humano base

- Archivo incluido: `nova_humanoid.glb`
- Recurso de origen: `assets/player.glb` del repositorio público [kendrekaran/striker-3d](https://github.com/kendrekaran/striker-3d).
- Commit de origen consultado: `57847f87ff3d924712a1bb37df9dae391aedc315`.
- README de origen identifica el modelo como Quaternius "Animated Men", convertido de FBX a GLB.
- Licencia del recurso: **CC0 1.0 Universal**, según `assets/LICENSE-quaternius.txt` del repositorio de origen. La dedicación al dominio público permite uso, modificación y redistribución sin obligación de atribución.
- Se conserva el crédito voluntario: **Character model: Quaternius — Animated Men (CC0 1.0), via kendrekaran/striker-3d.**
- El código del juego de `striker-3d` no se copia. Solo se incorpora el archivo binario de personaje y se implementa el renderer nativo de Fútbol Nova por separado.

## Alcance técnico verificado del GLB

- GLB 2.0, generado por FBX2glTF v0.9.7.
- 1 malla, 1 skin, 31 joints, 9 materiales y 11 clips.
- Incluye clips de reposo, caminar y correr, además de otras acciones genéricas.
- El renderer nativo actual utiliza el esqueleto y los clips, y recolorea la equipación con los colores de cada equipo. Los materiales/texturas originales no se renderizan todavía como PBR: se usa color de camiseta por equipo.
- El test de integración C++ carga el archivo real mediante el parser de producción y comprueba esqueleto, geometría y clips Idle/Walk/Run.

## Nota de derechos

El modelo es genérico y no contiene escudos oficiales, nombres ni marcas de clubes. Los uniformes NOVA se aplican en tiempo de renderizado. La licencia del modelo no cubre marcas, escudos ni otros recursos que se añadan por separado.
