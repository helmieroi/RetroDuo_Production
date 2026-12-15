# QA, preuves et gates de production

## Stratégie
Pyramide : unitaires domaine/codec/moteur, widget UI, intégration native/Flutter, deux processus déterministes, instrumentation Android, deux téléphones puis parc réel, closed testing. Tests de conformité NES distribuables légalement; vérifier licences des ROMs de test. Scripts headless et golden vectors dans repo. CI bloque régressions, analyse statique, build ou licence. Les preuves physiques ne sont jamais remplacées par émulateurs Android ou mocks.

| ID | Scénario | Preuve attendue |
|---|---|---|
| T01 | Install/upgrade, refus permissions, mode avion | Solo et bibliothèque légale sans WAN |
| T02 | ROM valide/invalide, tailles, mapper, archive hostile | Erreurs typées, pas de crash/allocation non bornée |
| T03 | CPU/PPU/APU, timings, reset, contrôles | Tests de référence et compatibilité documentée |
| T04 | 100 000 frames par ROM déclarée et paire ABI/build supportée | Même séquence d'inputs, hashes canoniques identiques; log SHA |
| T05 | Sauvegarde, crash entre file/DB, stockage plein, upgrade | Dernière sauvegarde valide récupérable |
| T06 | Pairing accept/refus, codes différents, radios, GMS absent | Session autorisée uniquement, solo préservé |
| T07 | ROM/build/config mismatch | Démarrage refusé et action claire |
| T08 | Deux joueurs, simultané, doublons, frames hors fenêtre | Résultat identique, mémoire bornée |
| T09 | 10/30/80/150 ms RTT injectée; pertes 0/1/5/10 %, jitter | Rapport par transport, p95, absence désync irrécupérable dans profil supporté; dégradé pause sûre |
| T10 | Coupure 5 s, longue coupure, background, lock, appel | Pause, reprise commune ou fin propre |
| T11 | Checkpoint corrompu, replay, mauvais slot, parse fuzz | Rejet sûr, pas de fuite/crash |
| T12 | Portrait/paysage, petits écrans, RTL, accessibilité, multitouch | Parcours lisibles, aucun input bloqué |
| T13 | Tournoi 4/8, BYE, égalité, abandon, crash et reprise | Bracket cohérent, résultat manuel identifié |
| T14 | Achat test, pending, cancel, restore, refund/revoke, offline | Aucun déblocage indu, free toujours disponible |
| T15 | 2 h solo et 2 h match, thermique/audio, mémoire | Logs, profilage, aucun crash ou dérive durable |
| T16 | AAB release signé, ABI, 16 Ko, minification, upgrade | Installation via canal test, symboles et vérification outils |
| T17 | Inventaire données, réseau SDK, privacy, droits | Déclarations comparées aux flux réels |
| T18 | Régression entière, closed test, retours utilisateurs | Rapport trié P0–P3, critères approbation |

## Mesures et seuils proposés à figer P00
- 6 appareils physiques minimum, au moins 3 marques, bas/milieu/haut de gamme, OS min et récents, GMS; tester un sans GMS si support annoncé. Déclarer exclusions, ABI, modèle, version, build, batterie, conditions radio. Matrice au moins 10 paires représentatives, tous jeux intégrés sur paires de référence; pour compatibilité élargie, matrice approuvée. Tester sans routeur/WAN, Wi-Fi local sans WAN, Bluetooth seul si annoncé. Mode avion avec radios réactivées manuellement.
- Connexion p95 ≤10 s et succès ≥98 % en nominal : au moins 100 tentatives distribuées sur paires, permissions déjà accordées, mesure depuis action connect jusqu'à transport authentifié; publier séparément temps de parcours complet et cold first use. Mesurer RTT p95 ≤30 ms nominal et jitter p95, au moins 1000 pings/paire en partie. Pas de mélange des transports pour masquer une faiblesse.
- Cold startup p95 ≤2 s cible sur appareil milieu de gamme, ≥30 lancements; frame pacing selon région (~60/50), p95 durée frame et frames manquées, latence input-to-display p95 proposée ≤100 ms nominal (caméra haute vitesse ou instrumentation vérifiée). Audio underruns et artefacts après rollback; CPU/RAM/thermique/batterie par heure, comparaison solo/multi. RAM ≤200 Mo PSS et download ≤40 Mo cibles à calibrer; exception documentée approuvée. Deux heures de jeu continu sans crash ni désync irrécupérable. Reconnexion p95 ≤5 s cible après retour radio sur nominal, au moins 30 essais, échec sûr si timeout. Les seuils non tenus imposent correction ou décision de périmètre, pas changement silencieux de KPI.
- 99,9 % crash-free sessions = SLO post-lancement, pas résultat déduit d'un petit échantillon. Avant release : zéro crash P0/P1 reproductible; rapport closed testing avec effectif, durée, session count et limites statistiques.

## Gates
G00 décisions et preuves de faisabilité/licences/transport approuvées; G01 build reproductible et frontières CI; G02 moteur et timings; G03 droits, bibliothèque et résilience; G04 transport réel authentifié; G05 déterminisme + match complet; G06 latence, resync, reprise; G07 UX/RTL/permissions/accessibilité; G08 tournois et stats; G09 entitlement et déclarations; G10 sécurité/QA/benchmarks; G11 RC et test Store; G12 approbation explicite et mise en production, surveillance.

### Gate final non négociable
Aucun P0/P1 ouvert; droits et licences documentés; tous T01–T18 obligatoires démontrés selon périmètre approuvé; AAB exact et provenance SHA, 16 Ko, cible SDK au jour de publication; privacy/Data Safety et fiches Store validées; closed testing requis achevé; sauvegardes migration et offline conformes; plan de rollback/forward fix, support et owner. Si permission/appareil/console/contrat absent : BLOCKED, pas de release. PASS technique ≠ autorisation humaine. Les métriques, tests non exécutés et écarts doivent figurer dans rapport final.
