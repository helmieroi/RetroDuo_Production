# P00 — Threat model initial

Date : 2026-12-15. Base : doc 06 § Threat model, complété par les constats techniques de P00. À réviser en P04 (transport), P05 (protocole) et P10 (hardening).

## Actifs
- ROMs autorisées et leurs preuves de droits.
- Sauvegardes (SRAM, états).
- Session et epoch.
- Entrées et résultats de match.
- Entitlement Premium.
- Logs.
- Clés de signature et secrets CI.
- Appareil de l'utilisateur.

## Frontières de confiance
1. Fichier importé (SAF) → parseur ROM/iNES natif.
2. **Pair réseau → décodeur protocole → `retro_unserialize`**. C'est la frontière la plus exposée, voir T3.
3. Dart ↔ natif (FFI) et Kotlin ↔ natif (JNI).
4. Stockage local (SQLite + fichiers) ↔ crash ou coupure.
5. SDK tiers (Google Play Services, Billing) ↔ données.
6. Chaîne de build (dépendances, CI, signature).

## Menaces et mesures

| ID | Menace | Constat P00 | Mesure exigée | Phase |
|---|---|---|---|---|
| T1 | ROM ou archive malformée (OOB, zip bomb, zip slip) | Non testé | Taille bornée avant lecture (le harnais refuse > 64 Mo), allowlist iNES/NES 2.0, pas d'archive en V1 sauf ADR, fuzz du chargeur ROM | P02/P03/P10 |
| T2 | État de sauvegarde local corrompu (crash, stockage plein) | Les cœurs acceptent des états corrompus (FCEUmm 523/606 avec bits inversés) | Enveloppe RetroDuo (magic, version, core build, taille, SHA-256), écriture temp → fsync → rename, conservation de la sauvegarde précédente | P02/P03 |
| **T3** | **État envoyé par un pair malveillant ou corrompu (STATE_SYNC)** | **Nestopia : lecture hors limites confirmée par ASan. QuickNES : fuite de 3 octets du tas dans chaque état. Aucun cœur ne valide l'intégrité.** | Jamais de `retro_unserialize` sur des données non vérifiées. Hash attendu fixé par le checkpoint confirmé des deux côtés, taille exacte, canal authentifié, quota de tentatives. Fuzz continu du chargeur d'état du cœur retenu. | P02/P05/P10 |
| T4 | Message protocole surdimensionné, rejoué ou slot usurpé | — | Codec borné avant allocation, epoch et séquence, fenêtre de frames, slot lié à l'identité de session, golden vectors, fuzz | P05 |
| T5 | Détournement d'appairage (MITM pendant la découverte) | — | Code court confirmé des deux côtés (RG03). Si transport sans GMS (ADR-003 T2–T4) : chiffrement et authentification à concevoir et à revoir, **pas de crypto maison** | P04 |
| T6 | Fuite de données (logs, télémétrie, SRAM) | QuickNES fait fuir de la mémoire du processus vers le pair | Logs expurgés, export volontaire, minimisation STATE_SYNC (RG21), correctif amont si QuickNES était retenu | P02/P09 |
| T7 | Désynchronisation exploitée pour truquer un résultat | — | Résultats uniquement sur frames confirmées (RG20), résultat manuel identifié (RG22). Pas d'anti-triche absolu en P2P (assumé) | P05/P08 |
| T8 | Fraude entitlement (déblocage indu) | — | Validation selon ADR-007, Premium cosmétique seulement (RG15) | P09 |
| T9 | Compromission de la chaîne de dépendances | Sources de cœur récupérées à un commit épinglé et vérifiées (`fetch_cores.sh`) | Commits et versions épinglés, SBOM, revue des mises à jour, secrets hors dépôt, signature Play App Signing | P01/P10 |
| T10 | Non-conformité de licence (GPL ↔ bibliothèques propriétaires) | Risque identifié (ADR-001) | Revue juridique avant P01 ; source complète publiée si GPL | P00/P01/P09 |

## Hypothèses
- Aucun enjeu financier entre joueurs (tournois amicaux, aucun pari).
- Les deux joueurs sont physiquement proches.
- L'attaquant le plus probable : un pair malveillant à portée radio ou une ROM ou sauvegarde piégée.
