# P00 — Matrice appareils et critères chiffrés (proposés, à approuver)

## 1. Matrice appareils (gabarit à remplir avec les appareils réellement disponibles)
Minimum doc 04 : 6 appareils physiques, au moins 3 marques, bas/milieu/haut de gamme, OS minimum et récent, GMS. **Inventaire actuel : 0 appareil connecté** (`adb devices` vide le 2026-12-15).

| Slot | Gamme | Contrainte | Marque/modèle | Android / API | SoC / RAM | GMS | Disponible |
|---|---|---|---|---|---|---|---|
| D1 | Bas | Android 8–10 (proche de minSdk 26) | | | | oui | ☐ |
| D2 | Bas | Marque ≠ D1, populaire en Tunisie | | | | oui | ☐ |
| D3 | Milieu | **Appareil de référence** pour les seuils p95 | | | | oui | ☐ |
| D4 | Milieu | Marque ≠ D3 | | | | oui | ☐ |
| D5 | Haut | Android 15+ (pages 16 Ko si disponible) | | | | oui | ☐ |
| D6 | Haut/milieu | Android 16 | | | | oui | ☐ |
| D7 (option) | Quelconque | **Sans GMS**, uniquement si ADR-003 retient un transport sans GMS | | | | non | ☐ |

**Pour débloquer G00 : D3 + un deuxième appareil d'une autre marque suffisent** (transport et déterminisme ARM64). Les 6 sont requis en P10.

Paires prioritaires P04/P06 : (D3, D4), (D1, D5), (D2, D6), puis au moins 10 paires représentatives (doc 04).

## 2. Critères chiffrés proposés

| Domaine | Critère | Seuil proposé | Méthode, n minimal | Origine |
|---|---|---|---|---|
| Émulation | Fréquence | 60,0998 Hz NTSC (valeur annoncée par FCEUmm) | Frame pacing p95, frames manquées / 10 min | doc 04 + P00 |
| Émulation | Coût CPU d'une frame d'émulation | p95 ≤ 4 ms sur D3 | Harnais `bench` sur appareil, 20 000 frames | **nouveau P00** (marge pour rendu et réseau dans 16,64 ms) |
| Déterminisme | 100 000 frames, entrées identiques | Hashes identiques pour toutes les paires d'ABI et de builds supportées, 0 divergence | `run_eval.py` D1/X1 + `compare`, par ROM du catalogue | doc 04 T04 |
| Rollback (si ADR-006) | Restauration + 8 frames | p95 ≤ 8 ms sur D3 | Harnais `bench` | **nouveau P00** |
| Connexion | Succès / temps | ≥ 98 % ; p95 ≤ 10 s depuis l'action « connecter » jusqu'au transport authentifié | ≥ 100 tentatives réparties sur les paires | doc 04 |
| Réseau | RTT / gigue | RTT p95 ≤ 30 ms nominal ; gigue p95 rapportée | ≥ 1 000 pings par paire, en partie | doc 04 |
| Reconnexion | Après retour radio | p95 ≤ 5 s, ≥ 30 essais ; échec sûr après 30 s | Procédure 06 | doc 04 |
| Latence | Toucher → affichage | p95 ≤ 100 ms | Caméra haute vitesse ou instrumentation vérifiée | doc 04 |
| Démarrage | Cold start | p95 ≤ 2 s sur D3 | ≥ 30 lancements | doc 04 |
| Ressources | RAM / téléchargement | ≤ 200 Mo PSS ; ≤ 40 Mo | dumpsys meminfo ; taille AAB par ABI | doc 04 (cibles indicatives) |
| Endurance | 2 h solo + 2 h match | 0 crash, 0 désync irrécupérable | Logs + profilage | doc 04 T15 |
| Robustesse | Chargeur d'état du cœur retenu | 0 crash ASan/UBSan sur la campagne de fuzz P10 (durée à fixer) | Fuzz guidé par couverture | **nouveau P00** |

Les seuils non tenus imposent une correction ou une décision de périmètre écrite, jamais un changement silencieux.
