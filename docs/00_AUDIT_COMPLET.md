# Audit de conception — RetroDuo / SwiftUp Solutions
**15 décembre 2026 — version consolidée 1.0**

## 1. Synthèse et décision
Application Android d'émulation NES, en solo ou à deux téléphones sans Internet. Promesse : « No Internet. No Limits. Just Play Together. » Une note de 9,5/10 est un objectif qualitatif, pas un résultat validé. Faisabilité estimée élevée, mais difficulté principale : déterminisme, latence, droits et adoption. GO pour travaux internes de faisabilité et de production incrémentale; NO-GO publication jusqu'à validation intégrale. Aucun code, appareil, concurrent ou chiffre commercial n'a été testé dans cet audit.

## 2. Concurrence et positionnement
RetroArch (netplay et multi-console), Lemuroid (simplicité et multi-console), Nostalgia.NES (émulation NES et fonctions de contrôleurs) constituent des références à benchmarker; les capacités exactes selon version et plateforme sont à vérifier. Ne pas confondre téléphone-manette et deux écrans synchronisés. Les autres noms cités lors du brainstorming ne sont pas retenus comme concurrence vérifiée. Tester au moins trois concurrents : temps installation→premier jeu, import, connexion offline, deux écrans, reconnexion, UX, prix, permissions, stabilité, avis récents. Produire captures autorisées, versions et dates. Différenciation visée : démarrage rapide, catalogue autorisé immédiatement utilisable, connexion guidée, partie stable, tournois locaux. Aucun classement objectif sans benchmark.

## 3. Fonctionnel et expérience
P0 : NES solo, bibliothèque/import, sauvegardes, deux téléphones et deux contrôles, découverte, appairage, vérification des ROMs et paramètres, synchronisation, reconnexion, permissions, tutoriel, portrait/paysage, multitouch, manettes physiques, audio. P1 retenus pour V1 : tournois amicaux séquentiels, profil local, statistiques simples, personnalisation de commandes, achat Premium sans avantage de jeu. P2 exclus : iOS, cross-platform, SNES/Sega/GBA/PS1, TV, téléphone-manette, online, cloud, rewind avancé, enregistrement de clips, filtres lourds. Ne pas vendre P2 comme disponible. Le périmètre normatif est la spécification 01.

## 4. UI et UX
Style gaming sombre premium, palette #0B0D17, #181C2C, #8B5CF6, #22D3EE; contrastes AA là où applicables, police lisible, pas de néon envahissant. Home avec Play Together, Solo, bibliothèque et reprise. Lobby avec état des radios, invitations, code vérifié, jeu compatible, ready et progression. Gameplay centré sur la visibilité, zones tactiles réglables, retour d'état non intrusif. Tournoi lisible. Paramètres, licences, confidentialité et aide disponibles hors ligne. Localisation anglais/français/arabe, RTL validé. UX : connexion p95 ≤ 10 s après autorisations dans conditions nominales; parcours complet mesuré séparément. Aucun design produit n'a été testé auprès des utilisateurs.

## 5. Moteur
Réutiliser un moteur mature plutôt que réécrire l'émulation. Évaluer Nestopia/FCEUmm (copyleft potentiel selon commit) et candidats permissifs, sans considérer leur licence ni compatibilité acquise. Comparer exactitude CPU/PPU/APU, mappers, save RAM, sérialisation, déterminisme ARM, performances, ABI et maintenance. GPL : vente possible, obligations de diffusion source potentiellement incompatibles avec un produit propriétaire; ni FFI ni JNI ne contournent automatiquement ces obligations. Licence et commit exacts validés par revue avant intégration. Si aucun moteur acceptable : BLOCKED, pas de choix par défaut.

## 6. Réseau
Nearby Connections prioritaire pour Android GMS, découverte et échanges peer-to-peer sans Internet; il choisit notamment Bluetooth/Wi-Fi, ne garantit pas Bluetooth seul. Transport abstrait, fallback LAN authentifié si retenu; Bluetooth Classic RFCOMM en option strictement Android si le besoin Bluetooth-only est confirmé. BLE seul non prioritaire sans mesures. Pas de promesse sur iOS, appareils sans GMS ou latence avant tests. Vérification bilatérale du code, autorisations selon SDK, refus sans bloquer solo, radios coupées/reprises, Wi-Fi sans WAN. Voir documentation officielle dans 06.

## 7. Netplay
Les deux appareils exécutent le même état avec entrées par frame. Lockstep + buffer adaptatif borné comme première solution production; rollback si les mesures l'exigent et le moteur le supporte. Jamais de simulation prédite non réconciliée comme résultat confirmé. Host coordonne la session, checkpoints confirmés, hashes canoniques, restauration après coupure. Pas de transfert ROM commerciale, uniquement états nécessaires bornés. Compatibilité sur hash de ROM, build/core, région, mapper, configuration et état initial. Voir 03.

## 8. Architecture et données
Flutter/Dart pour UI, Kotlin pour Android et Nearby, C/C++ via FFI pour moteur/loop, rendu Texture et audio natif. Riverpod, GoRouter, Drift sont candidats à épingler et valider. SQLite pour métadonnées, fichiers privés pour ROMs autorisées, save states et SRAM. Migrations testées, écritures atomiques, quotas, checksum, sauvegarde précédente. Aucun backend obligatoire; séparation stricte de SwiftUp POS, dépôts, signatures et données. Voir 02.

## 9. Sécurité et conformité
Risques critiques : ROM/archives malformées, appels FFI et mémoire native, messages réseau falsifiés ou surdimensionnés, désynchronisation, corruption des sauvegardes, licence, chaîne de dépendances. Mesures : allowlist formats, validation tailles, fuzzing, ASan/UBSan, messages versionnés, session/epoch, anti-replay, appairage, confidentialité, SBOM, pinning, builds signés, pas de secret dans logs. P2P ne permet pas d'anti-triche absolu; tournois amicaux sans enjeux financiers. Pas de ROM, cover ou marque commerciale sans autorisation. Déclarations Google Play et collecte réelle des SDK à vérifier; offline gameplay ≠ aucun trafic SDK. Voir 06.

## 10. Performance et QA
Cibles initiales : ~60 FPS NTSC/~50 PAL selon fréquence réelle du core; p95 connexion ≤10 s, RTT ≤30 ms en nominal, cold startup ≤2 s, reconnexion ≤5 s après rétablissement idéalement, RAM ≤200 Mo indicative, téléchargement ≤40 Mo indicative, 2 h sans crash, zéro désync irrécupérable dans la matrice. Mesurer latence toucher→affichage, audio, batterie et température, percentiles et échantillons. 99,9 % sessions sans crash est un SLO production, pas une preuve sur quelques tests. Tester six appareils physiques minimum, plusieurs marques et niveaux. 100 000 frames déterministes avec entrées identiques par ROM/combinaison supportée; cas nominal, jitter, pertes, coupures, pause, version mismatch, mises à jour. Voir 04.

## 11. CI/CD
Feature branch, analyse Dart/Kotlin/native, tests unitaires/widget/intégration et protocole, build APK/AAB, checks licences et sécurité, vérification ABI et 16 Ko, QA matérielle, review, approbation, internal/closed testing selon compte, publication progressive quand disponible. Pas de merge ou publication automatique par l'IA. Agent lit specs, dépôt, API et tests existants avant code; jamais de runners/services redondants. Voir AGENTS.md.

## 12. Business et acquisition
Free : solo, multiplayer, import légal, catalogue autorisé, tournois standards. Premium : thèmes/options cosmétiques et statistiques enrichies, achat unique proposé 4,99 USD localisé. Prix à tester, aucune promesse de revenu. Pas d'annonces dans le lancement retenu; future publicité seulement menus et conforme consentement. Exemple : 100 000 utilisateurs × 3 % × 4,99 USD = 14 970 USD brut cumulés; à 15 % de commission hypothétique = 12 724,50 USD avant taxes/remboursements/coûts. Ce n'est pas un bénéfice ni un revenu mensuel. Cibles d'acquisition : étudiants, amis, familles, voyageurs, rétro-gamers. Vidéos montrant la connexion réelle, pages Store multilingues. Hypothèses à valider : activation 70 %, connexion réussie 98 %, multiplayer 40 %, J1 35 %, J7 15 %, J30 8 %, Premium 2–5 %, note 4,6/5. Instrumentation opt-in et proportionnée, pas de fausses métriques.

## 13. Roadmap et budget
Ordre 00–12, une seule V1 commerciale, gates internes. Charge indicative 12–20 semaines à temps plein avec moteur réutilisable, plus si licences/compatibilité difficiles; pas une promesse. Dépenses directes indicatives : appareils 500–1500 DT, assets 100–500, catalogue 0–1000, marketing 300–1500, revue juridique 200–800; total 1100–5300 DT hors temps de dev, frais Store additionnels et taxes. Compte SwiftUp à vérifier; serveur de jeu 0 DT, hébergement site/privacy éventuel séparé. Voir 05.

## 14. Registre des risques
| ID | Risque | Criticité | Réponse / gate |
|---|---|---|---|
| R1 | Déterminisme non fiable | Critique | P00/P02/P05, tests 100k frames |
| R2 | Licence ou contenu incompatible | Critique | P00/P03/P09, preuves de droits |
| R3 | Réseau offline instable | Haute | P04–06, matrice physique |
| R4 | Catalogue trop faible | Haute | P00/P03, 3–5 jeux autorisés visés |
| R5 | Appareils/OS incompatibles | Haute | P01/P10, support matrix |
| R6 | Adoption et conversion faibles | Moyenne | P11/P12, tests utilisateurs |
| R7 | Dette et maintenance | Moyenne | AGENTS + CI + revue |
| R8 | Rejet Store | Haute | P09/P11, règles actualisées |
| R9 | Vulnérabilité native ou corruption | Critique | P02/P03/P10, fuzz + tests interruption |
| R10 | Confusion Bluetooth-only / offline | Haute | P00/P04, démonstration et libellé exact |

## 15. Verdict et score
| Axe | Ambition /10 (subjective) |
|---|---:|
| Faisabilité | 9 |
| UX | 9,8 |
| Différenciation | 9 |
| Viral | 9,8 |
| Évolutivité | 9,6 |
| Exploitation | 9,9 |
| Monétisation | 9,1 |

9,5/10 = ambition de produit; aucun score production calculé aujourd'hui. GO pour phase 00 uniquement; NO-GO pour lancement. Les gates du doc 04 remplacent tout score subjectif pour décider de publier. Android-first, Flutter, nom provisoire, no-ads au lancement et tournoi amical sont des choix de conception proposés à valider. Aucun test, contrat de droits ni benchmark concurrent n'est acquis. Sources officielles et limites dans 06.
