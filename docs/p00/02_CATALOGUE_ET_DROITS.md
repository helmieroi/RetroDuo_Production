# P00 — Catalogue : inventaire des droits

Collecte du 2026-12-15, **corrigée le même jour par l'audit G00** (voir « Corrections » en fin de document). **Aucune autorisation écrite n'est obtenue à ce jour.** Ce document n'est pas un avis juridique.

Exigences (spec 01) : 3 jeux au minimum, dont au moins 1 coopératif et 1 compétitif à deux joueurs, avec un mapper géré par le moteur.

## 1. Candidats prioritaires

| Jeu (auteur) | Deux joueurs | Licence publiée par l'auteur | Points à régler avant usage |
|---|---|---|---|
| **Thwaite** v0.04 (Damian Yerrick) | **Coopératif simultané** : « a 2-player cooperative game » ([manuel](https://github.com/pinobatch/thwaite-nes/blob/v0.04/USAGE.html)) | GPL-3.0-or-later | Musique décrite par l'auteur comme inspirée d'**Animal Crossing** (`docs/tech_notes.html`). Concept attribué à Atari. Code source à fournir |
| **RHDE: Furniture Fight** v0.07 (Damian Yerrick et coauteurs) | Compétitif simultané : « for two players » | Texte permissif « GNU All-Permissive » ([LICENSE.txt](https://github.com/pinobatch/rhde-nes/blob/v0.07/LICENSE.txt)) | Musique de « The Eighth Bit and an anonymous contributor » : accord des musiciens à établir. NovaSquirrel figure parmi les coauteurs (voir §3) |
| **Concentration Room** v0.02a (Damian Yerrick) | Compétitif **au tour par tour** | GPL-3.0-or-later, avec exception autorisant les copies exactes sans code source ([README](https://github.com/pinobatch/croom-nes/blob/v0.02a/README.md)) | Police du menu inspirée d'Apple Chicago et logo en « Wasted Collection », d'après l'auteur : droits à confirmer |
| **Super Tilt Bro.** v2.6 (Sylvain Gadrat) | Compétitif simultané | WTFPL dans le fichier [LICENSE](https://github.com/sgadrat/super-tilt-bro/blob/master/LICENSE) | Au moins un morceau sous « © 2025 Liam Zaffora-Reeder », sans licence. Personnages de tiers (Kiki, Pepper, Sinbad, VGSage, Sunny). Version PAL seulement |

## 2. Fichiers officiels vérifiés

Les ROM ont été téléchargées depuis les pages des auteurs, hors du dépôt. Chargement testé avec FCEUmm et le harnais P00 (`docs/reports/evidence/P00/audit_g00_log.txt`).

| Jeu | Fichier et source | Mapper | Chargement FCEUmm | SHA-256 |
|---|---|---|---|---|
| Thwaite | [thwaite.nes](https://github.com/pinobatch/thwaite-nes/releases/download/v0.04/thwaite.nes) | 0 | OK | `a2df24d9c9f72e56c2fdc4c703becc47a5700ad0158da8208247635ebeb3779c` |
| RHDE | [rhde.nes](https://github.com/pinobatch/rhde-nes/releases/download/v0.07/rhde.nes) | 0 | OK | `b2c4748a5b3651e393572046daf126213653b58b55472cdfdf4b863834dd0241` |
| Concentration Room | [croom.nes](https://github.com/pinobatch/croom-nes/releases/download/v0.02a/croom.nes) | 0 | OK | `2ce17df1ad66a8a0533c0a8739f5b5ebe275c264924bbe350c42c5ac0394f20e` |
| Super Tilt Bro., fichier seul | `Super_Tilt_Bro_(E).nes` sur [itch.io](https://sgadrat.itch.io/super-tilt-bro) | 2 (sous-mapper 1) | OK | `847155bb712e474f71554174c9d9ed402bf651b13ff1e4afc9a42ec69cd03d8d` |
| Super Tilt Bro., archives Windows/Linux | `super_tilt_bro_(E).nes` | 682 | **Échec : mapper non géré** | `d07f2d1937a0edd6a945174c93ca5683eeedd20c35a5e6cb488e6629f4bc094b` |

« OK » signifie que la ROM se charge et se rejoue à l'identique sur 20 000 frames. **Aucune partie n'a été jouée, ni à un ni à deux joueurs.**

## 3. Écartés ou en attente

| Jeu | Raison |
|---|---|
| Squirrel Domino (NovaSquirrel) | Code sous zlib, mais l'auteur demande : « please don't reuse the background graphics for other projects ». Pas de coop trouvé |
| Double Action Blaster Guys et Big City Sliding Blaster (NovaSquirrel) | Coop annoncé, mais l'auteur écrit depuis décembre 2026 : « **Do not involve this game with AI-assisted projects.** » RetroDuo est développé avec des agents IA : écartés |
| Miroh Jr. | Coop, mais éléments graphiques et sonores réservés par trois auteurs |
| Lantern Moth | Coop annoncé, aucun fichier de licence |
| Spacegulls, Micro Mages (Morphcat) | Commerciaux ; licence à négocier |
| Zap Ruder | Exige deux pistolets optiques |
| Alter Ego | L'auteur n'a pas pu poser de licence, d'après le fil NESdev |
| LAN Master, Lawn Mower | Solo. CC0 à confirmer à la source |

La recherche de jeux coop n'est pas exhaustive.

## 4. Ce qui reste bloqué

- **Le critère G00 « preuves de droits » reste BLOCKED.** Un candidat existe désormais pour chaque rôle, mais chacun a au moins un point de droits ouvert.
- **Quelle preuve suffit ?** Ce document exigeait une autorisation écrite pour chaque jeu. ADR-008 accepte aussi « le fichier de licence au commit/version ». Le propriétaire doit trancher, après avis du juriste.
- **Solution de repli pour le coop** si Thwaite échoue : commander un jeu original, ou négocier une licence commerciale. Retirer le coop du lancement exige une décision écrite (spec 01).

Les demandes préparées sont dans `02c_DEMANDES_PAR_JEU.md`. **Aucune n'est envoyée.**

## 5. Corrections apportées par l'audit

| Affirmation initiale | Constat |
|---|---|
| Aucun jeu coop sous licence claire | Inexact : le manuel de Thwaite décrit un mode coopératif à deux, sous GPL-3.0-or-later |
| Super Tilt Bro. hors réseau = mapper 30 | Le fichier gratuit actuel est en mapper 2. La version 30 est une autre configuration de compilation |
| Super Tilt Bro. : éléments « all rights reserved » | D'après l'enquête, cette mention vise le Supporter Pack payant. À confirmer par l'auteur |
| Concentration Room : « fournir la source de la ROM » | L'auteur dispense de source les copies exactes |
| Concentration Room : « compatible avec un APK GPL » | Conclusion juridique retirée ; question 9 du dossier juriste |
