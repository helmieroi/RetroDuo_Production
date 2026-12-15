# Registre d'avancement

État production : NO-GO. Phase active : **P00, BLOCKED** en attente de décisions et de moyens du propriétaire (voir `docs/reports/RAPPORT_P00_AUDIT_G00.md` §12).

| Phase | État | SHA | Rapport | Gate | Approbation humaine |
|---|---|---|---|---|---|
| P00 | **BLOCKED** | `1cacc33` (base `a408e5d`), audité sur `feature/retroduo-p00-audit-g00` | `docs/reports/RAPPORT_P00.md`, `docs/reports/RAPPORT_P00_AUDIT_G00.md` | G00 BLOCKED (droits, transport/ARM64, revue GPL, approbations) | — |
| P01 | NOT STARTED | — | — | NOT RUN | — |
| P02 | NOT STARTED | — | — | NOT RUN | — |
| P03 | NOT STARTED | — | — | NOT RUN | — |
| P04 | NOT STARTED | — | — | NOT RUN | — |
| P05 | NOT STARTED | — | — | NOT RUN | — |
| P06 | NOT STARTED | — | — | NOT RUN | — |
| P07 | NOT STARTED | — | — | NOT RUN | — |
| P08 | NOT STARTED | — | — | NOT RUN | — |
| P09 | NOT STARTED | — | — | NOT RUN | — |
| P10 | NOT STARTED | — | — | NOT RUN | — |
| P11 | NOT STARTED | — | — | NOT RUN | — |
| P12 | NOT STARTED | — | — | NOT RUN | — |

## Décisions
| ADR | Sujet | Statut |
|---|---|---|
| ADR-001 | Moteur/commit/licence et modèle commercial | PROPOSED : FCEUmm `fb919fb`, app GPL-3.0-or-later, revue juridique GPL ↔ GMS/Billing requise |
| ADR-002 | Android minSdk, ABI, versions | PROPOSED : minSdk 26, target 36, arm64-v8a + x86_64 |
| ADR-003 | Offline vs Bluetooth-only, transport | Promesse « sans Internet » ACCEPTED (2026-12-15) ; technologie OPEN |
| ADR-004 | Scheduler, interface native, codec/protocole | À ouvrir (P01/P05) |
| ADR-005 | Format de sauvegarde, état canonique, déterminisme | À ouvrir (P02) ; entrées P00 : enveloppe obligatoire, options du cœur figées |
| ADR-006 | Rollback ou lockstep optimisé | À ouvrir (P06) ; entrées P00 : coût rollback mesuré sur PC seulement |
| ADR-007 | Entitlement et validation achat | À ouvrir (P09) ; dépend de la revue GPL |
| ADR-008 | Droits catalogue, marque, Store | PROPOSED, BLOCKED (0 autorisation ; candidat coop : Thwaite, musique à clarifier) |

## Journal
| Date | Phase | Décision/risque | Responsable | Preuve | Statut |
|---|---|---|---|---|---|
| 2026-12-15 | P00 | Dossier initial, hypothèses non approuvées | Product owner | Audit | OPEN |
| 2026-12-15 | P00 | GO P00 avec défauts : git local, branche P00, évaluation GPL + LGPL/permissif, promesse « sans Internet » | Product owner | Conversation de lancement | ACCEPTED |
| 2026-12-15 | P00 | Aucun moteur permissif mature : le choix réaliste impose une app GPL | Agent | `docs/p00/01_EVALUATION_MOTEURS.md` | À APPROUVER |
| 2026-12-15 | P00 | Risque GPL ↔ bibliothèques Google propriétaires (Nearby, Billing) | Propriétaire + juriste | ADR-001 | OPEN (P0 projet) |
| 2026-12-15 | P00 | Aucun jeu coop sous licence claire identifié | Propriétaire | `docs/p00/02_CATALOGUE_ET_DROITS.md` | **REMPLACÉ** par l'audit : voir la ligne Thwaite |
| 2026-12-15 | P00 | Aucun téléphone : ARM64 et transport non démontrés | Propriétaire | `adb devices` vide | OPEN (P0 projet) |
| 2026-12-15 | P00 | Défauts amont : QuickNES (padding non initialisé), Nestopia (OOB APU) | Agent | `docs/reports/evidence/P00/` | DOCUMENTÉ |
| 2026-12-15 | P00 | Audit de clôture et revue indépendante : verdict BLOCKED confirmé, rapport P00 corrigé | Agent | `docs/reports/RAPPORT_P00_AUDIT_G00.md` | À RELIRE |
| 2026-12-15 | P00 | Thwaite identifié comme candidat coop (GPL-3.0-or-later) ; musique inspirée d'Animal Crossing | Propriétaire + juriste | `docs/p00/02_CATALOGUE_ET_DROITS.md` | OPEN (P0 projet) |
| 2026-12-15 | P00 | Interblocage sonde ↔ choix du transport : autorisation de sonde demandée (RD-008) | Propriétaire | `docs/p00/06_PROCEDURE_TRANSPORT_DEUX_TELEPHONES.md` | OPEN (P0 projet) |
| 2026-12-15 | P00 | 12 fichiers FCEUmm sans mention « GPL 2 ou ultérieure » | Juriste | `docs/p00/08_DOSSIER_JURISTE.md` | OPEN |
