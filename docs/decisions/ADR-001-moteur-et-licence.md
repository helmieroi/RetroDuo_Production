# ADR-001 — Moteur NES, commit et modèle de licence
Statut : **PROPOSED** (décision du propriétaire et revue juridique requises)
Date : 2026-12-15 / décideur : product owner SwiftUp / phase : P00 / SHA base : `a408e5d`

## Contexte et exigences
RetroDuo V1 doit réutiliser un moteur NES mature, déterministe, sérialisable rapidement, compilable pour Android (ABI 64 bits, pages 16 Ko) et couvrant les mappers des jeux homebrew visés. Le dossier initial laissait ouverte la question licence propriétaire contre copyleft. Le 2026-12-15, le propriétaire a autorisé l'évaluation des deux voies.

## Options comparées
Détail et preuves : `docs/p00/01_EVALUATION_MOTEURS.md`.

| Option | Licence | Points forts | Points bloquants / risques |
|---|---|---|---|
| **A. FCEUmm `fb919fb`** | GPL-2.0-or-later pour l'essentiel ; 12 fichiers compilés ont une autre mention ou aucune (`docs/p00/08_DOSSIER_JURISTE.md` §3.1) | Couverture mappers la plus large (28/30/111/218). Bit-identique entre MSVC x64 et Clang Android x86_64 sur 100 000 frames. Sérialisation 2 à 11 µs. Pas de crash sous ASan sur 3 000 états mutés. Maintenu (nov. 2026). Déjà utilisé comme cœur NES par Lemuroid. | Distribution GPL. Accepte silencieusement des états corrompus (enveloppe obligatoire). Rollback 8 frames = 2,25 ms sur desktop, à mesurer sur ARM. |
| B. Nestopia (libretro) `d071ee0` | GPL-2.0-or-later | Bit-identique entre compilateurs. Réputation de précision (non mesurée en P00). | **Lecture hors limites confirmée par ASan** après un état corrompu (`NstApu.cpp:3092`). Environ 3 fois plus lent que FCEUmm sous Windows, 2,5 fois sur émulateur (frame médiane) ; rollback peu réaliste. Pas de mappers 111/218. |
| C. QuickNES `26bb785` | GPL-2.0 (le LGPL ne couvre qu'une partie) | Le plus rapide (rollback 0,74 ms sur desktop). | **3 octets non initialisés dans chaque état** (hash brut non déterministe, fuite mémoire vers le pair). Pas de mappers 28/111/218. Pas de voie LGPL propre. |
| D. agnes `0e4220b` | MIT | Seule licence permissive. | Mappers 0/1/2/4 seulement, pas de libretro, maintenance minimale. **Catalogue homebrew moderne impossible.** |
| E. MesenCE `7756516` | GPL-3.0 | Précision et couverture maximales. | Base multi-système lourde, non compilée en P00, GPL-3.0. |
| F. Moteur propriétaire écrit en interne | Propriétaire | Code fermé possible. | Des mois de développement et un risque de précision : hors budget et contraire au principe « réutiliser un moteur mature » de l'audit. |

## Preuves et limites
- Preuves : `docs/reports/evidence/P00/*.json`, `asan_fuzzstate_windows.txt`, `quicknes_state_padding.txt`, `alignment_16kb.txt`.
- Pas encore démontré :
  - déterminisme sur ARM64 physique (aucun appareil, BLOCKED) ;
  - précision CPU/PPU/APU par suites de tests (P02) ;
  - performance sur téléphone.
- Ce document n'est pas un avis juridique.

## Décision proposée
1. **Moteur : FCEUmm, commit `fb919fb6fa881aaa6279b765d480220579e5c606`**, intégré par l'API libretro (C ABI stable, MIT pour `libretro.h`) derrière le port `EmulatorPort`. Nestopia est l'alternative documentée.
2. **Licence de l'application : GPL compatible.** Proposition : le code RetroDuo sous **GPL-3.0-or-later**, avec le code source complet correspondant publié pour chaque version distribuée. Conséquences acceptées si l'ADR est approuvé :
   - n'importe qui peut forker l'application, y compris en retirant le Premium cosmétique ;
   - la valeur protégée reste la **marque** (non couverte par la GPL), le **catalogue licencié** (sous ses propres licences ; statut d'œuvres séparées à confirmer par le juriste), l'UX et la distribution Store ;
   - le dépôt public ne doit contenir ni secret ni ROM non redistribuable.
3. **Obligations techniques liées** :
   - enveloppe d'état RetroDuo signée/hachée avant tout `retro_unserialize` ;
   - options du cœur figées (ADR-005) ;
   - fuzzing du chargeur d'état en P02/P10 ;
   - avis de licence et SBOM dans l'application.

## Risque juridique bloquant à lever avant P01 : GPL et bibliothèques Google propriétaires
L'architecture prévue embarque des bibliothèques Google non libres dans le même APK que le cœur GPL : `play-services-nearby` (ADR-003) et Play Billing (achat Premium, F12). La FSF indique qu'un programme GPL ne peut être lié à une bibliothèque non couverte par l'exception « bibliothèque système » qu'avec une permission des titulaires de droits ([FSF Licensing Lab FAQ](https://www.fsf.org/blogs/licensing/licensing-and-compliance-lab-the-most-frequently-asked-frequently-asked-questions), [GPL FAQ](https://www.gnu.org/licenses/gpl-faq.html), à relire par le juriste). SwiftUp peut accorder cette permission pour son propre code, pas pour celui des nombreux contributeurs de FCEUmm.

Faits, versions, textes applicables et questions : `docs/p00/08_DOSSIER_JURISTE.md`.

Options à soumettre au juriste. **(a) seule laisse Billing dans l'APK, et (b) seule y laisse Nearby** : elles peuvent devoir être combinées.

| Option | Effet |
|---|---|
| (a) Transport sans GMS, par API du framework Android (LocalOnlyHotspot + sockets, Wi-Fi Direct, Bluetooth RFCOMM) | Pas de bibliothèque Nearby dans l'APK ; statut de ces API au regard de la GPL à confirmer par le juriste. Bonus : appareils sans GMS (Huawei) couverts. |
| (b) Premium vendu comme application payante distincte (« clé ») | Pas de Billing Library dans l'APK GPL. |
| (c) Avis juridique formel validant l'exception système pour ces bibliothèques | Le choix de Nearby et de la Billing Library devient possible. |
| (d) Renoncer au Premium | Simplifie, mais change le modèle économique. |

**Tant que cette question n'est pas tranchée, ADR-003 garde « sans Internet » comme promesse mais n'arrête pas la technologie (Nearby ou API framework).**

## Migration / rollback / critères de réévaluation
- Le port `EmulatorPort` et l'API libretro permettent de changer de cœur sans toucher au domaine. Un changement de cœur casse la compatibilité des sauvegardes et du netplay : il faut un `core_id`/build dans F06 et ADR-005.
- Réévaluer si : FCEUmm diverge sur ARM64, la précision P02 est insuffisante, le juriste refuse la voie GPL, ou un moteur permissif mature apparaît.
- Mise à jour du commit : uniquement par ADR, avec les tests D1–F1 rejoués sur la matrice d'appareils.

## Approbation
- [ ] Propriétaire : moteur FCEUmm `fb919fb` — date / signature :
- [ ] Propriétaire : application distribuée sous GPL-3.0-or-later, source publique — date / signature :
- [ ] Juriste : compatibilité GPL ↔ GMS Nearby / Play Billing, ou option (a)/(b) retenue — date / référence :
