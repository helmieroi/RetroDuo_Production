# Dossier pour le juriste : moteur GPL, Nearby et Play Billing

Date des faits : 2026-12-15. Préparé pour la question RD-002 du projet RetroDuo (SwiftUp Solutions).

**Ce document expose des faits et des questions. Il ne contient aucun avis juridique et ne conclut pas sur la compatibilité des licences.** Aucun des choix décrits n'est approuvé.

## 1. La question en bref

RetroDuo est une application Android de jeux NES, jouable à deux sur deux téléphones sans Internet. Le moteur d'émulation proposé, FCEUmm, est sous licence GPL. L'application pourrait aussi contenir deux bibliothèques de Google qui ne sont pas libres :
- **Nearby Connections**, pour relier les deux téléphones ;
- **Play Billing**, pour vendre une option Premium cosmétique.

**SwiftUp peut-elle distribuer sur Google Play une application qui réunit ces composants ? Si oui, à quelles conditions ? Sinon, quelle variante du §6 convient ?**

## 2. Le produit et son mode de distribution

| Point | Situation |
|---|---|
| Éditeur | SwiftUp Solutions. Forme sociale et pays d'établissement : **à compléter par le propriétaire** |
| Distribution | Google Play, au format AAB ; Google génère et signe les APK livrés (Play App Signing) |
| Marché | Tunisie, puis international |
| Prix | Application gratuite, avec un achat unique Premium cosmétique (4,99 USD, hypothèse) |
| Contenu | 3 à 5 jeux NES sous licence de leurs auteurs. Aucun droit obtenu à ce jour |
| Licence envisagée pour le code RetroDuo | GPL-3.0-or-later, source publiée. **Proposition non approuvée** (ADR-001). Lieu de publication des sources non décidé |
| État du code | Aucun code d'application n'existe. Rien n'a été distribué. Ni Nearby ni Billing n'ont été intégrés |

## 3. Les composants

### 3.1 FCEUmm (moteur)

- Dépôt : https://github.com/libretro/libretro-fceumm
- Version évaluée : commit `fb919fb6fa881aaa6279b765d480220579e5c606` du 2026-11-22
- Licence du dépôt : fichier `Copying`, texte de la GPL version 2
- Titulaires : nombreux. GitHub recense 85 contributeurs, et le fichier `Authors` précise que sa propre liste peut être incomplète. Aucun accord de cession n'a été recherché.

Mentions relevées dans les **506 fichiers `.c` compilés** pour l'évaluation :

| Mention dans le fichier | Nombre | Fichiers |
|---|---|---|
| GPL version 2 « or (at your option) any later version » | 481 | Cœur, mappers, périphériques |
| MIT | 13 | Utilitaires `libretro-common` |
| BSD-3-Clause | 1 | `src/boards/pic16c5x.c` (Tony La Porta, issu de MAME) |
| « licensed under the GPL », **sans numéro de version** | 1 | `src/md5.c` (Christophe Devine) |
| Auteur nommé, **aucune licence indiquée** | 1 | `src/boards/emu2413.c` (Mitsutaka Okazaki, 2001-2002, modifié en 2004). L'auteur publie aujourd'hui emu2413 [sous MIT](https://raw.githubusercontent.com/digital-sound-antiques/emu2413/master/LICENSE) ; le lien avec cette ancienne version n'est pas établi |
| **Aucune mention** | 9 | `src/boards/` : `__serial.c`, `eeprom_24C0x.c`, `eeprom_93Cx6.c`, `flashrom.c`, `vrcirq.c` ; `src/input/cursor.c` ; `src/filter.c` ; `src/drivers/libretro/` : `libretro.c`, `libretro_dipswitch.c` |

Des fichiers d'en-tête (`.h`) n'ont pas non plus de mention. Aucune clause « non commercial » n'a été trouvée dans les sources.

Deux options du moteur étaient **désactivées** dans l'évaluation :
- le filtre NTSC (`src/ntsc/`), sous LGPL 2.1, que le fichier de compilation Android du projet d'origine active par défaut ;
- les packs HD, qui ajoutent une copie de zlib.

Les activer changerait l'inventaire ci-dessus.

### 3.2 Nearby Connections

| Point | Fait |
|---|---|
| Composant | `com.google.android.gms:play-services-nearby` |
| Dernière version stable | 19.5.1 (2026-09-28). Aucune version n'est retenue par le projet |
| Licence déclarée | « Android Software Development Kit License », qui renvoie à https://developer.android.com/studio/terms.html |
| Contenu livré | `classes.jar` de 1,59 Mo (bytecode), pas de bibliothèque native |
| Dépendances | 26 au total : 3 de Google sous la même licence (`base`, `basement`, `tasks`), 23 sous Apache 2.0 |
| Code source | Aucun `-sources.jar` sur Google Maven et aucune publication officielle trouvée (recherche non exhaustive) |
| À l'exécution | Exige Google Play services sur le téléphone |

Google publie aussi https://github.com/google/nearby sous Apache 2.0. Le dépôt précise « This is not an officially supported Google product ». Son équivalence avec la bibliothèque Android n'est pas établie.

### 3.3 Play Billing

| Point | Fait |
|---|---|
| Composant | `com.android.billingclient:billing` |
| Dernière version stable | 9.2.1 (2026-12-08). Aucune version n'est retenue par le projet |
| Version minimale acceptée par Google Play | 8, depuis le 2026-08-31 |
| Licence déclarée | La même que Nearby |
| Contenu livré | `classes.jar` de 640 Ko (bytecode), pas de bibliothèque native |
| Dépendances | 46 au total : 5 de Google sous la même licence, 41 sous Apache 2.0 |
| Code source | Aucune publication officielle trouvée (même réserve) |
| À l'exécution | Les demandes sont traitées par l'application Google Play Store |

Les listes de dépendances viennent des fichiers POM. Elles restent à confirmer sur un vrai projet Gradle.

## 4. Comment ces composants seraient réunis

Architecture **prévue**, non réalisée (`docs/02_ARCHITECTURE.md`) :

```text
Un seul AAB / APK, une seule application, un seul processus prévu
├── Interface Flutter/Dart (code RetroDuo)
├── Code Kotlin (RetroDuo) ── appelle ──> Nearby et Billing (bytecode inclus dans l'APK)
│                                              └── communiquent avec Google Play services
│                                                  et Google Play Store (déjà sur le téléphone)
└── Bibliothèque native .so : FCEUmm + code RetroDuo, appelée par interface C (FFI/JNI)
```

- FCEUmm serait compilé depuis ses sources et **inclus** dans l'APK. L'évaluation P00 l'a compilé en liaison statique et en `.so` séparé. Le choix final n'est pas fait.
- Les bibliothèques clientes de Nearby et Billing seraient elles aussi **incluses** dans l'APK. Google l'indique : « These SDKs only require a lightweight client library to be included in your app » ; cette partie « communicates with a full implementation running in the main Google Play services application » ([source](https://developers.google.com/android/guides/overview)).
- Le code RetroDuo appellerait les deux côtés. Aucun appel direct entre FCEUmm et les bibliothèques Google n'est prévu.
- Aucune modification de FCEUmm n'a été faite. Des correctifs sont possibles plus tard.

## 5. Textes à examiner

**Licence du SDK Android**, version du 28 avril 2026 ([texte](https://developer.android.com/studio/terms)) :
- 3.1 : licence accordée « solely to develop applications for compatible implementations of Android ».
- 3.4 : « Except to the extent required by applicable third party licenses, you may not copy (except for backup purposes), modify, adapt, redistribute, decompile, reverse engineer, disassemble, or create derivative works of the SDK or any part of the SDK. »
- 3.5 : les composants du SDK sous licence open source sont régis par cette seule licence.

**GPL version 2** ([texte](https://www.gnu.org/licenses/old-licenses/gpl-2.0.en.html)) :
- §3, exception système : le code source fourni « need not include anything that is normally distributed […] with the major components (compiler, kernel, and so on) of the operating system on which the executable runs, unless that component itself accompanies the executable ».
- §6 : « You may not impose any further restrictions on the recipients' exercise of the rights granted herein. »

**GPL version 3** ([texte](https://www.gnu.org/licenses/gpl-3.0.en.html)) : §1 (« System Libraries »), §6 (« Installation Information »), §7 (permissions additionnelles), §10 (restrictions supplémentaires).

**Position publiée par la FSF**, auteur de la GPL :
- « If you want your GPLed program to link against a library not covered by the system library exception, you need to provide permission to do that. » ([FSF, 2019](https://www.fsf.org/blogs/licensing/licensing-and-compliance-lab-the-most-frequently-asked-frequently-asked-questions))
- Apache 2.0 est présentée comme compatible avec la GPL version 3, mais pas avec la version 2 ([liste des licences](https://www.gnu.org/licenses/license-list.en.html#apache2)). Or les dépendances AndroidX et Kotlin sont sous Apache 2.0.
- FAQ à lire à la source : [bibliothèques incompatibles](https://www.gnu.org/licenses/gpl-faq.en.html#GPLIncompatibleLibs), [bibliothèques système](https://www.gnu.org/licenses/gpl-faq.en.html#SystemLibraryException), [liaison statique ou dynamique](https://www.gnu.org/licenses/gpl-faq.en.html#GPLStaticVsDynamic).

**Google Play** :
- [Contrat de distribution](https://play.google/developer-distribution-agreement.html) (15 septembre 2025), §5.3 : licence accordée à l'utilisateur, qui prévaut sur un EULA contraire.
- [Politique de paiement](https://support.google.com/googleplay/android-developer/answer/9858738) : les achats numériques dans l'application passent par le système de Google Play, sauf exceptions. Ces exceptions varient selon les pays et évoluent.

## 6. Variantes à départager

Aucune n'est choisie. La dernière colonne décrit l'effet produit, pas la conformité.

| Variante | Nearby dans l'APK | Billing dans l'APK | Effet |
|---|---|---|---|
| A. Architecture prévue | oui | oui | Aucun changement de produit |
| B. Transport par les API Android (Wi-Fi local, Wi-Fi Direct ou Bluetooth) | non | oui | Plus de travail réseau ; téléphones sans services Google couverts |
| C. Premium vendu dans une seconde application payante | oui ou non | non | Parcours d'achat moins simple ; conformité à la politique Google Play à vérifier |
| D. Aucune bibliothèque Google non libre | non | non | Pas de Premium intégré, ou variante C |
| E. Autre moteur, sans GPL | oui | oui | Le seul candidat permissif évalué (agnes, MIT) ne gère que 4 types de cartouches : catalogue moderne impossible |

## 7. Questions posées

1. Inclure Nearby ou Billing dans le même APK que FCEUmm est-il permis par la GPL ? La réponse change-t-elle entre les versions 2 et 3 ?
2. L'exception « bibliothèque système » s'applique-t-elle à ces bibliothèques, alors que leur partie cliente est incluse dans l'APK ?
3. La réponse dépend-elle de la technique de liaison, ou d'une séparation en plusieurs processus ou applications ?
4. Une permission additionnelle accordée par SwiftUp sur son propre code suffit-elle, sans l'accord des auteurs de FCEUmm ?
5. La clause 3.4 de la licence du SDK permet-elle de redistribuer ces bibliothèques dans un APK sous GPL ?
6. Passer de « GPL 2 ou ultérieure » à la GPL version 3 pour l'ensemble est-il possible malgré les fichiers sans mention ou sans version (§3.1) ?
7. La distribution par Google Play (signature par Google, licence d'utilisateur du §5.3) respecte-t-elle la GPL, notamment les « Installation Information » de la version 3 ?
8. Quelles obligations pratiques en découlent : publication du code source, mentions dans l'application, durée, scripts de compilation ?
9. Les jeux préinstallés sous d'autres licences restent-ils des œuvres séparées du programme ?
10. Parmi les variantes B à E, laquelle lève le risque ? Les API Android de la variante B posent-elles une difficulté comparable ?

Questions complémentaires sur les jeux (`02_CATALOGUE_ET_DROITS.md`) :

11. La licence publiée par l'auteur suffit-elle comme preuve de droits, ou faut-il un accord écrit pour chaque jeu ?
12. Thwaite est sous GPL, mais son auteur décrit sa musique comme inspirée d'Animal Crossing. Que faut-il obtenir avant de le distribuer ?

**Réponse attendue :** un écrit daté et référencé, qui répond aux questions 1 à 5 et désigne les variantes acceptables avec leurs conditions. Il sera versé au dossier d'ADR-001.

## 8. Limites de ce dossier

- Les citations de la licence SDK, des pages Google et de la page FSF ont été lues à la source le 2026-12-15. Celles de gnu.org ont été lues par un outil automatique, et les réponses de la FAQ n'ont pas pu être extraites intégralement. **À relire en ligne avant usage.**
- L'inventaire de FCEUmm repose sur les mentions en tête de fichier, pas sur une recherche d'antériorité.
- Les conditions affichées dans la Play Console n'ont pas été consultées.
- Empreintes SHA-256 des fichiers examinés :
  - `play-services-nearby-19.5.1.aar` : `ad7f451f7e98dff862230d6cfd6b57cd408fb3421a9cd2ebc705e5ed07b03d9c`
  - `billing-9.2.1.aar` : `6b337b7c7231ac09fa0eb60d7dba45d4f33f1912875192d2a5ec282c136ddbbb`
