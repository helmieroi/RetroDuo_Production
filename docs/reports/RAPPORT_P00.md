# Rapport de phase P00 — Cadrage et décisions

- Date : 2026-12-15
- Agent : Claude (Opus 5.5) dans Claude Code. Rôles architecte, natif, licences et QA tenus par un seul agent. Recherches web déléguées à des sous-agents de lecture (aucune modification de fichier par un sous-agent).
- Reviewer : **aucun reviewer indépendant** ; auto-revue explicite (section 9). Revue humaine requise.
- Branche : `feature/retroduo-p00-cadrage`. SHA avant : `a408e5d` (commit de base du dossier sur `main`). SHA après : voir le commit de clôture P00 sur la branche (`git log -1`).
- Gate précédent : aucun (P00). Autorisation de démarrage : GO du propriétaire le 2026-12-15, avec les défauts proposés (git init local, branche P00, évaluation des voies GPL et LGPL/permissive, promesse « sans Internet »).
- **Verdict : BLOCKED.** La faisabilité moteur est démontrée sur x86_64. Restent bloqués : droits du catalogue (aucun obtenu ; corrigé : un candidat coop existe, Thwaite), transport et ARM64 (aucun téléphone), revue juridique GPL, approbations propriétaire.

> **Erratum du 2026-12-15 (audit G00).** Les passages marqués « corrigé » ont été rectifiés : compteurs de tests (§6), jeu coopératif (§5, §7), benchmark (§5), procédure et ordre des actions (§12). Le verdict BLOCKED est inchangé. Détail : `RAPPORT_P00_AUDIT_G00.md`.

## 1. Mission et périmètre
Uniquement P00 : inventaire, décisions bloquantes, preuves de faisabilité moteur et transport, droits du catalogue, benchmark, ADR-001/002/003/008, threat model, matrice, métriques, backlog. Aucune fonctionnalité produit n'a été développée. Le seul code écrit sert d'outillage de test interne réutilisable (`tools/`).

## 2. État initial et cartographie
- Dossier de conception uniquement (AGENTS, docs 00–07, phases 00–12, templates). **Pas de dépôt git, aucun code, aucun test, aucune CI.**
- Registre : toutes les phases NOT STARTED.
- Environnement constaté :
  - Windows 11 10.0.26300, AMD Ryzen 5 5600H, 19,9 Go ;
  - Git 2.51 ; Flutter 3.47.8 / Dart 3.13.7 ; Temurin JDK 17.0.20.1 ;
  - SDK Android (plateformes 35/36, build-tools 36.0.0, NDK 28.2.13676358, CMake 3.22.1, émulateur, AVD Android 15 x86_64) ;
  - VS 2022 avec MSVC 14.44 ; Python 3.13 ;
  - absents : `gh`, clang hôte.
- Appareils physiques : **aucun**. Compte Play Console : non vérifié (hors accès agent).
- Contrainte : disque C: à 92 %.

## 3. Changements

| Fichier | Raison | Impact |
|---|---|---|
| `.gitattributes`, `.gitignore` | Dépôt initial : LF, binaires, exclusion des builds, des sources tierces et des secrets | Base |
| `tools/testrom/make_testrom.py` (+ `retroduo_determinism.nes`) | ROM de test **originale**, droits certains, reproductible | Réutilisable P02/P05/CI |
| `tools/engine_eval/fetch_cores.sh` | Sources des candidats à commit épinglé, vérifiées, hors dépôt | Traçabilité ADR-001 |
| `tools/engine_eval/harness/retroduo_headless.c` | Frontal libretro headless : run/replay/bench/fuzzstate, contrôles négatifs | Réutilisable P02 (T03/T04) |
| `tools/engine_eval/CMakeLists.txt`, `build_windows.cmd`, `build_android.sh` | Builds MSVC, MSVC+ASan, NDK arm64/x86_64 + contrôle 16 Ko | Réutilisable P01 CI |
| `tools/engine_eval/run_eval.py` | Matrice D1/D2/R1/R2/X1/B1/F1 + comparaison inter-plateformes | Réutilisable P02/P10 |
| `docs/p00/01..07_*.md`, `02b_*` | Évaluation moteurs, catalogue et droits, benchmark, threat model, matrice et métriques, procédure transport, backlog | Livrables P00 |
| `docs/decisions/ADR-001/002/003/008` | Décisions proposées ou acceptées | Gate G00 |
| `docs/reports/evidence/P00/*` | Preuves brutes (JSON, ASan, alignement, padding QuickNES) | Preuves |
| `docs/07_REGISTRE_AVANCEMENT.md` | État P00 et journal | Registre |

Aucune source tierce n'est commitée (`third_party_eval/` est ignoré).

## 4. ADR et alternatives
- **ADR-001 (PROPOSED)** : FCEUmm `fb919fb`, application sous GPL-3.0-or-later. Alternatives écartées avec preuves : Nestopia (OOB ASan, lenteur), QuickNES (état non déterministe, mappers, licence mixte), agnes (mappers 0/1/2/4), MesenCE (lourd, GPL-3), moteur maison (coût). **Risque juridique ouvert : GPL ↔ GMS Nearby / Play Billing.**
- **ADR-002 (PROPOSED)** : minSdk 26, target 36, arm64-v8a + x86_64, armeabi-v7a exclu en V1, NDK r28.2.
- **ADR-003 (promesse ACCEPTED / techno OPEN)** : « sans Internet », pas de « Bluetooth seul » ; Nearby contre API framework (LocalOnlyHotspot, Wi-Fi Direct, RFCOMM) à départager.
- **ADR-008 (PROPOSED, BLOCKED)** : règle de preuve de droits, shortlist, marque non recherchée.

## 5. Traçabilité

| Exigence P00 / G00 | Test ou travail | Commande / artefact | Résultat | Preuve |
|---|---|---|---|---|
| Inventaire dépôt, outils, appareils | Inspection | `git status`, `flutter --version`, `adb devices`, vswhere, sdk | FAIT (0 appareil) | §2 |
| ≥ 2 moteurs comparés (commit, licence transitive, mappers) | Lecture des LICENSE et en-têtes, scan des mappers | `fetch_cores.sh`, grep | FAIT (5 candidats, 3 compilés) | `01_EVALUATION_MOTEURS.md` §1–2 |
| Test headless minimal | D1 sur 100 000 frames | `run_eval.py run` | PASS FCEUmm/Nestopia ; FAIL QuickNES (état brut) | `evidence/P00/engine_eval_*.json` |
| Restauration d'état | R1, X1 | idem | PASS ×3 cœurs, ×2 plateformes | idem |
| Le test détecte une violation | D2, R2 (contrôles négatifs), contrôle 16 Ko à 4 Ko | idem + clang `max-page-size=4096` | Détecté ×3, FAIL attendu obtenu | idem, `alignment_16kb.txt` |
| Déterminisme inter-builds | MSVC x64 vs Clang Android x86_64 | `run_eval.py compare` | IDENTIQUE FCEUmm/Nestopia | §4.1 évaluation |
| ARM64 et 16 Ko | Build NDK, `llvm-readelf` | `build_android.sh` | Alignement 0x4000 PASS ; **exécution ARM64 NOT RUN** | `alignment_16kb.txt` |
| Robustesse et sécurité mémoire du chargeur d'état | F1, ASan MSVC | `fuzzstate`, build ASan | FCEUmm/QuickNES sans erreur sur l'échantillon ; **Nestopia OOB** | `asan_fuzzstate_windows.txt` |
| Transport 2 téléphones (Nearby, sans WAN, reconnexion) | Procédure 06 partie B | — | **BLOCKED** (aucun appareil, sonde non écrite) | `06_PROCEDURE_*` |
| ≥ 3 jeux autorisés (coop + compétitif) avec preuves | Recherche de licences | Sources web datées | **BLOCKED** (0 autorisation). Corrigé : candidat coop identifié, Thwaite | `02_CATALOGUE_ET_DROITS.md` |
| Benchmark de 3 concurrents | Documentaire + pratique | Sources web | Corrigé : 2 concurrents documentés sur 3 ; pratique **BLOCKED** | `03_BENCHMARK_CONCURRENTS.md` |
| ADR-001/002/003/008 | Rédaction | `docs/decisions/` | FAIT (approbations en attente) | fichiers ADR |
| Threat model, matrice, critères chiffrés, backlog | Rédaction | `docs/p00/04,05,07` | FAIT (à approuver) | fichiers |
| Confirmation Android-first, deux écrans, offline vs BT, Free/Premium, nom | GO propriétaire + ADR | — | Android-first et promesse offline confirmés ; Premium et GPL à trancher ; nom non recherché | ADR-002/003/008 |

## 6. Résultats réels
- Matrice Windows MSVC (`run_eval.py run --frames 100000`) : exit 1. Corrigé : **16 PASS, 2 FAIL** (QuickNES D1, Nestopia F1), **3 MEASURED** (B1), soit 21 tests. Logs bruts : `tools/engine_eval/results/raw/windows-x64-msvc-20261215-213629/` (local, ignoré) ; résumé commité.
- Matrice Android 15 émulateur x86_64 (NDK clang, `--adb emulator-5554`) : exit 0. Corrigé : **18 PASS, 0 FAIL, 3 MEASURED** (B1), soit 21 tests. Résumé commité.
- Comparaison inter-plateformes (exit 1, à cause de QuickNES) : FCEUmm IDENTICAL, Nestopia IDENTICAL, QuickNES DIFF (état brut seulement).
- ASan MSVC, fuzzstate 3 000 itérations : Nestopia `access-violation` dans `Apu::MixLevel` (exit 1) ; FCEUmm exit 0 ; QuickNES exit 0.
- Builds : Windows MSVC Release et ASan OK (3 cœurs) ; NDK arm64-v8a et x86_64 OK, 12 binaires alignés sur 0x4000.
- ROM de test : SHA-256 `f487fd7a…48a10`, régénération identique octet pour octet.
- L'émulateur démarré pour les tests a été arrêté (`adb emu kill`).

## 7. Bugs et risques

| ID | Prio | Description | Propriétaire | Statut |
|---|---|---|---|---|
| B-P00-1 | P2 (P1 si QuickNES est retenu) | QuickNES : 3 octets de tas non initialisés dans chaque état (`nes_data.h` `unused2`) | Amont / RD-024 | OUVERT, non bloquant avec FCEUmm |
| B-P00-2 | P2 (P0 si Nestopia est retenu) | Nestopia : lecture hors limites APU après état corrompu | Amont / RD-024 | OUVERT, non bloquant avec FCEUmm |
| R-P00-1 | **P0 (projet)** | Compatibilité GPL ↔ bibliothèques Google propriétaires | Propriétaire + juriste (RD-002) | OUVERT |
| R-P00-2 | **P0 (projet)** | Aucune autorisation écrite. Corrigé : Thwaite est un candidat coop sous GPL-3.0-or-later, avec une musique à clarifier | Propriétaire (RD-003) | OUVERT |
| R-P00-3 | **P0 (projet)** | Aucun appareil : ARM64 et transport non démontrés | Propriétaire (RD-004) | OUVERT |
| R-P00-4 | P1 | Les cœurs acceptent des états corrompus : enveloppe RetroDuo obligatoire | P02 (RD-020) | PLANIFIÉ |

Les P0 projet sont des **bloquants de gate**, pas des défauts de code. Il n'existe aucun code produit, donc aucun P0/P1 de code.

## 8. Sécurité, licences, régression, limites
- Licences : aucune source tierce dans le dépôt. Les outils sont du code original. La ROM de test est une œuvre originale.
- Les mesures de performance viennent d'un PC et d'un émulateur. Elles ne sont **pas** représentatives d'un téléphone et ne doivent pas être citées comme telles.
- La précision d'émulation (suites de tests CPU/PPU/APU) n'a pas été mesurée.
- Le fuzz des états est une sonde par mutation (3 000 itérations), pas une campagne guidée par couverture.

## 9. Auto-revue
- Chaque test PASS a un contrôle négatif correspondant (D2, R2, alignement 4 Ko) qui échoue comme attendu. Les tests ne sont donc pas tautologiques.
- Le FAIL QuickNES D1 a été analysé jusqu'à la cause racine (offsets et ligne de code), pas masqué. Le PASS sur Android a été interprété comme dépendant du tas, pas comme une correction.
- Le crash Nestopia a été reproduit, puis localisé sous ASan.
- Le harnais ne modifie aucune source tierce. Les différences de flags entre plateformes sont documentées (`NO_UNALIGNED_ACCESS` GCC/Clang seulement, `NST_NO_ZLIB` partout).
- Sans reviewer indépendant, la relecture humaine des ADR est obligatoire.

## 10. Gate G00

| Critère | État | Preuve / manque |
|---|---|---|
| Moteur, commit et obligations approuvés | **En attente** (ADR-001 PROPOSED) | Approbation propriétaire + revue juridique |
| Preuves de droits catalogue | **BLOCKED** | 0 autorisation ; un point de droits ouvert sur chaque candidat |
| Choix offline / Bluetooth-only approuvé | **FAIT** | GO du 2026-12-15 (ADR-003) |
| Faisabilité moteur constatée | **Partielle** : x86_64 PASS, ARM64 NOT RUN | 2 téléphones requis |
| Faisabilité transport constatée | **BLOCKED** | 2 téléphones + sonde |
| Périmètre et métriques approuvés | **En attente** | `05_*`, ADR-002 |

## 11. Reproduction et rollback
Commandes : `docs/p00/01_EVALUATION_MOTEURS.md` §7 et `tools/README.md`. Rollback : la branche est isolée ; `main` ne contient que le dossier initial.

## 12. Action humaine nécessaire (ne pas exécuter la phase suivante)
> Corrigé : la liste à jour et son ordre sont au §12 de `RAPPORT_P00_AUDIT_G00.md`. La partie B de la procédure 06 n'est pas exécutable avant la décision RD-008.

1. Décider ADR-001 : FCEUmm + GPL-3.0-or-later, oui ou non.
2. Lancer la revue juridique GPL ↔ Nearby/Billing (RD-002). Elle conditionne ADR-003 et le modèle Premium.
3. Envoyer les demandes de licence (modèle `02b_*`) et décider de la stratégie pour le jeu coop (RD-003).
4. Fournir deux téléphones (RD-004). Ensuite, l'agent exécute la procédure 06 (parties A et B) **dans le cadre de P00**.
5. Approuver ADR-002 et les métriques.

P01 ne doit pas démarrer avant la levée de G00.
