# Architecture de production — contrat initial

## Composants
```text
Flutter UI → Application use cases → Domain ports
                  ↓                        ↓
             composition root          adapters
                /              |              
 native runtime C ABI      Kotlin transport      SQLite + fichiers
 emulation/texture/audio    Nearby / option LAN  transactions/quotas
                  \         /
                   netplay/session
```
Domaine sans dépendance Flutter/SQLite/Kotlin; infrastructure implémente ports. Flutter gère interface, état de vue et orchestration; Kotlin gère radios/permissions/lifecycle; natif possède boucle d'émulation, buffer audio et rendu; un propriétaire unique de session et clock. Choix du propriétaire natif/Dart du moteur de synchronisation à figer en ADR selon mesures; aucun double scheduler. Événements natifs bornés, coalescés; aucune frame copiée via MethodChannel. Flutter Texture et callbacks natifs à évaluer selon intégration réelle. FFI C ABI, version, handles opaques, erreurs sans exceptions traversant ABI, ownership/threads/close documentés. Release sans code de debug ni fake transport.

## Organisation proposée (adapter au dépôt réel)
```text
apps/mobile/lib/{app,core,design_system,features/{library,gameplay,multiplayer,tournament,profile,settings,premium}}
apps/mobile/{android,test,integration_test}
packages/{emulator_bridge,multiplayer_protocol,nearby_transport}
native/{emulator_runtime,emulator_cores,netplay,renderer,audio,tests}
third_party/  docs/{architecture,specifications,protocols,licenses,decisions,test_plans,reports}
scripts/  .github/workflows/
```
Ne pas créer des dossiers vides ou des modules pour la forme. Packages séparés uniquement si frontière réelle. Versions SDK, NDK, Gradle, Flutter et dépendances épinglées après P00/P01. minSdk 26 proposé à valider selon marché et dépendances; target/compile SDK compatibles exigences actuelles.

## Ports logiques (noms à adapter)
- EmulatorPort : open validated ROM/config, reset, step(input[2]), serialize/restore, stateDigest, pause/resume, close. Appels sérialisés sur thread propriétaire. Core build ID et capacités explicites.
- GameRepository : import, list, remove, resolve compatible ROM (contenu local autorisé), metadata transactionnelle. Aucun accès chemin fourni par peer.
- SaveRepository : writeAtomic, loadVerified, enumerate, migrate/retain. Quotas et rollback fichier valide; SRAM distinct des états; export volontaire.
- TransportPort : advertise, discover, request, verify, connect, send, receive, disconnect, close; événements session et erreurs, backpressure, limites payload, annulation, timeout; contrat livraison documenté par transport, pas d'hypothèse UDP sur Nearby.
- SessionCoordinator : state machine, clock, slots, negotiation, ready/start, submit inputs, pause/reconnect/end. Un seul propriétaire et machine d'état.
- NetplayEngine : confirmedFrame, input buffer, checkpoints, digest/resync, optional prediction/rollback. Pas d'I/O UI depuis boucle critique.
- EntitlementPort : free baseline, validated purchase, restore, cache, expiration/revocation policy. Aucun secret Store dans APK; décider validation backend minimale ou risque documenté pour achat faible enjeu. Aucun serveur de jeu.

## Données
`games(id,rom_hash,core_id,title,region,local_ref,rights_ref)`; `save_states(id,game_id,core_build,schema,config_hash,frame,checksum,file_ref,created_at)`; `profiles(id,nickname,locale,settings)`; `sessions(id,game_id,mode,status,start,end)`; `session_players(session_id,slot,local_profile_ref,result,verification)`; `tournaments(id,status,format)`; `matches(id,tournament_id,slots,status,result,verification)`; `entitlements(product_id,state,last_verified_at)` (sans jeton en clair). Clés étrangères, migrations transactionnelles, index par game/hash et historiques. Ne pas mettre ROMs et états massifs dans SQLite. Fichiers app-private, chemin non contrôlé par peer, URI SAF persisté ou copie autorisée. Écriture temp→flush→rename sur même volume, ordre transactionnel et reconciliation startup; crash entre DB et fichier testé. Sauvegarde précédente et quotas. Identifiants locaux non synchronisés automatiquement.

## ADR obligatoires
Licence moteur, plateformes et ABI, modèle réseau/Bluetooth-only, protocol v1 et codec, scheduler/ownership, stratégie d'état et hash canonique, compatibilité save, stratégie rollback, modèle Premium/validation, collecte/diagnostics, publication. Chaque ADR inclut alternatives, preuve, coût et migration. Toute évolution du protocole ou save format exige compatibilité explicite.
