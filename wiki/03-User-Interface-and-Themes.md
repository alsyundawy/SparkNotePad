# 03. User Interface & Themes

SparkNotePad is crafted for visual comfort, accessibility, and high productivity during extended coding sessions.

---

## 1. 76 Developer Themes Across 26 Families

SparkNotePad features a curated library of **76 high-contrast syntax color themes** grouped across 25 developer theme families plus SparkNotePad Default (26 families total):

| Theme Family         | Dark Mode Variants             | Light Mode Variants       |
| :------------------- | :----------------------------- | :------------------------ |
| **One Dark / Light** | Atom One Dark, One Dark Pro    | Atom One Light            |
| **Dracula**          | Dracula Official, Dracula Soft | Dracula Alucard           |
| **Nord**             | Nord Deep, Nord Snowstorm      | Nord Light                |
| **Catppuccin**       | Mocha, Macchiato, Frappé       | Latte                     |
| **Gruvbox**          | Gruvbox Dark Hard/Medium       | Gruvbox Light Hard/Medium |
| **Tokyo Night**      | Tokyo Night Storm, Night       | Tokyo Night Day           |
| **Solarized**        | Solarized Dark, Solarized Blue | Solarized Light           |
| **GitHub**           | GitHub Dark, GitHub Dimmed     | GitHub Light Default      |
| **Monokai**          | Monokai Pro, Monokai Classic   | Monokai Light             |
| **Rosé Pine**        | Rosé Pine Main, Rosé Pine Moon | Rosé Pine Dawn            |
| **SynthWave '84**    | SynthWave 84 Neon, Cyberpunk   | SynthWave Daylight        |
| **Palenight**        | Material Palenight, Deep Ocean | Material Light            |

### Switching Themes & Toolbar Configurations

- Press `Cmd+Alt+T` (macOS) or `Ctrl+Alt+T` (Linux) to toggle between Dark and Light mode variants instantly.
- Select themes and configure toolbar icon packs via `Preferences > Themes & Toolbar` tab.
- Customize toolbar buttons and action order via `Preferences > Custom Toolbar Config` tab or `Settings > Customize Toolbar...`.

---

## 2. WCAG 2.1 AA / AAA Accessibility Standards

Every theme's foreground and background colors are audited to ensure high contrast ratios:

- Standard body text meets minimum contrast ratio of **4.5:1** (WCAG AA).
- Large text, comments, and line numbers maintain legible contrast against canvas backdrops.
- High-contrast accessibility schemes are available for users with visual impairments.

---

## 3. Qt Advanced Docking System (ADS 5.1.1)

All side panels in SparkNotePad use the **Qt Advanced Docking System**:

- **Drag & Dock**: Click and drag panel header tabs to dock them to the Left, Right, Top, or Bottom.
- **Tabbed Stacking**: Drag one panel over another to stack them into tabbed notebooks.
- **Floating Windows**: Tear off any dock widget into an independent desktop window across multiple displays.
- **Auto-Hide Sidebars**: Pin panels to automatically slide out when hovered or clicked.

---

## 4. Toolbar Icon Packs Suite (69 Built-In Packs), Plus (+) Tab Button & Visual Customizer

SparkNotePad provides a comprehensive toolbar theming and customization architecture with 69 curated icon packs, full high-DPI (2x Retina) multi-resolution support, and dynamic Dark Mode luminance adaptation (`#mainToolBar` locked permanently to dark background `#21252b`):

### Built-in Toolbar Icon Packs (69 Packs)

1. **Modern Ribbon (Default)** (`modernRibbon`): High-DPI 20x20 monoline vector SVG suite with refined contours (Default).
2. **Fugue Classic (Silk Suite)** (`fugue`): Authentic pixel-perfect Fugue 3.5.6 iconography by Yusuke Kamiyamane across all 6 resolutions.
3. **Windows 7 (Aero Glass Vector)** (`aero_win7`): Windows 7 Aero Glass vector iconography.
4. **Windows 7 (Classic Aero Desktop)** (`windows7`): Authentic Windows 7/8 Aero Glass desktop suite rebuilt with translucent cyan gradients and polished chrome borders.
5. **Microsoft Fluent Design Regular** (`fluent_regular`): Microsoft Fluent Design regular vector suite.
6. **Microsoft Fluent Design Filled** (`fluent_filled`): Microsoft Fluent Design filled bold vector suite.
7. **Windows 11 (Fluent 2)** (`windows11`): Microsoft Fluent Design System 2 with rounded geometry from Directory Opus 32px iconography.
8. **Notepad++ Classic** (`notepadPlusPlus`): Authentic high-DPI vector recreations of classic Notepad++ iconography.
9. **Glossy Orange** (`glossy_orange`): Vibrant skeuomorphic orange vector icons.
10. **Windows XP (Luna Classic)** (`windowsXp`): Authentic Windows XP Luna 3D skeuomorphic nostalgia rebuilt from official master icons (master 64×64 PNG supporting 16×16 to 64×64).
11. **SparkNotepad Classic (Silk)** (`notepadNext`): Authentic 16x16 Silk bitmap icons from SparkNotepad.
12. **Vibrant DuoTone (Cyberpunk)** (`vibrantDuotone`): High-luminance electric cyan & radiant magenta dual-tone contrast.
13. **Monochrome Outline (Minimalist)** (`monochrome`): Clean 1.8px monoline wireframes engineered for dark and light themes.
14. **Elegant Themes** (`eleganticons`): Authentic classic 48x48 iconography by Nicholas Roach across all resolution scales.
15. **Seven Classic** (`seven`): Classic Windows 7 / Seven glossy desktop iconography suite across 6 resolutions (16x16, 20x20, 24x24, 32x32, 48x48, 64x64).
16. **Mignon Icon Theme** (`mignon`): Modern, elegant vector icons by Igor F. Moraes.
17. **Palette Icon Theme** (`palette`): Colorful vector icon theme by mjkim0727.
18. **Diagonal Icon Theme** (`diagonal`): Dynamic diagonal vector styling by Tamás Csábi.
19. **Aksara Icon Pack Rounded** (`aksara-icon-pack-rounded`): Soft geometric rounded vector icons delivering modern desktop elegance.
20. **Aksara macOS Big Sur** (`aksara-macos-bigsur`): Apple macOS Big Sur & Monterey squircle aesthetic with authentic gradients.
21. **Aksara Windows XP** (`aksara-npp-xp`): Authentic Windows XP Luna nostalgic desktop toolbar suite.
22. **Aksara Windows Vista** (`aksara-npp-vista`): Translucent glossy Vista glass iconography.
23. **Aksara Windows 10** (`aksara-npp-win10`): Flat modern Windows 10 monochromatic vector iconography.
24. **Aksara Windows 11** (`aksara-npp-win11`): Modern Windows 11 Fluent 2 rounded iconography.
25. **Aksara Vista Aero** (`aksara-vista-aero`): Authentic Vista Aero Glass desktop styling.
26. **Aksara Ubuntu Yaru** (`aksara-ubuntu-yaru`): Ubuntu official Yaru desktop theme vector iconography.
27. **Aksara Arch Linux** (`aksara-arch-linux`): Arch Linux cyan and dark blue minimalist iconography.
28. **Aksara Elementary OS** (`aksara-elementary-os`): Elementary OS human-centered design vector iconography.
29. **Royal Blue** (`royal_blue`): Royal Blue Aero Glossy skeuomorphic glass desktop iconography.
30. **Notepad Pro** (`notepad_pro`): Modern elegant Vista/7 aero translucent iconography.
31. **Pastel Modern** (`pastel`): Warm minimalist pastel color palette.
32. **Fluent Modern** (`fluent_modern`): Windows 11 Fluent 3D layered iconography.
33. **macOS Big Sur Modern** (`macos_bigsur_modern`): Sleek macOS squircle aesthetics with vibrant accents.
34. **Dark Neon Pro** (`dark_neon_pro`): High-contrast cyberpunk neon glowing on dark palettes.
35. **macOS Glass** (`macos_glass`): Translucent frosted glass aero acrylic aesthetic.
36. **Modern Flat & Colorful** (`modern_flat_colorful`): Clean vector flat style with distinct high-contrast colors.
37. **Glossy 3D Skeuomorphic** (`glossy_3d_skeuomorphic`): Tactile volumetric glossy 3D clay aesthetic.
38. **Retro 8-Bit Pixel Art** (`retro_8bit_pixel`): Pixel-perfect retro arcade gaming iconography.
39. **Sketchy Hand-Drawn Doodle** (`sketchy_doodle`): Expressive hand-drawn artistic doodle iconography.
40. **macOS Big Sur (2020)** (`01-macos-big-sur`): Soft 3D, white/translucent squircle with vibrant skeuomorphic elements and subtle drop shadow.
41. **Windows 11 Fluent (2021)** (`02-windows-11-fluent`): Dark acrylic squircle with deep glossy blue/cyan backlight and crisp reflections.
42. **Fluent Glass (2024)** (`03-fluent-glass`): Frosted glass squircle with heavy translucency, pastel gradients, and refractive edges.
43. **Dark Neon Pro (2020)** (`04-dark-neon-pro`): Dark obsidian background with intense glowing neon purple, pink, and cyan outlines.
44. **Modern Colorful (2020)** (`05-modern-colorful`): Bright soft 3D squircle with vibrant, saturated colors inspired by modern mobile OS.
45. **Metallic Pro (2023)** (`06-metallic-pro`): Brushed metal and chrome squircle with machined silver/grey 3D bevels.
46. **Material Design 3 (2023)** (`07-material-design-3`): Dynamic color palettes with soft rounded 3D and tonal elevations.
47. **Neumorphism (2019)** (`08-neumorphism`): Soft UI with extruded plastic surfaces and dual light/dark soft shadows.
48. **Claymorphism (2022)** (`09-claymorphism`): Matte 3D clay with puffy, rounded soft geometry and playful tactile warmth.
49. **Aurora Gradient (2021)** (`10-aurora-gradient`): Glowing mesh gradients with smooth 3D blends of cyan, purple, and emerald.
50. **Bento Grid (2023)** (`11-bento-grid`): Modular, clean distinct colors with glossy card finishes and sharp micro-borders.
51. **Cyber-Y2K (2024)** (`12-cyber-y2k`): Metallic liquid silver with vibrant neon pink and cyan specular reflections.
52. **Glassmorphism Light (2021)** (`13-glassmorphism-light`): Ultra-clean semi-transparent white acrylic glass with chromatic edge refraction.
53. **Windows XP (2001)** (`14-windows-xp`): Authentic 3D skeuomorphic Windows XP Luna icons with vibrant primary colors and bevels.
54. **Flat 2.0 Squircle (2022)** (`15-flat-20-squircle`): Modern flat vector aesthetic enclosed in soft squircle bounding cards.
55. **Techno Blueprint (2023)** (`16-techno-blueprint`): Engineering schematic CAD blueprint wireframes in technical cyan on gridlines.
56. **Pastel Dream (2022)** (`17-pastel-dream`): Soothing dreamy pastel palette with soft marshmallow 3D forms.
57. **Vaporwave (2020)** (`18-vaporwave`): Retro 80s/90s vaporwave aesthetic with wireframe grids and palm-tree magenta sunsets.
58. **Neo-Brutalism (2023)** (`19-neo-brutalism`): High-contrast stark black 2px borders, bold primary colors, and hard drop shadows.
59. **Monochrome Steel (2022)** (`20-monochrome-steel`): Industrial brushed steel and slate grey monochromes for focused minimalism.
60. **Deep Space (2023)** (`21-deep-space`): Cosmic nebula gradients with glowing stellar cyan and violet accents.
61. **Liquid Glass (2024)** (`22-liquid-glass`): Fluid organic glass shapes with specular highlights and liquid refraction.
62. **Retro Mac OS Classic (1991)** (`23-retro-mac-os-classic`): Classic System 7 / Platinum 1-bit & 8-bit black-and-white dithered nostalgic iconography.
63. **Holographic (2024)** (`24-holographic`): Iridescent pearlescent foil reflections with rainbow specular highlights.
64. **Earthy Organic (2023)** (`25-earthy-organic`): Natural botanical olive, terracotta, and warm ochre tones.
65. **AI Generative (2024)** (`26-ai-generative`): Futuristic neural spark iconography with luminous quantum purple and cyan gradients.
66. **High-Tech Carbon (2023)** (`27-high-tech-carbon`): Woven carbon fiber weave texture with racing yellow accents.
67. **Synthwave Neon (2021)** (`28-synthwave-neon`): Outrun 80s synthwave neon gridlines in radiant hot pink and electric cobalt.
68. **Fluent Acrylic (2023)** (`29-fluent-acrylic`): Windows 11 Sun Valley Mica/Acrylic translucent desktop styling.
69. **Swiss Minimal 3D (2024)** (`30-swiss-minimal-3d`): International typographic style translated into disciplined 3D geometric forms.

### High-DPI & Retina Clarity

All icon packs feature multi-resolution pixmaps (16x16, 20x20, 24x24, 32x32, 48x48, 64x64) and automatic `@2x` Retina DPR rendering (`setDevicePixelRatio(2.0)`). Vector SVG packs render dynamically on physical display coordinates without blur or interpolation artifacts.

### Dark Mode Luminance Tone Mapping

Under dark themes, wireframe outline packs (such as `monochrome`) automatically invert dark pixels to luminous silver-white, while chromatic packs undergo HSL tone mapping to boost lightness while preserving original hue and saturation.

### Permanent Dark Mode Toolbar Invariant

SparkNotePad enforces an architectural invariant where the primary toolbar (`#mainToolBar`, `QToolBar`) is permanently rendered in dark mode (`#21252b !important`) across all themes (light, dark, auto) and OS appearance modes:

- **Consistent Visual Contrast**: Pastel and chromatic toolbar icon packs maintain sharp visibility and high contrast without risk of blending into white or light gray canvas backgrounds.
- **Native Window Bleed-Through Prevention**: Explicit `setAutoFillBackground(true)` and high-specificity QSS prevent native Cocoa or light parent widget backgrounds from bleeding through the toolbar.
- **Subtle Dark Separation**: A 1px dark border (`#181a1f`) cleanly delineates the toolbar from dock headers and the central Scintilla workspace.

### Plus (+) Button on Tab Bar

Every dock area title bar includes an interactive **Plus (+)** button positioned directly next to the open editor tabs. Clicking this button immediately creates a new editor tab ("New 1", "New 2", etc.).

### Dynamic Menubar & Right-Click Context Menu Synchronization

Changing toolbar icon packs instantaneously propagates active iconography across all top-level menubars, submenus, tab context menus, and the editor right-click context menu via `ToolbarIconManager::applyToWindow()` and `applyToMenu()`. Default toolbar icons render at 24×24 and menu icons at 16×16 (with 32×32 retina assets).

### Dynamic Toolbar Icon Sizing & Menu Organization

Switch icon size seamlessly from `Themes > Toolbar Icon Size` (located above `Toolbar Icon Packs`) or toolbar right-click. Toolbar buttons can be customized via `Tools > Customize Toolbar Buttons...`:

- **16 × 16** (Compact)
- **20 × 20** (Medium)
- **24 × 24** (Default / Recommended)
- **32 × 32** (Large / High-DPI)
- **48 × 48** (Extra Large)
- **64 × 64** (Ultra High-DPI)

### Dedicated Preferences Tabs for Themes and Toolbar

- **Themes & Toolbar Tab (Tab 3)**:
  - Consolidates active theme selection, window opacity slider, tail -f reload interval, and multi-display safety guards.
  - Comprehensive Toolbar Icon Packs manager featuring 69 distinct packs, active icon pack selector with responsive description card styling, multi-DPI icon size selector (16x16 to 64x64), live icon sample preview strip, custom icon packs folder launcher, and live rescan.
- **Custom Toolbar Config Tab (Tab 4)**:
  - Embedded visual toolbar customizer (`CustomizeToolbarWidget`) directly inside Preferences.
  - Add, remove, and reorder toolbar buttons using intuitive dual list views with search filtering.
  - Insert separators and reset toolbar to default configuration with instant hot-reload.

### Visual Toolbar Customizer (`CustomizeToolbarDialog`)

- Add, remove, and reorder toolbar buttons using an intuitive dual-list dialog.
- Drag-and-drop reordering with `InternalMove` support.
- Insert custom separator divider lines.
- Instant search filter for fast action discovery.
- Reset to Defaults button restoring the standard 33-button layout.

### Editor Right-Click Context Menu Ergonomics

- **Convert Case Relocation**: Moved directly below `Select All` for intuitive text transformation.
- **Compact Aesthetics**: Scaled font down by 1–2px (11px) and icons to 14×14px with sleek 3px padding.
- **Non-Destructive Restoration**: Connected `aboutToHide` signal to cleanly preserve standard menu bar styling.

---

## 5. Multi-Monitor & Retina High-DPI Adaptation

SparkNotePad includes dedicated multi-monitor ergonomics:

- **Move to Next Screen**: `Cmd+Alt+Right` / `Ctrl+Alt+Right`
- **Move to Previous Screen**: `Cmd+Alt+Left` / `Ctrl+Alt+Left`
- **Center on Screen**: `Cmd+Alt+C` / `Ctrl+Alt+C`
- **Display Diagnostics Dialog**: `Cmd+Alt+D` / `Ctrl+Alt+D` (inspect DPI, DPR, refresh rate, and resolution).
- **Off-Screen Recovery Guard**: Prevents windows from being trapped off-screen when disconnecting external monitors.

---

## 6. Markdown Live Preview with 30 Built-in Themes

SparkNotePad features an interactive, sandboxed live preview dock (`Ctrl+Shift+M` / `Cmd+Shift+M`) and dedicated tab preview (`Ctrl+Shift+P` / `Cmd+Shift+P`):

- **30 Curated Classless Themes**:
  - `GITHUB`, `GITHUB-DARK`, `ALMOND`, `AWSM`, `AXIST`, `BAMBOO`, `BULLFRAME`, `HOLIDAY`, `KACIT`, `LATEX`, `MARX`, `MINI`, `MODEST`, `NEW`, `NO-CLASS`, `PICO`, `RETRO`, `SAKURA`, `SAKURA-VADER`, `SEMANTIC`, `SIMPLE`, `STYLE-SANS`, `STYLE-SERIF`, `STYLIZE`, `SUPERSTYLIN`, `TACIT`, `VANILLA`, `WATER`, `WATER-DARK`, `WRIT`.
- **Extended Format Auto-Detection**:
  - Markdown: `\.(?:markdown|mdown|mkdn|md|mkd|mdwn|mdtxt|mdtext|text)(?:#.*|\?.*)?$`
  - HTML: `\.(?:html|htm|shtml|xhtml|xht|dhtml)(?:#.*|\?.*)?$`
- **Complete markdown-it Formatting**:
  - GFM tables, interactive task lists (`- [ ]`, `- [x]`), strikethrough (`~~text~~`), highlight (`==text==`), subscript (`~text~`), superscript (`^text^`), insert (`++text++`), footnotes (`[^1]`), Mermaid diagrams, and LaTeX math blocks (`$$...$$` and `$math$`).
- **Synchronized Two-Way Scrolling**:
  - Real-time scrollbar synchronization between the Scintilla text editor and the preview display.

---

Next Chapter: **[[04. Military-Grade Document Encryption|04-Military-Grade-Encryption]]**
