# Random Object Tab (Geometry Dash 2.2091 + Geode 6.2.0)

## Compilar sin instalar nada (GitHub)
1. Crea un repositorio y sube TODO el contenido de esta carpeta (incluida `.github`).
2. En la pestaña **Actions**, espera a que termine "Compilar mod".
3. Descarga el artefacto `mod-compilado`; dentro está el archivo `.geode`.

## Compilar en tu PC
Necesitas Geode CLI, el SDK 6.2.0, CMake y un compilador de C++ (en Windows, Visual Studio).

    geode sdk install-binaries
    geode build

## Instalar
Copia el `.geode` a `Geometry Dash/geode/mods/`. Instala también **Editor Tab API** (3.0.4 o superior)
desde el menú de mods; esta requiere Node IDs.

## Personalizar
En `mod.json` cambia `id`, `developer` y `name` por los tuyos.
