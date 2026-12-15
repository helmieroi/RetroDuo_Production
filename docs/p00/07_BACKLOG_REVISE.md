# P00 — Backlog révisé et rebaseline

Date : 2026-12-15. Les estimations sont en jours-personne d'un développeur senior à temps plein. Ce sont des enveloppes, pas des engagements.

## Bloquants G00 (propriétaire)

| ID | Priorité | Élément | Responsable | Dépend de |
|---|---|---|---|---|
| RD-001 | P0 | Approuver ou refuser ADR-001 (FCEUmm `fb919fb` + application sous GPL-3.0-or-later) | Propriétaire | RD-002, RD-010 |
| RD-002 | P0 | **Revue juridique GPL ↔ Nearby/Play Billing** (dossier `08_DOSSIER_JURISTE.md`) | Propriétaire + juriste | — |
| RD-003 | P0 | Obtenir ≥ 3 autorisations écrites dont **1 coop** et 1 compétitif, ou décider la commande d'un jeu coop original. Brouillons : `02c_DEMANDES_PAR_JEU.md` | Propriétaire | Relecture du juriste |
| RD-004 | P0 | Fournir 2 téléphones physiques de marques différentes (slots D3/D4) | Propriétaire | — |
| RD-008 | P0 | Autoriser ou refuser une sonde de transport interne, non distribuée, sur des transports nommés (ne vaut pas choix d'ADR-003) | Propriétaire | — |
| RD-005 | P1 | Approuver ADR-002 (minSdk 26, arm64-v8a + x86_64) et les métriques de `05_*` | Propriétaire | — |
| RD-006 | P2 | Recherche de marque « RetroDuo » | Propriétaire / juriste | — |
| RD-007 | P2 | Libérer ≥ 20 Go sur le disque C: avant P01 (91 % plein, 33 Go libres) | Propriétaire | — |
| RD-009 | P2 | Confirmer le compte Play Console (type, accès) et fournir les données de marché qui fondent minSdk 26 | Propriétaire | — |

## Travaux techniques restants de P00 (dès RD-004)

| ID | Priorité | Élément | Charge |
|---|---|---|---|
| RD-013 | P1 | Corriger l'outillage P00 (possible sans téléphone) : création du dossier de build, code de sortie du contrôle 16 Ko, F1 incomplet signalé, `compare` qui lit les verdicts, état NOT RUN, SHA et état Git fiables | 0,5–1 j |
| RD-010 | P0 | Partie A de la procédure 06 : déterminisme et bench ARM64 sur 2 téléphones | 0,5 j |
| RD-011 | P0 | Sonde transport (après RD-008, sur les transports autorisés) + partie B | 3–5 j |
| RD-012 | P1 | Benchmark pratique des concurrents (`03_*`) | 1 j |

## Nouveaux éléments issus des constats P00 (à planifier dans les phases indiquées)

| ID | Priorité | Phase | Élément | Charge |
|---|---|---|---|---|
| RD-020 | P1 | P02 | Enveloppe d'état RetroDuo (magic, version, core build, taille, SHA-256) + hash canonique ; refus systématique avant `retro_unserialize` | 2–3 j |
| RD-021 | P1 | P02 | Figer toutes les options du cœur (RAM init, région, palette, etc.) dans la config de session ; les inclure dans le `config_hash` de F06 | 1 j |
| RD-022 | P1 | P02/P10 | Fuzz guidé par couverture (libFuzzer/ASan, clang) du chargeur d'état et du chargeur iNES de FCEUmm ; patchs amont si défauts | 3–5 j |
| RD-023 | P1 | P02 | Suites de ROMs de précision CPU/PPU/APU dont la licence permet l'usage, avec résultats documentés | 2 j |
| RD-024 | P2 | P02 | Proposer en amont les correctifs QuickNES (`unused2`) et Nestopia (bornes APU) : contribution open source, pas bloquant si FCEUmm est retenu | 0,5 j |
| RD-025 | P1 | P01 | Réutiliser `tools/engine_eval` comme test de non-régression CI (D1/R1/X1 sur x86_64 + contrôle 16 Ko) | 1 j |

## Rebaseline
- **Engagement de charge indicatif inchangé : 12 à 20 semaines** à temps plein (doc 05).
- Ce sont désormais les **décisions externes**, et non la technique, qui fixent le chemin critique :
  - revue juridique (RD-002) ;
  - droits du catalogue, en particulier la musique de Thwaite (RD-003) ;
  - autorisation de la sonde (RD-008) ;
  - téléphones (RD-004).
- Si RD-003 aboutit à la commande d'un jeu coop original, prévoir un délai de production externe parallèle de plusieurs semaines, à chiffrer avec le prestataire.
- Le risque technique R1 (déterminisme) est **réduit** sur x86_64 (bit à bit entre deux compilateurs) mais **reste ouvert sur ARM64**.
