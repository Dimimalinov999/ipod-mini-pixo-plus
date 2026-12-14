# Release v1.3.0 — Pixo OS 1.4.1 Plus (iPod mini 1st & 2nd Gen)

## English

46 enhancements (`45` core features + `1` `[Experimental]` 30-pin Bluetooth adapter module) across `6` full UI languages (`English`, `Español`, `Deutsch`, `Français`, `Italiano`, `Português`) for Apple's `1.4.1` firmware on both **iPod mini 2nd Gen** (`PP5022`, Hardware-Tested) and **iPod mini 1st Gen** (`PP5020`, `[Experimental / Community Hardware Testing]`).

### Assets
| Asset | SHA-256 / Notes |
|---|---|
| `pixo141plus-v1.3.0-mini2g.ipepatch` (`96,263` B) | `b0cd0286ab4caec64e26ac01a8bc682af4b327d363ebd694c949ac8d24390b79` |
| `pixo141plus-v1.3.0-mini1g.ipepatch` (`96,098` B) | `a6b5dbbdc2d8b719e006aef829665ff748ecfe752395bc005cbc93a619809ce8` |
| `apply_patch.py` | standalone stdlib-only Python 3.9+ patcher (supports `auto`, directory, or explicit `.ipepatch`) |
| `pixo141plus-patcher-windows-x64.exe`, `-macos`, `-linux-x64` | one-click apps auto-detecting 1G vs 2G (no Python needed) |
| `pixo141plus-flasher-windows-x64.exe`, `-macos`, `-linux-x64` | guided "Flash my iPod" app auto-detecting 1G vs 2G (needs Rockbox `ipodpatcher` beside it) |

No install at all: use the auto-detecting browser patcher at https://rosselman.github.io/ipod-mini-pixo-plus/web/ (runs locally).

Contains no Apple ROM bytes. Bring your own stock firmware.

### Expected results

**iPod mini 2nd Gen (`PP5022`, `2005` — Hardware-Tested):**
| Output | SHA-256 |
|---|---|
| Patched MacPod `mdfw` (32 MiB, from stock) | `3e38bd26dfab031ae8b2104aa2bbb8bdc2cafb0c4de849b95f6aea0999112b68` |
| Patched `osos` (`3,692,044` B), any 2G input | `28cc0f81bc0a082d27bd2e518d0bd44f4fc382b9d8c639f595110b0205f8ee0c` |
| Compiled ELF (`build/enhanced_141.elf`) | `a166e667aba06e13625128cae34758f5d7c7a2ceafb93958394d58fd8a4a269f` |

**iPod mini 1st Gen (`PP5020`, `2004`, Apple `3.1.4.1` / HP `6.1.4.1` — `[Experimental]`):**
| Output | SHA-256 |
|---|---|
| Patched `Firmware-3.2.6.1` / `6.2.6.1` (`4,797,952` B) | `c87e720b175783ceffd2a0cdc1683efee984408d099aea32985ab7fc94836912` |
| Patched `osos` (`3,692,168` B), any 1G input | `cd967602100355c0a23ba5d270c9bfe307d39b130c75b4b842b6b53dba5db291` |
| Compiled ELF (`build/mini1g/enhanced_141.elf`) | `1f73873a8546bb6e3f86cf817adf447cffd712e1f4b82c09991cceb4c40dfc27` |

### What's New in v1.3.0
- **Embedded `Lyrics` (`lyrics`, `Settings → Display → Lyrics`):** Zero-spin-up Flash `trch` prefetch + bounded (`<= 8 KiB`) on-demand reader for MP4 (`©lyr`), ID3v2.2/2.3/2.4 (`ULT`/`USLT`/`SYLT`), and LRC (`[offset]`, chorus lines, NFD→NFC normalization) with `2.5 s` Now Playing Stars hold preview and scrollable viewer across Mini 2G & 1G.
- **Clean-Room `Music → Search` (`search`):** Zero-I/O UTF-16LE `'strc'` incremental search across Artists, Albums, and Songs with NFD/digram folding, word-prefix priority ranking, `138x91` 2bpp iPod 5.5G / nano 2G-style character bar (`View 0x6123`), stock `10 px` scrollbar and `Text Speed`-aware selected-row marquee in results, direct queue playback or Hold-Select *Play Next*, and optional `Settings → Main Menu` pinning.
- **`Extras → Stopwatch` (`stopwatch`) & `Extras → Screen Lock` (`screen_lock`):** `10 ms` precision stopwatch with 64-lap buffer and background timing, plus a 4-digit PIN tumbler padlock with automatic USB Disk Mode unlock (both pinnable to `Main Menu`).
- **`Settings` Submenus (`settings_submenus`), `Hold Menu` Mode & `Skip When Shuffling`:** Reorganizes `Settings` cleanly into **`Sound`**, **`Display`**, and **`Playback`** submenus; adds `Settings → Main Menu → Hold Menu` (`Home` / `Light`); and honors each track's *Skip when shuffling* flag during shuffled playback (`skip_shuffle`).
- **`Português` 6th Full UI Language:** Full Portuguese localization (all stock UI & date/time resources plus all `46` custom features, verified `0` missing glyphs across all Pixo bitmap fonts) added as a selectable language alongside `English`, `Español`, `Deutsch`, `Français`, and `Italiano`.
- **Gapless MP3/AAC & Overnight-Charge Battery Unplug Fixes:** Fixes MP3/AAC seamless track continuity regressions and resolves the overnight-charge -> unplug empty battery icon bug across both icon mode (`Battery %: Off`) and `Battery %: On`, Disk Mode `ui[0x18A1]` transitions, and deep-sleep charging wake-ups.

### Previous highlights (`v1.2.0` / `v1.1.0` / `v1.0.0`)
- Sample-accurate gapless AAC / MP3 / ALAC with CF / SD / Microdrive pre-wake.
- COP shelving EQ (`Q2.30`), IEM curve (`-79..+6 dB`), 13-step balance, mono, hardware volume limit, `BT Adapter` (`[Experimental]`).
- Play Next / Play Last on songs, albums & playlists (`playlist_actions`), live `Playing Queue`, `View Album`/`View Artist` detours with back-stack restore, chronological artist albums.
- Podcast / Audiobook separation, chapters, skip guard, `Start Over`, `Smart Scrobble`, `Now Playing` (`3 Lines` / `2 Lines`) & 5-speed `Text Speed` toggles, `Hold MENU` Home/backlight toggle, calibrated header/About `1%` battery, `End of Track` sleep, Pomodoro, and 5 UI languages.

### Easiest install (no dump, no `ipodpatcher`)
1. Download Apple's official `1.4.1` IPSW for your iPod mini:
   - **Mini 2G:** [`iPod_7.1.4.1.ipsw`](https://secure-appldnld.apple.com/iPod/SBML/osx/bundles/061-2690.20060912.PdMin/iPod_7.1.4.1.ipsw) (SHA-256 `8811a6c7…49ae9`)
   - **Mini 1G Apple `[Experimental]`:** [`iPod_3.1.4.1.ipsw`](https://secure-appldnld.apple.com/iPod/SBML/osx/bundles/061-2688.20060912.iDMni/iPod_3.1.4.1.ipsw) (SHA-256 `2fe8d980…5abc2`)
   - **Mini 1G HP `[Experimental]`:** [`iPod_6.1.4.1.ipsw`](https://secure-appldnld.apple.com/iPod/SBML/osx/bundles/061-2689.20060912.ipDmn/iPod_6.1.4.1.ipsw) (SHA-256 `1db1cd67…ca25b`)
2. Patch it with the [browser patcher](https://rosselman.github.io/ipod-mini-pixo-plus/web/) or `pixo141plus-patcher-*` from the assets (auto-detects 1G vs 2G).
3. In iTunes/Finder, Option-click (Mac) / Shift-click (Windows) **Update** (keeps music) or **Restore** (erases) and pick the patched `.ipsw`.

No iTunes? Use `pixo141plus-flasher-*` (needs Rockbox `ipodpatcher` beside it; run as admin/`sudo`). The apps are not code-signed, so macOS/Windows may warn on first launch.

### Quick flash (classic)
```sh
ipodpatcher -r stock_mdfw.bin                 # Disk Mode; keep this backup
python3 apply_patch.py auto stock_mdfw.bin pixo_mdfw.bin
# or pass the matching patch file explicitly:
# python3 apply_patch.py pixo141plus-v1.3.0-mini2g.ipepatch stock_mdfw.bin pixo_mdfw.bin
# python3 apply_patch.py pixo141plus-v1.3.0-mini1g.ipepatch stock_mdfw.bin pixo_mdfw.bin
ipodpatcher -w pixo_mdfw.bin
```
Supports MacPod, WinPod (`41,094,144` B), compact `!ATA`, Apple/HP `.ipsw` and raw `osos` (`-rb` / `-wb`). Charge ≥ 50% and keep the iPod connected. See [README.md](README.md).

---

## Español

46 mejoras (`45` módulos centrales + `1` módulo `[Experimental]` para adaptador Bluetooth de 30 patillas) en `6` idiomas completos de interfaz (`English`, `Español`, `Deutsch`, `Français`, `Italiano`, `Português`) para el firmware `1.4.1` de Apple en el **iPod mini 2.ª gen.** (`PP5022`, probado en hardware) y el **iPod mini 1.ª gen.** (`PP5020`, `[Experimental / Pruebas comunitarias en hardware]`).

### Archivos
| Archivo | SHA-256 / Notas |
|---|---|
| `pixo141plus-v1.3.0-mini2g.ipepatch` (`96.263` B) | `b0cd0286ab4caec64e26ac01a8bc682af4b327d363ebd694c949ac8d24390b79` |
| `pixo141plus-v1.3.0-mini1g.ipepatch` (`96.098` B) | `a6b5dbbdc2d8b719e006aef829665ff748ecfe752395bc005cbc93a619809ce8` |
| `apply_patch.py` | parcheador autónomo en Python 3.9+ solo stdlib (admite `auto`, carpeta o `.ipepatch` explícito) |
| `pixo141plus-patcher-windows-x64.exe`, `-macos`, `-linux-x64` | apps de un clic con autodetección 1G/2G (sin Python) |
| `pixo141plus-flasher-windows-x64.exe`, `-macos`, `-linux-x64` | app guiada «Flash my iPod» con autodetección 1G/2G (requiere `ipodpatcher` de Rockbox al lado) |

Sin instalar nada: usá el parcheador en el navegador https://rosselman.github.io/ipod-mini-pixo-plus/web/ (autodetección local).

No contiene bytes de ROM de Apple. Usá tu propio firmware original.

### Resultados esperados

**iPod mini 2.ª gen. (`PP5022`, `2005` — Probado en hardware):**
| Salida | SHA-256 |
|---|---|
| `mdfw` MacPod parcheado (32 MiB, desde original) | `3e38bd26dfab031ae8b2104aa2bbb8bdc2cafb0c4de849b95f6aea0999112b68` |
| `osos` parcheado (`3.692.044` B), cualquier entrada 2G | `28cc0f81bc0a082d27bd2e518d0bd44f4fc382b9d8c639f595110b0205f8ee0c` |
| ELF compilado (`build/enhanced_141.elf`) | `a166e667aba06e13625128cae34758f5d7c7a2ceafb93958394d58fd8a4a269f` |

**iPod mini 1.ª gen. (`PP5020`, `2004`, Apple `3.1.4.1` / HP `6.1.4.1` — `[Experimental]`):**
| Salida | SHA-256 |
|---|---|
| `Firmware-3.2.6.1` / `6.2.6.1` parcheado (`4.797.952` B) | `c87e720b175783ceffd2a0cdc1683efee984408d099aea32985ab7fc94836912` |
| `osos` parcheado (`3.692.168` B), cualquier entrada 1G | `cd967602100355c0a23ba5d270c9bfe307d39b130c75b4b842b6b53dba5db291` |
| ELF compilado (`build/mini1g/enhanced_141.elf`) | `1f73873a8546bb6e3f86cf817adf447cffd712e1f4b82c09991cceb4c40dfc27` |

### Novedades en v1.3.0
- **Letras incrustadas (`lyrics`, `Ajustes → Pantalla → Letras`):** Precarga en Flash sin encender el disco y lector acotado (`<= 8 KiB`) para MP4 (`©lyr`), ID3v2.2/2.3/2.4 (`ULT`/`USLT`/`SYLT`) y LRC (`[offset]`, estribillos, normalización NFD→NFC), accesible manteniendo el botón central en la vista de estrellas de Ahora suena en Mini 2G y 1G.
- **Búsqueda limpia `Música → Buscar` (`search`):** Motor incremental UTF-16LE sobre `'strc'` sin E/S de disco para Artistas, Álbumes y Canciones con plegado NFD/dígrafos, prioridad por prefijo de palabra, barra de caracteres de 2 bpp estilo iPod 5.5G / nano 2G (`Vista 0x6123`), barra de desplazamiento nativa de `10 px` y marquesina según `Vel. texto` en resultados, reproducción inmediata o *Reproducir a continuación* con Hold-Select y opción de anclado en `Ajustes → Menú principal`.
- **`Extras → Cronómetro` (`stopwatch`) y `Extras → Bloqueo pantalla` (`screen_lock`):** Cronómetro de `10 ms` con 64 vueltas y marcha en segundo plano, más candado PIN de 4 dígitos con desbloqueo automático al montar en Disk Mode USB (ambos anclables en `Menú principal`).
- **Submenús en `Ajustes` (`settings_submenus`), modo de `Mantener Menú` y `Omitir al mezclar` (`skip_shuffle`):** Organiza `Ajustes` en **`Sonido`**, **`Pantalla`** y **`Reproducción`**; agrega `Ajustes → Menú principal → Mantener Menú` (`Inicio` / `Luz`); y respeta la marca de omitir al mezclar durante la reproducción aleatoria.
- **6.º idioma completo `Português`:** Traducción portuguesa completa (cadenas y fechas/hora nativas de Apple junto con las `46` mejoras, `0` glifos faltantes en todas las fuentes bitmap) seleccionable junto a `English`, `Español`, `Deutsch`, `Français` e `Italiano`.
- **Correcciones en Gapless MP3/AAC y batería vacía tras carga nocturna:** Corrige la continuidad sin pausas en MP3/AAC y soluciona la lectura vacía tras desenchufar después de cargar toda la noche tanto con porcentaje desactivado (modo icono) como activado, en transiciones Disk Mode y en despertadores tras carga en reposo profundo.

### Destacados anteriores (`v1.2.0` / `v1.1.0` / `v1.0.0`)
- Gapless exacto AAC / MP3 / ALAC con pre-activación de CF / SD / Microdrive.
- EQ shelving en el COP (`Q2.30`), curva IEM (`-79..+6 dB`), balance en 13 pasos, mezcla mono, límite de volumen por hardware, `Adaptador BT` (`[Experimental]`).
- A continuación / Al final en canciones, álbumes y listas (`playlist_actions`), `Cola actual` en vivo, desvíos `Ver álbum`/`Ver artista` con pila de retorno, discografías cronológicas.
- Separación de Podcasts / Audiolibros, capítulos, skip guard, `Desde el inicio`, `Smart Scrobble`, selectores `Ahora suena` (`3 lín.` / `2 lín.`) y `Vel. texto` de 5 velocidades, `Hold MENU` para inicio/luz, batería al `1%` en barra y Acerca de, sueño `Fin de canción`, Pomodoro y 5 idiomas.

### Instalación más fácil (sin volcado ni `ipodpatcher`)
1. Descargá el `.ipsw` oficial `1.4.1` para tu iPod mini:
   - **Mini 2G:** [`iPod_7.1.4.1.ipsw`](https://secure-appldnld.apple.com/iPod/SBML/osx/bundles/061-2690.20060912.PdMin/iPod_7.1.4.1.ipsw) (SHA-256 `8811a6c7…49ae9`)
   - **Mini 1G Apple `[Experimental]`:** [`iPod_3.1.4.1.ipsw`](https://secure-appldnld.apple.com/iPod/SBML/osx/bundles/061-2688.20060912.iDMni/iPod_3.1.4.1.ipsw) (SHA-256 `2fe8d980…5abc2`)
   - **Mini 1G HP `[Experimental]`:** [`iPod_6.1.4.1.ipsw`](https://secure-appldnld.apple.com/iPod/SBML/osx/bundles/061-2689.20060912.ipDmn/iPod_6.1.4.1.ipsw) (SHA-256 `1db1cd67…ca25b`)
2. Parchealo con el [parcheador en el navegador](https://rosselman.github.io/ipod-mini-pixo-plus/web/) o `pixo141plus-patcher-*` (detecta 1G vs 2G automáticamente).
3. En iTunes/Finder, Option+clic (Mac) / Shift+clic (Windows) en **Actualizar** (conserva la música) o **Restaurar** (borra) y elegí el `.ipsw` parcheado.

¿Sin iTunes? Usá `pixo141plus-flasher-*` (necesita `ipodpatcher` de Rockbox al lado; ejecutala como administrador/`sudo`). Las apps no están firmadas, así que macOS/Windows pueden mostrar una advertencia la primera vez.

### Flasheo rápido (clásico)
```sh
ipodpatcher -r stock_mdfw.bin                 # Disk Mode; guardá este respaldo
python3 apply_patch.py auto stock_mdfw.bin pixo_mdfw.bin
# o pasá explícitamente el archivo correspondiente:
# python3 apply_patch.py pixo141plus-v1.3.0-mini2g.ipepatch stock_mdfw.bin pixo_mdfw.bin
# python3 apply_patch.py pixo141plus-v1.3.0-mini1g.ipepatch stock_mdfw.bin pixo_mdfw.bin
ipodpatcher -w pixo_mdfw.bin
```
Soporta MacPod, WinPod (`41.094.144` B), `!ATA` compacto, `.ipsw` de Apple/HP y `osos` crudo (`-rb` / `-wb`). Batería ≥ 50% y iPod conectado durante la escritura. Ver [README.es.md](README.es.md).
