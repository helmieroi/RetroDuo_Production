# Spécifications fonctionnelles — V1 commerciale

## Périmètre et contrat
Android seulement. NES/Famicom selon compatibilité déclarée, deux joueurs sur deux appareils pour les jeux compatibles. Solo sans compte ni WAN, et multiplayer sans WAN; radios nécessaires. Nearby en premier choix; promesse Bluetooth-only conditionnelle à ADR et preuves physiques. Pas de streaming vidéo, serveur de jeu, ROMs commerciales distribuées, iOS ou multi-console. Tournois amicaux de 4/8 participants par matchs à deux successifs; pas de promesse de 4 appareils dans une même partie. Achat unique Premium cosmétique; pas d'annonces au lancement. 3–5 jeux autorisés visés, minimum 3 si droits disponibles; au moins un jeu de coopération et un compétitif pour la release. Si le catalogue ne passe pas, gate bloqué, changement de périmètre uniquement par décision.

## Parcours et critères
| ID | Fonction | Acceptation |
|---|---|---|
| F01 | Onboarding | Langue, pseudo facultatif, solo accessible même si toutes permissions réseau refusées |
| F02 | Bibliothèque | Jeux légaux préinstallés, import via SAF, recherche/favoris, erreur explicite pour formats incompatibles |
| F03 | Solo | Chargement, pause, reprise, reset confirmé, contrôles physiques/tactiles, audio et orientation stable |
| F04 | Sauvegarde | SRAM et états versionnés, reprise après crash, incompatibilité signalée sans écraser |
| F05 | Lobby | Host/join, découvertes avec expiration, refus et annulation, appairage bilatéral |
| F06 | Compatibilité | Hash contenu, core build, config et mode contrôlés avant ready; mismatch bloque |
| F07 | Match | Entrées par frame, écrans synchronisés, host coordonne, détection désync, pause sûre |
| F08 | Reconnexion | Re-authentification, epoch nouvelle, checkpoint commun, reprise confirmée par deux peers; délai dépassé → fin explicite |
| F09 | UX | En/fr/ar, RTL, contrastes, tailles, manette réglable, multitouch, erreurs accessibles |
| F10 | Tournoi | Bracket 4/8, BYE si prévu, abandon/égalité, historique local, résultat confirmé ou saisi manuellement explicitement |
| F11 | Profil/statistiques | Pseudo et avatar locaux, historique, export/suppression locale, aucune identité serveur |
| F12 | Premium | Achat validé selon règles Store, restore online, cache offline documenté, annulé/pending sans activation, aucun avantage compétitif |
| F13 | Confidentialité | Politique, licences, permissions minimales, aide et Data Safety cohérentes; consentement si requis |
| F14 | Lifecycle | App background, écran verrouillé, appel, rotation, audio focus; solo reprend; match pause sûre |
| F15 | Diagnostics | Logs locaux expurgés et export volontaire, aucun ROM/pseudo/token dans télémétrie par défaut |

## Règles métier
RG01 Solo sans WAN; RG02 compte facultatif (aucun serveur d'identité); RG03 invitation acceptée et code confirmé par les deux; RG04 contenu incompatible interdit; RG05 versions et config communes; RG06 host seul configure avant start; RG07 chaque input a slot/frame/epoch; RG08 doublons idempotents; RG09 coupure → pause bornée; RG10 reprise checkpoint commun validé; RG11 save atomique, précédente préservée; RG12 rewind et cheats interdits en tournoi/multiplayer; RG13 aucun transfert ROM commerciale; RG14 publicité jamais dans le gameplay (aucune V1); RG15 premium non compétitif; RG16 permission refusée ne bloque pas solo; RG17 tournoi seulement sur jeux compatibles et aucun pari; RG18 aucun serveur de jeu; RG19 crash ne détruit pas dernière sauvegarde valide; RG20 résultats confirmés sur frames confirmées uniquement; RG21 synchronisation ne transmet pas automatiquement les données locales de profil ni SRAM privée; RG22 résultat manuel identifié, non prétendu vérifié; RG23 absence de réseau Store ne bloque pas gameplay gratuit.

## États et erreurs utilisateur
Session : IDLE → DISCOVERING/ADVERTISING → AUTHENTICATING → NEGOTIATING → READY → RUNNING → PAUSED/RECONNECTING → RUNNING ou ENDED. Toute transition invalide rejetée; abandon possible avant start. Erreurs typées : PERMISSION_DENIED, RADIO_OFF, TRANSPORT_UNAVAILABLE, PAIRING_REJECTED, VERSION_MISMATCH, ROM_MISMATCH, CORE_UNSUPPORTED, SAVE_INCOMPATIBLE, TIMEOUT, DESYNC, RECONNECT_EXPIRED, STORAGE_FULL, INVALID_ROM, INVALID_MESSAGE, PURCHASE_PENDING, PURCHASE_UNAVAILABLE. Afficher action de récupération, pas stack trace. Aucun bouton factice.
