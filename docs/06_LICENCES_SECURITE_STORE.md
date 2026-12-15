# Licences, sécurité, confidentialité et Store

## Check-list droits
Inventaire SPDX/SBOM : moteur, commit, tous fichiers tiers, dépendances transitives natives/Dart/Kotlin, assets, polices, musiques et ROMs de test/production. Conserver textes de licences et avis, auteur, provenance, version, droits de redistribution commerciale, modification, attribution, restriction et preuve (contrat/lien/commit). Licence permissive ne dispense pas de respecter avis et dépendances. GPL/c/copyleft : revue du mode de distribution et obligations source; pas de contournement via FFI. Si décision propriétaire incompatible, changer de moteur ou modèle de licence avec validation; pas d'importation automatique. Vérifier nom et marques. Pas de contenu commercial Nintendo inclus sans droits ni fonctionnalité de téléchargement pirate. Catalogue homebrew sous droits explicites, aucune présomption de domaine public. Documenter droits des screenshots et du Store.

## Threat model
Actifs : ROM locale, saves, appareil, session, entitlement, logs, clés de signature. Frontières : fichiers importés, FFI, peer, SDK tiers, DB et build CI. Menaces : OOB/UAF, zip bomb/slip, parsing hostile, déni de service, session hijack, replay, slot spoofing, état corrompu, triche, fuite, dependency compromise. Mesures : input validation et quotas, fuzzing, ASan/UBSan, code natif review, isolation adaptée, auth bilatérale, transport chiffré vérifié, secret/token non logué, clés CI protégées, sauvegardes atomiques, SBOM et versions épinglées. Pas d'anti-cheat absolu P2P. Aucun pari ni gain réel. Logs exportés volontairement, expurgés; stockage local effaçable. Pour chaque SDK, documenter données, finalité, conservation, partage, contrôle consentement et trafic réel. Offline gameplay ne signifie pas SDK sans collecte.

## Store et release
À revalider le jour de P09/P11 : target SDK, 16 KB natif, ABIs, AAB signé, versionCode, Play App Signing, fiche et screenshots légaux, privacy URL publique et lien in-app, Data Safety, contenu/âge et audience, ads declaration, règles billing, compte organisation, obligations testing propres au compte. Internal/closed testing et production access selon Console réelle, pas de nombre de testeurs/durée inventés. Pas de secret de signature dans Git. App gratuite hors connexion; achat/restauration dépend du Store. Vérifier règles de validation achat, acknowledgment, pending/refund et stratégie de révocation; backend minimal si nécessaire, aucun backend de jeu. Interdire faux succès achat ou dépendance du free au service de paiement.

## Sources officielles consultées le 15/12/2026 (à revérifier avant release)
- Nearby overview, P2P et collecte : https://developers.google.com/nearby/connections/overview
- Nearby Android, permissions : https://developers.google.com/nearby/connections/android/get-started
- Appairage : https://developers.google.com/nearby/connections/android/manage-connections
- Payloads : https://developers.google.com/nearby/connections/android/exchange-data
- Libretro Netplay, déterminisme/sérialisation : https://docs.libretro.com/development/retroarch/netplay/
- Google Play target SDK (API 36 actuellement indiqué pour nouvelles apps mobiles concernées) : https://developer.android.com/google/play/requirements/target-sdk
- Compatibilité pages 16 Ko : https://developer.android.com/guide/practices/page-sizes
- Propriété intellectuelle : https://support.google.com/googleplay/android-developer/answer/9888072
- Data Safety : https://support.google.com/googleplay/android-developer/answer/10787469
- Données utilisateur : https://support.google.com/googleplay/android-developer/answer/10144311
- Préparation revue : https://support.google.com/googleplay/android-developer/answer/9859455
- Canaux test : https://support.google.com/googleplay/android-developer/answer/9845334
- Compte personnel, conditions spécifiques (ne pas appliquer automatiquement à une organisation) : https://support.google.com/googleplay/android-developer/answer/14151465

Références complémentaires à vérifier pendant les phases : GNU GPL FAQ https://www.gnu.org/licenses/gpl-faq.html ; Play Billing https://developer.android.com/google/play/billing ; dépôts officiels des moteurs candidats et fichiers LICENSE au commit choisi. L'audit n'est pas un avis juridique; aucun droit de distribution ni certificat de conformité n'est acquis.
