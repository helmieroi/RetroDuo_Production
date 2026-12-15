# P00 — Benchmark concurrents (partie documentaire)

Date : 2026-12-15. **Partie pratique (installation → premier jeu, connexion à deux appareils, reconnexion, stabilité) : BLOCKED, aucun téléphone.** Les fiches Google Play n'ont pas pu être lues automatiquement : version, date, prix, installations et note ne sont **pas vérifiés**. Rien n'est complété de mémoire.

**Écart avec P00 (trois concurrents exigés) :** seuls Lemuroid et RetroArch ont des données. Le troisième, Nostalgia.NES, n'en a aucune : le compléter ou le remplacer (RD-012).

| Concurrent | Faits vérifiés (source) | Multijoueur deux appareils | Non vérifié |
|---|---|---|---|
| **Lemuroid** | Open source **GPL-3.0**, basé sur libretro, NES via **FCEUmm**, distribué sur F-Droid et Google Play. Fonctionnalité listée : « Local multiplayer » ([README GitHub](https://github.com/Swordfish90/Lemuroid)) | Le README ne mentionne ni netplay, ni Wi-Fi, ni jeu sur deux appareils ; « Local multiplayer » n'est pas détaillé | Version Play, date, note ; nature exacte du multijoueur local |
| **RetroArch** | La version Google Play « has not been updated for years due to Play Store policy changes ». Le guide recommande le sideload ou F-Droid (build stable citée : 1.22.2) ([guide libretro, maj 2026-10-22](https://docs.libretro.com/guides/install-android)). Netplay : salon local possible sur le réseau domestique, hôte en TCP 55435, même cœur et même contenu exigés des deux côtés ([FAQ netplay libretro](https://github.com/libretro/docs/blob/master/docs/guides/netplay-faq.md)) | Netplay via réseau IP (routeur ou relais), pas de découverte ni d'appairage hors ligne intégrés | Version et état actuels sur Play (sources secondaires contradictoires) |
| **Nostalgia.NES** | Le domaine nostalgiaemulators.com sert désormais un contenu sans rapport (site de jeux d'argent) : **source officielle introuvable, ne pas la citer** | — | Toutes les fonctionnalités, le prix et les dates |

## Lecture pour le positionnement (hypothèses à confirmer en pratique)
- RetroArch fait du netplay sur IP, mais il faut un réseau et une configuration ; sa version Play est déconseillée par l'éditeur lui-même.
- Lemuroid utilise le même cœur que celui proposé en ADR-001. Le différenciateur RetroDuo ne sera donc **pas** l'émulation mais :
  - l'appairage guidé sans Internet ;
  - le catalogue légal immédiatement jouable ;
  - les tournois locaux.
- Aucune affirmation « meilleur que X » n'est autorisée avant le benchmark pratique.

## Protocole pratique (à exécuter dès que deux téléphones sont disponibles)
Pour chaque application, sur deux téléphones avec le Wi-Fi sans WAN puis en mode avion avec les radios réactivées :
1. Temps installation → premier jeu.
2. Import d'une ROM autorisée.
3. Tentative de partie à deux appareils.
4. Coupure et reprise.
5. Permissions demandées.
6. Prix et achats intégrés.
7. Avis récents.

Noter version, date, modèle d'appareil et captures autorisées. Gabarit : `templates/FICHE_TEST.md`.
