# tools/ — outillage interne (jamais livré dans l'APK)

| Dossier | Rôle | Doc |
|---|---|---|
| `testrom/` | Génère la ROM de déterminisme originale `retroduo_determinism.nes` | En-tête de `make_testrom.py` |
| `engine_eval/` | Harnais libretro headless, builds MSVC/ASan/NDK, matrice de tests D1–F1, contrôle 16 Ko | `docs/p00/01_EVALUATION_MOTEURS.md` §7 |

Commandes vérifiées le 2026-12-15 (Windows 11, Git Bash + cmd) :
```bash
bash tools/engine_eval/fetch_cores.sh
python -I tools/testrom/make_testrom.py
cmd //c "tools\\engine_eval\\build_windows.cmd"                       # depuis Git Bash
bash tools/engine_eval/build_android.sh
python -I tools/engine_eval/run_eval.py run --bin-dir build/engine_eval/windows-x64 --platform windows-x64-msvc
```
Codes de sortie du harnais : 0 OK, 2 usage, 3 chargement, 4 divergence (replay), 5 sérialisation.
