# Cambios / Changelog

Cada versión tiene su sección `## vX.Y.Z`. Al subir el tag, el texto de esa sección se usa como notas del Release (`tools/release_notes.py`). Sin sección, el Release no se publica. Lo que aún no sale se anota en `## Sin publicar`.

Each version has its own `## vX.Y.Z` section, used as the Release notes when the tag is pushed.

## v0.6.0 — 2027-01-01

### Añadido
- **Discos en `.chd`, y `.bin`/`.img` sin `.cue`**: además de `.cue/.bin`, el launcher y RecompLauncher aceptan estos formatos. Un `.iso` no sirve, porque pierde el audio y los videos del disco.
- **Discos verificados en RecompLauncher**: `recomplauncher.json` trae el tamaño y el CRC32 de Redump de los cuatro discos, para reconocer una copia exacta.
- **Ajustes desde RecompLauncher**: resolución, modo de ventana, antialiasing, filtro de pantalla y volumen de cada juego se cambian en su ficha. La pantalla ancha sigue en nuestro launcher.
- RecompLauncher ya sabe que Jugar abre el juego directo, sin pasar por otra ventana.

### Cambiado
- La opción «Suavizado de bordes» ahora se llama **Antialiasing (suavizado de bordes)**.

### Quitado
- **Interpolación de cuadros** (Gráficos): la casilla no hacía nada, y al hacerla funcionar tampoco se notaba. Syphon Filter 1 dibuja 20 imágenes por segundo.

### Arreglado
- **Pantalla ancha en Syphon Filter 1**: la partida seguía en 4:3 con barras negras aunque estuviera activada. Ahora llena la pantalla, como en SF2 y SF3.

### Added (English)
- **`.chd` discs, and `.bin`/`.img` without a `.cue`**: the launcher and RecompLauncher now take these as well as `.cue/.bin`. An `.iso` won't work, because it leaves out the disc's audio and video.
- **Verified discs in RecompLauncher**: `recomplauncher.json` has the Redump size and CRC32 of all four discs, so an exact copy can be recognized.
- **Settings in RecompLauncher**: change each game's resolution, window mode, anti-aliasing, screen filter and volume from its page. Widescreen is still set in our launcher.
- RecompLauncher now knows that Play opens the game directly, with no other window first.

### Changed (English)
- "Edge smoothing" is now called **Anti-aliasing**.

### Removed (English)
- **Frame interpolation** (Graphics): the checkbox did nothing, and once working it made no visible difference. Syphon Filter 1 draws 20 images per second.

### Fixed (English)
- **Widescreen in Syphon Filter 1**: gameplay stayed in 4:3 with black bars even when it was on. It now fills the screen, as in SF2 and SF3.

## v0.5.0 — 2026-12-18

### Cambiado
- **Nuevo nombre: Syphon Filter Collection** (antes Syphon Filter Recomped), para que se distinga de los otros ports y diga que trae los tres juegos. El repo pasó a `MatiasSeb/Syphon-Filter-Collection` (los links viejos redirigen), el launcher es `SyphonFilterCollection.exe` y el zip `SyphonFilterCollection-vX.Y.Z-windows-x64.zip`. Tus partidas y ajustes no cambian de lugar: si descomprimes encima de la carpeta anterior, puedes borrar el `SyphonFilterRecomped.exe` viejo.

### Changed (English)
- **New name: Syphon Filter Collection** (formerly Syphon Filter Recomped), so it stands apart from the other ports and says it has all three games. The repo is now `MatiasSeb/Syphon-Filter-Collection` (old links redirect), the launcher is `SyphonFilterCollection.exe` and the zip `SyphonFilterCollection-vX.Y.Z-windows-x64.zip`. Your saves and settings stay where they were: if you unzip over the old folder, you can delete the old `SyphonFilterRecomped.exe`.

## v0.4.1 — 2026-12-18

### Añadido
- **Respaldo de partidas en RecompLauncher**: `recomplauncher.json` dice dónde están las partidas de los tres juegos (memory cards y guardados rápidos), así RecompLauncher las respalda después de cada sesión y las puede llevar a otro PC.

### Added (English)
- **Save backups in RecompLauncher**: `recomplauncher.json` now lists where all three games keep their saves (memory cards and save states), so RecompLauncher backs them up after each session and can carry them to another PC.

## v0.4.0 — 2026-12-18

### Añadido
- **Instalable desde [RecompLauncher](https://recomplauncher.com)**: el zip trae `recomplauncher.json`. RecompLauncher pide el disco de cada juego, lo revisa, compila el juego y lo abre con Jugar, como un juego más de su biblioteca. Por debajo, el launcher acepta `--prepare` (compilar sin ventana) y `--play=sf1|sf2|sf3`. Abierto desde RecompLauncher, no busca versiones nuevas (las trae RecompLauncher) y guarda las herramientas de compilación dentro de su carpeta de datos.
- **Más atajos de mando en el launcher**: X abre Partidas desde la biblioteca, Start juega desde Configurar, Select cancela al asignar un botón del mando, y la barra lateral muestra los botones. Elegir carpetas o archivos (discos, importar y exportar) sigue pidiendo mouse, porque abre las ventanas de Windows.

### Added (English)
- **Installable from [RecompLauncher](https://recomplauncher.com)**: the zip ships `recomplauncher.json`. RecompLauncher asks for each game's disc, checks it, builds the game and starts it with Play, like any other game in its library. Underneath, the launcher accepts `--prepare` (build with no window) and `--play=sf1|sf2|sf3`. Started from RecompLauncher, it skips its own update check (RecompLauncher brings updates) and keeps the build tools inside RecompLauncher's data folder.
- **More gamepad shortcuts in the launcher**: X opens Saves from the library, Start plays from Configure, Select cancels while assigning a gamepad button, and the sidebar shows the buttons. Picking folders or files (discs, import and export) still needs the mouse, since it opens Windows dialogs.

## v0.3.2 — 2026-12-15

### Corregido
- **La instalación fallaba al compilar en v0.3.0 y v0.3.1** (issue #1): el zip no traía `psxrecomp/runtime/src/hd_texture_dump.cpp` (el volcado de texturas HD que agrega nuestro parche), y cmake se detenía con «Cannot find source file». Ahora viene, y el armado del zip revisa que esté todo lo que pide CMake antes de publicarse.

### Fixed (English)
- **Installs failed while building in v0.3.0 and v0.3.1** (issue #1): the zip was missing `psxrecomp/runtime/src/hd_texture_dump.cpp` (the HD texture dump our patch adds), so cmake stopped with "Cannot find source file". It's included now, and packaging checks that everything CMake asks for is in the zip before publishing.

## v0.3.1 — 2026-12-14

### Añadido
- **Botones del mando repetidos** (Configurar → Controles): si dos acciones usan el mismo botón del mando, se marcan en amarillo como las teclas repetidas, y al pasar el mouse se ve con qué otra acción choca. Las teclas repetidas ahora también dicen con cuál.
- **Aceleración para trackpad** (Configurar → Mouse → Aceleración): apagada por defecto (1:1 exacto). Con trackpad, los movimientos lentos siguen 1:1 y los rápidos giran más, hasta el doble con 0.50 y el triple con 1.00. Los juegos instalados antes necesitan reinstalarse para tenerla.

### Corregido
- **Instalación que falla sin decir por qué** (issue #1): el error ahora trae el motivo que dio el generador en vez de solo «código N». Si el disco tiene el serial correcto pero es otra revisión u otro volcado, lo dice con esas palabras. Si la carpeta está en una unidad que no es NTFS (un pendrive o disco FAT32/exFAT), también.
- **«Reportar en GitHub» tras una instalación fallida** abre el formulario con el juego, la versión y el reporte (error + final de `install.log`) ya llenos, y lo deja copiado. La ruta de tu carpeta de usuario sale como `%USERPROFILE%`.
- `install.log` empieza con la carpeta, la unidad, el espacio libre y los discos, y ya no repite cada línea dos veces.

### Added (English)
- **Repeated gamepad buttons** (Configure → Controls): two actions on the same gamepad button are marked in yellow, like repeated keys, and the tooltip names the other action. Repeated keys now name it too.
- **Trackpad acceleration** (Configure → Mouse → Acceleration): off by default (exact 1:1). On a trackpad, slow moves stay 1:1 and fast ones turn further, up to double at 0.50 and triple at 1.00. Games installed earlier need a reinstall.

### Fixed (English)
- **Installs that failed without saying why** (issue #1): the error now carries the generator's reason instead of just "code N", and says so plainly when the disc has the right serial but is another revision or dump, or when the folder is on a non-NTFS drive.
- **«Report on GitHub» after a failed install** opens the form with the game, version and report (error + end of `install.log`) already filled in, and copies it too. Your user folder shows as `%USERPROFILE%`.
- `install.log` starts with the folder, drive, free space and discs, and no longer repeats every line twice.

## v0.3.0 — 2026-12-11

### Quitado
- **Carga rápida**: aceleraba el juego en plena partida (Syphon Filter lee el disco mientras juegas), lo que daba tirones y cortes de audio. El launcher la apaga sola al jugar.

### Añadido
- **Packs de texturas HD** (Configurar → Gráficos → Pack de texturas HD): copia los PNG de un pack en la carpeta que abre el botón y el juego los usa (solo OpenGL). Sirven los PNG que guarda «Guardar texturas», retocados.
- **PGXP (experimental)** en Configurar → Gráficos → Precisión 3D: polígonos y texturas 3D más precisos. Se nota con supersampling 2x o más. La instalación compila una versión extra del juego para esto (~1 minuto más).
- **Filtro CRT mejorado** (Configurar → Gráficos → Estilo de TV): curvatura de pantalla y máscara de fósforo, cada una de 0 a 1. El preset Fiel las enciende suaves. Los juegos instalados antes necesitan reinstalarse para tenerlo.

### Removed (English)
- **Fast loading**: it sped the game up mid-play (Syphon Filter reads the disc while you play), causing stutter and audio dropouts. The launcher turns it off when you play.

### Added (English)
- **HD texture packs** (Configure → Graphics → HD texture pack): copy a pack's PNGs into the folder the button opens and the game uses them (OpenGL only). The PNGs saved by «Save textures», edited, work as a pack.
- **PGXP (experimental)** in Configure → Graphics → 3D precision: more precise 3D polygons and textures. Visible with 2x supersampling or more. Installing builds an extra version of the game for it (~1 more minute).
- **Better CRT filter** (Configure → Graphics → TV style): screen curvature and phosphor mask, 0 to 1 each. The Faithful preset turns them on lightly. Games installed earlier need a reinstall.

## v0.2.1 — 2026-12-11

### Añadido
- **Guardar texturas para packs HD** (Configurar → Gráficos): cada textura que dibuja el juego se guarda una vez como PNG, para que alguien pueda hacer un pack en alta resolución. Apagado por defecto. Los juegos instalados antes necesitan reinstalarse para tenerlo. Todavía no se cargan packs.
- **Exportar partidas** (Configurar → Partidas): la memory card entera como `.mcr`/`.mcd` (DuckStation, ePSXe, PCSX), `.srm` (RetroArch), `.gme` o `.vgs`, o una sola partida como `.mcs`.
- **Versus local** (Configurar → Controles → Jugadores): un jugador, teclado y mouse contra mando, o dos mandos, para el modo de 2 jugadores de SF2 y SF3. Todavía no se ha probado con dos mandos de verdad: si algo falla, usa **Reportar en GitHub**.
- **Reportar en GitHub** en la pantalla de error de un juego y en la instalación fallida: copia el reporte y abre el formulario de problemas.
- Plantilla "Sugerir una idea" para los issues.

### Cambiado
- El mando ahora funciona como jugador 1 sin dejar de lado el teclado y el mouse (antes el jugador 1 era solo teclado y la columna Mando no se usaba).
- La interpolación de cuadros (Gráficos) ahora dice "No recomendado".

### Added (English)
- **Save textures for HD packs** (Configure → Graphics): every texture the game draws is saved once as PNG, so HD packs can be made. Off by default; games installed earlier need a reinstall. Packs are not loaded yet.
- **Export saves** (Configure → Saves): the whole memory card as `.mcr`/`.mcd`, `.srm`, `.gme` or `.vgs`, or a single save as `.mcs`.
- **Local versus** (Configure → Controls → Players): single player, keyboard and mouse vs controller, or two controllers, for the 2-player mode of SF2 and SF3. Not yet tested with two real controllers: please report any problem.
- A controller now drives player 1 alongside keyboard and mouse.
- **Report on GitHub** button on the crash screen and on a failed install: copies the report and opens the issue form.

## v0.2.0 — 2026-12-10

### Añadido
- **Botones del mouse reasignables** (Configurar → Mouse): cada botón (izquierdo, derecho, central y los dos laterales) puede apretar cualquier botón de PS1, o nada. El que tenga L1 es el que apunta. El dibujo de Controles muestra lo que elegiste.
- **Saltar videos** (Configurar → Comodidad): casilla opcional, apagada por defecto, que salta las intros y escenas en video apenas empiezan.
- **Guardados rápidos en el launcher** (Configurar → Partidas): las ranuras del menú F7 del juego con su miniatura y fecha, y un botón para borrar las que no uses (pide confirmación).
- **Launcher en inglés**: sigue el idioma de Windows y se cambia arriba a la derecha de la biblioteca (Automático / Español / English).
- **Aviso de versión nueva**: al abrir, el launcher revisa en GitHub si hay un release más nuevo y muestra un botón para descargarlo. Se apaga en la biblioteca.

### Added (English)
- **Remappable mouse buttons** (Configure → Mouse): each button (left, right, middle and both side buttons) can press any PS1 button, or nothing. The one with L1 aims.
- **Skip videos** (Configure → Comfort): optional checkbox, off by default, that skips intros and video cutscenes.
- **Quick saves in the launcher** (Configure → Saves): the in-game F7 slots with thumbnail and date, and a button to delete them.
- **English launcher**: follows the Windows language; switch it at the top right of the library.
- **New version notice**: the launcher checks GitHub for a newer release on start. It can be turned off.

## v0.1.1 — 2026-12-10

### Añadido
- **Importar partidas** (Configurar → Partidas → Importar partidas...): trae partidas de memory card de otros emuladores (DuckStation, ePSXe, RetroArch...) o de una consola: tarjetas `.mcd`/`.mcr`/`.gme`/`.vgs` y partidas sueltas `.mcs`/`.psv`. Marca solas las del juego, avisa las de otro juego, y respalda tu memory card antes de cambiarla (`saves\respaldos`). Los save states de emuladores no sirven.

### Cambiado
- Las herramientas de compilación que baja el launcher quedan fijadas a una versión probada (cmake-clang-v1 1.0.14) y la descarga se verifica antes de usarla: una versión nueva publicada por otros ya no puede romper la instalación.

### Added (English)
- **Import saves** (Configure → Saves → Import saves...): memory card saves from other emulators or a console (`.mcd`/`.mcr`/`.gme`/`.vgs` cards, `.mcs`/`.psv` single saves). Your card is backed up first. Emulator save states are not supported.

### Changed (English)
- The build tools the launcher downloads are pinned to a tested version (cmake-clang-v1 1.0.14) and verified by SHA-256 before use.

## v0.1.0 — 2026-12-10

Primera versión pública. / First public release.

### Añadido
- **Syphon Filter 1, 2 y 3** (PS1, USA) recompilados a nativo para Windows, con un launcher para los tres.
- **Mouse 1:1:** el mouse gira la cámara y apunta directo; clic derecho apunta, clic izquierdo dispara y la rueda cambia de arma.
- **Pantalla ancha** 16:9 / 21:9, hasta 4× de resolución interna y presets de gráficos **Fiel** (como la PS1) y **Mejorado**.
- **Carga rápida**, rebobinar (F8) y guardado rápido (F7).
- SF2 cambia solo al disco 2.
- **Controles** de teclado y mando configurables, iguales en los tres juegos (**Igual en los 3 juegos**) o por juego.
- **Instalación desde tus discos:** eliges la carpeta y el launcher genera y compila en tu PC todos los juegos que encuentra (la primera vez baja ~200 MB de herramientas).
- Tiempo jugado por juego y pantalla de error con **Copiar reporte** si un juego se cae.

### Added (English)
- **Syphon Filter 1, 2 and 3** (PS1, USA) statically recompiled to native Windows, with one launcher for all three.
- **True 1:1 mouse aim** (right click aims, left click fires, wheel switches weapons).
- **Widescreen** 16:9 / 21:9, up to 4× internal resolution, **Faithful** and **Enhanced** graphics presets.
- Fast loading, rewind (F8) and quick save (F7). SF2 swaps to disc 2 on its own.
- Remappable keyboard and gamepad, shared across the three games or per game.
- Install from your own discs: pick the folder and the launcher generates and builds every game it finds on your PC (first time downloads ~200 MB of tools).
- Play time per game and a crash screen with **Copy report**.
