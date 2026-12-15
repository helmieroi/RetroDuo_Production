# RetroDuo — Production V1 | SwiftUp Solutions

**Date : 2026-12-15 — Dossier de conception, pas un produit déjà testé.**

Objectif : livrer une seule application Android V1.0 commerciale, stable, utilisable sans Internet, avec NES solo et multiplayer à deux téléphones. Les étapes sont des jalons internes et non des versions publiques ou des prototypes jetables. La décision de publier appartient au propriétaire du produit.

## Démarrage

1. Copier le dossier dans le dépôt, par exemple sous `planning/retroduo/` (ou conserver ses chemins relatifs).
2. Lire `docs/00_AUDIT_COMPLET.md`, `docs/01_SPECIFICATIONS_V1.md` et `docs/02_ARCHITECTURE.md`.
3. Donner à l'agent `AGENTS.md` puis **uniquement** le fichier de la phase active. Chaque phase contient un prompt autonome avec garde-fous et critères de sortie.
4. Commencer par `phases/00_CADRAGE_ET_DECISIONS.md`. Les preuves techniques sont produites dans le code destiné à la production, derrière des flags internes si nécessaire.
5. Faire relire chaque phase, compléter le rapport de validation et le registre, puis autoriser explicitement le passage à la suivante. Ne jamais transformer un test non exécuté en PASS.
6. Ne pas demander à un agent de réaliser les 13 phases dans une seule session. Pour reprendre, lui fournir le dernier rapport et le SHA Git de référence.

## Ordre des phases

| Phase | Mission | Dépendances |
|---|---|---|
| 00 | Cadrage, licences, faisabilité et choix bloquants | — |
| 01 | Fondation Flutter/native, CI, architecture | 00 |
| 02 | Moteur NES, rendu, audio, entrées | 01 |
| 03 | Bibliothèque, ROMs, catalogue et sauvegardes | 02 |
| 04 | Transport local et appairage sécurisé | 01, 03 |
| 05 | Protocole, sessions et lockstep | 02, 04 |
| 06 | Réactivité, rollback si nécessaire, resync et reconnexion | 05 |
| 07 | UX premium, accessibilité, internationalisation | 03, 06 |
| 08 | Tournois locaux, profils et statistiques | 07 |
| 09 | Premium, confidentialité et contenu Store | 07, 08 |
| 10 | Hardening sécurité, performance et QA réelle | 09 |
| 11 | Release candidate, Google Play testing | 10 |
| 12 | Publication contrôlée et exploitation | 11 |

## Documents transversaux

- `AGENTS.md` : contrat permanent des agents IA.
- `MASTER_PROMPT_ORCHESTRATEUR.md` : démarrage, reprise, audit de phase.
- `docs/00_AUDIT_COMPLET.md` : audit consolidé et rectifié.
- `docs/01_SPECIFICATIONS_V1.md` : périmètre contractuel et règles métier.
- `docs/02_ARCHITECTURE.md` : interfaces, limites, organisation.
- `docs/03_PROTOCOLE_NETPLAY.md` : contrat réseau initial à figer après validation.
- `docs/04_TESTS_ET_RELEASE_GATES.md` : matrice QA, mesure et critères de sortie.
- `docs/05_ROADMAP_ET_BUDGET.md` : ordre, charge, commercialisation.
- `docs/06_LICENCES_SECURITE_STORE.md` : conformité, menaces et sources.
- `docs/07_REGISTRE_AVANCEMENT.md` : état initial et trace des décisions.
- `templates/` : rapports de phase, ADR, ticket, revue, fiche de test et release.

## Choix explicités

Android-first, Flutter + runtime natif C/C++, deux joueurs par partie, catalogue légal et pas de serveur de jeu. Tournois amicaux (matchs à deux, organisés successivement) et Premium sont retenus pour la V1; pas de publicité intégrée au lancement afin de limiter SDK et risques. Bluetooth strict et Nearby sont distingués : Nearby peut utiliser le Wi-Fi; si Bluetooth seul est contractuel, il doit faire l'objet d'une preuve physique avant validation du périmètre. Le nom RetroDuo est provisoire. La licence du moteur, le catalogue, le nom et les versions de dépendances restent à valider; aucune prétention à une conformité juridique ou technique déjà obtenue.
