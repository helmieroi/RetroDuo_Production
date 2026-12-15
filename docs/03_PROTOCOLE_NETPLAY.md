# Protocole Netplay — proposition v1 à valider

## Principes
Deux moteurs déterministes exécutent les mêmes entrées; host coordonne mais n'est pas un serveur anti-triche. Deux slots 0/1 fixes, session aléatoire, epoch renouvelée à reconnexion, séquences et frames bornées, messages authentifiés via transport ou couche appropriée vérifiée. Ne pas inventer cryptographie; si LAN/RFCOMM ajoutés, définir authentification, intégrité/confidentialité et revue dédiée avant activation. Pas de ROM ou asset transféré. Les états peuvent inclure données SRAM; minimiser, informer, n'envoyer que checkpoint nécessaire au jeu autorisé.

## Contrat logique
Envelope : protocolVersion, messageType, sessionId, epoch, sequence, payloadLength, payload; codec binaire déterministe ou autre format validé avec limites avant allocation. Définir endian, tailles exactes, erreurs, versioning et max payload lors de P05; utiliser golden vectors. Ne pas décoder de structures natives brutes. Transport fournit ses garanties réelles : pour flux fiable ordonné, mesurer head-of-line; pour non fiable, définir ack/retransmission/ordre. Pas de boucle busy-wait.

| Message | Contenu / invariants |
|---|---|
| HELLO | versions supportées, nonce/identité session, capacités |
| SESSION_CONFIG | core ID/build, ROM hash SHA-256, mapper, région, config hash, format état, slots, mode |
| ROM_CHECK | confirmation du contenu et paramètres locaux sans envoyer ROM |
| READY | acceptation explicite, digest initial, epoch |
| START | frame de départ + configuration figée; barrière des deux peers |
| INPUT_FRAME | frame, slot autorisé, masque boutons; batch borné; doublons identiques ignorés, conflits rejetés |
| FRAME_ACK | frame confirmée monotone, jamais au-delà d'une frame réellement connue |
| STATE_HASH | hash canonique de la même frame confirmée, hors métadonnées non déterministes |
| STATE_SYNC | checkpoint confirmé, hash, taille, chunks bornés, version; aucun chemin ou exécution externe |
| PING/PONG | timestamps monotones locaux et token; mesure RTT, pas comparaison d'horloges murales |
| PAUSE/RESUME | raison, barrière frame, acceptation mutuelle |
| RECONNECT | identité vérifiée, nouvelle epoch, dernier checkpoint commun, expiration |
| END_SESSION | cause, dernier résultat confirmé, fermeture idempotente |

## Invariants
- Toutes les transitions respectent l'état courant; pas d'INPUT avant RUNNING, pas de messages anciens après epoch changée.
- Fenêtre d'inputs futurs bornée, historique circulaire, quotas de messages/s, tailles et timeouts; rejet avant allocation. Les seuils sont à mesurer et documenter.
- Lockstep : exécuter uniquement si entrées des deux slots disponibles; buffer de 1–3 frames initial à calibrer; adapter dans limites mesurées et de manière coordonnée.
- Rollback optionnel : conserver checkpoints et inputs confirmés, prédire inputs distants selon règle déterministe; à divergence restaurer état avant frame et rejouer sans dupliquer audio/effets/événements. Fenêtre max fixée par mesure; dépassement → pause/resync, jamais boucle infinie. Les résultats tournoi ne viennent que d'états confirmés.
- Resync : détecter divergence sur hashes périodiques (proposition 120 frames); pause coordonnée, choisir checkpoint confirmé host selon politique explicite, vérifier hash avant chargement, confirmer des deux côtés. Nombre de tentatives borné; échec visible. Ne pas charger des pointeurs ou fichiers arbitraires.
- Reconnexion : pause sur coupure détectée, réserver slot pour délai proposé 30 s, appairer/re-auth selon transport, nouvelle epoch, checkpoint confirmé commun et start barrier. Ancien trafic rejeté. Expiration termine match sans falsifier résultat.
- Fuzz parseur, fragmentation, doublons, tailles, version mismatch, replay, slot spoofing, frames hors fenêtre, corruption état, timeout et races. Tester deux processus puis deux appareils. Le transport Nearby peut être fiable; simuler les fautes à la couche logique sans prétendre reproduire toutes les conditions radio.
