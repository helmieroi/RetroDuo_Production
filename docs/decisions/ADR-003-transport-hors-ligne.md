# ADR-003 — Promesse « sans Internet », transport local et repli
Statut : **ACCEPTED pour la promesse produit** (GO propriétaire du 2026-12-15) / **OPEN pour la technologie** (revue GPL + mesures 2 téléphones)
Date : 2026-12-15 / phase : P00 / SHA base : `a408e5d`

## Contexte
Le dossier distinguait « sans Internet » (radios locales, aucun WAN) de « Bluetooth seul » (Wi-Fi coupé). Le propriétaire a validé le 2026-12-15 :
- promesse V1 : **« sans Internet »** ;
- **pas de promesse « Bluetooth seul »**.

## Décision (acceptée)
- Libellé Store et UI : « Jouez à deux sans Internet ». Ne jamais écrire « Bluetooth » comme promesse de transport.
- Les radios nécessaires (Wi-Fi et/ou Bluetooth) et les permissions sont expliquées avant la demande. Leur refus n'empêche jamais le solo (RG16).
- Pas de serveur, pas de relais, pas de WAN.

## Technologie : options à départager (OPEN)

| Option | API | GMS requis | Point d'attention |
|---|---|---|---|
| T1. Nearby Connections (P2P_POINT_TO_POINT) | `play-services-nearby` | oui | Bibliothèque propriétaire dans un APK GPL (ADR-001), appareils sans GMS exclus. Découverte et upgrade de bande passante automatiques. |
| T2. LocalOnlyHotspot + TCP/UDP | `WifiManager.startLocalOnlyHotspot` (API 26), `WifiNetworkSpecifier` (API 29) | non | Une seule radio Wi-Fi ; l'hôte perd temporairement son Wi-Fi « client ». Échange des identifiants par QR code ou code court. |
| T3. Wi-Fi Direct + sockets | `WifiP2pManager` | non | Comportement variable selon les constructeurs, dialogues système. |
| T4. Bluetooth Classic RFCOMM | `BluetoothSocket` | non | Latence et gigue plus élevées ; débit suffisant pour des entrées, lent pour un STATE_SYNC (environ 14 Ko). |

Critères de choix, mesurés sur deux téléphones réels (procédure `docs/p00/06_PROCEDURE_TRANSPORT_DEUX_TELEPHONES.md`) :
- succès de connexion ≥ 98 % ;
- temps de connexion p95 ≤ 10 s ;
- RTT p95 ≤ 30 ms ;
- reconnexion p95 ≤ 5 s ;
- compatibilité GPL (ADR-001) ;
- couverture des appareils sans GMS.

Le `TransportPort` (doc 02) isole la technologie. Un repli (par exemple T2 si T1 est indisponible) reste possible sans toucher au protocole.

## Preuves
NOT RUN : aucun téléphone disponible en P00. **Le gate G00 reste BLOCKED sur la faisabilité transport.**

Les mesures exigent une sonde, qui n'est pas écrite. Le propriétaire doit d'abord autoriser une sonde d'évaluation interne sur des transports nommés (RD-008). Cette autorisation ne vaut pas choix technologique.

## Approbation
- [x] Propriétaire : promesse « sans Internet », pas de « Bluetooth seul » — GO du 2026-12-15 (conversation de lancement P00, non archivée dans le dépôt ; à contresigner)
- [ ] Choix technologique (T1 à T4) après mesures et revue GPL — date / signature :
