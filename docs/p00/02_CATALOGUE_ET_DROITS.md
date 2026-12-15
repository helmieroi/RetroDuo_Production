# P00 — Catalogue autorisé : inventaire des droits

Date de collecte : 2026-12-15. **Aucun droit n'est acquis à ce jour.** Une licence publique sur le code d'un jeu ne couvre pas automatiquement les graphismes, la musique, les personnages ou le nom. Chaque jeu retenu exige une **autorisation écrite** de l'auteur, couvrant la redistribution commerciale dans une application qui contient un achat, l'usage du nom et des captures sur le Store, et l'attribution attendue.

Exigences (spec 01) :
- 3 à 5 jeux visés, minimum 3 ;
- au moins **1 coopératif** et **1 compétitif** à deux joueurs ;
- mapper supporté par le moteur retenu (ADR-001 : FCEUmm, mappers 28/30/111/218 inclus).

## Candidats examinés

| Jeu | Auteur | Mode 2J (source) | Licence constatée (source, date) | Mapper | Statut / action |
|---|---|---|---|---|---|
| **Super Tilt Bro.** | sgadrat | 1–2 joueurs, multijoueur local, tag « Versus » ([itch.io](https://sgadrat.itch.io/super-tilt-bro), v2.6 du 2026-01-31) | **Code : WTFPL** (fichier [LICENSE](https://raw.githubusercontent.com/sgadrat/super-tilt-bro/master/LICENSE), lu le 2026-12-15). **Assets : non précisé** ; commentaire de l'auteur : bande-son « mostly CC-BY », autres éléments « all rights reserved ». | ROM (E) : « requires RAINBOW mapper » d'après le README, mais « mapper 30 » d'après un commentaire de l'auteur (contradiction). Une build « no_network_unrom » existe. | **Candidat compétitif n°1.** Demander une autorisation écrite couvrant code et assets et confirmer la build hors réseau (mapper 30). Le mapper RAINBOW n'est pris en charge par aucun cœur évalué. |
| **RHDE: Furniture Fight** (version 32K) | Damian Yerrick | « A 2-player battle » ([pineight.com/nes](http://pineight.com/nes/)) | « GNU All-Permissive » ([fil NESdev 2013–2019](https://nesdev.nes.science/f22/t10404.xhtml), libellé abrégé du posteur) | non vérifié | **Candidat compétitif n°2.** Vérifier le fichier de licence de l'archive source et le mapper, puis demander une confirmation écrite. |
| **Concentration Room** | Damian Yerrick | Mode « 1P vs. 2P » ([wiki NESdev](https://www.nesdev.org/wiki/User:Tepples/Concentration_Room), 2023-03-18) | « GNU General Public License, version 3 or later » (même page) | non vérifié | Candidat compétitif (jeu de mémoire). Compatible avec un APK GPL ; fournir la source de la ROM. |
| **Thwaite** | Damian Yerrick | non indiqué sur les pages lues | « GNU GPL » (fil NESdev) | non vérifié | À vérifier : un mode 2 joueurs coopératif est possible mais **non confirmé**. |
| **Squirrel Domino** | NovaSquirrel | 1–2 joueurs (résultat de recherche itch.io) | Code « zlib » (listing itch.io), assets non vérifiés | non vérifié | À vérifier : coop ou versus, licence des assets. |
| Spacegulls / Micro Mages | Morphcat Games | coop (non vérifié sur page officielle) | Commerciaux, aucune licence publique | — | Licence commerciale à négocier ; coût hors budget actuel probable. |
| LAN Master, Lawn Mower | Shiru | non indiqué | « CC0 » (fil NESdev) | non vérifié | Utilisable pour le solo si le CC0 est confirmé à la source. |
| Zap Ruder | Damian Yerrick | 2 joueurs avec deux **Zappers** | « GNU All-Permissive » | — | **Exclu** : pistolet optique, incompatible avec l'écran tactile. |
| Alter Ego | Shiru / Denis | — | Le fil indique que l'auteur n'a pas pu poser de licence (« repros for personal use ») | — | **Exclu**. |

## Constat bloquant
- **Compétitif** : au moins deux pistes sérieuses (Super Tilt Bro., RHDE), plus Concentration Room.
- **Coopératif** : **aucun jeu coopératif à deux joueurs avec une licence claire n'a été confirmé.** L'exigence « au moins un jeu coop » de la spec 01 est donc **BLOCKED**.

Options pour le propriétaire :
1. Prospecter les studios homebrew commerciaux (Morphcat, Broke Studio, etc.) pour une licence payante. Le budget « contenu légal 0–1000 DT » risque d'être insuffisant.
2. **Commander un jeu original coopératif à deux joueurs** (NES homebrew, mapper 0/30). RetroDuo en posséderait les droits, ce qui crée aussi un différenciateur exclusif. À chiffrer.
3. Changer le périmètre (pas de coop au lancement). Interdit sans décision écrite (spec 01).

## Modèle de demande d'autorisation
Fichier joint : `docs/p00/02b_MODELE_DEMANDE_LICENCE.md`. Ce n'est pas un contrat ; à faire relire par le juriste.

## Sources (consultées le 2026-12-15)
- https://github.com/sgadrat/super-tilt-bro et https://raw.githubusercontent.com/sgadrat/super-tilt-bro/master/LICENSE
- https://sgadrat.itch.io/super-tilt-bro
- https://nesdev.nes.science/f22/t10404.xhtml (archive 2019 du fil NESdev « Games that can be reproduced and sold »)
- https://www.nesdev.org/wiki/User:Tepples/Concentration_Room et https://www.nesdev.org/wiki/Projects
- http://pineight.com/nes/
- https://novasquirrel.itch.io/squirrel-domino (résultat de recherche, non ouvert)
- https://morphcatgames.itch.io/spacegulls (résultat de recherche, non ouvert)
