# Rapport de phase P00 — Audit de clôture et préparation de G00

- Date : 2026-12-15
- Agent : Claude (Opus 5.5) dans Claude Code
- Reviewer : sous-agent indépendant, en lecture seule, sans accès aux conclusions de l'agent. **La revue humaine reste requise.**
- Branche : `feature/retroduo-p00-audit-g00`, issue de `1cacc33`
- SHA avant : `1cacc33`. SHA après : aucun, modifications non commitées à la rédaction
- Gate précédent : aucun (P00)
- **Verdict P00 : BLOCKED, confirmé.** Aucun critère bloqué n'a changé d'état.

## 1. Mission et périmètre

Vérifier que les preuves de P00 soutiennent son verdict, corriger les écarts et préparer les décisions de G00. Aucune fonctionnalité, sonde ou modification d'outil n'a été réalisée. Aucun choix de moteur, de licence, de transport ou de Premium n'est approuvé. Personne n'a été contacté.

## 2. État initial

- Arbre Git propre, commit `1cacc33` présent en tête de `feature/retroduo-p00-cadrage`, aucun dépôt distant.
- Logs bruts locaux présents et identiques aux JSON commités.
- Aucun téléphone connecté.
- Disque C: : 33 Go libres sur 374, occupé à 91 %.

## 3. Changements

| Fichier | Raison |
|---|---|
| `docs/p00/08_DOSSIER_JURISTE.md` (nouveau) | Aucun dossier juridique dédié n'existait |
| `docs/p00/02c_DEMANDES_PAR_JEU.md` (nouveau) | Seul un modèle vierge existait. Deux brouillons, non envoyés |
| `docs/p00/02_CATALOGUE_ET_DROITS.md`, `02b_*` | Faits corrigés et vérifiés à la source ; modèle complété |
| `docs/p00/06_PROCEDURE_*` | La procédure échouait depuis un dépôt propre et ne définissait pas de verdict |
| `docs/p00/01_*`, `03_*`, `05_*`, `07_*` | Licences de FCEUmm, benchmark, fréquence, ordre et ajout d'actions |
| ADR-001, ADR-003, ADR-008 | Faits et renvois seulement. **Statuts et cases d'approbation inchangés** |
| `docs/reports/RAPPORT_P00.md` | Erratum et passages marqués « corrigé » |
| `docs/07_REGISTRE_AVANCEMENT.md` | SHA de P00, rapport d'audit, nouveaux risques |
| `docs/reports/evidence/P00/audit_g00_*` (nouveaux) | Preuves de l'audit |

## 4. ADR et alternatives

Aucune décision prise. ADR-001, 002 et 008 restent PROPOSED. Pour ADR-003, la promesse reste ACCEPTED et la technologie OPEN.

## 5. Traçabilité : exigences P00 → preuves → verdict

| Exigence | Preuve vérifiée | Verdict d'audit |
|---|---|---|
| Inventaire du dépôt et des outils | Git, SDK, NDK et `adb` recontrôlés | **DÉMONTRÉ** |
| Compte Store, marché | Aucune | **NOT RUN** (RD-009) |
| Au moins 2 moteurs comparés | 6 dépôts aux commits épinglés, sans modification | **DÉMONTRÉ** (exactitude d'émulation NOT RUN, prévue en P02) |
| Test headless et restauration d'état, x86_64 | Matrice reconstruite et rejouée : FCEUmm et Nestopia donnent les mêmes empreintes | **DÉMONTRÉ** pour FCEUmm. Image comparée sur la dernière frame seulement |
| Déterminisme entre compilateurs x86_64 | `compare` rejoué | **DÉMONTRÉ** pour FCEUmm et Nestopia |
| Alignement 16 Ko | 12 binaires reconstruits, 0x4000 | **DÉMONTRÉ**. Contrôle négatif : une ligne de commentaire, sans log |
| Exécution ARM64 | Compilation seulement | **NOT RUN**, bloqué par RD-004 |
| Robustesse du chargeur d'état | ASan rejoué : FCEUmm et QuickNES sans erreur, Nestopia en lecture hors limites à l'itération 1 984 | **DÉMONTRÉ** sur cet échantillon |
| Transport sur deux téléphones | Aucune | **BLOCKED** (RD-004, RD-008, RD-011) |
| Au moins 3 jeux autorisés | 4 candidats documentés, dont 1 coop. 0 autorisation | **BLOCKED** (RD-003) |
| Benchmark de 3 concurrents | 2 documentés, versions Play non vérifiées | **PARTIEL** ; pratique NOT RUN |
| ADR, threat model, matrice, métriques, backlog | Fichiers présents | **RÉDIGÉ**, approbations en attente |

## 6. Résultats réels

Arbre extrait de `1cacc33` et reconstruit hors du dépôt. Détail : `evidence/P00/audit_g00_log.txt` et `audit_g00_rebuild_windows.json`.

| Commande | Code | Résultat |
|---|---|---|
| Builds MSVC, MSVC+ASan, NDK | 0, 0, 0 | OK |
| `run_eval.py run`, Windows, 100 000 frames | 1 | 17 PASS, 1 FAIL (Nestopia F1), 3 MEASURED |
| `compare` P00 Windows ↔ reconstruction | 1 | FCEUmm et Nestopia IDENTICAL, QuickNES DIFF |
| ASan FCEUmm, QuickNES, Nestopia | 0, 0, 1 | Crash Nestopia reproduit |
| Procédure 06 partie A, version d'origine | 1 | Échec à la compilation |
| Procédure 06, étapes 2 et 3 corrigées | 0 | 6 binaires ARM64 |
| Procédure 06, étape 4 | 0 | Vérifiée avec un `adb` simulé, pas avec un téléphone |
| 4 ROM candidates dans FCEUmm | 0 | Chargées, rejouées à l'identique sur 20 000 frames. Aucune partie jouée. Pour RHDE et Concentration Room, le contrôle négatif n'a rien détecté : essai non concluant sur la prise en compte des entrées |

**NOT RUN pendant l'audit :** rejeu sur émulateur Android (logs existants relus), contrôle négatif 16 Ko, tout essai sur téléphone.

## 7. Écarts et risques

| ID | Prio | Écart | Responsable | Statut |
|---|---|---|---|---|
| A-01 | P1 | « Aucun jeu coop sous licence claire » était inexact : Thwaite est coopératif et sous GPL-3.0-or-later | Agent | Corrigé ; droits ouverts |
| A-02 | P1 | Interblocage : la sonde attendait le choix du transport, qui attendait la sonde | Propriétaire (RD-008) | **OUVERT** |
| A-03 | P1 | Procédure ARM64 inexécutable depuis un dépôt propre | Agent | Corrigé dans la procédure ; script inchangé (RD-013) |
| A-04 | P1 | Partie transport sans règle PASS/FAIL | Propriétaire (RD-005) | Règles proposées, à approuver |
| A-05 | P1 | 12 fichiers FCEUmm compilés sans mention « GPL 2 ou ultérieure » : 1 BSD, 1 GPL sans version, 10 sans licence indiquée | Juriste (RD-002) | **OUVERT** |
| A-06 | P1 | Demandes de licence non prêtes | Propriétaire (RD-003) | Brouillons faits ; champs et relecture ouverts |
| A-07 | P2 | Compteurs faux : les 3 mesures B1 étaient comptées comme PASS | Agent | Corrigé |
| A-08 | P2 | L'outillage peut donner un résultat trompeur : F1 incomplet en PASS, `compare` qui ignore les verdicts, contrôle 16 Ko toujours en code 0 | Agent (RD-013) | **OUVERT**, sans effet sur les résultats FCEUmm commités |
| A-09 | P2 | Les JSON de P00 citent `a408e5d`, qui ne contient pas l'outillage | Agent | Levé par la reconstruction depuis `1cacc33` (Windows) |
| A-10 | P2 | QuickNES D1 intermittent : FAIL en P00, PASS au rejeu | Agent | Documenté |
| A-11 | P2 | Le GO du propriétaire (ADR-003) n'a pas de trace dans le dépôt | Propriétaire | **OUVERT** |

Les P0 projet de P00 restent ouverts : R-P00-1 (GPL et bibliothèques Google), R-P00-2 (droits), R-P00-3 (téléphones).

## 8. Sécurité, licences, limites

- Aucune source tierce ni ROM de jeu ajoutée au dépôt. Les auteurs sont cités par leur nom publié et leur page de contact publique, sans adresse.
- Les faits juridiques sont sourcés, sans conclusion. Les pages de gnu.org n'ont été lues que partiellement : à relire en ligne.
- La liste des dépendances Google vient des fichiers POM, pas d'un projet Gradle réel.
- **Disque :** les plus gros postes liés au projet sont l'émulateur (10,7 Go), le SDK (6,1 Go), le cache Gradle (5,7 Go) et Flutter (2,4 Go). Suffisant pour la partie A (environ 1 Go). Espace à libérer avant P01. Aucun fichier du projet n'a été supprimé.

## 9. Revue indépendante

Le sous-agent confirme BLOCKED et jugeait le dossier initial inapte à fonder les décisions G00. Ses constats A-01 à A-06 ont été vérifiés par l'agent, puis traités comme indiqué au §7. Les corrections elles-mêmes n'ont pas eu de seconde revue.

## 10. Gate G00

| Critère | État | Manque |
|---|---|---|
| Moteur, commit et obligations approuvés | **BLOCKED** | Avis du juriste, ARM64, signature |
| Preuves de droits du catalogue | **BLOCKED** | 0 autorisation |
| Choix « sans Internet » approuvé | **FAIT**, trace à contresigner | Signature dans ADR-003 |
| Faisabilité moteur | **PARTIELLE** | ARM64 NOT RUN |
| Faisabilité transport | **BLOCKED** | Décision RD-008, sonde, téléphones |
| Périmètre et métriques approuvés | **EN ATTENTE** | Signature ADR-002 et `05_*` |

## 11. Reproduction et rollback

Commandes : `docs/p00/06_PROCEDURE_*` et `docs/p00/01_EVALUATION_MOTEURS.md` §7. Rollback : revenir à `feature/retroduo-p00-cadrage`, inchangée.

## 12. Actions pour lever G00, par priorité

| # | Action | Responsable | Dépend de | Critère d'acceptation |
|---|---|---|---|---|
| 1 | RD-002 : transmettre `08_DOSSIER_JURISTE.md` au juriste | Propriétaire, puis juriste | Forme sociale et pays à compléter (§2 du dossier) | Écrit daté répondant aux questions 1 à 5 et désignant les variantes acceptables |
| 2 | RD-004 : fournir 2 téléphones arm64 de marques différentes | Propriétaire | — | `adb devices` les liste, ABI `arm64-v8a` confirmée |
| 3 | RD-008 : autoriser ou refuser la sonde de transport | Propriétaire | — | Décision écrite nommant les transports |
| 4 | RD-003 : compléter, faire relire et envoyer les demandes | Propriétaire | Relecture du juriste | Preuves acceptées pour au moins 3 jeux, dont 1 coop et 1 compétitif |
| 5 | RD-010 : exécuter la partie A | Agent | 2 | Verdict PASS de la partie A, preuves archivées |
| 6 | RD-011 : écrire la sonde, exécuter la partie B | Agent | 2 et 3 | Au moins un transport en PASS |
| 7 | RD-005 : approuver ADR-002, les métriques et les règles de la partie B | Propriétaire | Avant 6 pour les règles de la partie B | Cases signées et datées |
| 8 | RD-001 : décider ADR-001, puis la technologie d'ADR-003 | Propriétaire | 1, 5 et 6 | Cases signées et datées |

Les actions 1 à 4 peuvent démarrer en parallèle. **P01 ne doit pas démarrer avant la levée de G00.**
