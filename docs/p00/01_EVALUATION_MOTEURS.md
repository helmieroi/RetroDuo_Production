# P00 — Évaluation des moteurs NES

Date : 2026-12-15. Branche `feature/retroduo-p00-cadrage`, base `a408e5d`.
Preuves brutes : `docs/reports/evidence/P00/`. Outils : `tools/engine_eval/`, `tools/testrom/`.

## 1. Candidats et commits épinglés

| Candidat | Dépôt évalué | Commit (date) | Licence constatée dans le dépôt | Statut P00 |
|---|---|---|---|---|
| FCEUmm | github.com/libretro/libretro-fceumm | `fb919fb6fa88` (2026-11-22) | `Copying` = GPL-2.0 ; en-têtes « version 2 … or (at your option) any later version » → **GPL-2.0-or-later** pour 481 des 506 fichiers `.c` compilés. libretro-common : MIT (13). Autres : 1 BSD-3-Clause, 1 « GPL » sans version, 1 avec auteur sans licence, 9 sans mention (détail : `08_DOSSIER_JURISTE.md` §3.1). LGPL-2.1 pour `src/ntsc/`, non compilé ici mais activé par défaut dans l'`Android.mk` d'origine. | Compilé, testé |
| Nestopia UE (port libretro) | github.com/libretro/nestopia | `d071ee07c39b` (2026-12-13) | `COPYING` = GPL-2.0 ; en-têtes « any later version » → **GPL-2.0-or-later**. `nes_ntsc` LGPL. | Compilé, testé |
| QuickNES | github.com/libretro/QuickNES_Core | `26bb785c9ded` (2026-07-06) | `LICENSE` = **GPL-2.0** ; 25 fichiers `Nes_Emu` LGPL-2.1+, 35 fichiers de mappers + tous les en-têtes + `libretro.cpp` sans mention → couverts par le GPL-2.0 du dépôt ; emu2413 permissif. **Pas de voie LGPL propre.** | Compilé, testé |
| agnes | github.com/kgabis/agnes | `0e4220b084c4` (2025-12-25) | **MIT** | Revue de code seulement |
| MesenCE | github.com/nesdev-org/MesenCE | `775651628f7c` (2026-11-30) | **GPL-3.0** | Revue de code seulement |

Constats de provenance :
- `0ldsk00l/nestopia` ne contient plus que la GUI win32 ; le cœur est maintenu sur `gitlab.com/jgemu/nestopia` (HEAD `953bc5a8`), le port libretro sur `libretro/nestopia`.
- `SourMesen/Mesen2` est archivé (« archive … around version 2.1.1 in mid-2025 ») ; le fork actif est `nesdev-org/MesenCE`.
- Aucun texte « non-commercial » ou restriction additionnelle trouvé dans les sources des trois cœurs compilés (scan `grep`, hors texte GPL).

**Conclusion licence : aucun moteur mature permissif n'existe parmi les candidats. agnes (MIT) ne gère que les mappers 0, 1, 2 et 4.** Utiliser FCEUmm, Nestopia, QuickNES ou MesenCE impose une distribution GPL de l'application (voir ADR-001). Ce n'est pas un avis juridique.

## 2. Couverture des mappers homebrew (lue dans le code au commit épinglé)

| Mapper | Usage homebrew | FCEUmm | Nestopia | QuickNES | agnes | MesenCE |
|---|---|---|---|---|---|---|
| 0, 1, 2, 4 | NROM, MMC1, UxROM, MMC3 | oui | oui | oui | oui | oui |
| 3, 7 | CNROM, AxROM | oui | oui | oui | **non** | oui |
| 28 | Action 53 | oui | oui | **non** | non | oui |
| 30 | UNROM-512 (très fréquent en homebrew récent) | oui | oui | oui | non | oui |
| 34, 66, 69 | BNROM, GxROM, FME-7 | oui | oui | oui | non | oui |
| 111 | GTROM / Cheapocabra | oui | **non** | **non** | non | oui |
| 218 | Magic Floor | oui | **non** | **non** | non | oui |
| Entrées de table | | 605 `INES_BOARD` | ~250 `case` | 55 | 4 | n/a |

Références : `fceumm/src/ines.c` (l.490–708), `nestopia-libretro/source/core/board/NstBoard.cpp`, `quicknes/nes_emu/Nes_Mapper.cpp` (l.245–300), `agnes/agnes.c` (l.2187), `mesence/Core/NES/MapperFactory.cpp`.

## 3. Banc de test

- **ROM de test** : `tools/testrom/make_testrom.py` génère `retroduo_determinism.nes` (iNES, mapper 0, 24 592 octets, SHA-256 `f487fd7ad40e8d45edcf1ebbe36e576ed6fa57e9638361191ae206d589b48a10`). C'est une œuvre originale SwiftUp, donc ses droits sont certains. Elle sollicite CPU, PPU (NMI, OAM DMA, VRAM, scroll), APU (pulse, triangle, noise) et lit les deux manettes à chaque frame. Les entrées sont injectées dans un LFSR et en RAM, si bien que toute divergence se propage. La génération est reproductible octet pour octet (vérifié).
- **Harnais** : `tools/engine_eval/harness/retroduo_headless.c` est un frontal libretro headless lié statiquement à un seul cœur. Commandes `run`, `replay`, `bench` et `fuzzstate`. Le digest d'évaluation est FNV-1a 64 bits sur l'état sérialisé ; ce n'est pas le hash canonique de production (ADR-005).
- **Matrice** : `tools/engine_eval/run_eval.py` exécute D1, D2, R1, R2, X1, B1 et F1 (définitions dans l'en-tête du script). D2 et R2 sont des **contrôles négatifs** : une entrée inversée doit être détectée.
- **Environnements**
  - Hôte : Windows 11 10.0.26300, AMD Ryzen 5 5600H, 19,9 Go, MSVC 14.44 (VS 2022), CMake 3.22.1, Ninja.
  - Android : émulateur Android 15 `sdk_gphone64_x86_64` (WHPX, page 4 Ko), binaires NDK 28.2.13676358 clang, minSdk 26.
  - **Aucun appareil ARM physique.**

## 4. Résultats (100 000 frames, seed 1, scripts d'entrées 2 joueurs)

### 4.1 Déterminisme et sérialisation

| Test | FCEUmm | Nestopia | QuickNES |
|---|---|---|---|
| D1 deux processus — Windows MSVC | PASS | PASS | **FAIL** (état sérialisé seulement ; WRAM, image et audio identiques) |
| D1 — Android x86_64 clang | PASS | PASS | PASS (dépend du contenu du tas) |
| D2 contrôle négatif (entrée inversée frame 50 000) | détecté | détecté | détecté |
| R1 save → continue → restore → replay (250 checkpoints) | PASS | PASS | PASS |
| R1 double sérialisation / aller-retour octet à octet | identique | identique | identique |
| R2 contrôle négatif (perturbation frame 12 500) | détecté (1re divergence 12 560) | détecté (12 560) | détecté (12 560) |
| X1 export état processus A → import processus B | PASS | PASS | PASS |
| **Inter-compilateurs** MSVC x64 vs Clang Android x86_64 | **identique** (état, WRAM, audio, dernière image) | **identique** | WRAM/image/audio identiques, état différent |

Inter-cœurs : après 100 000 frames, Nestopia et QuickNES produisent la **même WRAM** (`60c5b3be4388c214`). FCEUmm diffère : au contrôle à 600 frames, son compteur de frames en RAM a une unité de moins. C'est cohérent avec un découpage de frame décalé d'une unité par rapport aux autres cœurs. Ce n'est pas un défaut, mais il interdit tout mélange de cœurs entre deux pairs (déjà exigé par F06).

### 4.2 Défauts trouvés

1. **QuickNES : 3 octets de mémoire non initialisée dans chaque état sérialisé.**
   - Cause : `nes_emu/nes_data.h`, `ppu_state_t::unused2[3]` n'est jamais initialisé (`Nes_Ppu_Impl.cpp:35` ne met à zéro que `unused`), et la structure est écrite telle quelle dans le bloc `PPUR` (offsets 0x61–0x63).
   - Le test D1 ne le détecte pas toujours : FAIL dans la matrice P00, PASS au rejeu de l'audit. Une seule paire d'exécutions ne suffit pas.
   - Preuve : sur 6 exécutions identiques, 2 contiennent `49 4f 4e` (« ION », reste du tas) au lieu de `00 00 00` (`evidence/P00/quicknes_state_padding.txt`).
   - Impact : le hash brut de l'état est non déterministe, et 3 octets du tas fuient vers le pair à chaque resync. La correction amont tient en une ligne.
2. **Nestopia : lecture hors limites après chargement d'un état corrompu.**
   - Après 1 984 mutations, un état avec quelques bits inversés est accepté, puis `Apu::MixLevel` (`NstApu.cpp:3092`) indexe `lutPulse`/`lutTnd` sans borne.
   - Résultat : crash `0xC0000005` en build Release, confirmé par AddressSanitizer MSVC (`evidence/P00/asan_fuzzstate_windows.txt`). Sur Android x86_64, aucun crash en 3 000 itérations : le défaut est silencieux selon la disposition mémoire.
3. **Aucun cœur ne valide l'intégrité de ses états.**

   | Mutation | FCEUmm acceptés | QuickNES acceptés |
   |---|---|---|
   | Bits inversés | 523/606 | 571/583 |
   | Surtaille | 575/575 | 612/612 |
   | Troncature, préfixe, aléatoire | 0 | 0 |

   Chiffres Windows. Sur Android, FCEUmm accepte 534 états aux bits inversés sur 606 : les mutations générées diffèrent probablement selon le compilateur (ordre d'évaluation en C).

   FCEUmm et QuickNES : aucune erreur ASan en 3 000 mutations. C'est un échantillon, pas une preuve d'absence de défaut. **Conséquence d'architecture : un état venant d'un pair ou du disque ne doit jamais être passé à `retro_unserialize` sans enveloppe RetroDuo** (version, build du cœur, taille, hash vérifié contre le checkpoint confirmé, canal authentifié).

### 4.3 Performance

Hôte Ryzen 5 5600H. Ce ne sont **pas** des mesures téléphone. B1 : 20 000 frames, 2 000 itérations.

| Mesure (µs) | FCEUmm MSVC | FCEUmm emu | Nestopia MSVC | Nestopia emu | QuickNES MSVC | QuickNES emu |
|---|---|---|---|---|---|---|
| Frame p50 / p95 | 269 / 322 | 187 / 508 | 824 / 927 | 471 / 670 | 89 / 137 | 73 / 123 |
| Sérialisation p50 | 2,1 | 11,0 | 16,4 | 15,5 | 0,9 | 10,3 |
| Désérialisation p50 | 12,3 | 19,0 | 5,4 | 12,8 | 1,3 | 11,0 |
| Rollback 8 frames p50 / p95 | 2 250 / 2 308 | 1 719 / 3 980 | 6 629 / 6 759 | 3 868 / 4 297 | 738 / 789 | 514 / 757 |
| Taille d'état (octets) | 13 758 | 13 758 | 5 420 | 5 420 | 12 792 | 12 792 |

Lecture, budget frame NTSC = 16,64 ms :
- **Lockstep** : les trois cœurs conviennent largement sur l'hôte.
- **Rollback 8 frames** : Nestopia consomme déjà 6,6 ms sur un CPU desktop. Avec l'hypothèse non mesurée d'un téléphone milieu de gamme 4 à 8 fois plus lent, c'est irréaliste. FCEUmm serait limite, QuickNES confortable.
- Les mesures ARM sur appareils réels sont obligatoires avant ADR-006.

### 4.4 Android et 16 Ko

`tools/engine_eval/build_android.sh` compile les trois cœurs (`.so`) et les harnais pour arm64-v8a et x86_64 (NDK 28.2.13676358, minSdk 26). Tous les segments `LOAD` sont alignés sur **0x4000**. Contrôle négatif : une bibliothèque liée avec `max-page-size=4096` est bien signalée `FAIL(<16KB)` (`evidence/P00/alignment_16kb.txt`). L'exécution arm64 n'a **pas été faite** : aucun appareil.

## 5. Synthèse comparative

| Critère | FCEUmm | Nestopia | QuickNES | agnes | MesenCE |
|---|---|---|---|---|---|
| Licence | GPL-2.0+ | GPL-2.0+ | GPL-2.0 (LGPL partiel) | MIT | GPL-3.0 |
| Mappers homebrew (28/30/111/218) | 4/4 | 2/4 | 1/4 | 0/4 | 4/4 |
| Déterminisme mesuré (x86_64, 2 compilateurs) | ✔ bit à bit | ✔ bit à bit | ✔ émulation, ✘ état brut | non mesuré | non mesuré |
| Robustesse état corrompu (échantillon) | pas de crash, ASan propre | **OOB lecture** | pas de crash, fuite 3 octets | non mesuré | non mesuré |
| Coût rollback 8 frames (hôte) | 2,25 ms | 6,6 ms | 0,74 ms | — | — |
| Maintenance (dernier commit) | 2026-11 | 2026-12 | 2026-07 | 2025-12 (cosmétique) | 2026-11 |
| Intégration libretro (C ABI stable) | oui | oui | oui | non | non évalué |
| Usage Android constaté | cœur NES de Lemuroid (README Lemuroid) | — | — | — | — |

**Recommandation : FCEUmm au commit `fb919fb`, sous les conditions de l'ADR-001.** Nestopia reste l'alternative précision, si le rollback n'est pas retenu et le défaut APU corrigé.

## 6. Non exécuté / limites (NOT RUN)

- Exécution et déterminisme sur **ARM64 physique** : BLOCKED (aucun appareil). C'est le risque R1 restant.
- Précision CPU/PPU/APU (suites de ROMs de test) : NOT RUN. Les licences des suites publiques ne sont pas vérifiées ; prévu en P02.
- Builds MesenCE et agnes : non compilés (revue de code seulement).
- Performance sur téléphone : NOT RUN. Les chiffres ci-dessus viennent d'un PC.
- Options de cœur : défauts du cœur, rien n'est épinglé. RetroDuo devra figer toutes les options (ADR-005).

## 7. Reproduction

```bash
bash tools/engine_eval/fetch_cores.sh                 # sources épinglées -> third_party_eval/ (ignoré par git)
python -I tools/testrom/make_testrom.py               # ROM de test + SHA-256
tools\engine_eval\build_windows.cmd                   # MSVC Release (cmd.exe)
tools\engine_eval\build_windows.cmd build\engine_eval\windows-x64-asan ON   # variante ASan
bash tools/engine_eval/build_android.sh               # NDK arm64-v8a + x86_64 + contrôle 16 Ko
python -I tools/engine_eval/run_eval.py run --bin-dir build/engine_eval/windows-x64 --platform windows-x64-msvc
python -I tools/engine_eval/run_eval.py run --bin-dir build/engine_eval/android-arm64-v8a --platform <modele> --adb <serial>
python -I tools/engine_eval/run_eval.py compare <a>/summary.json <b>/summary.json
```
Les exécutables ASan MSVC demandent `clang_rt.asan_dynamic-x86_64.dll` dans le PATH (dossier `VC\Tools\MSVC\<ver>\bin\Hostx64\x64`).
