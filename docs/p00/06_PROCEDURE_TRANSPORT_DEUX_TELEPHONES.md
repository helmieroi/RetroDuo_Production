# P00 — Procédure de preuve transport et ARM64 (à exécuter dès que deux téléphones sont disponibles)

Statut : **NOT RUN / BLOCKED**, aucun appareil le 2026-12-15. Cette procédure ferme les critères G00 « faisabilité transport » et « déterminisme ARM64 ».

## Prérequis
- Deux téléphones Android ≥ 8.0, de marques différentes, avec GMS, débogage USB activé, batterie ≥ 50 %.
- Remplir les slots D3/D4 de `05_MATRICE_APPAREILS_ET_METRIQUES.md` : modèle, Android, build, SoC.
- Aucun réseau Internet : routeur débranché, ou Wi-Fi désactivé et mode avion activé avec les radios réactivées manuellement.

## Partie A : déterminisme ARM64 (outillage prêt)
```bash
bash tools/engine_eval/build_android.sh arm64-v8a
adb devices -l     # noter les deux numéros de série
python -I tools/engine_eval/run_eval.py run --bin-dir build/engine_eval/android-arm64-v8a --platform <modele1> --adb <serial1>
python -I tools/engine_eval/run_eval.py run --bin-dir build/engine_eval/android-arm64-v8a --platform <modele2> --adb <serial2>
python -I tools/engine_eval/run_eval.py compare <res_modele1>/summary.json <res_modele2>/summary.json
python -I tools/engine_eval/run_eval.py compare docs/reports/evidence/P00/engine_eval_windows-x64-msvc.json <res_modele1>/summary.json
```
Attendu pour FCEUmm : `IDENTICAL` entre les deux téléphones **et** avec la référence x86_64. Les mesures B1 des téléphones remplacent les chiffres PC pour ADR-006.

## Partie B : transport sans Internet
L'outillage n'est **pas encore écrit** : une sonde Android minimale reste à produire. Elle n'est pas construite en P00 tant qu'ADR-003 n'a pas tranché Nearby contre API framework, et tant qu'aucun appareil n'est disponible pour la valider.

Fonctions de la sonde :
- Hôte / client.
- Affichage du code d'authentification des deux côtés.
- Ping/pong 60 Hz de 16 octets pendant 5 minutes.
- Export CSV des RTT.
- Bouton « couper / reprendre ».

Mesures pour chaque transport candidat (T1 Nearby, T2 LocalOnlyHotspot ; T3 et T4 si T1 et T2 échouent) :

| # | Scénario | Mesure | n |
|---|---|---|---|
| B1 | Connexion, permissions déjà accordées | Succès, temps action → transport authentifié | 30 en P00 (100 en P04) |
| B2 | Ping 60 Hz en jeu simulé | RTT p50/p95/p99, gigue, pertes | ≥ 1 000 par session |
| B3 | Coupure radio de 5 s puis rétablissement | Temps de reconnexion | 10 en P00 (30 en P06) |
| B4 | Distance 1 m / 5 m / 10 m, obstacle | RTT p95 | 3 sessions |
| B5 | Mode avion + radios réactivées | Fonctionne / ne fonctionne pas | 3 |

Consigner dans `templates/FICHE_TEST.md` : modèles, OS, build, radios actives, distance, durée et fichiers CSV. Si un transport échoue : documenter et mesurer l'alternative suivante (ADR-003). **Aucun chiffre ne peut être estimé à la place d'une mesure.**
