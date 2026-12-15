# ADR-002 — Plateforme Android, SDK, ABI et chaîne d'outils
Statut : **PROPOSED** (valeurs par défaut à confirmer par le propriétaire ; épinglage final en P01)
Date : 2026-12-15 / phase : P00 / SHA base : `a408e5d`

## Contexte
V1 = Android seulement. Le code natif impose le 64 bits et l'alignement 16 Ko (Google Play). Le marché visé est la Tunisie puis l'international, avec un parc Android hétérogène et des appareils bas de gamme. Le choix des ABI multiplie la matrice de preuves de déterminisme : chaque ABI ajoute une colonne au test T04.

## Options et décision proposée

| Sujet | Proposition | Alternatives / raison |
|---|---|---|
| minSdk | **26 (Android 8.0)** | API 26 apporte LocalOnlyHotspot, Wi-Fi Aware et AAudio (via Oboe). En dessous, gain de parc marginal et coût de test élevé. À confirmer avec des données de marché que SwiftUp doit fournir. |
| targetSdk / compileSdk | **36** | Exigence Play actuelle d'après doc 06, à revérifier le jour de P09/P11. Plateforme 36 installée. |
| ABI livrées | **arm64-v8a** (cible produit) + **x86_64** (Chromebooks/émulateurs, non annoncé) | armeabi-v7a exclu de V1 : appareils 32 bits seulement, colonne de déterminisme supplémentaire, hors exigence 16 Ko. À rouvrir si les données de marché le justifient. |
| Pages 16 Ko | Linker `-z max-page-size=16384` explicite + contrôle `llvm-readelf` en CI | Preuve P00 : tous les `.so` sont à 0x4000 en NDK r28.2, contrôle négatif OK. |
| NDK | **28.2.13676358** | Installé, alignement 16 Ko par défaut. |
| CMake | 3.22.1 (SDK) | Installé. |
| JDK | Temurin 17.0.20.1 | Installé ; compatibilité AGP à figer en P01. |
| Flutter / Dart | 3.47.8 / 3.13.7 (stable, 2026-10-22) | Installés ; épinglage et compatibilité AGP/Gradle en P01. |
| Build-tools | 36.0.0 | Installé. |
| Services Google (GMS) | **Non requis** pour le solo. Pour le multijoueur, dépend d'ADR-003 et de la revue GPL. | Si Nearby est retenu, les appareils sans GMS sont exclus du multijoueur et l'exclusion est déclarée. |

## Preuves et limites
- Build NDK réussi pour arm64-v8a et x86_64 (3 cœurs + harnais), alignement vérifié : `docs/reports/evidence/P00/alignment_16kb.txt`.
- Pas encore vérifié :
  - exécution sur appareil arm64 (aucun appareil) ;
  - versions AGP/Gradle/Kotlin compatibles (P01) ;
  - part de marché par version Android en Tunisie (donnée propriétaire à fournir).
- ⚠ Environnement de build : disque C: rempli à 92 % (33 Go libres). Gradle, l'émulateur et le NDK peuvent en consommer 10 à 20 Go : libérer de l'espace avant P01.

## Migration / réévaluation
Abaisser minSdk ou ajouter armeabi-v7a se fait plus tard sans casse, mais ajoute des colonnes à la matrice T04/T15. Relever minSdk après publication exclut des utilisateurs existants : à éviter.

## Approbation
- [ ] Propriétaire : minSdk 26 / target 36 / arm64-v8a + x86_64 / armeabi-v7a exclu V1 — date / signature :
