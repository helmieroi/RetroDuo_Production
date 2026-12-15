# ADR-008 — Catalogue, preuves de droits, marque et contenus Store
Statut : **PROPOSED — BLOCKED** (aucune autorisation écrite obtenue)
Date : 2026-12-15 / phase : P00 / SHA base : `a408e5d`

## Contexte
La spec 01 exige 3 à 5 jeux autorisés, dont au moins 1 coopératif et 1 compétitif à deux joueurs, sans ROM commerciale ni marque non licenciée.

## Décision proposée
1. **Règle de preuve** : un jeu n'entre dans le build que si le dossier `docs/licenses/catalogue/<jeu>/` contient :
   - l'autorisation écrite ou le fichier de licence au commit/version (**à trancher** : le fichier de licence suffit-il sans accord écrit ?) ;
   - la ROM exacte (SHA-256) ;
   - le périmètre (code, assets, nom, captures) ;
   - l'attribution attendue ;
   - le mapper vérifié par le harnais P00.
2. **Shortlist** (`docs/p00/02_CATALOGUE_ET_DROITS.md`) :

   | Rôle | Jeu |
   |---|---|
   | Coopératif | Thwaite (GPL-3.0-or-later ; musique à clarifier) |
   | Compétitif | RHDE: Furniture Fight (licence permissive ; musique à clarifier) |
   | Compétitif | Concentration Room (GPL-3.0-or-later avec exception ; tour par tour) |
   | Compétitif | Super Tilt Bro. (WTFPL ; musiques et personnages à autoriser ; PAL) |

   Proposition de secours si Thwaite n'aboutit pas : commander un jeu coop original à deux joueurs, propriété SwiftUp.
3. **Marque « RetroDuo »** : nom provisoire. Recherche d'antériorité NOT RUN :
   - INNORPI (Tunisie) ;
   - WIPO Global Brand Database, EUIPO, USPTO ;
   - recherche Google Play.

   À faire par le propriétaire ou le juriste avant les assets Store de P09.
4. **Contenus Store** : captures uniquement de jeux autorisés et de l'UI RetroDuo. Aucune marque Nintendo, « NES » seulement à titre descriptif selon l'avis du juriste.

## Preuves
Inventaire daté avec sources : `docs/p00/02_CATALOGUE_ET_DROITS.md`. Aucune preuve de droits obtenue (BLOCKED).

## Approbation
- [ ] Propriétaire : shortlist et budget de licence ou de commande d'un jeu coop — date / signature :
- [ ] Autorisations écrites reçues (≥ 3 jeux, dont coop et compétitif) — références :
- [ ] Recherche de marque — résultat :
